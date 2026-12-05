.include "bios.inc"
.set noreorder

.text
biosfunc ReturnFromException, 0xB0, 0x17
