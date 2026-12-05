.ifndef .L_BIOS_INC
.L_BIOS_INC:

.include "macro.inc"

## Kernel entry stubs used by the Psy-Q libapi/libc/libcard modules

# Jump through BIOS function table \table (0xA0, 0xB0 or 0xC0) to function \id
.macro biosfunc name, table, id
glabel \name
    li      $t2, \table
    jr      $t2
     li     $t1, \id
endlabel \name
.endm

# Leaf function issuing syscall \id
.macro sysfunc name, id
glabel \name
    li      $a0, \id
    syscall 0
    jr      $ra
     nop
endlabel \name
.endm

.endif
