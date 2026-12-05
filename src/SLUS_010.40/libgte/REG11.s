.include "macro.inc"
.set noreorder

glabel SetFarColor
    sll     $a0, 4
    sll     $a1, 4
    sll     $a2, 4
    ctc2    $a0, $21
    ctc2    $a1, $22
    ctc2    $a2, $23
    j       $ra
    .nop
endlabel SetFarColor
