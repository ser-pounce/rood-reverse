#pragma once

#include "common.h"
#include <stddef.h>
#include <libetc.h>

void* startIntrVSync(void);
void* DMACallback(int dma, void (*func)());
void* InterruptCallback(int irq, void (*func)(void));
int VSyncCallbacks(int ch, void (*f)(void));
u_short GetIntrMask(void);
int SetIntrMask(int mask);

extern volatile long Hcount;
extern volatile long Vcount;
