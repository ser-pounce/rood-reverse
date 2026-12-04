.include "bios.inc"
.set noreorder

.text
biosfunc WaitEvent, 0xB0, 0xA
