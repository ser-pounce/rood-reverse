.include "bios.inc"
.set noreorder

.text
biosfunc UnDeliverEvent, 0xB0, 0x20
