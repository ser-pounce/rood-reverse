.include "bios.inc"
.set noreorder

.text
biosfunc setjmp, 0xA0, 0x13
