.include "bios.inc"
.set noreorder

.text
biosfunc DisableEvent, 0xB0, 0xD
