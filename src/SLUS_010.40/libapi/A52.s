.include "bios.inc"
.set noreorder

.text
biosfunc read, 0xB0, 0x34
