#include <stdio.h>
#include "src/SLUS_010.40/libcd/libcdInternal.h"
#include "src/SLUS_010.40/libds/libdsInternal.h"
#include "src/SLUS_010.40/libetc/libetcInternal.h"

typedef struct {
    int active;
    u_char command;
    u_char param[4];
    u_char pad[3];
    u_char* paramPtr;
    u_char result[8];
    u_char status;
    int unk1C;
    int systemStatus[2];
    int unkA4;
    u_char lastCom;
    u_char lastMode;
    DslLOC lastPos;
    u_char lastSeek;
    u_char lastRead;
    struct {
        u_int playing : 8;
        u_int seeking : 8;
        u_int reading : 8;
        u_int motorOn : 8;
    } activity;
    int unkB4;
    int shellOpen;
    int unkBC;
    int timeout;
    int unkC4;
    int unkC8;
    u_char unkCC;
    u_char unkCD;
} DsSystem;

void DsReadMode(u_int);
void CD_init(void);
void CD_initvol(void);
void CD_flush(void);
int CD_cw(u_char com, u_char* param, u_char* result, int async);
int CD_sync(int mode, u_char* result);
int CD_ready(int mode, u_char* result);
void parcpy(u_char* dst, u_char* src);
void rescpy(u_char* dst, u_char* src);
void DS_reset_members(void);
void DS_parse_status(u_char status, u_char* result);
int DS_send_command(u_char com, u_char* param);
void DS_sync_dispatch(u_char status, u_char* result);
void DS_sync_user(u_char status, u_char* result);
void DS_sync_system(u_char status, u_char* result);
void DS_sync_cb(u_char status, u_char* result);
void DS_ready_cb(u_char status, u_char* result);
void DS_vsync_handler(void);
int DS_retry_command(void);

static char __ps_libinfo__[] = "Ps\x16\0\0\0\x45";

static DsSystem dsSystem = { 0 };

static int dsTimeout[32] = { 0, 0, 0, 0, 0, 0, 0, 5, 3, 2, 5, 0, 0, 0, 0, 0, 0, 0, 5, 0,
    0, 3, 3, 0, 0, 0, 5, 0, 0, 0, 0, 0 };

static int dsResultLen[32] = { 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 4, 0, 1, 1,
    1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0 };

static int dsToggle = 0;

static void (*volatile dsVsyncCb)(void);
static volatile DslCB dsSyncCb;
static volatile DslCB dsReadyCb;
static volatile DslCB dsStartCb;

void DS_init(void)
{
    CD_init();
    CD_initvol();

    dsSyncCb = dsReadyCb = NULL;
    dsVsyncCb = NULL;

    DS_reset_members();
    DsReadMode(0);

    CD_cbsync = DS_sync_dispatch;
    CD_cbready = DS_ready_cb;
    VSyncCallbacks(0, DS_vsync_handler);

    DsInitialized = 1;
    dsSystem.active = 1;
}

void DS_reset_members(void)
{
    int i;

    dsSystem.active = 0;
    dsSystem.command = 0;

    for (i = 0; i < 4; ++i) {
        dsSystem.param[i] = 0;
    }

    dsSystem.paramPtr = NULL;

    for (i = 0; i < 8; ++i) {
        dsSystem.result[i] = 0;
    }

    dsSystem.status = 0;
    dsSystem.unk1C = 0;
    dsSystem.systemStatus[0] = 2;
    dsSystem.systemStatus[1] = 0xE;
    dsSystem.unkA4 = 0x15;
    dsSystem.lastCom = 0;
    dsSystem.lastMode = 0;

    DsIntToPos(0, &dsSystem.lastPos);

    dsSystem.lastSeek = 0;
    dsSystem.lastRead = 0;
    dsSystem.activity.playing = 0;
    dsSystem.activity.seeking = 0;
    dsSystem.activity.reading = 0;
    dsSystem.activity.motorOn = 0;
    dsSystem.unkB4 = 0;
    dsSystem.shellOpen = 1;
    dsSystem.unkBC = 0;
    dsSystem.unkC4 = 0;
    dsSystem.timeout = 0;
    dsSystem.unkC8 = 0;
    dsSystem.unkCC = 0;
    dsSystem.unkCD = 0;
}

void DS_close(void)
{
    dsSystem.active = 0;

    CD_flush();

    CD_cbsync = NULL;
    CD_cbready = NULL;

    VSyncCallbacks(0, NULL);
}

int DS_cw(u_char com, u_char* param)
{
    if (dsSystem.timeout > 0) {
        return 0;
    }

    if (dsSystem.active == 0) {
        return 0;
    }

    if (dsSystem.systemStatus[0] != 1) {
        return 0;
    }

    dsSystem.unk1C = 0x1F;
    dsSystem.systemStatus[0] = 2;
    dsSystem.systemStatus[1] = 0xB;

    return DS_send_command(com, param);
}

void DS_vsync_callback(void (*func)(void)) { dsVsyncCb = func; }

void DS_sync_callback(DslCB func) { dsSyncCb = func; }

void DS_ready_callback(DslCB func) { dsReadyCb = func; }

void DS_start_callback(DslCB func) { dsStartCb = func; }

int DS_system_status(int i) { return dsSystem.systemStatus[i]; }

u_char DS_lastcom(void) { return dsSystem.lastCom; }

u_char DS_lastmode(void) { return dsSystem.lastMode; }

DslLOC* DS_lastpos(void) { return &dsSystem.lastPos; }

u_char DS_lastseek(void) { return dsSystem.lastSeek; }

u_char DS_lastread(void) { return dsSystem.lastRead; }

u_char DS_status(void) { return dsSystem.status; }

int DS_sync(u_char* result) { return CD_sync(1, result); }

int DS_ready(u_char* result) { return CD_ready(1, result); }

int DS_shell_open(void) { return dsSystem.shellOpen; }

int DS_cw_system(u_char com, u_char* param)
{
    if (dsSystem.timeout > 0) {
        return 0;
    }

    dsSystem.unk1C = 0x20;

    return DS_send_command(com, param);
}

int DS_send_command(u_char com, u_char* param)
{
    CD_flush();
    dsSystem.command = com;

    if (param != NULL) {
        parcpy(dsSystem.param, param);
        dsSystem.paramPtr = dsSystem.param;
    } else {
        dsSystem.paramPtr = NULL;
    }

    dsSystem.timeout =
        dsTimeout[dsSystem.command] ? dsTimeout[dsSystem.command] * 60 : 30;
    dsSystem.unkC4 = 0;

    switch (dsSystem.command) {
    case 9:
        if (dsSystem.unkCC != 0 && dsSystem.unkCD == 9) {
            dsSystem.command = 1;
        }
        break;

    case 7:
        if (dsSystem.activity.motorOn == 1) {
            dsSystem.command = 1;
        }
        break;

    case 8:
        if (dsSystem.activity.motorOn != 1) {
            dsSystem.command = 1;
        }
        break;
    }

    if (dsSystem.command == 1) {
        dsSystem.paramPtr = NULL;
        dsSystem.timeout =
            dsTimeout[dsSystem.command] ? dsTimeout[dsSystem.command] * 60 : 30;
    }

    if (CD_cw(dsSystem.command, dsSystem.paramPtr, NULL, 1)) {
        dsSystem.unkC4 = 0;
        dsSystem.timeout = 0;

        return 0;
    }

    dsSystem.lastCom = dsSystem.command;

    if (dsSystem.command != 1) {
        dsSystem.unkCD = dsSystem.command;
        dsSystem.unkCC = 0;
    }

    return 1;
}

static inline int DsTimeout(void) { return dsSystem.timeout; }

void DS_vsync_handler(void)
{
    if (dsSystem.timeout > 0) {
        --dsSystem.timeout;

        if (dsSystem.timeout == 0) {
            DS_retry_command();

            return;
        }
    }

    if (dsSystem.unkBC > 0) {
        --dsSystem.unkBC;
    }

    if (dsSystem.unkC8 > 0) {
        --dsSystem.unkC8;
    }

    switch (dsSystem.systemStatus[0]) {
    case 1:
        break;

    case 2:
        if (dsSystem.systemStatus[1] == 0xB) {
            break;
        }

        if (dsSystem.systemStatus[1] == 0xC) {

            if (dsToggle != 0) {
                u_char param[4];
                u_char* p = param;

                param[0] = 0;

                if (DsTimeout() <= 0) {
                    dsSystem.unk1C = 0x20;
                    DS_send_command(0xE, p);
                }

                dsToggle = 0;
            } else {

                if (DsTimeout() <= 0) {
                    dsSystem.unk1C = 0x20;
                    DS_send_command(1, NULL);
                }

                dsToggle = 1;
            }
        } else if (dsSystem.systemStatus[1] == 0xD) {

            dsToggle = 0;

            if (DsTimeout() <= 0) {
                dsSystem.unk1C = 0x20;
                DS_send_command(1, NULL);
            }

        } else if (dsSystem.systemStatus[1] == 0xE) {

            if (dsSystem.unkA4 == 0x15) {

                if (DsTimeout() <= 0) {
                    dsSystem.unk1C = 0x20;
                    DS_send_command(1, NULL);
                }

            } else if (dsSystem.unkA4 == 0x16) {

                ++dsSystem.unkB4;

                if (DsTimeout() <= 0) {
                    dsSystem.unk1C = 0x20;
                    DS_send_command(1, NULL);
                }

            } else if (dsSystem.unkA4 == 0x17) {

                if (DsTimeout() <= 0) {
                    dsSystem.unk1C = 0x20;
                    DS_send_command(0x13, NULL);
                }

            } else if (dsSystem.unkA4 == 0x18) {

                if (DsTimeout() <= 0) {
                    dsSystem.unk1C = 0x20;
                    DS_send_command(1, NULL);
                }
            }
        } else if (dsSystem.systemStatus[1] == 0xF) {

            if (dsSystem.unkBC == 0) {
                dsSystem.systemStatus[0] = 1;
                dsSystem.systemStatus[1] = 0xB;
            }

        } else if (dsSystem.systemStatus[1] == 0x10) {

            if (dsSystem.activity.playing != 0) {
                dsSystem.systemStatus[0] = 1;
                dsSystem.systemStatus[1] = 0xB;
            } else if (DsTimeout() <= 0) {
                dsSystem.unk1C = 0x20;
                DS_send_command(1, NULL);
            }

        } else if (dsSystem.systemStatus[1] == 0x11) {

            if (dsSystem.activity.reading != 0) {
                dsSystem.systemStatus[0] = 1;
                dsSystem.systemStatus[1] = 0xB;
            } else if (DsTimeout() <= 0) {
                dsSystem.unk1C = 0x20;
                DS_send_command(1, NULL);
            }
        }
        break;
    }

    if (dsVsyncCb != NULL && dsSystem.active != 0) {
        dsVsyncCb();
    }

    if (((dsSystem.systemStatus[0] == 1 && dsSystem.activity.motorOn == 0)
            || dsSystem.systemStatus[0] == 3)
        && DsTimeout() <= 0) {

        dsSystem.unk1C = 0x21;

        DS_send_command(1, NULL);
    }
}

int DS_retry_command(void)
{
    CD_flush();

    ++dsSystem.unkC4;
    dsSystem.timeout =
        dsTimeout[dsSystem.command] ? dsTimeout[dsSystem.command] * 60 : 30;

    CD_cw(dsSystem.command, dsSystem.paramPtr, NULL, 1);

    return 0;
}

void DS_sync_dispatch(u_char status, u_char* result)
{
    u_char s = status;

    DS_parse_status(s, result);

    dsSystem.timeout = dsSystem.unkC4 = 0;

    if (s == 2 && dsSystem.command != 1
        && (dsSystem.command != 9
            || (dsSystem.activity.playing == 0 && dsSystem.activity.reading == 0))) {
        dsSystem.unkCC = 1;
    }

    if (dsSystem.status & 0x10) {
        status = 5;
    }

    switch (dsSystem.unk1C) {
    case 0x1F:
        DS_sync_user(status, result);
        break;

    case 0x20:
        DS_sync_system(status, result);
        break;

    default:
        DS_sync_cb(status, result);
        break;
    }

    if (dsSystem.timeout == 0) {
        dsSystem.unk1C = 0x21;
    }
}

void DS_sync_user(u_char status, u_char* result)
{
    if (status == 2) {
        u_char cmd = dsSystem.command;

        if (cmd == 0xE) {

            if ((dsSystem.lastMode ^ dsSystem.param[0]) & 0x80) {
                dsSystem.systemStatus[1] = 0xF;
                dsSystem.systemStatus[0] = 2;
                dsSystem.unkBC = 3;
            } else {
                dsSystem.systemStatus[0] = 1;
                dsSystem.systemStatus[1] = 0xB;
            }

            dsSystem.lastMode = dsSystem.param[0];

        } else if (cmd == 3) {

            dsSystem.systemStatus[1] = 0x10;
            dsSystem.systemStatus[0] = 2;
            dsSystem.lastRead = cmd;
            dsSystem.unkC8 = 0x4B0;

        } else if (cmd == 6 || cmd == 0x1B) {

            dsSystem.systemStatus[1] = 0x11;
            dsSystem.systemStatus[0] = 2;
            dsSystem.lastRead = cmd;
            dsSystem.unkC8 = 0x4B0;

        } else {

            switch (dsSystem.command) {
            case 2:
                dsSystem.lastPos = *(DslLOC*)dsSystem.param;
                break;

            case 0x15:
            case 0x16:
                dsSystem.lastSeek = dsSystem.command;
                break;

            case 3:
            case 6:
            case 0x1B:
                dsSystem.lastRead = dsSystem.command;
                break;
            }

            dsSystem.systemStatus[0] = 1;
            dsSystem.systemStatus[1] = 0xB;
        }

    } else if (dsSystem.status & 0x10) {
        dsSystem.systemStatus[0] = 2;
        dsSystem.systemStatus[1] = 0xC;
    } else {
        dsSystem.systemStatus[0] = 1;
        dsSystem.systemStatus[1] = 0xB;
    }

    if (dsSyncCb != NULL && dsSystem.active != 0) {
        dsSyncCb(status, result);
    }
}

void DS_sync_system(u_char status, u_char* result)
{
    if (dsSystem.systemStatus[1] == 0xC) {
        dsSystem.systemStatus[1] = 0xD;
    }

    if (status == 2) {
        if (dsSystem.systemStatus[1] == 0xD) {

            if (!(dsSystem.status & 0x10)) {
                dsSystem.systemStatus[1] = 0xE;
                dsSystem.systemStatus[0] = 2;
                dsSystem.unkA4 = 0x15;
                ++dsSystem.shellOpen;
            }

        } else if (dsSystem.systemStatus[1] == 0xE) {

            if (dsSystem.unkA4 == 0x15) {

                if (!(dsSystem.status & 0x10)) {
                    dsSystem.systemStatus[0] = 2;
                    dsSystem.systemStatus[1] = 0xE;
                    dsSystem.unkA4 = 0x16;
                    dsSystem.unkB4 = 0;
                }

            } else if (dsSystem.unkA4 == 0x16) {
                if (!(dsSystem.status & 2)) {

                    if (dsSystem.unkB4 > 0x12C) {

                        dsSystem.systemStatus[0] = 3;

                        if (dsStartCb != NULL) {
                            dsStartCb(5, result);
                        }
                    }

                } else {
                    dsSystem.systemStatus[0] = 2;
                    dsSystem.systemStatus[1] = 0xE;
                    dsSystem.unkA4 = 0x17;
                }

            } else if (dsSystem.unkA4 == 0x17) {

                dsSystem.systemStatus[0] = 2;
                dsSystem.systemStatus[1] = 0xE;
                dsSystem.unkA4 = 0x18;

            } else if (dsSystem.unkA4 == 0x18) {

                if (dsSystem.status == 2) {
                    dsSystem.systemStatus[0] = 1;
                    dsSystem.systemStatus[1] = 0xB;
                    dsSystem.unkA4 = 0;

                    if (dsStartCb != NULL) {
                        dsStartCb(2, result);
                    }
                }
            }

        } else if (dsSystem.systemStatus[1] == 0x10 || dsSystem.systemStatus[1] == 0x11) {
            if (dsSystem.unkC8 == 0 && !(dsSystem.status & 2)) {
                dsSystem.systemStatus[0] = 1;
                dsSystem.systemStatus[1] = 0xB;

                if (dsReadyCb != NULL && dsSystem.active != 0) {
                    dsReadyCb(5, result);
                }

                if (dsSyncCb != NULL && dsSystem.active != 0) {
                    dsSyncCb(5, result);
                }
            }
        }
    } else if (dsSystem.status & 0x10) {
        dsSystem.systemStatus[0] = 2;
        dsSystem.systemStatus[1] = 0xC;
    } else if (dsSystem.systemStatus[1] == 0x10 || dsSystem.systemStatus[1] == 0x11) {
        dsSystem.systemStatus[0] = 1;
        dsSystem.systemStatus[1] = 0xB;
    }
}

void DS_sync_cb(u_char status, u_char* result)
{
    if (status == 2 && dsSystem.command == 0xE) {
        if ((dsSystem.lastMode ^ dsSystem.param[0]) & 0x80) {
            dsSystem.systemStatus[1] = 0xF;
            dsSystem.systemStatus[0] = status;
            dsSystem.unkBC = 3;
        }

        dsSystem.lastMode = dsSystem.param[0];
    }

    if (status != 5) {
        return;
    }

    if (dsSystem.status & 0x10) {
        dsSystem.systemStatus[0] = 2;
        dsSystem.systemStatus[1] = 0xC;

        if (dsSyncCb != NULL && dsSystem.active != 0) {
            dsSyncCb(5, result);
        }
    } else {
        dsSystem.systemStatus[0] = 1;
        dsSystem.systemStatus[1] = 0xB;
    }
}

void DS_ready_cb(u_char status, u_char* result)
{
    DS_parse_status(status, result);

    if (dsSystem.status & 0x10) {
        dsSystem.systemStatus[0] = 2;
        dsSystem.systemStatus[1] = 0xC;
    }

    if (dsReadyCb != NULL && dsSystem.active != 0) {
        dsReadyCb(status, result);
    }
}

void DS_parse_status(u_char status, u_char* result)
{
    int idx;
    u_char flags;

    if (status != 5) {
        idx = dsResultLen[dsSystem.command] - 1;

        if (idx < 0) {
            return;
        }
    } else {
        idx = 0;
    }

    flags = result[idx];
    dsSystem.activity.playing = flags >> 7;
    dsSystem.activity.seeking = (flags >> 6) & 1;
    dsSystem.activity.reading = (flags >> 5) & 1;
    dsSystem.activity.motorOn = (flags >> 1) & 1;
    dsSystem.status = flags;

    rescpy(dsSystem.result, result);
}

void DS_stop(void)
{
    int cmd;

    dsSystem.active = 0;

    CD_flush();

    dsSystem.unkC4 = 0;
    dsSystem.timeout = 0;

    if (dsSystem.systemStatus[0] != 2) {
        return;
    }

    cmd = dsSystem.systemStatus[1];

    if (cmd == 0xB || cmd == 0x11 || cmd == 0x10) {
        dsSystem.systemStatus[0] = 1;
        dsSystem.systemStatus[1] = 0xB;
    }
}

void DS_restart(void) { dsSystem.active = 1; }

int DS_system_active(void) { return dsSystem.active; }

void parcpy(u_char* dst, u_char* src)
{
    if (src != NULL) {
        if (dst != NULL) {
            int i;

            for (i = 0; i < 4; ++i) {
                *dst++ = *src++;
            }
        }
    } else if (dst != NULL) {
        *dst = 0;
    }
}

void rescpy(u_char* dst, u_char* src)
{
    if (src != NULL) {
        if (dst != NULL) {
            int i;

            for (i = 0; i < 8; ++i) {
                *dst++ = *src++;
            }
        }
    } else if (dst != NULL) {
        *dst = 0;
    }
}

void tipDsSystem(void)
{
    printf("*** STATUS of DS system ***\n");
    printf("\tcommand status: %d %d %d\n", dsSystem.systemStatus[0],
        dsSystem.systemStatus[1], dsSystem.unkA4);
    printf("\tlast command: %02x %02x%02x%02x%02x\n", dsSystem.command, dsSystem.param[0],
        dsSystem.param[1], dsSystem.param[2], dsSystem.param[3]);
    printf("\tcommand execution(remain): %d\n", dsSystem.timeout);
    printf("\tsystem timer: %d\n", dsSystem.unkBC);
    printf("\tcallbacks vsync: %08x sync: %08x ready: %08x\n", (u_int)dsVsyncCb,
        (u_int)dsSyncCb, (u_int)dsReadyCb);
    printf("\tready system: %s\n", ER_active() ? "active" : "none");
}
