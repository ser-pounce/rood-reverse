.include "macro.inc"
.set noreorder

.lcomm saveRa, 4

.text
glabel _patch_card_info
    sw      $ra, saveRa
    li      $t1, 0x57
    li      $t2, 0xB0
    jalr    $t2
    nop
    li      $t2, 0x9
    lw      $v0, 0x16C($v0)
    nop
    add     $v1, $v0, 0x1988
    jal     FlushCache
    sw      $zero, 0x0($v1)
    lw      $ra, saveRa
    nop
    jr      $ra
    nop
endlabel _patch_card_info

/* Copied to 0xDF80 by _copy_memcard_patch */
patchDF80:
    lhu     $t7, 0xA($v1)
    lui     $t0, 0
    or      $t8, $t7, $v0
    ori     $t9, $t8, 0x12
    sh      $t9, 0xA($v1)
    li      $t0, 0x28
0:
    addiu   $t0, -0x1
    bnez    $t0, 0b
    nop
    jr      $ra
    nop

/* Copied to 0xDFAC by _copy_memcard_patch */
patchDFAC:
    lw      $v0, 0x1074($v1)
    nop
    andi    $v0, 0x80
    beqz    $v0, 1f
    nop
0:
    lw      $v0, 0x1044($v1)
    nop
    andi    $v0, 0x80
    bnez    $v0, 0b
    nop
    lui     $v0, 0x1
    lw      $v0, -0x2004($v0)
    nop
    jr      $v0
    nop
1:
    jr      $ra
    nop
patchEnd:

/* Copied into the BIOS by _patch_card */
patchCard:
    lui     $v0, %hi(0xA000DFAC)
    addiu   $v0, %lo(0xA000DFAC)
    jr      $v0
    nop
    nop

/* Copied into the BIOS by _patch_card2 */
patchCard2:
    lui     $t0, %hi(0xA000DF80)
    addiu   $t0, %lo(0xA000DF80)
    jalr    $t0
    nop
    nop
patchCard2End:

glabel _patch_card
    sw      $ra, saveRa
    jal     EnterCriticalSection
    nop
    li      $t1, 0x56
    li      $t2, 0xB0
    jalr    $t2
    nop
    lw      $v0, 0x18($v0)
    nop
    lw      $v1, 0x70($v0)
    nop
    andi    $t1, $v1, 0xFFFF
    sll     $t1, 16
    lw      $v1, 0x74($v0)
    nop
    andi    $t2, $v1, 0xFFFF
    addu    $v1, $t1, $t2
    addiu   $v0, $v1, 0x28
    la      $t2, patchCard
    la      $t1, patchCard2
0:
    lw      $v1, 0x0($t2)
    nop
    sw      $v1, 0x0($v0)
    addiu   $t2, 0x4
    bne     $t2, $t1, 0b
    addiu   $v0, 0x4
    .set noat
    lui     $at, 0x1
    jal     FlushCache
    sw      $v0, -0x2004($at)
    .set at
    lw      $ra, saveRa
    nop
    jr      $ra
    nop
endlabel _patch_card

glabel _patch_card2
    sw      $ra, saveRa
    jal     EnterCriticalSection
    nop
    li      $t1, 0x57
    li      $t2, 0xB0
    jalr    $t2
    nop
    lw      $v0, 0x16C($v0)
    nop
    lw      $v1, 0x9C8($v0)
    la      $t2, patchCard2
    la      $t1, patchCard2End
0:
    lw      $t0, 0x0($t2)
    nop
    sw      $t0, 0x9C8($v0)
    addiu   $t2, 0x4
    bne     $t2, $t1, 0b
    addiu   $v0, 0x4
    jal     FlushCache
    nop
    lw      $ra, saveRa
    nop
    jr      $ra
    nop
endlabel _patch_card2

glabel _copy_memcard_patch
    li      $v0, 0xDF80
    la      $t2, patchDF80
    la      $t1, patchEnd
0:
    lw      $v1, 0x0($t2)
    nop
    sw      $v1, 0x0($v0)
    addiu   $t2, 0x4
    bne     $t2, $t1, 0b
    addiu   $v0, 0x4
    jr      $ra
    nop
endlabel _copy_memcard_patch
