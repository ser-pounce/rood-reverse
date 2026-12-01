.include "macro.inc"
.set noreorder

.lcomm saveRa, 4
.lcomm unused, 4
.lcomm enablePad, 4
.lcomm disablePad, 4

.text
glabel EnablePAD
    lw      $t1, enablePad
    .nop
    jr      $t1
    .nop
endlabel EnablePAD

glabel DisablePAD
    lw      $t1, disablePad
    .nop
    jr      $t1
    .nop
endlabel DisablePAD

glabel _patch_pad
    sw      $ra, saveRa
    jal     EnterCriticalSection
    .nop
    li      $t1, 0x57
    li      $t2, 0xB0
    jalr    $t2
    .nop
    lw      $v0, 0x16C($v0)
    li      $t1, 0xB
    add     $v1, $v0, 0x884
    sw      $v1, enablePad
    add     $v1, $v0, 0x894
    sw      $v1, disablePad
0:
    sw      $zero, 0x594($v0)
    addu    $v0, 0x4
    addu    $t1, -0x1
    bnez    $t1, 0b
    .nop
    jal     FlushCache
    .nop
    lw      $ra, saveRa
    .nop
    jr      $ra
    .nop
endlabel _patch_pad
