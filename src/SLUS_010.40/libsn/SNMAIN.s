.include "macro.inc"
.set noreorder

.data
__initialised:  .word 0
__heapbase:     .word 0
__heapsize:     .word 0
__text:         .word 0x80010AA4
__textlen:      .word 0x0001EA90
__data:         .word 0x8002F534
__datalen:      .word 0x00004140
__bss:          .word 0x80033680
__bsslen:       .word 0x0000CB28

.section .sdata
gpBase: .word 0 # _gp points here

.section .sbss
__ra_temp:
    .space 8

.text
glabel __SN_ENTRY_POINT
    la      $v0, __ra_temp
    la      $v1, D_800401A8
0:
    sw      $zero, 0x0($v0)
    addiu   $v0, 0x4
.set noat
    sltu    $at, $v0, $v1
    bnez    $at, 0b
.set at
    .nop
    lw      $v0, _ramsize
    .nop
    addi    $v0, -0x8
    lui     $t0, 0x8000
    or      $sp, $v0, $t0
    la      $a0, D_800401A8
    sll     $a0, 3
    srl     $a0, 3
    lw      $v1, _stacksize
    .nop
    subu    $a1, $v0, $v1
    subu    $a1, $a0
    sw      $a1, __heapsize
    or      $a0, $t0
    sw      $a0, __heapbase
    sw      $ra, __ra_temp
    la      $gp, _gp
    addu    $fp, $sp, $zero
    jal     InitHeap
    addi    $a0, 0x4
    lw      $ra, __ra_temp
    .nop
    jal     vs_main_exec
    .nop
    break   0, 1
endlabel __SN_ENTRY_POINT

glabel __main
    lw      $t0, __initialised
    addiu   $sp, -0x10
    sw      $s0, 0x4($sp)
    sw      $s1, 0x8($sp)
    sw      $ra, 0xC($sp)
    bnez    $t0, 1f
    ori     $t0, $zero, 0x1
    sw      $t0, __initialised
    la      $s0, .ctors
    la      $s1, __nCtors
    beqz    $s1, 1f
    .nop
0:
    lw      $t0, 0x0($s0)
    addiu   $s0, 0x4
    jalr    $t0
    addiu   $s1, -0x1
    bnez    $s1, 0b
    .nop
1:
    lw      $ra, 0xC($sp)
    lw      $s1, 0x8($sp)
    lw      $s0, 0x4($sp)
    addiu   $sp, 0x10
    jr      $ra
    .nop
endlabel __main

glabel __do_global_dtors
    lw      $t0, __initialised
    addiu   $sp, -0x10
    sw      $s0, 0x4($sp)
    sw      $s1, 0x8($sp)
    sw      $ra, 0xC($sp)
    beqz    $t0, 1f
    .nop
    la      $s0, .dtors
    la      $s1, __nDtors
    beqz    $s1, 1f
    .nop
0:
    lw      $t0, 0x0($s0)
    addiu   $s0, 0x4
    jalr    $t0
    addiu   $s1, -0x1
    bnez    $s1, 0b
    .nop
1:
    lw      $ra, 0xC($sp)
    lw      $s1, 0x8($sp)
    lw      $s0, 0x4($sp)
    addiu   $sp, 0x10
    jr      $ra
    .nop
endlabel __do_global_dtors
