#include <stddef.h>
#include <libapi.h>

typedef struct {
    void* next;
    int (*func2)(void);
    int (*func1)(void);
    int dummy;
} IntRP;

void _remove_ChgclrPAD(void);
void _patch_pad(void);
void PAD_init2(long, long*, long, long);
void InitPAD2(char*, long, char*, long);
void StartPAD2(void);
void StopPAD2(void);
int SysDeqIntRP(int, void*);
int SysEnqIntRP(int, void*);
static int SetPatchPad(void);
static int RemovePatchPad(void);
static int Pad1(void);
static int IsVSync(void);

static int initPadFlag = 0;
static volatile u_short* sio = (u_short*)0x1F801040;
static volatile int* intc = (int*)0x1F801070;
static IntRP patch0;

void SetInitPadFlag(int flag) { initPadFlag = flag; }

int ReadInitPadFlag(void) { return initPadFlag; }

long PAD_init(long mode, long* tbl, long a2, long a3)
{
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    PAD_init2(mode, tbl, a2, a3);

    initPadFlag = 1;

    return 1;
}

long InitPAD(char* bufA, long lenA, char* bufB, long lenB)
{
    _remove_ChgclrPAD();
    EnterCriticalSection();
    _patch_pad();
    ExitCriticalSection();
    ChangeClearPAD(0);
    SetPatchPad();
    InitPAD2(bufA, lenA, bufB, lenB);

    initPadFlag = 1;

    return 1;
}

long StartPAD(void)
{
    StartPAD2();
    ChangeClearPAD(0);
    EnablePAD();

    return 1;
}

void StopPAD(void)
{
    DisablePAD();
    StopPAD2();
    RemovePatchPad();

    initPadFlag = 0;
}

static inline void SetVsync(void)
{
    patch0.func2 = Pad1;
    patch0.func1 = IsVSync;
    patch0.next = 0;
    patch0.dummy = 0;
}

static int SetPatchPad(void)
{
    EnterCriticalSection();
    SetVsync();
    SysDeqIntRP(1, &patch0);
    SysEnqIntRP(1, &patch0);
    ExitCriticalSection();

    return 1;
}

static int RemovePatchPad(void)
{
    EnterCriticalSection();
    SysDeqIntRP(1, &patch0);
    ExitCriticalSection();

    return 1;
}

static int Pad1(void)
{
    volatile int i[4];

    sio[5] = 0;
    i[0] = 10;

    while (--i[0] != -1) { }

    return 0;
}

static int IsVSync(void)
{
    if ((intc[1] & 1) == 0 || (intc[0] & 1) == 0) {
        return 0;
    }

    return 1;
}
