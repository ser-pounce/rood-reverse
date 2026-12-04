.include "bios.inc"
.set noreorder

.text
biosfunc write, 0xB0, 0x35
