.include "macro.inc"
.set noreorder

.lcomm saveRa, 4

.text
glabel _ExitCard
    sw      $ra, saveRa
    jal     EnterCriticalSection
    nop
    li      $t1, 0x56
    li      $t2, 0xB0
    jalr    $t2
    nop
    lw      $v0, 0x18($v0)
    la      $t2, clearWords
    la      $t1, clearWordsEnd
0:
    lw      $v1, 0x0($t2)
    nop
    sw      $v1, 0x70($v0)
    addiu   $t2, 0x4
    bne     $t2, $t1, 0b
    addiu   $v0, 0x4
    jal     FlushCache
    nop
    jal     ExitCriticalSection
    nop
    lw      $ra, saveRa
    nop
    jr      $ra
    nop
endlabel _ExitCard

/* Copied to offset 0x70 of the BIOS table _patch_card reads from */
clearWords:
    .word 0, 0, 0
clearWordsEnd:
