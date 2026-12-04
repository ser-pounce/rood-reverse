.include "bios.inc"
.set noreorder

.text
__ps_libinfo__:
    .ascii "Ps\x00\0\0\0\x45\0"

biosfunc _96_remove, 0xA0, 0x72
