"""
Emulates PSYLINK, aligns .bss to 4 bytes, or 8 when it has a common of 8 bytes or more

Usage: bssAlign.py LINK_LD
"""

import os
import re
import sys

PIECE = re.compile(r'^(\s*)(?:\. = ALIGN\(\d+\); )?(\S+\.o\(\.bss\);)', re.M)
COMM = re.compile(r'^\s*\.comm\s+[^,]+,(\d+)', re.M)


def alignment(script):
    for line in PIECE.finditer(script):
        obj = line.group(2)[:-len('(.bss);')]
        cc1 = obj[:-len('.o')] + '.cc1.s'
        if obj.endswith('.c.o') and os.path.exists(cc1):
            with open(cc1) as f:
                if any(int(size) >= 8 for size in COMM.findall(f.read())):
                    return 8
    return 4


if __name__ == '__main__':
    with open(sys.argv[1]) as f:
        script = f.read()
    align = alignment(script)
    aligned = PIECE.sub(lambda m: f'{m.group(1)}. = ALIGN({align}); {m.group(2)}', script)
    if aligned != script:
        with open(sys.argv[1], 'w') as f:
            f.write(aligned)
