#pragma once

#include "common.h"
#include <stddef.h>
#include <libds.h>

typedef struct {
    DslCB sync;
    DslCB ready;
    DslCB start;
} DsCallbacks;

extern DsCallbacks dsCallbacks;

DslCB DsStartCallback(DslCB func);
int DS_system_status(int i);
int DS_cw(u_char com, u_char* param);
void parcpy(u_char* dst, u_char* src);
void rescpy(u_char* dst, u_char* src);
int DS_cw_system(u_char com, u_char* param);
void DS_stop(void);
void DS_restart(void);
void DS_close(void);
void DS_init(void);
void DS_sync_callback(DslCB func);
void DS_ready_callback(DslCB func);
void DS_start_callback(DslCB func);
void DS_vsync_callback(void (*func)(void));
int DS_ready(u_char* result);
int DS_sync(u_char* result);
void DS_CQ_flush(void);
DslLOC* DS_lastpos(void);
u_char DS_lastmode(void);
u_char DS_lastread(void);
int ER_active(void);
void ER_clear(void);
