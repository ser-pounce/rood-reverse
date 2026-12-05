.ifndef .L_BIOS_INC
.L_BIOS_INC:

.include "macro.inc"

.set noreorder

.macro biosfunc name, table, id
glabel \name
    li      $t2, \table
    jr      $t2
     li     $t1, \id
endlabel \name
.endm

.macro sysfunc name, id
glabel \name
    li      $a0, \id
    syscall 0
    jr      $ra
     nop
endlabel \name
.endm

.endif
