.include "bios.inc"
.set noreorder

.text
biosfunc printf, 0xA0, 0x3F
