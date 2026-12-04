.include "bios.inc"
.set noreorder

.text
biosfunc HookEntryInt, 0xB0, 0x19
