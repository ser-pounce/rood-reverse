.include "bios.inc"
.set noreorder

.text
biosfunc DeliverEvent, 0xB0, 0x7
