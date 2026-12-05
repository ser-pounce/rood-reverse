.include "macro.inc"
.set noreorder

glabel SetGeomScreen
    ctc2    $a0, $26
    j       $ra
    .nop
endlabel SetGeomScreen
