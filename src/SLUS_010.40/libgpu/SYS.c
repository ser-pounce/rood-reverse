#include "common.h"
#include <stddef.h>
#include <libgte.h>
#include <libgpu.h>
#include <libetc.h>
#include "src/SLUS_010.40/libetc/libetcInternal.h"
#include <stdio.h>
#include "src/SLUS_010.40/libapi/libapiInternal.h"

typedef struct {
    const char* rcsid;
    void (*addque)(void (*)(), u_long*, int);
    int (*addque2)(void (*)(), void*, int, int);
    int (*clr)(RECT*, u_long);
    int (*ctl)(u_long);
    int (*cwb)(u_long*, int);
    void (*cwc)(u_long*);
    int (*drs)(RECT*, u_long*);
    int (*dws)(RECT*, u_long*);
    int (*exeque)(void);
    int (*getctl)(int);
    int (*otc)(u_long*, int);
    int (*param)(int);
    int (*reset)(int);
    u_long (*status)(void);
    int (*sync)(int);
} gpu;

typedef struct {
    u_char version;
    u_char queue_mode;
    u_char level;
    u_char reverse;
    short w;
    short h;
    volatile int cb_pending;
    void (*drawsync_cb)();
    DRAWENV draw;
    DISPENV disp;
} GpuCtl;

typedef struct {
    void (*func)();
    void* param;
    int arg;
    u_long buf[21];
} QueueItem;

typedef struct {
    u_short start;
    u_short end;
} HRange;

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : (x) > (hi) ? (hi) : (x))

// real call: SYS.c is built with -fno-builtin
void* memcpy(void*, void*, int);
void _GPU_ResetCallback(void);
static void _addque(void (*func)(), u_long* param, int arg);
static int _addque2(void (*func)(), void* param, int len, int arg);
static int _clr(RECT* rect, u_long color);
static int _ctl(u_long cmd);
static int _cwb(u_long* p, int n);
static void _cwc(u_long* p);
static int _drs(RECT* rect, u_long* p);
static int _dws(RECT* rect, u_long* p);
static int _exeque(void);
static int _getctl(int n);
static int _otc(u_long* ot, int n);
static int _param(int n);
static int _reset(int mode);
static u_long _status(void);
static int _sync(int mode);
static void checkRECT(char* log, RECT* r);
static void SetDrawEnv2(DR_ENV* dr_env, DRAWENV* env);
static u_long get_mode(int dfe, int dtd, int tpage);
static u_long get_cs(short x, short y);
static u_long get_ce(short x, short y);
static u_long get_ofs(short x, short y);
static u_long get_tw(RECT* tw);
static void set_alarm(void);
static int get_alarm(void);
static int _version(int mode);
static void memset(void* ptr, int value, int num);

static char __ps_libinfo__[] = "Ps\x07\0\0\0\x45";

static gpu jtb = {
    "$Id: sys.c,v 1.140 1998/01/12 07:52:27 noda Exp yos $",
    _addque,
    _addque2,
    _clr,
    _ctl,
    _cwb,
    _cwc,
    _drs,
    _dws,
    _exeque,
    _getctl,
    _otc,
    _param,
    _reset,
    _status,
    _sync,
};
static gpu* jtbp = &jtb;
int (*GPU_printf)(char* fmt, ...) = printf;
GpuCtl GEnv = { 0 };
static int def_width[] = { 1024, 1024, 1024 };
static int def_height[] = { 512, 512, 1024 };
static u_long com[5] = { 0x04FFFFFF, 0x80000000 };
static u_long nop[5] = { 0x04FFFFFF };
static u_long term[5] = { 0, 0x80000000, 0, 0, (1 << 16) | 2 };
static HRange hrange[2][5] = {
    { { 0x24E, 0xC4E }, { 0x258, 0xC58 }, { 0x21B, 0xC9B }, { 0x267, 0xC67 },
        { 0x26C, 0xC6C } },
    { { 0x262, 0xC62 }, { 0x270, 0xC70 }, { 0x230, 0xCB0 }, { 0x27B, 0xC7B },
        { 0x280, 0xC80 } },
};
static u_char hclocks[5] = { 10, 8, 7, 5, 4 };
static volatile u_long* gp0 = (u_long*)0x1F801810;
static volatile u_long* gp1 = (u_long*)0x1F801814;
static volatile u_long* d2_madr = (u_long*)0x1F8010A0;
static volatile u_long* d2_bcr = (u_long*)0x1F8010A4;
static volatile u_long* d2_chcr = (u_long*)0x1F8010A8;
static volatile u_long* d6_madr = (u_long*)0x1F8010E0;
static volatile u_long* d6_bcr = (u_long*)0x1F8010E4;
static volatile u_long* d6_chcr = (u_long*)0x1F8010E8;
static volatile u_long* d_pcr = (u_long*)0x1F8010F0;
static u_char ctlbuf[0x100];
volatile int _qin = 0;
volatile int _qout = 0;
static UNUSED int _0[2];
static volatile QueueItem _que[64];

int ResetGraph(int mode)
{
    switch (mode & 7) {
    case 0:
    case 3:
        printf("ResetGraph:jtb=%08x,env=%08x\n", (u_int)&jtb, (u_int)&GEnv);

        // Fallthrough
    case 5:
        memset(&GEnv, 0, sizeof(GEnv));
        ResetCallback();
        GPU_cw((u_long)jtbp & 0xFFFFFF);

        GEnv.version = _reset(mode);
        GEnv.queue_mode = 1;
        GEnv.w = def_width[GEnv.version];
        GEnv.h = def_height[GEnv.version];

        memset(&GEnv.draw, -1, sizeof(DRAWENV));
        memset(&GEnv.disp, -1, sizeof(DISPENV));

        return GEnv.version;
    }

    if (GEnv.level >= 2) {
        GPU_printf("ResetGraph(%d)...\n", mode);
    }

    return jtbp->reset(1);
}

int SetGraphDebug(int level)
{
    u_char old = GEnv.level;

    if ((GEnv.level = level)) {
        GPU_printf("SetGraphDebug:level:%d,type:%d reverse:%d\n", GEnv.level,
            GEnv.version, GEnv.reverse);
    }

    return old;
}

int SetGraphQueue(int mode)
{
    u_char old = GEnv.queue_mode;

    if (GEnv.level >= 2) {
        GPU_printf("SetGrapQue(%d)...\n", mode);
    }

    if (mode != GEnv.queue_mode) {
        jtbp->reset(1);
        GEnv.queue_mode = mode;

        DMACallback(2, NULL);
    }

    return old;
}

int GetGraphDebug(void) { return GEnv.level; }

u_long DrawSyncCallback(void (*func)())
{
    void (*old)();

    if (GEnv.level >= 2) {
        GPU_printf("DrawSyncCallback(%08x)...\n", func);
    }

    old = GEnv.drawsync_cb;
    GEnv.drawsync_cb = func;

    return (u_long)old;
}

void SetDispMask(int mask)
{
    if (GEnv.level >= 2) {
        GPU_printf("SetDispMask(%d)...\n", mask);
    }

    if (mask == 0) {
        memset(&GEnv.disp, -1, sizeof(DISPENV));
    }

    jtbp->ctl(mask ? 0x03000000 : 0x03000001);
}

int DrawSync(int mode)
{
    if (GEnv.level >= 2) {
        GPU_printf("DrawSync(%d)...\n", mode);
    }

    return jtbp->sync(mode);
}

static void checkRECT(char* log, RECT* r)
{
    switch (GEnv.level) {
    case 1:
        if (r->w > GEnv.w || r->w + r->x > GEnv.w || r->y > GEnv.h || r->y + r->h > GEnv.h
            || r->w <= 0 || r->x < 0 || r->y < 0 || r->h <= 0) {
            GPU_printf("%s:bad RECT", log);
            GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        }
        break;

    case 2:
        GPU_printf("%s:", log);
        GPU_printf("(%d,%d)-(%d,%d)\n", r->x, r->y, r->w, r->h);
        break;
    }
}

int ClearImage(RECT* rect, u_char r, u_char g, u_char b)
{
    checkRECT("ClearImage", rect);

    return jtbp->addque2(
        (void (*)())jtbp->clr, rect, sizeof(RECT), (b << 16) | (g << 8) | r);
}

int ClearImage2(RECT* rect, u_char r, u_char g, u_char b)
{
    checkRECT("ClearImage2", rect);

    return jtbp->addque2(
        (void (*)())jtbp->clr, rect, sizeof(RECT), 0x80000000 | (b << 16) | (g << 8) | r);
}

int LoadImage(RECT* rect, u_long* p)
{
    checkRECT("LoadImage", rect);

    return jtbp->addque2((void (*)())jtbp->dws, rect, sizeof(RECT), (int)p);
}

int StoreImage(RECT* rect, u_long* p)
{
    checkRECT("StoreImage", rect);

    return jtbp->addque2((void (*)())jtbp->drs, rect, sizeof(RECT), (int)p);
}

int MoveImage(RECT* rect, int x, int y)
{
    checkRECT("MoveImage", rect);

    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }

    com[2] = *(u_long*)&rect->x;
    com[3] = (y << 16) | (x & 0xFFFF);
    com[4] = *(u_long*)&rect->w;

    return jtbp->addque2(jtbp->cwc, com, sizeof(com), 0);
}

u_long* ClearOTag(u_long* ot, int n)
{
    if (GEnv.level >= 2) {
        GPU_printf("ClearOTag(%08x,%d)...\n", ot, n);
    }

    while (--n) {
        setlen(ot, 0);
        setaddr(ot, ot + 1);
        ot++;
    }

    term[0] = ((u_long)nop & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)term & 0xFFFFFF;

    return ot;
}

u_long* ClearOTagR(u_long* ot, int n)
{
    if (GEnv.level >= 2) {
        GPU_printf("ClearOTagR(%08x,%d)...\n", ot, n);
    }

    jtbp->otc(ot, n);
    term[0] = ((u_long)nop & 0xFFFFFF) | 0x04000000;
    *ot = (u_long)term & 0xFFFFFF;

    return ot;
}

void DrawPrim(void* p)
{
    int len = getlen(p);
    jtbp->sync(0);
    jtbp->cwb((u_long*)p + 1, len);
}

void DrawOTag(u_long* p)
{
    if (GEnv.level >= 2) {
        GPU_printf("DrawOTag(%08x)...\n", p);
    }

    jtbp->addque2(jtbp->cwc, p, 0, 0);
}

DRAWENV* PutDrawEnv(DRAWENV* env)
{
    if (GEnv.level >= 2) {
        GPU_printf("PutDrawEnv(%08x)...\n", env);
    }

    SetDrawEnv2(&env->dr_env, env);
    termPrim(&env->dr_env);
    jtbp->addque2(jtbp->cwc, &env->dr_env, sizeof(DR_ENV), 0);
    memcpy(&GEnv.draw, env, sizeof(DRAWENV));

    return env;
}

void DrawOTagEnv(u_long* p, DRAWENV* env)
{
    if (GEnv.level >= 2) {
        GPU_printf("DrawOTagEnv(%08x,&08x)...\n", p, env);
    }

    SetDrawEnv2(&env->dr_env, env);
    setaddr(&env->dr_env, p);
    jtbp->addque2(jtbp->cwc, &env->dr_env, sizeof(DR_ENV), 0);
    memcpy(&GEnv.draw, env, sizeof(DRAWENV));
}

DRAWENV* GetDrawEnv(DRAWENV* env)
{
    memcpy(env, &GEnv.draw, sizeof(DRAWENV));

    return env;
}

DISPENV* PutDispEnv(DISPENV* env)
{
    long h_start, h_end, v_start, v_end;
    long width;
    volatile RECT* old;
    int mode;
    u_long cmd;

    cmd = 0x08000000;

    if (GEnv.level >= 2) {
        GPU_printf("PutDispEnv(%08x)...\n", env);
    }

    jtbp->ctl(0x05000000 | ((env->disp.y & 0x3FF) << 10) | (env->disp.x & 0x3FF));
    old = &GEnv.disp.disp;

    if (*(long*)&GEnv.disp.isinter != *(long*)&env->isinter || old->x != env->disp.x
        || old->y != env->disp.y || old->w != env->disp.w || old->h != env->disp.h) {

        if ((env->pad0 = GetVideoMode()) == 1) {
            cmd |= 0x08;
        }

        if (env->isrgb24) {
            cmd |= 0x10;
        }

        if (env->isinter) {
            cmd |= 0x20;
        }

        if (GEnv.reverse) {
            cmd |= 0x80;
        }

        if (env->disp.w > 280) {
            if (env->disp.w <= 352) {
                cmd |= 1;
            } else if (env->disp.w <= 400) {
                cmd |= 0x40;
            } else if (env->disp.w <= 560) {
                cmd |= 2;
            } else {
                cmd |= 3;
            }
        }

        if (env->disp.h <= (env->pad0 ? 288 : 256)) {
        } else {
            cmd |= 0x24;
        }

        jtbp->ctl(cmd);
        env->pad0 = 8;
    }

    old = &GEnv.disp.screen;

    if (old->x != env->screen.x || old->y != env->screen.y || old->w != env->screen.w
        || old->h != env->screen.h || env->pad0 == 8) {

        env->pad0 = GetVideoMode();
        v_start = env->screen.y + (env->pad0 ? 19 : 16);
        v_end = v_start + (env->screen.h ? env->screen.h : 240);

        if (env->disp.w <= 280) {
            mode = 0;
        } else if (env->disp.w <= 352) {
            mode = 1;
        } else if (env->disp.w <= 400) {
            mode = 2;
        } else if (env->disp.w <= 560) {
            mode = 3;
        } else {
            mode = 4;
        }

        h_start = hrange[env->pad0][mode].start + env->screen.x * hclocks[mode];
        width = hrange[env->pad0][mode].end - hrange[env->pad0][mode].start;
        h_end = h_start + (env->screen.w ? (width * env->screen.w) >> 8 : width);

        if (env->pad0) {
            h_start = CLAMP(h_start, 0x21C, 0xC94);
            h_end = CLAMP(h_end, h_start + hclocks[mode] * 4, 0xCBC);
            v_start = CLAMP(v_start, 19, 303);
            v_end = CLAMP(v_end, v_start + 2, 305);
        } else {
            h_start = CLAMP(h_start, 0x1F4, 0xCB2);
            h_end = CLAMP(h_end, h_start + hclocks[mode] * 4, 0xCDA);
            v_start = CLAMP(v_start, 16, 257);
            v_end = CLAMP(v_end, v_start + 2, 258);
        }
        jtbp->ctl(0x06000000 | ((h_end & 0xFFF) << 12) | (h_start & 0xFFF));
        jtbp->ctl(0x07000000 | ((v_end & 0x3FF) << 10) | (v_start & 0x3FF));
    }

    memcpy(&GEnv.disp, env, sizeof(DISPENV));

    return env;
}

DISPENV* GetDispEnv(DISPENV* env)
{
    memcpy(env, &GEnv.disp, sizeof(DISPENV));
    return env;
}

int GetODE(void) { return jtbp->status() >> 31; }

void SetDrawArea(DR_AREA* p, RECT* r)
{
    setlen(p, 2);
    p->code[0] = get_cs(r->x, r->y);
    p->code[1] = get_ce(r->x + r->w - 1, r->y + r->h - 1);
}

void SetDrawOffset(DR_OFFSET* p, u_short* ofs)
{
    setlen(p, 2);
    p->code[0] = get_ofs(ofs[0], ofs[1]);
    p->code[1] = 0;
}

void SetDrawEnv(DR_ENV* dr_env, DRAWENV* env)
{
    u_long* p = (u_long*)dr_env;
    RECT r;
    int len;

    p[1] = get_cs(env->clip.x, env->clip.y);
    p[2] = get_ce(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    p[3] = get_ofs(env->ofs[0], env->ofs[1]);
    p[4] = get_mode(env->dfe, env->dtd, env->tpage);
    p[5] = get_tw(&env->tw);
    p[6] = 0xE6000000;
    len = 7;

    if (env->isbg) {
        r.x = env->clip.x;
        r.y = env->clip.y;
        r.w = env->clip.w;
        r.h = env->clip.h;
        r.w = CLAMP(r.w, 0, GEnv.w - 1);
        r.h = CLAMP(r.h, 0, GEnv.h - 1);
        r.x -= env->ofs[0];
        r.y -= env->ofs[1];
        p[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
        p[len++] = *(u_long*)&r.x;
        p[len++] = *(u_long*)&r.w;
    }

    setlen(p, len - 1);
}

static void SetDrawEnv2(DR_ENV* dr_env, DRAWENV* env)
{
    u_long* code = (u_long*)dr_env;
    RECT rect;
    int len;

    code[1] = get_cs(env->clip.x, env->clip.y);
    code[2] = get_ce(env->clip.w + env->clip.x - 1, env->clip.y + env->clip.h - 1);
    code[3] = get_ofs(env->ofs[0], env->ofs[1]);
    code[4] = get_mode(env->dfe, env->dtd, env->tpage);
    code[5] = get_tw(&env->tw);
    code[6] = 0xE6000000;

    len = 7;

    if (env->isbg) {

        setRECT(&rect, env->clip.x, env->clip.y, env->clip.w, env->clip.h);
        setWH(&rect, CLAMP(rect.w, 0, GEnv.w - 1), CLAMP(rect.h, 0, GEnv.h - 1));

        if ((rect.x & 0x3F) || (rect.w & 0x3F)) {
            rect.x -= env->ofs[0];
            rect.y -= env->ofs[1];
            code[len++] = 0x60000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            code[len++] = *(u_long*)&rect.x;
            code[len++] = *(u_long*)&rect.w;
        } else {
            code[len++] = 0x02000000 | (env->b0 << 16) | (env->g0 << 8) | env->r0;
            code[len++] = *(u_long*)&rect.x;
            code[len++] = *(u_long*)&rect.w;
        }
    }

    setlen(code, len - 1);
}

static u_long get_mode(int dfe, int dtd, int tpage)
{
    return (dtd ? 0xE1000200 : 0xE1000000) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}

static u_long get_cs(short x, short y)
{
    x = CLAMP(x, 0, GEnv.w - 1);
    y = CLAMP(y, 0, GEnv.h - 1);

    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

static u_long get_ce(short x, short y)
{
    x = CLAMP(x, 0, GEnv.w - 1);
    y = CLAMP(y, 0, GEnv.h - 1);

    return 0xE4000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}

static u_long get_ofs(short x, short y)
{
    return 0xE5000000 | ((y & 0x7FF) << 11) | (x & 0x7FF);
}

static u_long get_tw(RECT* tw)
{
    u_long pad[4];

    if (tw != NULL) {
        pad[0] = (tw->x & 0xFF) >> 3;
        pad[2] = (-tw->w & 0xFF) >> 3;
        pad[1] = (tw->y & 0xFF) >> 3;
        pad[3] = (-tw->h & 0xFF) >> 3;

        return 0xE2000000 | (pad[1] << 15) | (pad[0] << 10) | (pad[3] << 5) | pad[2];
    }

    return 0;
}

static u_long _status(void) { return *gp1; }

static int _otc(u_long* ot, int n)
{
    *d_pcr |= 0x08000000;
    *d6_chcr = 0;
    *d6_madr = (u_long)&ot[n - 1];
    *d6_bcr = n;
    *d6_chcr = 0x11000002;

    set_alarm();

    while (*d6_chcr & 0x01000000) {
        if (get_alarm()) {
            return -1;
        }
    }

    return n;
}

static int _clr(RECT* rect, u_long color)
{
    static u_long p0[9];
    static u_long p1[8];

    rect->w = CLAMP(rect->w, 0, GEnv.w - 1);
    rect->h = CLAMP(rect->h, 0, GEnv.h - 1);

    if (rect->x & 0x3F || rect->w & 0x3F) {
        p0[0] = ((u_long)p1 & 0xFFFFFF) | 0x08000000;
        p0[1] = 0xE3000000;
        p0[2] = 0xE4FFFFFF;
        p0[3] = 0xE5000000;
        p0[4] = 0xE6000000;
        p0[5] = 0xE1000000 | (*gp1 & 0x7FF) | ((color >> 31) << 10);
        p0[6] = 0x60000000 | (color & 0xFFFFFF);
        p0[7] = *(u_long*)&rect->x;
        p0[8] = *(u_long*)&rect->w;
        p1[0] = 0x03FFFFFF;
        p1[1] = _param(3) | 0xE3000000;
        p1[2] = _param(4) | 0xE4000000;
        p1[3] = _param(5) | 0xE5000000;
    } else {
        p0[0] = 0x05FFFFFF;
        p0[1] = 0xE6000000;
        p0[2] = 0xE1000000 | (*gp1 & 0x7FF) | ((color >> 31) << 10);
        p0[3] = 0x02000000 | (color & 0xFFFFFF);
        p0[4] = *(u_long*)&rect->x;
        p0[5] = *(u_long*)&rect->w;
    }

    _cwc(p0);

    return 0;
}

static int _dws(RECT* rect, u_long* p)
{
    int size;
    int n;
    int i;
    int isbg = 0;

    set_alarm();
    rect->w = CLAMP(rect->w, 0, GEnv.w);
    rect->h = CLAMP(rect->h, 0, GEnv.h);

    size = (rect->w * rect->h + 1) / 2;

    if (size <= 0) {
        return -1;
    }

    i = size % 16;
    n = size / 16;

    while (!(*gp1 & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }

    *gp1 = 0x04000000;
    *gp0 = 0x01000000;
    *gp0 = isbg ? 0xB0000000 : 0xA0000000;
    *gp0 = *(u_long*)&rect->x;
    *gp0 = *(u_long*)&rect->w;

    while (i--) {
        *gp0 = *p++;
    }

    if (n) {
        *gp1 = 0x04000002;
        *d2_madr = (u_long)p;
        *d2_bcr = (n << 16) | 0x10;
        *d2_chcr = 0x01000201;
    }

    return 0;
}

static int _drs(RECT* rect, u_long* p)
{
    int size;
    int n;
    int i;

    set_alarm();

    rect->w = CLAMP(rect->w, 0, GEnv.w);
    rect->h = CLAMP(rect->h, 0, GEnv.h);
    size = (rect->w * rect->h + 1) / 2;

    if (size <= 0) {
        return -1;
    }

    i = size % 16;
    n = size / 16;

    while (!(*gp1 & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }

    *gp1 = 0x04000000;
    *gp0 = 0x01000000;
    *gp0 = 0xC0000000;
    *gp0 = *(u_long*)&rect->x;
    *gp0 = *(u_long*)&rect->w;

    while (!(*gp1 & 0x08000000)) {
        if (get_alarm()) {
            return -1;
        }
    }

    while (i--) {
        *p++ = *gp0;
    }

    if (n) {
        *gp1 = 0x04000003;
        *d2_madr = (u_long)p;
        *d2_bcr = (n << 16) | 0x10;
        *d2_chcr = 0x01000200;
    }

    return 0;
}

static int _ctl(u_long cmd)
{
    *gp1 = cmd;
    ctlbuf[cmd >> 24] = cmd;
}

static int _getctl(int n) { return ctlbuf[n]; }

static int _cwb(u_long* p, int n)
{
    int i = n - 1;

    *gp1 = 0x04000000;

    if (n) {
        do {
            *gp0 = *p++;
        } while (i-- != 0);
    }

    return 0;
}

static void _cwc(u_long* p)
{
    *gp1 = 0x04000002;
    *d2_madr = (u_long)p;
    *d2_bcr = 0;
    *d2_chcr = 0x01000401;
}

static int _param(int n)
{
    *gp1 = 0x10000000 | n;

    return *gp0 & 0xFFFFFF;
}

static void _addque(void (*func)(), u_long* param, int arg)
{
    _addque2(func, param, 0, arg);
}

static int _addque2(void (*func)(), void* param, int len, int arg)
{
    static int i_mask_save = 0;
    int i;

    set_alarm();

    while (((_qin + 1) & 0x3F) == _qout) {
        if (get_alarm()) {
            return -1;
        }
        _exeque();
    }

    i_mask_save = SetIntrMask(0);
    GEnv.cb_pending = 1;

    if (GEnv.queue_mode == 0
        || (_qin == _qout && !(*d2_chcr & 0x01000000) && GEnv.drawsync_cb == NULL)) {

        while (!(*gp1 & 0x04000000)) { }

        func(param, arg);
        SetIntrMask(i_mask_save);

        return 0;
    }

    DMACallback(2, (void (*)())_exeque);

    if (len) {
        for (i = 0; i < len / 4; ++i) {
            _que[_qin].buf[i] = ((u_long*)param)[i];
        }
        _que[_qin].param = (void*)_que[_qin].buf;
    } else {
        _que[_qin].param = param;
    }

    _que[_qin].arg = arg;
    _que[_qin].func = func;
    _qin = (_qin + 1) & 0x3F;

    SetIntrMask(i_mask_save);
    _exeque();

    return (_qin - _qout) & 0x3F;
}

static int _exeque(void)
{
    static int i_mask_save = 0;

    if (*d2_chcr & 0x01000000) {
        return 1;
    }

    i_mask_save = SetIntrMask(0);

    while (_qin != _qout && !(*d2_chcr & 0x01000000)) {
        if (((_qout + 1) & 0x3F) == _qin && GEnv.drawsync_cb == NULL) {
            DMACallback(2, NULL);
        }

        while (!(*gp1 & 0x04000000)) { }

        _que[_qout].func(_que[_qout].param, _que[_qout].arg);
        _qout = (_qout + 1) & 0x3F;
    }

    SetIntrMask(i_mask_save);

    if (_qin == _qout && !(*d2_chcr & 0x01000000) && GEnv.cb_pending
        && GEnv.drawsync_cb != NULL) {
        GEnv.cb_pending = 0;
        GEnv.drawsync_cb();
    }

    return (_qin - _qout) & 0x3F;
}

static int i_mask_save = 0;
static int target = 0;
static int nenter = 0;

static int _reset(int mode)
{
    i_mask_save = SetIntrMask(0);
    _qin = _qout = 0;

    switch (mode & 7) {
    case 0:
    case 5:
        *d2_chcr = 0x401;
        *d_pcr |= 0x800;
        *gp1 = 0;
        memset(ctlbuf, 0, sizeof(ctlbuf));
        memset((void*)_que, 0, sizeof(_que));

        break;

    case 1:
    case 3:
        *d2_chcr = 0x401;
        *d_pcr |= 0x800;
        *gp1 = 0x02000000;
        *gp1 = 0x01000000;

        break;
    }

    SetIntrMask(i_mask_save);

    if ((mode & 7) == 0) {
        return _version(mode);
    }

    return 0;
}

static int _sync(int mode)
{
    int n;

    if (mode == 0) {
        set_alarm();
        while (_qin != _qout) {
            _exeque();
            if (get_alarm()) {
                return -1;
            }
        }

        while ((*d2_chcr & 0x01000000) || !(*gp1 & 0x04000000)) {
            if (get_alarm()) {
                return -1;
            }
        }

        return 0;
    }

    n = (_qin - _qout) & 0x3F;

    if (n) {
        _exeque();
    }

    if ((*d2_chcr & 0x01000000) || !(*gp1 & 0x04000000)) {

        if (n) {
            return n;
        }

        return 1;
    }

    return n;
}

static void set_alarm(void)
{
    target = VSync(-1) + 240;
    nenter = 0;
}

static int get_alarm(void)
{
    if ((VSync(-1) > target) || (nenter++ > 0xF0000)) {
        *gp1;

        printf("GPU timeout:que=%d,stat=%08x,chcr=%08x,madr=%08x\n",
            (_qin - _qout) & 0x3F, (u_int)*gp1, (u_int)*d2_chcr, (u_int)*d2_madr);

        i_mask_save = SetIntrMask(0);

        _qin = _qout = 0;
        *d2_chcr = 0x401;
        *d_pcr |= 0x800;
        *gp1 = 0x02000000;
        *gp1 = 0x01000000;

        SetIntrMask(i_mask_save);

        return -1;
    }

    return 0;
}

static int _version(int mode)
{
    *gp1 = 0x10000007;

    if ((*gp0 & 0xFFFFFF) != 2) {
        *gp0 = (*gp1 & 0x3FFF) | 0xE1001000;
        *gp0;
        return 0;
    }

    if (!(mode & 8)) {
        return 1;
    }

    *gp1 = 0x09000001;

    return 2;
}

int LoadImage2(RECT* rect, u_long* p)
{
    checkRECT("LoadImage2", rect);

    target = VSync(-1) + 240;
    nenter = 0;

    while ((*d2_chcr & 0x01000000) || !(*gp1 & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }

    DMACallback(2, _GPU_ResetCallback);
    jtbp->dws(rect, p);

    return 0;
}

int StoreImage2(RECT* rect, u_long* p)
{
    checkRECT("StoreImage", rect);

    target = VSync(-1) + 240;
    nenter = 0;

    while ((*d2_chcr & 0x01000000) || !(*gp1 & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }

    DMACallback(2, _GPU_ResetCallback);
    jtbp->drs(rect, p);

    return 0;
}

int MoveImage2(RECT* rect, int x, int y)
{
    checkRECT("MoveImage", rect);

    target = VSync(-1) + 240;
    nenter = 0;

    while ((*d2_chcr & 0x01000000) || !(*gp1 & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }

    DMACallback(2, _GPU_ResetCallback);

    if (rect->w == 0 || rect->h == 0) {
        return -1;
    }

    com[2] = *(u_long*)&rect->x;
    com[3] = (y << 16) | (x & 0xFFFF);
    com[4] = *(u_long*)&rect->w;
    jtbp->cwc(com);

    return 0;
}

int DrawOTag2(u_long* p)
{
    if (GEnv.level >= 2) {
        GPU_printf("DrawOTag(%08x)...\n", p);
    }

    target = VSync(-1) + 240;
    nenter = 0;

    while ((*d2_chcr & 0x01000000) || !(*gp1 & 0x04000000)) {
        if (get_alarm()) {
            return -1;
        }
    }

    DMACallback(2, _GPU_ResetCallback);
    jtbp->cwc(p);

    return 0;
}

void _GPU_ResetCallback(void) { DMACallback(2, (void (*)())_exeque); }

static void memset(void* ptr, int value, int num)
{
    u_char* p = ptr;
    int i = num - 1;

    if (num) {
        do {
            *p++ = value;
        } while (i-- != 0);
    }
}
