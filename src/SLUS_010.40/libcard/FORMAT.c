#include "libcardInternal.h"
#include <memory.h>

typedef struct {
    int state;
    int size;
    u_short next;
    u_char unk_A[22];
} CardDirEntry;

extern u_char D_80040128[128];
extern CardDirEntry D_8003FEF8[15];
extern int D_800400D8[20];

int func_8002F154(int chan, int block, u_char* buf)
{
    u_char readBuf[128];
    u_char* data;
    u_char sum;
    u_char checksum;
    int i = 0;
    int j;

    data = buf;
    sum = 0;

    for (j = 0; j < 127; ++j) {
        checksum = sum ^ *data;
        ++data;
        sum = checksum;
    }

    *data = checksum;

    for (;;) {
        u_char* dest;
        u_char* readPos;
        u_char readSum;
        int k;

        if (i >= 8) {
            return 0;
        }

        _new_card();

        if (_card_write(chan, block, buf) != 1) {
            return 0;
        }

        while (!(_card_status(chan >> 4) & 1)) { }

        dest = readBuf;

        bzero(dest, 128);
        _new_card();

        if (_card_read(chan, block, dest) == 1) {
            while (!(_card_status(chan >> 4) & 1)) { }
        }

        readPos = readBuf;
        readSum = 0;

        for (k = 0; k < 127; ++k) {
            readSum ^= *readPos;
            ++readPos;
        }

        if (buf[127] == readSum) {
            return 1;
        }

        ++i;
    }
}

long _card_format(long chan)
{
    int i;
    int ret;

    for (i = 0; i < 15; ++i) {

        bzero(D_80040128, 128);
        bzero((u_char*)&D_8003FEF8[i], sizeof(CardDirEntry));

        D_8003FEF8[i].state = 0xA0;
        D_8003FEF8[i].size = 0;
        D_8003FEF8[i].next = 0xFFFF;

        memcpy(D_80040128, &D_8003FEF8[i], sizeof(CardDirEntry));

        if (func_8002F154(chan, i + 1, D_80040128) != 1) {
            return 0;
        }
    }

    for (i = 0; i < 20; ++i) {

        D_800400D8[i] = -1;

        bzero(D_80040128, 128);
        memcpy(D_80040128, &D_800400D8[i], 4);

        if (func_8002F154(chan, i + 16, D_80040128) != 1) {
            return 0;
        }
    }

    bzero(D_80040128, 128);

    D_80040128[0] = 'M';
    D_80040128[1] = 'C';

    ret = func_8002F154(chan, 0, D_80040128);

    if (ret != 1) {
        return 0;
    }

    bzero(D_80040128, 128);
    _new_card();

    if (_card_read(chan, 0, D_80040128) == ret) {
        while (!(_card_status(chan >> 4) & 1)) { }
        ret = 1;
    } else {
        ret = 0;
    }

    if (ret != 1) {
        return 0;
    }

    _new_card();

    if (_card_load(chan) != ret) {
        return 0;
    }

    while (!(_card_status(chan >> 4) & 1)) { }

    return 1;
}
