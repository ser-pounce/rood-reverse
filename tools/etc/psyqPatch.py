"""Assembly filter between cc1 and GNU as for objects that Sony built with GNU as.

PsyQ's library objects were assembled in GNU as's reorder mode (the assembler fills j/jr/jal
delay slots with the preceding instruction, including the tail of a lui/sw macro), not by
ASPSX, so cc1's output goes straight to as with only these changes:

    header      `.include "macro.inc"` is added first.
    move        `move rd,rs` becomes `addu rd,rs,$0`, the encoding the original assembler used.
    .comm       `.comm sym,size` becomes a real definition in .bss, in place. GNU as would turn
                it into a COMMON symbol and ld places those itself, but the layout of a PsyQ
                library's uninitialised globals is reproduced by defining them in order.
    divu/remu   The three-operand macros are expanded the way the old GNU as did it: the divide
                comes first, then the zero check with a nop in its delay slot (binutils 2.7 and
                2.8.1, gas/config/tc-mips.c, do_divu3). Current GNU as moves the divide into
                the branch delay slot instead. Signed div/rem are not handled yet; old gas
                adds an overflow check to those (do_div3).
"""
import re
import sys
from typing import List

MOVE = re.compile(r'^\tmove\t([^,]+),(.+)$')
COMM = re.compile(r'^\t\.comm\t([^,]+),(\d+)$')
UNSIGNED_DIV = re.compile(r'^\t(divu|remu)\t([^,]+),([^,]+),(\$\w+)$')

# Psylink never aligned a common beyond 8 bytes, and rounded smaller ones down to a power of two.
MAX_COMM_ALIGNMENT = 3


def comm_alignment(size: int) -> int:
    return min(size.bit_length() - 1, MAX_COMM_ALIGNMENT)


def patch_line(line: str) -> List[str]:
    text = line.rstrip('\n')

    if match := MOVE.match(text):
        return [f'\taddu\t{match.group(1)},{match.group(2)},$0\n']

    if match := COMM.match(text):
        symbol, size = match.group(1), int(match.group(2))
        return [
            f'\t.globl\t{symbol}\n',
            '\t.pushsection\t.bss\n',
            f'\t.align\t{comm_alignment(size)}\n',
            f'{symbol}:\n',
            f'\t.space\t{size}\n',
            '\t.popsection\n',
        ]

    if match := UNSIGNED_DIV.match(text):
        op, dest, dividend, divisor = match.groups()
        result = 'mflo' if op == 'divu' else 'mfhi'
        return [
            '\t.set\tnoreorder\n',
            f'\tdivu\t$0,{dividend},{divisor}\n',
            f'\tbnez\t{divisor},1f\n',
            '\tnop\n',
            '\tbreak\t7\n',
            '1:\n',
            '\t.set\treorder\n',
            f'\t{result}\t{dest}\n',
        ]

    return [line]


def process_lines(lines: List[str]) -> List[str]:
    output = ['.include "macro.inc"\n']
    for line in lines:
        output.extend(patch_line(line))
    return output


if __name__ == '__main__':
    sys.stdout.writelines(process_lines(sys.stdin.readlines()))
