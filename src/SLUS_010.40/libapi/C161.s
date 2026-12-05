.include "bios.inc"
.set noreorder

.text
biosfunc SystemError, 0xA0, 0xA1
