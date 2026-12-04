.include "bios.inc"
.set noreorder

.text
biosfunc ResetEntryInt, 0xB0, 0x18
