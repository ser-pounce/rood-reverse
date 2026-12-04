#include "libcardInternal.h"
#include <memory.h>

typedef struct {
    int state;
    int size;
    u_short next;
    u_char unk_A[22];
} CardDirEntry;

static CardDirEntry dirFrames[15];
static int brokenSectors[20];
static u_char frameBuf[128];

static int writeFrame(int chan, int block, u_char* buf)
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

        bzero(frameBuf, 128);
        bzero((u_char*)&dirFrames[i], sizeof(CardDirEntry));

        dirFrames[i].state = 0xA0;
        dirFrames[i].size = 0;
        dirFrames[i].next = 0xFFFF;

        memcpy(frameBuf, &dirFrames[i], sizeof(CardDirEntry));

        if (writeFrame(chan, i + 1, frameBuf) != 1) {
            return 0;
        }
    }

    for (i = 0; i < 20; ++i) {

        brokenSectors[i] = -1;

        bzero(frameBuf, 128);
        memcpy(frameBuf, &brokenSectors[i], 4);

        if (writeFrame(chan, i + 16, frameBuf) != 1) {
            return 0;
        }
    }

    bzero(frameBuf, 128);

    frameBuf[0] = 'M';
    frameBuf[1] = 'C';

    ret = writeFrame(chan, 0, frameBuf);

    if (ret != 1) {
        return 0;
    }

    bzero(frameBuf, 128);
    _new_card();

    if (_card_read(chan, 0, frameBuf) == ret) {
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
