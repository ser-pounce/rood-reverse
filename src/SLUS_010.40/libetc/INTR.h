#pragma once

void* DMACallback(int dma, void (*func)());
void* InterruptCallback(int irq, void (*func)(void));
