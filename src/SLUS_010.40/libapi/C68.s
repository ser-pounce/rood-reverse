.include "bios.inc"
.set noreorder

.text
biosfunc FlushCache, 0xA0, 0x44
