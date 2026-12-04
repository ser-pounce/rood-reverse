#pragma once

#include <stddef.h>
#include <libapi.h>
#include <setjmp.h>

void _remove_ChgclrPAD(void);
void _patch_pad(void);
void PAD_init2(long, long*, long, long);
void InitPAD2(char*, long, char*, long);
void StartPAD2(void);
void StopPAD2(void);
int SysDeqIntRP(int, void*);
int SysEnqIntRP(int, void*);
int ChangeClearRCnt(int, int);
int ReadInitPadFlag(void);
void SetInitPadFlag(int flag);
void ResetEntryInt(void);
void HookEntryInt(jmp_buf buf);
void GPU_cw(u_long);
