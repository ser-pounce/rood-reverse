#include "libetcInternal.h"

static void trapIntrVSync(void);
void func_80020058(int, void (*)(void));
static void memclr(void (**ptr)(void), int count);

static void (*vsyncCallbacks[8])(void) = { 0 };
volatile long Vcount = 0;
static int* rcnt1Mode = (int*)0x1F801114;

void* startIntrVSync(void)
{
    *rcnt1Mode = 0x100;
    Vcount = 0;

    memclr(vsyncCallbacks, 8);
    InterruptCallback(0, trapIntrVSync);

    return func_80020058;
}

static void trapIntrVSync(void)
{
    int i;

    ++Vcount;
    for (i = 0; i < 8; ++i) {
        if (vsyncCallbacks[i] != NULL) {
            vsyncCallbacks[i]();
        }
    }
}

void func_80020058(int index, void (*callback)(void))
{
    if (callback != vsyncCallbacks[index]) {
        vsyncCallbacks[index] = callback;
    }
}

static void memclr(void (**ptr)(void), int count)
{
    while (count-- != 0) {
        *ptr++ = NULL;
    }
}
