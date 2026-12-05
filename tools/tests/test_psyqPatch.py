import unittest

from tools.etc.psyqPatch import comm_alignment, patch_line, process_lines


class PsyqPatchTests(unittest.TestCase):
    def test_header_is_first(self):
        self.assertEqual(process_lines(['\tnop\n']), ['.include "macro.inc"\n', '\tnop\n'])

    def test_move_becomes_addu(self):
        self.assertEqual(patch_line('\tmove\t$16,$4\n'), ['\taddu\t$16,$4,$0\n'])

    def test_other_lines_pass_through(self):
        for line in ['\tmovn\t$2,$3,$4\n', '# move\n', '\t.align\t2\n', 'label:\n']:
            self.assertEqual(patch_line(line), [line])

    def test_comm_becomes_bss_definition(self):
        self.assertEqual(
            patch_line('\t.comm\tStRgb24,4\n'),
            [
                '\t.globl\tStRgb24\n',
                '\t.pushsection\t.bss\n',
                '\t.align\t2\n',
                'StRgb24:\n',
                '\t.space\t4\n',
                '\t.popsection\n',
            ],
        )

    def test_comm_alignment_is_rounded_down_and_capped_at_eight(self):
        self.assertEqual([comm_alignment(n) for n in (1, 2, 4, 6, 8, 12, 16, 1400)],
                         [0, 1, 2, 2, 3, 3, 3, 3])

    def test_remu_is_expanded_with_divide_first(self):
        self.assertEqual(
            patch_line('\tremu\t$2,$5,$4\n'),
            [
                '\t.set\tnoreorder\n',
                '\tdivu\t$0,$5,$4\n',
                '\tbnez\t$4,1f\n',
                '\tnop\n',
                '\tbreak\t7\n',
                '1:\n',
                '\t.set\treorder\n',
                '\tmfhi\t$2\n',
            ],
        )

    def test_divu_takes_the_quotient(self):
        self.assertEqual(patch_line('\tdivu\t$2,$5,$4\n')[-1], '\tmflo\t$2\n')

    def test_lcomm_is_untouched(self):
        self.assertEqual(patch_line('\t.lcomm\ts.2,4\n'), ['\t.lcomm\ts.2,4\n'])


if __name__ == '__main__':
    unittest.main()
