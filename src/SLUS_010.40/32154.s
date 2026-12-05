.include "macro.inc"

.set noat
.set noreorder

.section .rodata

dlabel D_80040C18
    .short 4096, 4127, 4159, 4190, 4222, 4252, 4283, 4314
    .short 4344, 4374, 4404, 4434, 4463, 4492, 4521, 4550
    .short 4579, 4608, 4636, 4664, 4692, 4720, 4748, 4775
    .short 4802, 4830, 4857, 4884, 4910, 4937, 4964, 4990
    .short 5016, 5042, 5068, 5094, 5120, 5145, 5170, 5196
    .short 5221, 5246, 5271, 5296, 5320, 5345, 5369, 5394
    .short 5418, 5442, 5466, 5490, 5514, 5538, 5561, 5585
    .short 5608, 5632, 5655, 5678, 5701, 5724, 5747, 5769
    .short 5792, 5815, 5837, 5860, 5882, 5904, 5926, 5948
    .short 5970, 5992, 6014, 6036, 6058, 6079, 6101, 6122
    .short 6144, 6165, 6186, 6207, 6228, 6249, 6270, 6291
    .short 6312, 6333, 6353, 6374, 6394, 6415, 6435, 6456
    .short 6476, 6496, 6516, 6536, 6556, 6576, 6596, 6616
    .short 6636, 6656, 6675, 6695, 6714, 6734, 6753, 6773
    .short 6792, 6811, 6830, 6850, 6869, 6888, 6907, 6926
    .short 6945, 6963, 6982, 7001, 7020, 7038, 7057, 7075
    .short 7094, 7112, 7131, 7149, 7168, 7186, 7204, 7222
    .short 7240, 7258, 7276, 7294, 7312, 7330, 7348, 7366
    .short 7384, 7401, 7419, 7437, 7454, 7472, 7489, 7507
    .short 7524, 7542, 7559, 7576, 7594, 7611, 7628, 7645
    .short 7662, 7680, 7697, 7714, 7731, 7747, 7764, 7781
    .short 7798, 7815, 7832, 7848, 7865, 7882, 7898, 7915
    .short 7931, 7948, 7964, 7981, 7997, 8014, 8030, 8046
    .short 8062, 8079, 8095, 8111, 8127, 8143, 8159, 8175
enddlabel D_80040C18

dlabel D_80040D98
    .short 4096, 4064, 4033, 4003, 3973, 3944, 3916, 3888
    .short 3861, 3835, 3809, 3783, 3758, 3734, 3710, 3686
    .short 3663, 3640, 3618, 3596, 3575, 3554, 3533, 3513
    .short 3493, 3473, 3454, 3435, 3416, 3397, 3379, 3361
    .short 3344, 3327, 3310, 3293, 3276, 3260, 3244, 3228
    .short 3213, 3197, 3182, 3167, 3153, 3138, 3124, 3110
    .short 3096, 3082, 3069, 3055, 3042, 3029, 3016, 3003
    .short 2991, 2978, 2966, 2954, 2942, 2930, 2919, 2907
    .short 2896, 2885, 2873, 2862, 2852, 2841, 2830, 2820
    .short 2809, 2799, 2789, 2779, 2769, 2759, 2749, 2740
    .short 2730, 2721, 2711, 2702, 2693, 2684, 2675, 2666
    .short 2657, 2649, 2640, 2631, 2623, 2615, 2606, 2598
    .short 2590, 2582, 2574, 2566, 2558, 2550, 2543, 2535
    .short 2528, 2520, 2513, 2505, 2498, 2491, 2484, 2477
    .short 2469, 2462, 2456, 2449, 2442, 2435, 2428, 2422
    .short 2415, 2409, 2402, 2396, 2389, 2383, 2377, 2371
    .short 2364, 2358, 2352, 2346, 2340, 2334, 2328, 2322
    .short 2317, 2311, 2305, 2299, 2294, 2288, 2283, 2277
    .short 2272, 2266, 2261, 2255, 2250, 2245, 2239, 2234
    .short 2229, 2224, 2219, 2214, 2209, 2204, 2199, 2194
    .short 2189, 2184, 2179, 2174, 2170, 2165, 2160, 2155
    .short 2151, 2146, 2142, 2137, 2133, 2128, 2124, 2119
    .short 2115, 2110, 2106, 2102, 2097, 2093, 2089, 2084
    .short 2080, 2076, 2072, 2068, 2064, 2060, 2056, 2052
enddlabel D_80040D98

.space 0xC

.text

glabel SetFogNear
    sll        $v0, $a0, 2
    addu       $v0, $a0
    sll        $v0, 6
    negu       $v0, $v0
    div        $zero, $v0, $a1
    lui        $a2, (0x1400000 >> 16)
    ctc2       $a2, $28
    mflo       $a0
    ctc2       $a0, $27
    jr         $ra
     nop
endlabel SetFogNear

glabel func_80041980
    lwc2       $9, 0($a0)
    lwc2       $10, 0x4($a0)
    lwc2       $11, 0x8($a0)
    nop
    sqr        0
    swc2       $25, 0($a1)
    swc2       $26, 0x4($a1)
    swc2       $27, 0x8($a1)
    jr         $ra
     addu      $v0, $a1, $zero
endlabel func_80041980

glabel OuterProduct0
    cfc2       $t5, $0
    cfc2       $t6, $2
    cfc2       $t7, $4
    lw         $t0, 0($a0)
    lw         $t1, 0x4($a0)
    lw         $t2, 0x8($a0)
    ctc2       $t0, $0
    ctc2       $t1, $2
    ctc2       $t2, $4
    lwc2       $11, 0x8($a1)
    lwc2       $9, 0($a1)
    lwc2       $10, 0x4($a1)
    nop
    op         1
    swc2       $25, 0($a2)
    swc2       $26, 0x4($a2)
    swc2       $27, 0x8($a2)
    ctc2       $t5, $0
    ctc2       $t6, $2
    ctc2       $t7, $4
    jr         $ra
     nop
endlabel OuterProduct0

glabel DpqColor
    lwc2       $6, 0($a0)
    mtc2       $a1, $8
    nop
    dpcs
    swc2       $22, 0($a2)
  0:
    jr         $ra
     nop
endlabel DpqColor

glabel func_80041A1C
    mtc2       $a0, $30
    la         $v0, D_80040D98
    mfc2       $t2, $31
    addi       $t1, $zero, 0x1F
    srl        $t0, $t2, 5
    bnez       $t0, 0b
     andi      $t2, 0x1E
    sub        $t1, $t2
    addi       $t3, $t2, -0x18
    bltz       $t3, 0f
     li        $t0, 0x18
    sllv       $a0, $a0, $t3
    bgez       $zero, 1f
  0:
     sub       $t0, $t2
    srav       $a0, $a0, $t0
  1:
    sll        $a0, 1
    addu       $v0, $a0
    lh         $t0, -0x80($v0)
    sra        $t1, 1
    sw         $t1, 0($a2)
    jr         $ra
     sw        $t0, 0($a1)
endlabel func_80041A1C

glabel func_80041A78
    lw         $t0, 0($a0)
    addu       $a3, $ra, $zero
    lw         $t1, 0x4($a0)
    jal        func_80041AF4
     lw        $t2, 0x8($a0)
    bgez       $zero, 0f
     addu      $ra, $a3, $zero
endlabel func_80041A78

glabel VectorNormal
    lw         $t0, 0($a0)
    lw         $t1, 0x4($a0)
    addu       $a3, $ra, $zero
    jal        func_80041AF4
     lw        $t2, 0x8($a0)
    sw         $t0, 0($a1)
    addu       $ra, $a3, $zero
    sw         $t1, 0x4($a1)
    jr         $ra
     sw        $t2, 0x8($a1)
endlabel VectorNormal

glabel VectorNormalSS
    lw         $t0, 0($a0)
    addu       $a3, $ra, $zero
    sra        $t1, $t0, 16
    sll        $t0, 16
    sra        $t0, 16
    jal        func_80041AF4
     lh        $t2, 0x4($a0)
    addu       $ra, $a3, $zero
  0:
    sll        $t1, 16
    andi       $t0, 0xFFFF
    or         $t0, $t1, $t0
    sw         $t0, 0($a1)
    jr         $ra
     sh        $t2, 0x4($a1)
endlabel VectorNormalSS

glabel func_80041AF4
    mtc2       $t0, $9
    mtc2       $t1, $10
    mtc2       $t2, $11
    la         $t7, D_80040D98
    sqr        0
    mfc2       $t3, $25
    mfc2       $t4, $26
    mfc2       $t5, $27
    add        $t3, $t4
    add        $v0, $t3, $t5
    mtc2       $v0, $30
    li         $t3, -0x2
    li         $t6, 0x1F
    mfc2       $v1, $31
    mtc2       $t0, $9
    and        $v1, $t3
    addi       $t3, $v1, -0x18
    bltz       $t3, 0f
     li        $t4, 0x18
    bgez       $zero, 1f
     sllv      $t4, $v0, $t3
  0:
    sub        $t3, $t4, $v1
    srav       $t4, $v0, $t3
  1:
    sll        $t4, 1
    addu       $t5, $t4, $t7
    lh         $t5, -0x80($t5)
    mtc2       $t1, $10
    mtc2       $t5, $8
    mtc2       $t2, $11
    sub        $t6, $v1
    sra        $t6, 1
    gpf        0
    mfc2       $t0, $25
    mfc2       $t1, $26
    mfc2       $t2, $27
    srav       $t0, $t0, $t6
    srav       $t1, $t1, $t6
    jr         $ra
     srav      $t2, $t2, $t6
endlabel func_80041AF4

glabel SquareRoot0
    mtc2       $a0, $30
    la         $v0, D_80040C18
    mfc2       $t2, $31
    addi       $t1, $zero, 0x1F
    srl        $t0, $t2, 5
    bnez       $t0, 2f
     andi      $t2, 0x1E
    sub        $t1, $t2
    addi       $a1, $t2, -0x18
    bltz       $a1, 0f
     li        $t0, 0x18
    sllv       $a0, $a0, $a1
    bgez       $zero, 1f
  0:
     sub       $t0, $t2
    srav       $a0, $a0, $t0
  1:
    sll        $a0, 1
    addu       $v0, $a0
    lh         $t0, -0x80($v0)
    sra        $t1, 1
    sllv       $t0, $t0, $t1
  2:
    jr         $ra
     srl       $v0, $t0, 12
endlabel SquareRoot0

glabel SquareRoot12
    mtc2       $a0, $30
    la         $v0, D_80040C18
    mfc2       $t2, $31
    li         $t1, 0x13
    srl        $t0, $t2, 5
    bnez       $t0, 2f
     addu      $t3, $zero, $zero
    andi       $t2, 0x1E
    sub        $t1, $t2
    addi       $a1, $t2, -0x18
    bltz       $a1, 0f
     li        $t0, 0x18
    sllv       $a0, $a0, $a1
    bgez       $zero, 1f
  0:
     sub       $t0, $t2
    srav       $a0, $a0, $t0
  1:
    sll        $a0, 1
    addu       $v0, $a0
    lh         $t0, -0x80($v0)
    sra        $t1, 1
    bgtz       $t1, 2f
     sllv      $t3, $t0, $t1
    neg        $t1, $t1
    bgez       $zero, 2f
     srlv      $t3, $t0, $t1
  2:
    jr         $ra
     addu      $v0, $t3, $zero
endlabel SquareRoot12

glabel MulMatrix
    j          0f
     addu      $a2, $zero, $a0
  alabel func_80041C68
    addu       $a2, $zero, $a1
  0:
    lw         $t0, 0($a0)
    lw         $t1, 0x4($a0)
    lw         $t2, 0x8($a0)
    lw         $t3, 0xC($a0)
    lw         $t4, 0x10($a0)
    ctc2       $t0, $0
    ctc2       $t1, $1
    ctc2       $t2, $2
    ctc2       $t3, $3
    ctc2       $t4, $4
    lw         $t1, 0x4($a1)
    lw         $t2, 0x8($a1)
    lw         $t4, 0x10($a1)
    lui        $t9, (0xFFFF0000 >> 16)
    and        $t5, $t2, $t9
    andi       $t6, $t1, 0xFFFF
    or         $t5, $t6
    mtc2       $t5, $0
    mtc2       $t4, $1
    addu       $v0, $zero, $a2
    rtv0
    lw         $t0, 0($a1)
    lw         $t3, 0xC($a1)
    sll        $t6, $t2, 16
    srl        $t5, $t0, 16
    or         $t5, $t6
    srl        $t6, $t3, 16
    mfc2       $a1, $9
    mfc2       $a2, $10
    mfc2       $a3, $11
    mtc2       $t5, $0
    mtc2       $t6, $1
    sll        $a2, 16
    rtv0
    and        $t7, $t1, $t9
    andi       $t8, $t0, 0xFFFF
    or         $t7, $t8
    andi       $a1, 0xFFFF
    sh         $a3, 0x10($v0)
    mfc2       $t0, $9
    mfc2       $t1, $10
    mfc2       $t2, $11
    mtc2       $t7, $0
    mtc2       $t3, $1
    andi       $t1, 0xFFFF
    rtv0
    or         $t1, $a2
    sw         $t1, 0x8($v0)
    sll        $t0, 16
    sll        $t2, 16
    mfc2       $t3, $9
    mfc2       $t4, $10
    mfc2       $t5, $11
    andi       $t3, 0xFFFF
    or         $t3, $t0
    sw         $t3, 0($v0)
    sll        $t4, 16
    or         $t4, $a1
    sw         $t4, 0x4($v0)
    andi       $t5, 0xFFFF
    or         $t5, $t2
    jr         $ra
     sw        $t5, 0xC($v0)
endlabel MulMatrix
