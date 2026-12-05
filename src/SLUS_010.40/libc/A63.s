.include "bios.inc"

__ps_libinfo__:
    .ascii "Ps\x01\0\0\0\x45\0"

biosfunc std_out_puts, 0xB0, 0x3F
