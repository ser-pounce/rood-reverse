.include "bios.inc"
.set noreorder

.text
biosfunc _card_write, 0xB0, 0x4E
