.include "bios.inc"
.set noreorder

.text
biosfunc _card_status, 0xB0, 0x5C
