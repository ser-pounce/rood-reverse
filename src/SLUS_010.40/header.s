.section .data

header:
    .ascii  "PS-X EXE"
    .word   0, 0
    .word   __SN_ENTRY_POINT
    .word   0
    .word   0x80010000
    .word   SLUS_TEXT_SIZE
    .word   0, 0
    .word   0, 0
    .word   0x801FFFF0
    .word   0
    .word   0, 0, 0, 0, 0
    .ascii  "Sony Computer Entertainment Inc. for North America area"
    .space  0x800 - (. - header)
