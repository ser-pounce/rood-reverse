#define _FNTPRINT_
#include "common.h"
#include "libgpuInternal.h"
#include <stdarg.h>
#include <memory.h>
#include <strings.h>

typedef struct {
    TILE tile;
    DR_MODE mode;
    int capacity;
    SPRT_8* sprites;
    char* buffer;
    int written;
    int autosize;
} FntStream;

int FntPrint(int id, ...);

FntStream Font[8] = { { { 0 } } };
static int fontCount = 0;
static int dumpId = 0;

// 16 CLUTs followed by the 4bpp 128x32 glyph sheet
static u_char fontImage[] = {
#embed "build/assets/SLUS_010.40/libgpu/font.indexed.img.bin"
};

static int bufferUsed = 0;
static char* hexDigits = "0123456789ABCDEF";

static u_short tpage;
static u_short clut;

void SetDumpFnt(int id)
{
    if (id >= 0 && fontCount >= id) {
        dumpId = id;
        GPU_printf = (int (*)(char*, ...))FntPrint;
    }
}

void FntLoad(int tx, int ty)
{
    clut = LoadClut2((u_long*)fontImage, tx, ty + 0x80);
    tpage = LoadTPage((u_long*)(fontImage + 0x200), 0, 0, tx, ty, 0x80, 0x20);
    fontCount = 0;
    memset(Font, 0, sizeof(Font));
}

int FntOpen(int x, int y, int w, int h, int isbg, int n)
{
    static char str[0x400];
    static SPRT_8 sprt[0x400];
    int i;
    SPRT_8* sprites;
    RECT rect;

    if (fontCount >= 8) {
        return -1;
    }

    if (fontCount == 0) {
        bufferUsed = 0;
    }

    Font[fontCount].autosize = w == 0;

    if (bufferUsed + n > 0x400) {
        n = 0x400 - bufferUsed;
    }

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x100;
    rect.h = 0x100;
    SetDrawMode(&Font[fontCount].mode, 0, 0, tpage, &rect);

    if (isbg) {
        SetTile(&Font[fontCount].tile);
        setRGB0(&Font[fontCount].tile, 0, 0, 0);
        SetSemiTrans(&Font[fontCount].tile, isbg == 2);
    }

    setXY0(&Font[fontCount].tile, x, y);
    setWH(&Font[fontCount].tile, w, h);
    Font[fontCount].capacity = n;
    Font[fontCount].written = 0;
    Font[fontCount].buffer = &str[bufferUsed];
    Font[fontCount].sprites = &sprt[bufferUsed];
    *Font[fontCount].buffer = 0;

    sprites = Font[fontCount].sprites;
    for (i = 0; i < n; i++) {
        SetSprt8(sprites);
        sprites->clut = clut;
        sprites++;
    }

    bufferUsed += n;

    return fontCount++;
}

u_long* FntFlush(int id)
{
    DR_MODE* dr;
    int x, y;
    int width;
    int maxX, maxY;
    int len;
    int lineBreak;
    int ch;
    char* buf;
    FntStream* font;
    SPRT_8* sprt;
    int autosize;
    int r, g, b;
    u_char u, v;

    r = 0x80;
    g = 0x80;
    width = 0;
    b = 0x80;

    if (id < 0 || id >= fontCount) {
        id = dumpId;
        if (Font[id].buffer == NULL) {
            return NULL;
        }
    }

    font = &Font[id];
    dr = &font->mode;
    buf = font->buffer;
    len = font->capacity;
    x = font->tile.x0;
    y = font->tile.y0;
    maxX = x + font->tile.w;
    maxY = y + font->tile.h;
    sprt = font->sprites;
    autosize = font->autosize;
    TermPrim(dr);

    while (*buf != 0) {
        if (len == 0) {
            break;
        }

        lineBreak = 0;

        switch (*buf) {
        case '~':
            buf++;
            if (*buf == 'c') {
                buf++;
                r = (*buf++ - '0') << 4;
                g = (*buf++ - '0') << 4;
                b = (*buf - '0') << 4;
            }
            break;

        case '\n':
            lineBreak = 1;
            break;

        case '\t':
            x += 0x20;
            if (x >= maxX && !autosize) {
                lineBreak = 1;
            }
            break;

        case ' ':
            x += 8;
            if (x >= maxX && !autosize) {
                lineBreak = 1;
            }
            break;

        default:
            if (*buf >= 'a' && *buf <= 'z') {
                ch = *buf - 0x40;
            } else {
                ch = *buf - 0x20;
            }
            u = (ch % 16) * 8;
            v = (ch / 16) * 8;
            sprt->u0 = u;
            sprt->v0 = v;
            sprt->x0 = x;
            sprt->y0 = y;
            sprt->r0 = r;
            sprt->g0 = g;
            sprt->b0 = b;
            AddPrim(dr, sprt++);
            x += 8;
            if (x >= maxX && !autosize) {
                lineBreak = 1;
            }
            break;
        }

        if (lineBreak) {
            if (width < x) {
                width = x;
            }
            y += 8;
            x = font->tile.x0;
            if (y >= maxY) {
                break;
            }
        }

        buf++;
        len--;
    }

    if (font->tile.code != 0) {
        AddPrim(dr, &font->tile);
        if (autosize) {
            font->tile.w = width - font->tile.x0;
            font->tile.h = y - (short)(font->tile.y0 - 8);
        }
    }

    DrawOTag((u_long*)dr);
    font->written = 0;
    *font->buffer = 0;

    return (u_long*)dr;
}

// Takes the next variadic argument by advancing args through a typed pointer; va_arg
// produces different code.
#define NEXT_ARG(type) (*(*(type**)&args)++)

#define WRITE_CHAR(font, c)                                                              \
    do {                                                                                 \
        int index = (font)->written;                                                     \
        (font)->buffer[index] = (c);                                                     \
        if (((font)->written = index + 1) > (font)->capacity) {                          \
            return -1;                                                                   \
        }                                                                                \
    } while (0)

int FntPrint(int id, ...)
{
    char buf[0x200];
    va_list args;
    char* f;
    FntStream* font;
    int ch;

    va_start(args, id);

    if (id < 0 || id >= fontCount) {

        f = (char*)id;
        id = dumpId;

        if (Font[id].buffer == NULL) {
            return -1;
        }
    } else {
        f = NEXT_ARG(char*);
    }

    font = &Font[id];

    if (font->written > font->capacity) {
        return -1;
    }

    while ((ch = *f) != '\0') {
        if (ch != '%' || (ch = *++f) == '%') {
            WRITE_CHAR(font, ch);
        } else {
            char* p;
            int width = 0;
            int len;
            char padZeros = ch == '0';
            char sign;
            u_int num;

            while (ch >= '0' && ch <= '9') {
                width = width * 10 + (ch - '0');
                ch = *++f;
            }

            if (width <= 0) {
                width = 1;
            }

            p = buf + sizeof(buf);

            switch (ch) {
            case 'd':

                num = NEXT_ARG(int);

                if ((int)num < 0) {
                    num = -num;
                    sign = '-';
                } else {
                    sign = 0;
                }

                len = 0;

                do {
                    *--p = '0' + num % 10;
                    num /= 10;
                    len++;
                } while (len == 0 || num != 0);

                if (sign) {
                    *--p = sign;
                    len++;
                }

                break;

            case 'X':
            case 'x':

                len = 0;
                num = NEXT_ARG(u_int);

                do {
                    *--p = hexDigits[num & 15];
                    num >>= 4;
                    len++;
                } while (len == 0 || num != 0);

                if (padZeros) {
                    while (len < width) {
                        *--p = '0';
                        len++;
                    }
                }

                break;

            case 'c':
                *--p = NEXT_ARG(int);
                len = 1;
                break;

            case 's':
                p = NEXT_ARG(char*);
                len = strlen(p);
                break;
            }

            while (len < width) {
                ch = ' ';
                WRITE_CHAR(font, ch);
                width--;
            }

            while (len--) {
                WRITE_CHAR(font, *p++);
            }
        }

        f++;
    }

    font->buffer[font->written] = '\0';

    return font->written;
}
