.include "bios.inc"
.set noreorder

.text
biosfunc _card_read, 0xB0, 0x4F
