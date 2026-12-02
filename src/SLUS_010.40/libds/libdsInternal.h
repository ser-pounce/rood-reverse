#pragma once

#include <stddef.h>
#include <libds.h>

DslCB DsStartCallback(DslCB func);
int DS_system_status(int i);
int DS_cw(u_char com, u_char* param);
int DS_cw_system(u_char com, u_char* param);
void DS_stop(void);
void DS_restart(void);
void DS_CQ_flush(void);
DslLOC* DS_lastpos(void);
u_char DS_lastmode(void);
u_char DS_lastread(void);
int ER_active(void);
void ER_clear(void);
