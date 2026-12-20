#include "common.h"
#include "mpdPrivate.h"
#include "58578Private.h"
#include "146CPrivate.h"
#include "30DB0Private.h"
#include "40564Private.h"
#include "battleUi.h"
#include "579C0.h"
#include "57B1C.h"
#include "src/MENU/MAINMENU.PRG/224.h"
#include "5BF94Private.h"
#include "cameraPrivate.h"
#include "src/SLUS_010.40/pad.h"
#include "gpu.h"
#include "scratch.h"
#include "vs_inline_c.h"
#include "src/include/uiTexture.h"
#include <memory.h>
#include <stddef.h>
#include <inline_c.h>

typedef struct {
    SVECTOR unk0;
    SVECTOR unk8;
    short unk10[4];
    short unk18[4];
} func_800C0FA8_t2;

typedef struct {
    u_long tag;
    struct {
        VS_TILE tile;
        VS_POLY_G4_TPAGE poly;
        u_long tpage;
    } box;
} LabelBoxPrim;

typedef struct {
    u_long tag;
    struct {
        u_long tpage;
        u_long r0g0b0code;
        u_long x0y0;
        u_long x1y1;
    } line;
} TargetLinePrim;

typedef union {
    int raw;
    DVECTOR vec;
} TargetScreenXY;

typedef struct {
    short left;
    short right;
} TargetTriSpan;

typedef struct {
    TargetScreenXY verts[4];
    TargetTriSpan spans[141];
} TargetTriWork;

typedef struct {
    TargetScreenXY sxy;
    union {
        int raw;
        short value;
    } otz;
} TargetRingVertex;

int func_800C1034(func_800C1564_t* arg0, u_short* arg1);
int func_800C123C(func_800C1564_t* arg0, u_short* arg1, int arg2);
int func_800C1384(func_800C1564_t* arg0, u_short* arg1, int arg2);
void func_800C1DC4(D_800EB9B8_unk990* arg0);
void func_800C20B4(void);
void func_800C253C(int type);

#define RECIP(n) (0x8000 / (n))

static u_short D_800EA130[] = { 0xFFFF, RECIP(1), RECIP(2), RECIP(3), RECIP(4), RECIP(5),
    RECIP(6), RECIP(7), RECIP(8), RECIP(9), RECIP(10), RECIP(11), RECIP(12), RECIP(13),
    RECIP(14), RECIP(15), RECIP(16), RECIP(17), RECIP(18), RECIP(19), RECIP(20),
    RECIP(21), RECIP(22), RECIP(23), RECIP(24), RECIP(25), RECIP(26), RECIP(27),
    RECIP(28), RECIP(29), RECIP(30), RECIP(31), RECIP(32), RECIP(33), RECIP(34),
    RECIP(35), RECIP(36), RECIP(37), RECIP(38), RECIP(39), RECIP(40), RECIP(41),
    RECIP(42), RECIP(43), RECIP(44), RECIP(45), RECIP(46), RECIP(47), RECIP(48),
    RECIP(49), RECIP(50), RECIP(51), RECIP(52), RECIP(53), RECIP(54), RECIP(55),
    RECIP(56), RECIP(57), RECIP(58), RECIP(59), RECIP(60), RECIP(61), RECIP(62),
    RECIP(63), RECIP(64), RECIP(65), RECIP(66), RECIP(67), RECIP(68), RECIP(69),
    RECIP(70), RECIP(71), RECIP(72), RECIP(73), RECIP(74), RECIP(75), RECIP(76),
    RECIP(77), RECIP(78), RECIP(79), RECIP(80), RECIP(81), RECIP(82), RECIP(83),
    RECIP(84), RECIP(85), RECIP(86), RECIP(87), RECIP(88), RECIP(89), RECIP(90),
    RECIP(91), RECIP(92), RECIP(93), RECIP(94), RECIP(95), RECIP(96), RECIP(97),
    RECIP(98), RECIP(99), RECIP(100), RECIP(101), RECIP(102), RECIP(103), RECIP(104),
    RECIP(105), RECIP(106), RECIP(107), RECIP(108), RECIP(109), RECIP(110), RECIP(111),
    RECIP(112), RECIP(113), RECIP(114), RECIP(115), RECIP(116), RECIP(117), RECIP(118),
    RECIP(119), RECIP(120), RECIP(121), RECIP(122), RECIP(123), RECIP(124), RECIP(125),
    RECIP(126), RECIP(127), RECIP(128) };

#undef RECIP

static short D_800EA234[] = { 0, 0, 0, ONE, ONE / 2, 0, 0, 3547, -ONE / 2, 0, 0, 3547, 0,
    ONE / 2, 0, 3547, 0, -ONE / 2, 0, 3547, 0, 0, ONE / 2, 3547, 0, 0, -ONE / 2, 3547, 0,
    0, 0, ONE / 2, 0, 0, 0, 2731, 0, 0, 0, ONE * 5 / 6, 0, -ONE, 0, ONE / 2, 0, -ONE, 0,
    2731, 0, -ONE, 0, ONE * 5 / 6, 0, -ONE, 0, ONE, 0, -ONE / 3, 0, ONE, 0, -2731, 0, ONE,
    0, -ONE / 2, 0, ONE / 2, 0, -ONE, 0, ONE };

static short D_800EA2C4[] = { ONE / 2, 0, 0, ONE, 0, 0, ONE, -ONE / 3, 0, ONE, -2731, 0,
    ONE, -ONE, 0, ONE / 2, -ONE, 0, 0, -ONE, ONE / 2, 0, -ONE, ONE, 0, -2731, ONE, 0,
    -ONE / 3, ONE, 0, 0, ONE, 0, 0, ONE / 2, 0, 0, 0, ONE / 8, -ONE / 8, 0, ONE / 4,
    -ONE / 4, 0, ONE * 3 / 8, -ONE * 3 / 8, 0, ONE / 2, -ONE / 2, 0, ONE * 5 / 8,
    -ONE * 5 / 8, 0, ONE * 3 / 4, -ONE * 3 / 4, 0, ONE * 7 / 8, -ONE * 7 / 8, 0, ONE,
    -ONE, 0, 0, 0, 0, 0, -ONE / 8, ONE / 8, 0, -ONE / 4, ONE / 4, 0, -ONE * 3 / 8,
    ONE * 3 / 8, 0, -ONE / 2, ONE / 2, 0, -ONE * 5 / 8, ONE * 5 / 8, 0, -ONE * 3 / 4,
    ONE * 3 / 4, 0, -ONE * 7 / 8, ONE * 7 / 8, 0, -ONE, ONE, ONE, 0, ONE, ONE, 0, -ONE,
    -ONE, 0, -ONE, -ONE, 0, ONE, ONE, 0, -ONE, ONE, -ONE, -ONE, -ONE, -ONE, -ONE, -ONE, 0,
    -ONE, ONE, -ONE, -ONE, ONE, -ONE, ONE, -ONE, -ONE, ONE, -ONE, -ONE, -ONE, ONE, -ONE,
    ONE, ONE, 0, ONE, -ONE, 0, ONE, -ONE, -ONE, ONE, ONE, 0, 0, 0, 0, -ONE, -ONE, 0, 0, 0,
    0, ONE, 0, 0, -ONE, 0, -ONE, -ONE, -ONE, -ONE, 0, -ONE, 0, 0, 0, -ONE, -ONE, ONE,
    -ONE, 0, 0, -ONE, ONE, -ONE, -ONE, 0, ONE, -ONE, 0, ONE, 0, 0, 0, 0, ONE, 0, -ONE,
    ONE };

static u_char D_800EA438[] = { 0, 9, 18, 27, 36, 45, 54, 63, 72, 80, 87, 93, 98, 102, 105,
    107, 108, 116, 124, 132, 140, 146, 152, 158, 164, 170, 174, 178, 182, 184, 186, 188,
    190, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 207, 208, 209,
    213, 217 };

#define SHAPE_ARC(entry, plane, phaseEighths, arcEighths) \
    ((entry) | ((plane) << 5) | ((phaseEighths) << 8) | ((arcEighths) << 11))
#define SHAPE_SPIRAL(step, radius) (0x4000 | (((radius) - 1) << 10) | (step))
#define SHAPE_POLY(offset, count) (0x8000 | (((count) - 2) << 10) | (offset))

static u_short D_800EA46C[] = { SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 0), SHAPE_ARC(3, 4, 4, 0), SHAPE_ARC(5, 2, 0, 0),
    SHAPE_ARC(2, 0, 6, 0), SHAPE_ARC(4, 4, 4, 0), SHAPE_ARC(6, 2, 0, 0),
    SHAPE_ARC(1, 0, 6, 0), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 0), SHAPE_ARC(3, 4, 4, 0), SHAPE_ARC(5, 2, 0, 0),
    SHAPE_ARC(2, 0, 6, 0), SHAPE_ARC(4, 4, 4, 0), SHAPE_ARC(6, 2, 0, 0),
    SHAPE_ARC(1, 0, 6, 7), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 0), SHAPE_ARC(3, 4, 4, 0), SHAPE_ARC(5, 2, 0, 0),
    SHAPE_ARC(2, 0, 6, 0), SHAPE_ARC(4, 4, 4, 0), SHAPE_ARC(6, 2, 0, 7),
    SHAPE_ARC(1, 0, 6, 6), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 0), SHAPE_ARC(3, 4, 4, 0), SHAPE_ARC(5, 2, 0, 0),
    SHAPE_ARC(2, 0, 6, 0), SHAPE_ARC(4, 4, 4, 7), SHAPE_ARC(6, 2, 0, 6),
    SHAPE_ARC(1, 0, 6, 5), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 0), SHAPE_ARC(3, 4, 4, 0), SHAPE_ARC(5, 2, 0, 0),
    SHAPE_ARC(2, 0, 6, 7), SHAPE_ARC(4, 4, 4, 6), SHAPE_ARC(6, 2, 0, 5),
    SHAPE_ARC(1, 0, 6, 4), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 0), SHAPE_ARC(3, 4, 4, 0), SHAPE_ARC(5, 2, 0, 7),
    SHAPE_ARC(2, 0, 6, 6), SHAPE_ARC(4, 4, 4, 5), SHAPE_ARC(6, 2, 0, 4),
    SHAPE_ARC(1, 0, 6, 3), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 0), SHAPE_ARC(3, 4, 4, 7), SHAPE_ARC(5, 2, 0, 6),
    SHAPE_ARC(2, 0, 6, 5), SHAPE_ARC(4, 4, 4, 4), SHAPE_ARC(6, 2, 0, 3),
    SHAPE_ARC(1, 0, 6, 2), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 0),
    SHAPE_ARC(0, 3, 6, 7), SHAPE_ARC(3, 4, 4, 6), SHAPE_ARC(5, 2, 0, 5),
    SHAPE_ARC(2, 0, 6, 4), SHAPE_ARC(4, 4, 4, 3), SHAPE_ARC(6, 2, 0, 2),
    SHAPE_ARC(1, 0, 6, 1), SHAPE_ARC(0, 1, 0, 0), SHAPE_ARC(0, 5, 4, 7),
    SHAPE_ARC(0, 3, 6, 6), SHAPE_ARC(3, 4, 4, 5), SHAPE_ARC(5, 2, 0, 4),
    SHAPE_ARC(2, 0, 6, 3), SHAPE_ARC(4, 4, 4, 2), SHAPE_ARC(6, 2, 0, 1),
    SHAPE_ARC(0, 1, 0, 7), SHAPE_ARC(0, 5, 4, 6), SHAPE_ARC(0, 3, 6, 5),
    SHAPE_ARC(3, 4, 4, 4), SHAPE_ARC(5, 2, 0, 3), SHAPE_ARC(2, 0, 6, 2),
    SHAPE_ARC(4, 4, 4, 1), SHAPE_ARC(0, 1, 0, 6), SHAPE_ARC(0, 5, 4, 5),
    SHAPE_ARC(0, 3, 6, 4), SHAPE_ARC(3, 4, 4, 3), SHAPE_ARC(5, 2, 0, 2),
    SHAPE_ARC(2, 0, 6, 1), SHAPE_ARC(0, 1, 0, 5), SHAPE_ARC(0, 5, 4, 4),
    SHAPE_ARC(0, 3, 6, 3), SHAPE_ARC(3, 4, 4, 2), SHAPE_ARC(5, 2, 0, 1),
    SHAPE_ARC(0, 1, 0, 4), SHAPE_ARC(0, 5, 4, 3), SHAPE_ARC(0, 3, 6, 2),
    SHAPE_ARC(3, 4, 4, 1), SHAPE_ARC(0, 1, 0, 3), SHAPE_ARC(0, 5, 4, 2),
    SHAPE_ARC(0, 3, 6, 1), SHAPE_ARC(0, 1, 0, 2), SHAPE_ARC(0, 5, 4, 1),
    SHAPE_ARC(0, 1, 0, 1), SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(0, 4, 2, 0),
    SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(13, 1, 0, 0), SHAPE_POLY(0, 6), SHAPE_POLY(18, 6),
    SHAPE_ARC(14, 4, 2, 0), SHAPE_ARC(15, 1, 0, 0), SHAPE_ARC(7, 4, 2, 0),
    SHAPE_ARC(0, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(13, 1, 0, 0),
    SHAPE_POLY(0, 6), SHAPE_POLY(18, 6), SHAPE_ARC(14, 4, 2, 6), SHAPE_ARC(15, 1, 0, 6),
    SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(0, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0),
    SHAPE_ARC(13, 1, 0, 0), SHAPE_POLY(0, 6), SHAPE_POLY(18, 6), SHAPE_ARC(14, 4, 2, 4),
    SHAPE_ARC(15, 1, 0, 4), SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(0, 4, 2, 0),
    SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(13, 1, 0, 0), SHAPE_POLY(0, 6), SHAPE_POLY(18, 6),
    SHAPE_ARC(14, 4, 2, 2), SHAPE_ARC(15, 1, 0, 2), SHAPE_ARC(7, 4, 2, 0),
    SHAPE_ARC(0, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(13, 1, 0, 0),
    SHAPE_POLY(0, 6), SHAPE_POLY(18, 6), SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(0, 4, 2, 0),
    SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(13, 1, 0, 0), SHAPE_POLY(0, 5), SHAPE_POLY(18, 5),
    SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(0, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0),
    SHAPE_ARC(13, 1, 0, 0), SHAPE_POLY(0, 4), SHAPE_POLY(18, 4), SHAPE_ARC(7, 4, 2, 0),
    SHAPE_ARC(0, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(13, 1, 0, 0),
    SHAPE_POLY(0, 3), SHAPE_POLY(18, 3), SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(0, 4, 2, 0),
    SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(13, 1, 0, 0), SHAPE_POLY(0, 2), SHAPE_POLY(18, 2),
    SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(0, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0),
    SHAPE_ARC(13, 1, 0, 0), SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(9, 4, 2, 0),
    SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(12, 1, 0, 0), SHAPE_ARC(7, 4, 2, 0),
    SHAPE_ARC(8, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(11, 1, 0, 0),
    SHAPE_ARC(7, 4, 2, 0), SHAPE_ARC(10, 1, 0, 0), SHAPE_ARC(7, 4, 2, 6),
    SHAPE_ARC(10, 1, 0, 6), SHAPE_ARC(7, 4, 2, 4), SHAPE_ARC(10, 1, 0, 4),
    SHAPE_ARC(7, 4, 2, 2), SHAPE_ARC(10, 1, 0, 2), SHAPE_ARC(16, 1, 0, 0),
    SHAPE_ARC(17, 1, 0, 0), SHAPE_POLY(36, 9), SHAPE_POLY(63, 9), SHAPE_SPIRAL(16, 8),
    SHAPE_SPIRAL(32, 8), SHAPE_SPIRAL(48, 8), SHAPE_SPIRAL(64, 8), SHAPE_SPIRAL(80, 8),
    SHAPE_SPIRAL(96, 8), SHAPE_SPIRAL(112, 8), SHAPE_SPIRAL(128, 8), SHAPE_SPIRAL(128, 7),
    SHAPE_SPIRAL(128, 6), SHAPE_SPIRAL(128, 5), SHAPE_SPIRAL(128, 4),
    SHAPE_SPIRAL(128, 3), SHAPE_SPIRAL(128, 2), SHAPE_SPIRAL(128, 1), SHAPE_POLY(90, 4),
    SHAPE_POLY(102, 4), SHAPE_POLY(114, 4), SHAPE_POLY(126, 4), SHAPE_POLY(138, 4),
    SHAPE_POLY(150, 4), SHAPE_POLY(162, 4), SHAPE_POLY(174, 4) };

#undef SHAPE_ARC
#undef SHAPE_SPIRAL
#undef SHAPE_POLY

void func_800C0D78(void)
{
    func_800C1564_t* shape = VS_SCRATCH_AT(func_800C1564_t*, 0x378);
    int color = 0x10401;
    short* sine = VS_SCRATCH_AT(short*, 0x3B0);
    int i;

    if (D_800EB9B8 == NULL) {
        return;
    }

    for (i = 0; i < 40; ++i) {
        sine[i] = rsin(i * ONE / 32);
    }

    for (i = 0; i < 2; color = 0x10104, ++shape, ++i) {
        MATRIX* m;
        int type;
        int j;

        *shape = D_800EB9B8->unk0[i];
        func_800C02A8();
        gte_ldv0(&shape->unk8);
        gte_rtps2();
        gte_stszotz(&D_800EB9B8->unk20);
        switch (shape->unk0) {
        case 1:
            type = 0;
            break;
        case 2:
            shape->unk4.values[1] <<= 1;
            m = func_800C085C(shape->unk4.values, shape->unk2);
            for (j = 0; j < 3; ++j) {
                shape->unk8.xyz[j] += m->m[j][1] >> 1;
            }
            type = 1;
            break;
        case 3:
            type = 1;
            break;
        case 4:
            shape->unk4.values[3] += 0x80;
            m = func_800C085C(shape->unk4.values, shape->unk2);
            for (j = 0; j < 3; ++j) {
                shape->unk8.xyz[j] += m->m[j][1];
            }
            type = 2;
            break;
        case 5:
            type = 2;
            break;
        case 6:
            type = 3;
            break;
        case 7:
            type = 4;
            break;
        default:
            continue;
        }
        func_800C253C(type);
        func_800C0B50(shape, color);
    }
    func_800C20B4();
}

void func_800C0FA8(func_800C1564_t* arg0, func_800C0FA8_t2* arg1, MATRIX* arg2)
{
    int temp_v0;
    int i;
    char* new_var;

    for (i = 0; i < 3; ++i) {
        arg1->unk10[i] = arg0->unk8.xyz[i];
        arg1->unk18[i] = 0x8000 / *(new_var = &arg0->unk4.values[i]);
    }

    arg1->unk0.vx = arg0->unk4.values[3] * 0x10;
    arg1->unk0.vy = -arg0->unk2;
    arg1->unk0.vz = 0;

    RotMatrix_gte(&arg1->unk0, arg2);
}

int func_800C1034(func_800C1564_t* arg0, u_short* arg1)
{
    func_800C0FA8_t2 work;
    MATRIX matrix;
    int sum;
    int term;
    int i;

    func_800C0FA8(arg0, &work, &matrix);

    {
        void* ptr;
        void* base;
        int offset;

        i = 0;
        ptr = &work;
        base = ptr;
        offset = 0x10;

        do {
            *(short*)ptr = *arg1++ - *(u_short*)(base + offset);
            offset += 2;
            ++i;
            ptr += 2;
        } while (i < 3);
    }

    ApplyMatrixSV(&matrix, &work.unk0, &work.unk8);

    sum = 0;

    {
        char* base;
        int offset2;
        int offset;

        i = 0;
        base = (char*)&work;
        offset2 = 0x18;
        offset = 8;

        do {
            term = (*(short*)(base + offset) * *(short*)(base + offset2)) >> 12;
            sum += term * term;
            offset2 += 2;
            offset += 2;
            ++i;
        } while (i < 3);
    }

    return (sum >> 16) < 1u;
}

int func_800C110C(func_800C1564_t* arg0, u_short* arg1, int arg2)
{
    func_800C0FA8_t2 work;
    MATRIX matrix;
    int sum;
    int term;
    int i;

    func_800C0FA8(arg0, &work, &matrix);

    {
        short* ptr;
        void* base;
        int offset;

        i = 0;
        ptr = (short*)&work;
        base = &work;
        offset = 0x10;

        for (; i < 3; ++i) {
            *ptr = *arg1++ - *(u_short*)(base + offset);
            offset += 2;
            ++ptr;
        }
    }

    sum = 0;

    ApplyMatrixSV(&matrix, &work.unk0, &work.unk8);

    if (arg2 != 0) {
        work.unk8.vy -= arg0->unk4.flags.unk1 << 4;
    }

    if (!((u_short)-work.unk8.vy > (arg0->unk4.flags.unk1 << 5))) {
        char* base;
        int offset2;
        int offset;

        i = 0;
        base = (char*)&work;
        offset2 = 0x18;
        offset = 8;

        for (; i < 3; i += 2) {
            term = (*(short*)(base + offset) * *(short*)(base + offset2)) >> 12;
            sum += term * term;
            offset2 += 4;
            offset += 4;
        }

        sum = (sum >> 16) < 1u;
    }
    return sum;
}

int func_800C123C(func_800C1564_t* arg0, u_short* arg1, int arg2)
{
    func_800C0FA8_t2 work;
    MATRIX matrix;
    int temp1;
    int temp2;
    int divisor;
    int radius;

    func_800C0FA8(arg0, &work, &matrix);

    {
        int i;
        void* ptr;
        void* base;
        int offset;

        i = 0;
        ptr = &work;
        base = ptr;
        offset = 0x10;

        do {
            *(short*)ptr = *arg1++ - *(u_short*)(base + offset);
            offset += 2;
            ptr += 2;
            ++i;
        } while ((radius = i) < 3);
    }

    ApplyMatrixSV(&matrix, &work.unk0, &work.unk8);

    if (arg2 != 0) {
        work.unk8.vy -= arg0->unk4.flags.unk1 << 5;
    }

    if (!((u_short)-work.unk8.vy > (arg0->unk4.flags.unk1 << 5))) {
        divisor = -(((int)work.unk8.vy << 16) >> 13) / arg0->unk4.flags.unk1;
        temp1 = (work.unk8.vx * work.unk18[0]) >> 12;
        temp2 = ((radius = work.unk8.vz) * work.unk18[2]) >> 12;
        radius = 0x100 - divisor;

        if ((temp1 * temp1 + temp2 * temp2) < (radius * radius)) {
            return 1;
        }
    }
    return 0;
}

int func_800C1384(func_800C1564_t* shape, u_short* position, int angled)
{
    struct {
        int corners[5];
        int clip;
    } polygon;
    struct {
        short local[4];
        SVECTOR rotated;
        short origin[4];
    } work;
    MATRIX matrix;
    int i;
    int x;
    int z;
    int offsetX;
    int offsetZ;
    short* local;
    void* base;
    int offset;

    work.origin[0] = shape->unk8.xyz[0];
    work.origin[1] = shape->unk8.xyz[1];
    work.origin[2] = shape->unk8.xyz[2];
    work.local[0] = shape->unk4.values[3] << 4;
    work.local[1] = -shape->unk2;
    work.local[2] = 0;
    local = work.local;
    RotMatrix_gte((SVECTOR*)work.local, &matrix);
    for (i = 0, base = &work, offset = 16; i < 3; offset += 2, ++i, ++local) {
        *local = *position++ - *(u_short*)(base + offset);
    }
    ApplyMatrixSV(&matrix, (SVECTOR*)work.local, &work.rotated);
    if ((u_short)-work.rotated.vy > shape->unk4.values[1] * ONE / 128) {
        return 0;
    }
    x = shape->unk4.values[0] * ONE / 128;
    z = shape->unk4.values[2] * ONE / 128;
    if (angled) {
        offsetZ = z;
        offsetX = -x;
    } else {
        offsetZ = 0;
        offsetX = offsetZ;
    }
    polygon.corners[0] = (u_short)-x | (-offsetZ << 16);
    polygon.corners[1] = -offsetX | (-z << 16);
    polygon.corners[2] = x | (offsetZ << 16);
    polygon.corners[3] = (u_short)offsetX | (z << 16);
    polygon.corners[4] = (u_short)work.rotated.vx | (work.rotated.vz << 16);
    i = 0;
    do {
        gte_ldsxy3(polygon.corners[4], polygon.corners[i], polygon.corners[(i + 1) & 3]);
        gte_nclip2();
        gte_stopz(&polygon.clip);
        if (polygon.clip < 0) {
            return 0;
        }
        ++i;
    } while (i < 4);
    return 1;
}

int func_800C1564(func_800C1564_t* arg0, SVECTOR* arg1)
{
    func_800C1564_flags saved_unk4 = arg0->unk4.flags;
    int ret = 0;

    switch (arg0->unk0) {
    case 1:
        ret = func_800C1034(arg0, (u_short*)arg1);
        break;
    case 2:
        arg0->unk4.flags.unk1 <<= 1;
        ret = func_800C110C(arg0, (u_short*)arg1, 1);
        break;
    case 3:
        ret = func_800C110C(arg0, (u_short*)arg1, 0);
        break;
    case 4:
        ret = func_800C123C(arg0, (u_short*)arg1, 0);
        break;
    case 5:
        arg0->unk4.flags.unk3 = saved_unk4.unk3 + 0x80;
        ret = func_800C123C(arg0, (u_short*)arg1, 1);
        break;
    case 6:
        ret = func_800C1384(arg0, (u_short*)arg1, 1);
        break;
    case 7:
        ret = func_800C1384(arg0, (u_short*)arg1, 0);
        break;
    }

    arg0->unk4.flags = saved_unk4;
    return ret;
}

void func_800C1664(int arg0, D_800F19CC_t5* arg1, int arg2)
{
    int var_a0;
    int var_v0;

    var_a0 = arg0;
    if (D_800EB9B8 != NULL) {
        if (var_a0 >= 0x19) {
            var_a0 = 0x18;
        }
        D_800EB9B8->unk2C = var_a0;
        D_800EB9B8->unk40 = arg1;
        if (D_800EB9B8->unk2D >= var_a0) {
            var_v0 = 0;
            if (var_a0 == 0) {
                var_v0 = 0xFF;
            }
            D_800EB9B8->unk2D = var_v0;
        }
        D_800EB9B8->unk31 = arg2;
        func_800C58F8(0);
    }
}

void func_800C16DC(void)
{
    if (D_800EB9B8 != NULL) {
        D_800EB9B8->unk2C = 0;
    }
}

void func_800C16FC(int x0, int x1, int count)
{
    int y0;
    int y1 = x1 >> 16;
    int midX;
    int signY = 1;
    int signX = 1;
    int length;
    int dx;
    int i;
    int y1Bits;
    int segmentEnd;
    int segmentStart;

    x1 = (short)x1;
    y0 = x0 >> 16;
    x0 = (short)x0;
    length = y0 - y1;
    if (length < 0) {
        signY = -1;
        length = -length;
    }
    if (length & 1) {
        y0 -= signY;
    }
    length >>= 1;
    midX = x0 + length;
    dx = x1 - midX;
    if (dx < 0) {
        signX = -1;
        dx = -dx;
    }
    length = length * 2 + dx;
    segmentEnd = length;
    segmentStart = 0;
    y1Bits = y1 << 16;
    for (i = 0; i < 16; ++i, segmentEnd += length, segmentStart += length) {
        int level = i - count + 16;
        int gray;
        int color;
        int start;

        if (count < i || level < 0) {
            continue;
        }
        gray = ((level * 3) << 6) >> 4;
        gray |= gray << 8;
        color = gray | (((level * 255 + (16 - level) * 32) >> 4) << 16);
        start = segmentStart >> 4;
        if (start < dx) {
            int end = segmentEnd >> 4;

            if (end < dx) {
                vs_battle_addTile(vs_scratch.frontOt,
                    vs_getRGB0Raw(primLineF2SemiTrans, color),
                    ((x1 - start * signX) & 0xFFFF) | y1Bits,
                    ((x1 - (end - 1) * signX) & 0xFFFF) | y1Bits);
            } else {
                int lineColor = vs_getRGB0Raw(primLineF2SemiTrans, color);
                int tail;

                vs_battle_addTile(vs_scratch.frontOt, lineColor,
                    ((x1 - start * signX) & 0xFFFF) | y1Bits,
                    ((midX + signX) & 0xFFFF) | y1Bits);
                tail = length * (15 - i);
                if (y1 != y0 - (tail >> 4) * signY) {
                    vs_battle_addTile(vs_scratch.frontOt, lineColor,
                        (midX & 0xFFFF) | y1Bits,
                        vs_getXY_2(x0 + (tail >> 5), y0 - ((tail + 16) >> 4) * signY));
                }
            }
        } else {
            int far2 = length * (16 - i);
            int near2 = length * (15 - i);

            vs_battle_addTile(vs_scratch.frontOt,
                vs_getRGB0Raw(primLineF2SemiTrans, color),
                vs_getXY_2(x0 + (far2 >> 5), y0 - (far2 >> 4) * signY),
                vs_getXY_2(x0 + (near2 >> 5), y0 - ((near2 + 16) >> 4) * signY));
        }
    }
    vs_battle_insertTpage(_get_mode(0, 0, getTPage(clut4Bit, semiTransparencyFull, 0, 0)),
        vs_scratch.frontOt);
}

void func_800C1A40(int x0, int x1, int count)
{
    int y0;
    int y1 = x1 >> 16;
    int midX;
    int signY = 1;
    int signX = 1;
    int length;
    int dx;
    int i;
    int y1Bits;
    int segmentEnd;
    int segmentStart;

    x1 = (short)x1;
    y0 = x0 >> 16;
    x0 = (short)x0;
    length = y0 - y1;
    if (length < 0) {
        signY = -1;
        length = -length;
    }
    if (length & 1) {
        y0 -= signY;
    }
    length >>= 1;
    midX = x0 - length;
    dx = midX - x1;
    if (dx < 0) {
        signX = -1;
        dx = -dx;
    }
    length = length * 2 + dx;
    segmentEnd = length;
    segmentStart = 0;
    y1Bits = y1 << 16;
    for (i = 0; i < 16; ++i, segmentEnd += length, segmentStart += length) {
        int level = i - count + 16;
        int gray;
        int color;
        int start;

        if (count < i || level < 0) {
            continue;
        }
        gray = ((level * 3) << 6) >> 4;
        gray |= gray << 8;
        color = gray | (((level * 255 + (16 - level) * 32) >> 4) << 16);
        start = segmentStart >> 4;
        if (start < dx) {
            int end = segmentEnd >> 4;

            if (end < dx) {
                vs_battle_addTile(vs_scratch.frontOt,
                    vs_getRGB0Raw(primLineF2SemiTrans, color),
                    ((x1 + start * signX) & 0xFFFF) | y1Bits,
                    ((x1 + (end - 1) * signX) & 0xFFFF) | y1Bits);
            } else {
                int lineColor = vs_getRGB0Raw(primLineF2SemiTrans, color);
                int tail;

                vs_battle_addTile(vs_scratch.frontOt, lineColor,
                    ((x1 + start * signX) & 0xFFFF) | y1Bits,
                    ((midX - signX) & 0xFFFF) | y1Bits);
                tail = length * (15 - i);
                if (y1 != y0 - (tail >> 4) * signY) {
                    vs_battle_addTile(vs_scratch.frontOt, lineColor,
                        (midX & 0xFFFF) | y1Bits,
                        vs_getXY_2(x0 - (tail >> 5), y0 - ((tail + 16) >> 4) * signY));
                }
            }
        } else {
            int far2 = length * (16 - i);
            int near2 = length * (15 - i);

            vs_battle_addTile(vs_scratch.frontOt,
                vs_getRGB0Raw(primLineF2SemiTrans, color),
                vs_getXY_2(x0 - (far2 >> 5), y0 - (far2 >> 4) * signY),
                vs_getXY_2(x0 - (near2 >> 5), y0 - ((near2 + 16) >> 4) * signY));
        }
    }
    vs_battle_insertTpage(_get_mode(0, 0, getTPage(clut4Bit, semiTransparencyFull, 0, 0)),
        vs_scratch.frontOt);
}

int func_800C1D84(void)
{
    int i;
    for (i = 0; i < 24; ++i) {
        if (D_800EB9B8->unk990[i].unk0 > 1) {
            return 0;
        }
    }
    return 1;
}

void func_800C1DC4(D_800EB9B8_unk990* arg0)
{
    int gradient = arg0->unk2;
    u_long* nextPrim = vs_scratch.frontOt - (arg0->unk1 * 4 - 8);
    int color0;
    int color1;
    int isLeft;
    int x;
    int y;
    int xy;
    int textXy;
    int color;
    LabelBoxPrim* prim;

    if (arg0->unk1 != 0) {
        gradient = 8;
    }
    color0 = 8 - gradient;
    color0 = vs_battle_uiGradientStop(color0, arg0->unk7 * 8, 0x80);
    color1 = vs_battle_uiGradientStop(gradient, arg0->unk7 * 8, 0x80);

    xy = arg0->unk4;
    isLeft = xy < 160;
    if (isLeft) {
        y = color0;
        color0 = color1;
        color1 = y;
    }
    y = arg0->unk6 + D_800F4CB4;
    x = xy;
    if (isLeft) {
        x += 0x42;
    } else {
        x += 6;
    }
    color = 0x404040;
    textXy = vs_getXY_2(x, y - 1);
    if (arg0->unk1 != 0) {
        color = 0x808080;
    }
    vs_battle_renderTextRawColor(arg0->limbName, textXy, color, nextPrim);

    prim = vs_scratch.nextPrim;
    if (gradient != 0) {
        arg0->unk2 = gradient - 1;
    }
    x = arg0->unk4 & 0xFFFF;
    gradient = (arg0->unk4 < 160) * 2;
    prim->tag = vs_getTag(prim->box, *nextPrim);
    prim->box.tile.r0g0b0code = vs_getRGB0(primTile, 0, 0, 0);
    prim->box.tile.x0y0 = vs_getXY_2(x + 2 - gradient, y + 2);
    prim->box.tile.wh = (gradient + 0x48) | (8 << 16);
    prim->box.poly.tpage = _get_mode(0, 1, 0);
    prim->box.poly.r0g0b0code = vs_getRGB0Raw(primPolyG4, color0);
    prim->box.poly.x0y0 = x | (y << 16);
    prim->box.poly.r1g1b1 = color1;
    prim->box.poly.x1y1 = vs_getXY_2(x + 0x48, y);
    prim->box.poly.r2g2b2 = color0;
    prim->box.poly.x2y2 = x | ((y + 8) << 16);
    prim->box.poly.r3g3b3 = color1;
    prim->box.poly.x3y3 = vs_getXY_2(x + 0x48, y + 8);
    prim->box.tpage = _get_mode(0, 0, 0);
    *nextPrim = ((u_long)prim << 8) >> 8;
    ++prim;
    vs_scratch.nextPrim = prim;

    if (arg0->unk1 != 0) {
        int sxy;
        int otz;
        int ringXy;

        y += 4;
        func_800C02A8();
        gte_ldv0(&arg0->unk8);
        gte_rtps2();
        gte_stsxy(&sxy);
        gte_stotz(&otz);
        if (arg0->unk4 < 160) {
            x = (x + 0x47) & 0xFFFF;
            ringXy = x | (y << 16);
            func_800C1A40(sxy, ringXy, arg0->unk3 - 2);
            if (arg0->unk3 >= 18) {
                func_800C1A40(sxy, ringXy, (arg0->unk3 + 14) & 0x1F);
            }
        } else {
            ringXy = x | (y << 16);
            func_800C16FC(sxy, ringXy, arg0->unk3 - 2);
            if (arg0->unk3 >= 18) {
                func_800C16FC(sxy, ringXy, (arg0->unk3 + 14) & 0x1F);
            }
        }
    }
}

void func_800C20B4(void)
{
    int temp_a0;
    int var_s3;
    int var_v1;
    D_800EB9B8_unk990* var_s1 = D_800EB9B8->unk990;
    short* var_s0 = &D_800EB9B8->unk990[0].unk4;

    for (var_s3 = 0; var_s3 < 24; ++var_s3, var_s0 += 10, ++var_s1) {
        int v1 = var_s1->unk0;

        if (v1 == 0) {
            continue;
        }

        switch (v1) {
        case 0:
            break;
        case 2:
            temp_a0 = *var_s0;

            if (temp_a0 >= 160) {
                for (var_v1 = 0; var_v1 < 16; ++var_v1) {
                    if ((vs_battle_rowAnimationSteps[var_v1] + 0xF8) >= temp_a0) {
                        break;
                    }
                }

                if (var_v1 != 0) {
                    *var_s0 = vs_battle_rowAnimationSteps[var_v1 - 1] + 0xF8;
                } else {
                    *var_s0 = 0xF8;
                    var_s1->unk0 = 1;
                }
            } else {
                *var_s0 = temp_a0 - 0x20;
            }
            break;

        case 3:
            temp_a0 = *var_s0;

            if (temp_a0 >= 0xA0) {
                *var_s0 = temp_a0 + 0x20;
            } else {
                for (var_v1 = 0; var_v1 < 16; ++var_v1) {
                    if ((temp_a0 + 4) >= -vs_battle_rowAnimationSteps[var_v1]) {
                        break;
                    }
                }

                if (var_v1 != 0) {
                    temp_a0 = -vs_battle_rowAnimationSteps[var_v1 - 1];
                } else {
                    temp_a0 = 0;
                    var_s1->unk0 = 1;
                }

                *var_s0 = temp_a0 - 4;
            }
            break;
        }

        if ((*var_s0 + 0x7E) < 0x1BEU) {
            func_800C1DC4(var_s1);
        } else {
            var_s1->unk0 = 0;
        }
    }
}

int func_800C2254(int angle, int index)
{
    short (*basis)[3] = VS_SCRATCH_AT(void*, 0x398);
    int point = 0;
    int phase = angle;
    MenuShapeVertex* vertex = &D_800EB9B8->unk48[index];

    for (; point < 33; ++index, phase += ONE / 32, ++point, ++vertex) {
        int component;

        for (component = 0; component < 3; ++component) {
            int cosine = rcos(phase);
            int sine = rsin(phase);

            vertex->xyz[component] = basis[0][component]
                                   + ((basis[1][component] * cosine) >> 12)
                                   + ((basis[2][component] * sine) >> 12);
        }
        component = point != 0;
        vertex->flags = component;
    }
    return index;
}

int func_800C2368(int step, int radius, int index)
{
    short* basis = VS_SCRATCH_AT(short*, 0x398);
    int base;
    int i;
    MenuShapeVertex* vertex = &D_800EB9B8->unk48[index];

    for (base = 0; base < ONE; base += ONE / 4) {
        int x = 0;
        int y = 0;
        int z = 0;
        int phase = base - step * 4;
        int point;

        for (point = 0; point <= radius; ++index, ++point, phase += step, ++vertex) {
            vertex->xyz[0] = (x * rcos(phase)) >> 12;
            vertex->xyz[1] = y;
            vertex->xyz[2] = (z * rsin(phase)) >> 12;
            i = point != 0;
            vertex->flags = i;
            x += ONE / 8;
            y -= ONE / 8;
            z += ONE / 8;
        }
    }
    radius *= ONE / 8;
    for (i = 8; i >= 0; --i) {
        basis[i] = 0;
    }
    basis[1] = -radius;
    basis[3] = radius;
    basis[8] = radius;
    index = func_800C2254(step * 7, index);
    if (radius >= 5) {
        basis[1] = -ONE / 2;
        basis[3] = ONE / 2;
        basis[8] = ONE / 2;
        index = func_800C2254(step * 4, index);
    }
    return index;
}

void func_800C253C(int type)
{
    short* basis = VS_SCRATCH_AT(short*, 0x398);
    int index = 0;
    int shape = D_800EB9B8->unk24.pad;
    MenuShapeVertex* vertices = D_800EB9B8->unk48;
    int count;
    int command;
    u_short* commands;

    if (shape != 0) {
        D_800EB9B8->unk24.pad = shape - 1;
    }
    if (type < 3u) {
        if (type == 0) {
            D_800EB9B8->unk24.vx += (shape + 1) * 3;
            D_800EB9B8->unk24.vz += (shape + 1) * 11;
        }
        D_800EB9B8->unk24.vy += (shape * 2 + 1) * 7;
        shape += type * 16;
    } else {
        shape = type + 0x2D;
    }

    command = D_800EA438[shape];
    commands = &D_800EA46C[command];

    for (count = D_800EA438[shape + 1] - command; count > 0; --count) {
        short* src;
        int i;
        int j;

        command = *commands++;
        switch ((command >> 14) & 3) {
        case 0:
            src = &D_800EA234[(command << 2) & 0x7C];
            for (i = 0; i < 3; ++i) {
                basis[i] = *src++;
            }
            for (i = 4; i < 11; ++i) {
                basis[i] = 0;
            }
            j = (command >> 3) & 0x1C;
            i = *src;
            basis[(0x546465 >> j) & 0xF] = i;
            basis[(0x8A998A >> j) & 0xF] = i;
            i = (command >> 9) & 0x1C;
            if (i == 0) {
                i = 0x20;
            }
            index = func_800C0758((command >> 6) & 0x1C, i, index);
            break;
        case 1:
            index = func_800C2368(command & 0x3FF, ((command >> 10) & 7) + 1, index);
            break;
        case 2:
            src = &D_800EA2C4[command & 0x3FF];
            command = ((command >> 10) & 7) + 2;
            for (j = 0; j < 2; ++j) {
                for (i = command; i > 0; --i) {
                    vertices[index].xyz[0] = src[0];
                    src[0] = -vertices[index].xyz[0];
                    vertices[index].xyz[1] = src[1];
                    vertices[index].xyz[2] = src[2];
                    src[2] = -vertices[index].xyz[2];
                    vertices[index].flags = 1;
                    ++index;
                    src += 3;
                }
                vertices[index - command].flags = 0;
                src -= command * 3;
            }
            break;
        }
    }
    D_800EB9B8->unk32 = index;
}

void* func_800C282C(void)
{
    SphericalCamera camera;
    int temp_a0;
    int temp_s2;
    int yaw;
    short* p = VS_SCRATCH_AT(short*, 0x350);
    syncCameraAnglesFromPosition(&camera);
    yaw = camera.values.yaw;
    temp_s2 = rcos(yaw);
    temp_a0 = rsin(yaw);
    p[0] = temp_s2;
    p[2] = temp_a0;
    p[8] = -temp_a0;
    p[10] = temp_s2;
    D_800EB9B8->unk22 = yaw;
    return VS_SCRATCH_AT(void*, 0x350);
}

char* vs_battle_limbNames[] = { "", "#HEAD", "#R.ARM", "#L.ARM", "#LEGS", "#TAIL",
    "#BODY", "#CHEST", "#ABDOMEN", "#R.LEG", "#L.LEG", "#MOUTH", "#NECK", "#WINGS",
    "#R.ARM", "#L.ARM", "#TARGET", "#WEAPON", "#SHIELD", "#ACCESSORY" };

static int aoeCursorOffsets[] = { vs_getXY(4, -8), vs_getXY(4, 2), vs_getXY(-3, -4),
    vs_getXY(-4, -16), vs_getXY(-4, 4) };

static int aoeCursorSizes[] = { vs_uiWH(VS_UI_aoeCursorUpper),
    vs_uiWH(VS_UI_aoeCursorLower), vs_uiWH(VS_UI_aoeCenter),
    vs_uiWH(VS_UI_aoePlaneArrowUp), vs_uiWH(VS_UI_aoePlaneArrowDown) };

static int aoeCursorUvs[] = { vs_uiUV0Clut(VS_UI_aoeCursorUpper, 976, 223),
    vs_uiUV0Clut(VS_UI_aoeCursorLower, 976, 223), vs_uiUV0Clut(VS_UI_aoeCenter, 976, 223),
    vs_uiUV0Clut(VS_UI_aoePlaneArrowUp, 976, 223),
    vs_uiUV0Clut(VS_UI_aoePlaneArrowDown, 976, 223) };

static u_char aoeCursorAnimStep = 0;

void func_800C28AC(SVECTOR* position, int arg1)
{
    int xy;
    int i;
    u_long* prim;
    u_long* ot = vs_scratch.depthOt - 4;

    gte_ldv0(position);
    gte_rtps2();
    gte_stsxy(&xy);

    aoeCursorAnimStep = (aoeCursorAnimStep + 1) & 0xF;

    if (arg1 == 0) {
        prim = vs_scratch.nextPrim;
        prim[0] = vs_getTag(VS_POLY_FT4, *ot);
        prim[1] = vs_getRGB0(primPolyFT4, 0x80, 0x80, 0x80);
        prim[2] = xy + vs_getXY(-13, -9);
        prim[3] = vs_getUV0Clut(vs_uiUMirrorRight(VS_UI_aoeCursorUpper),
            vs_uiV(VS_UI_aoeCursorUpper), 976, 223);
        prim[4] = xy + vs_getXY(-3, -9);
        prim[5] = vs_getUV1Tpage(vs_uiUMirrorLeft(VS_UI_aoeCursorUpper),
            vs_uiV(VS_UI_aoeCursorUpper), 768, 0, clut4Bit, semiTransparencyHalf);
        prim[6] = xy + vs_getXY(-13, -2);
        prim[7] = vs_getUV(
            vs_uiUMirrorRight(VS_UI_aoeCursorUpper), vs_uiVBottom(VS_UI_aoeCursorUpper));
        prim[8] = xy + vs_getXY(-3, -2);
        prim[9] = vs_getUV(
            vs_uiUMirrorLeft(VS_UI_aoeCursorUpper), vs_uiVBottom(VS_UI_aoeCursorUpper));
        *ot = (u_long)prim;
        prim += 10;
        prim[0] = vs_getTag(VS_POLY_FT4, *ot);
        prim[1] = vs_getRGB0(primPolyFT4, 0x80, 0x80, 0x80);
        prim[2] = xy + vs_getXY(-13, 1);
        prim[3] = vs_getUV0Clut(vs_uiUMirrorRight(VS_UI_aoeCursorLower),
            vs_uiV(VS_UI_aoeCursorLower), 976, 223);
        prim[4] = xy + vs_getXY(-3, 1);
        prim[5] = vs_getUV1Tpage(vs_uiUMirrorLeft(VS_UI_aoeCursorLower),
            vs_uiV(VS_UI_aoeCursorLower), 768, 0, clut4Bit, semiTransparencyHalf);
        prim[6] = xy + vs_getXY(-13, 8);
        prim[7] = vs_getUV(
            vs_uiUMirrorRight(VS_UI_aoeCursorLower), vs_uiVBottom(VS_UI_aoeCursorLower));
        prim[8] = xy + vs_getXY(-3, 8);
        prim[9] = vs_getUV(
            vs_uiUMirrorLeft(VS_UI_aoeCursorLower), vs_uiVBottom(VS_UI_aoeCursorLower));
        *ot = (u_long)prim;
        prim += 10;
        vs_scratch.nextPrim = prim;
    }

    for (i = 0; i < 3; ++i) {
        int index = i + arg1 * 2;

        prim = vs_battle_setSpriteDefaultTexPage(
            index == 2 ? vs_battle_cursorBrightnessAnimation[aoeCursorAnimStep] : 0x80,
            xy + aoeCursorOffsets[index], aoeCursorSizes[index], ot);
        prim[4] = aoeCursorUvs[index];
    }
}

void func_800C2B0C(SVECTOR* position, u_int row)
{
    u_int width;
    u_int height;
    int column;

    if (row >= 9) {
        return;
    }
    memset(&D_800EB9B8->unk4AB8[row * 9], 0, 9);
    column = getCollisionMapDimensions(0);
    width = (column & 0xFFFF) >> 4;
    height = column >> 20;

    for (column = 0; column < 9; ++column) {
        int baseX = position->vx >> 7;
        int tileX = column - 4;
        int x = baseX + tileX;
        int baseZ = position->vz >> 7;
        int tileZ = row - 4;
        int z = baseZ + tileZ;
        int value = 0x10000;

        if ((x < width) & (z < height)) {
            MpdTile* room = getRoomTile(x, z, 0);

            if (room->unk0_6) {
                value = 0xF0800000;
                D_800EB9B8->unk4AB8[row * 9 + column] = 0;
            } else if (room->shape < tileShapeBlocked || (room->unk0_18 >> 1)) {
                int offset;
                int low;
                int high;
                int top;
                int dx;
                int dz;

                vs_mainMenu_getTileActorOffset(x, z, &offset);
                if (offset != 0) {
                    if (D_800F45E0[func_800A91DC(x, z, 0)]->unk16C.actorId < 2) {
                        value = 0;
                        offset += 0x20;
                    } else {
                        offset += 0x10;
                    }
                }
                x <<= 7;
                z <<= 7;
                low = 0x4000;
                high = -0x4000;
                top = -0x4000;
                for (dz = 0; dz < 0x80; dz += 0x20) {
                    for (dx = 0; dx < 0x80; dx += 0x20) {
                        int sample = func_8008DDA8(x + dx, z + dz);
                        int level = (sample << 17) >> 17;

                        level += offset;

                        if (level < low) {
                            low = level;
                        }
                        if (high < level) {
                            high = level;
                        }
                        level = (sample << 1) >> 17;
                        if (top < level) {
                            top = level;
                        }
                    }
                }
                if (value != 0) {
                    value = low == high;
                }
                if (room->shape - 1 < 4u) {
                    low = high;
                    D_800EB9B8->unk4AB8[row * 9 + column] = room->shape * 6;
                }
                value |= ((top + 0x30) << 17) | ((low & 0x7FFF) << 2);
            }
        }
        D_800EB9B8->unk4370[row * 9 + column] = value;
    }
}

#define EDGE_TILES(a, b) ((a) | ((b) << 8))

static u_short D_800EA6B0[180] = { EDGE_TILES(83, 0), EDGE_TILES(83, 1),
    EDGE_TILES(83, 2), EDGE_TILES(83, 3), EDGE_TILES(83, 4), EDGE_TILES(83, 5),
    EDGE_TILES(83, 6), EDGE_TILES(83, 7), EDGE_TILES(83, 8), EDGE_TILES(83, 0),
    EDGE_TILES(0, 1), EDGE_TILES(1, 2), EDGE_TILES(2, 3), EDGE_TILES(3, 4),
    EDGE_TILES(4, 5), EDGE_TILES(5, 6), EDGE_TILES(6, 7), EDGE_TILES(7, 8),
    EDGE_TILES(8, 83), EDGE_TILES(0, 9), EDGE_TILES(1, 10), EDGE_TILES(2, 11),
    EDGE_TILES(3, 12), EDGE_TILES(4, 13), EDGE_TILES(5, 14), EDGE_TILES(6, 15),
    EDGE_TILES(7, 16), EDGE_TILES(8, 17), EDGE_TILES(83, 9), EDGE_TILES(9, 10),
    EDGE_TILES(10, 11), EDGE_TILES(11, 12), EDGE_TILES(12, 13), EDGE_TILES(13, 14),
    EDGE_TILES(14, 15), EDGE_TILES(15, 16), EDGE_TILES(16, 17), EDGE_TILES(17, 83),
    EDGE_TILES(9, 18), EDGE_TILES(10, 19), EDGE_TILES(11, 20), EDGE_TILES(12, 21),
    EDGE_TILES(13, 22), EDGE_TILES(14, 23), EDGE_TILES(15, 24), EDGE_TILES(16, 25),
    EDGE_TILES(17, 26), EDGE_TILES(83, 18), EDGE_TILES(18, 19), EDGE_TILES(19, 20),
    EDGE_TILES(20, 21), EDGE_TILES(21, 22), EDGE_TILES(22, 23), EDGE_TILES(23, 24),
    EDGE_TILES(24, 25), EDGE_TILES(25, 26), EDGE_TILES(26, 83), EDGE_TILES(18, 27),
    EDGE_TILES(19, 28), EDGE_TILES(20, 29), EDGE_TILES(21, 30), EDGE_TILES(22, 31),
    EDGE_TILES(23, 32), EDGE_TILES(24, 33), EDGE_TILES(25, 34), EDGE_TILES(26, 35),
    EDGE_TILES(83, 27), EDGE_TILES(27, 28), EDGE_TILES(28, 29), EDGE_TILES(29, 30),
    EDGE_TILES(30, 31), EDGE_TILES(31, 32), EDGE_TILES(32, 33), EDGE_TILES(33, 34),
    EDGE_TILES(35, 36), EDGE_TILES(36, 83), EDGE_TILES(27, 36), EDGE_TILES(28, 37),
    EDGE_TILES(29, 38), EDGE_TILES(30, 39), EDGE_TILES(31, 40), EDGE_TILES(32, 41),
    EDGE_TILES(33, 42), EDGE_TILES(34, 43), EDGE_TILES(35, 44), EDGE_TILES(83, 36),
    EDGE_TILES(36, 37), EDGE_TILES(37, 38), EDGE_TILES(38, 39), EDGE_TILES(39, 40),
    EDGE_TILES(40, 41), EDGE_TILES(41, 42), EDGE_TILES(42, 43), EDGE_TILES(43, 44),
    EDGE_TILES(44, 83), EDGE_TILES(36, 45), EDGE_TILES(37, 46), EDGE_TILES(38, 47),
    EDGE_TILES(39, 48), EDGE_TILES(40, 49), EDGE_TILES(41, 50), EDGE_TILES(42, 51),
    EDGE_TILES(43, 52), EDGE_TILES(44, 53), EDGE_TILES(83, 45), EDGE_TILES(45, 46),
    EDGE_TILES(46, 47), EDGE_TILES(47, 48), EDGE_TILES(48, 49), EDGE_TILES(49, 50),
    EDGE_TILES(50, 51), EDGE_TILES(51, 52), EDGE_TILES(52, 53), EDGE_TILES(53, 83),
    EDGE_TILES(45, 54), EDGE_TILES(46, 55), EDGE_TILES(47, 56), EDGE_TILES(48, 57),
    EDGE_TILES(49, 58), EDGE_TILES(50, 59), EDGE_TILES(51, 60), EDGE_TILES(52, 61),
    EDGE_TILES(53, 62), EDGE_TILES(83, 54), EDGE_TILES(54, 55), EDGE_TILES(55, 56),
    EDGE_TILES(56, 57), EDGE_TILES(57, 58), EDGE_TILES(58, 59), EDGE_TILES(59, 60),
    EDGE_TILES(60, 61), EDGE_TILES(61, 62), EDGE_TILES(62, 83), EDGE_TILES(54, 63),
    EDGE_TILES(55, 64), EDGE_TILES(56, 65), EDGE_TILES(57, 66), EDGE_TILES(58, 67),
    EDGE_TILES(59, 68), EDGE_TILES(60, 69), EDGE_TILES(61, 70), EDGE_TILES(62, 71),
    EDGE_TILES(83, 63), EDGE_TILES(63, 64), EDGE_TILES(64, 65), EDGE_TILES(65, 66),
    EDGE_TILES(66, 67), EDGE_TILES(67, 68), EDGE_TILES(68, 69), EDGE_TILES(69, 70),
    EDGE_TILES(70, 71), EDGE_TILES(71, 83), EDGE_TILES(63, 72), EDGE_TILES(64, 73),
    EDGE_TILES(65, 74), EDGE_TILES(66, 75), EDGE_TILES(67, 76), EDGE_TILES(68, 77),
    EDGE_TILES(69, 78), EDGE_TILES(70, 79), EDGE_TILES(71, 80), EDGE_TILES(83, 72),
    EDGE_TILES(72, 73), EDGE_TILES(73, 74), EDGE_TILES(74, 75), EDGE_TILES(75, 76),
    EDGE_TILES(76, 77), EDGE_TILES(77, 78), EDGE_TILES(78, 79), EDGE_TILES(79, 80),
    EDGE_TILES(80, 83) };

#undef EDGE_TILES

static short D_800EA818[] = { 0, 799, 1567, 2279, 2896, 3406, 3784, 4017, ONE, 4017, 3784,
    3406, 2896, 2279, 1567, 799, 0, -799, -1567, -2279, -2896, -3406, -3784, -4017, -ONE,
    -4017, -3784, -3406, -2896, -2279, -1567, -799, 0, 799, 1567, 2279, 2896, 3406, 3784,
    4017 };

void func_800C2E24(SVECTOR* position, MATRIX* m, int scale)
{
    u_char* tileFlags = VS_SCRATCH_AT(u_char*, 0x88);
    int* grid = D_800EB9B8->unk4370;
    u_char* edgeFlags;
    u_char* spanCounts;
    short* spans;
    u_short* edges;
    int posY;
    int i;
    int x;
    int z;
    int k;
    int j;
    int y0;
    int y1;
    int fx0;
    int fx1;
    int startX;
    TargetLinePrim* prim;
    int fill = 0x01010101;

    for (i = 20; i >= 0; --i) {
        ((int*)tileFlags)[i] = fill;
    }

    tileFlags[83] = 0;

    for (i = 21; i < 122; ++i) {
        ((int*)tileFlags)[i] = 0;
    }

    posY = position->vy;
    i = 0;

#define SAMPLE_TILE(cellIndex, outIndex)                                                 \
    k = grid[cellIndex];                                                                 \
    fx0 = (k << 15) >> 17;                                                               \
    fx1 = k >> 17;                                                                       \
                                                                                         \
    if (posY >= fx0) {                                                                   \
        if (k & 1) {                                                                     \
            int diff = posY - fx0;                                                       \
                                                                                         \
            if (diff > 48) {                                                             \
                diff = 48;                                                               \
            }                                                                            \
                                                                                         \
            tileFlags[outIndex] = diff;                                                  \
        }                                                                                \
    } else if ((fx1 == 0) || (fx1 < posY)) {                                             \
        tileFlags[outIndex] = 0;                                                         \
    }

    switch (((D_800EB9B8->unk22 - ONE / 8) >> 10) & 3) {
    case 0:
        for (z = 0; z <= 72; z += 9) {
            for (x = 0; x < 9; ++i, ++x) {
                SAMPLE_TILE(x + z, i)
            }
        }
        break;

    case 1:
        for (x = 0; x < 9; ++x) {
            for (z = 72; z >= 0; ++i, z -= 9) {
                SAMPLE_TILE(x + z, i)
            }
        }
        break;

    case 2:
        for (z = 72; z >= 0; z -= 9) {
            for (x = 8; x >= 0; ++i, --x) {
                SAMPLE_TILE(x + z, i)
            }
        }
        break;

    case 3:
        for (x = 8; x >= 0; --x) {
            for (z = 0; z <= 72; ++i, z += 9) {
                SAMPLE_TILE(x + z, i)
            }
        }
        break;
    }

#undef SAMPLE_TILE

    edgeFlags = tileFlags + 308;
    i = 0;

    for (z = 0; z <= 152; z += 19) {
        for (x = 0; x < 9; ++x) {
            if (tileFlags[i++] == 0) {
                u_char* edge = &edgeFlags[x + z];

                edge[0] = 1 - edge[0];
                edge[9] = 1 - edge[9];
                edge[10] = 1 - edge[10];
                edge[19] = 1 - edge[19];
            }
        }
    }

    spanCounts = edgeFlags - 224;
    spans = D_800EB9B8->unkB70;
    x = ((position->vx >> 7) - 4) << 7;
    z = ((position->vz >> 7) - 4) << 7;
    edges = &D_800EB9B8->unk44B4[(((D_800EB9B8->unk22 - ONE / 8) >> 10) & 3) * 180];

// Projects both ends of the tile edge packed in key (start x/z in bits 0-3/4-7, end x/z
// in bits 8-11/12-15) at height vy. BEGIN leaves the start in fx0 (x << 16) and y0 and
// the end's rtps in flight.
#define PROJECT_EDGE_BEGIN(key, vy)                                                      \
    fx0 = vs_getXY_2(x + (((key) & 0xF) << 7), vy);                                      \
    __asm__ volatile("sll   $2, %2, 3;"                                                  \
                     "andi  $2, $2, 0x780;"                                              \
                     "addu  %1, %3, $2;"                                                 \
                     "mtc2  %4, $0;"                                                     \
                     "mtc2  %1, $1;"                                                     \
                     "srl   %0, %2, 5;"                                                  \
                     "andi  %0, %0, 0x780;"                                              \
                     "rtps;"                                                             \
                     "addu  %0, %0, %3"                                                  \
        : "=&r"(y1), "=&r"(y0)                                                           \
        : "r"(key), "r"(z), "r"(fx0)                                                     \
        : "$2");                                                                         \
    fx1 = vs_getXY_2(x + (((key) >> 1) & 0x780), vy);                                    \
    __asm__ volatile("mfc2  %0, $14;"                                                    \
                     "mtc2  %2, $0;"                                                     \
                     "mtc2  %3, $1;"                                                     \
                     "sra   %1, %0, 16;"                                                 \
                     "sll   %0, %0, 16;"                                                 \
                     "rtps"                                                              \
        : "=&r"(fx0), "=&r"(y0)                                                          \
        : "r"(fx1), "r"(y1))

// Reads the end into fx1/y1 and rounds both x values to 16.16 + 0.5.
#define PROJECT_EDGE_END()                                                               \
    __asm__ volatile("mfc2  %0, $14;"                                                    \
                     "addu  %1, %1, 0x8000;"                                             \
                     "sra   %2, %0, 16"                                                  \
        : "=&r"(fx1), "+r"(fx0), "=r"(y1));                                              \
    fx1 = (fx1 << 16) + 32768

    for (i = 0; i < 180; ++i) {
        if (edgeFlags[i] == 0) {
            continue;
        }

        k = edges[i];
        PROJECT_EDGE_BEGIN((u_int)k, posY);
        edgeFlags[i] = 0;
        PROJECT_EDGE_END();

        if ((y0 - y1 >= -2) && (y0 - y1 <= 2)) {
            edgeFlags[i] = (fx1 < fx0) ? 0xFF : 0x7F;
            edgeFlags[i + 180] = y0;
        }

        if (y0 < y1) {
            if ((y1 <= 0) || (y0 >= 224)) {
                continue;
            }

            k = (y0 >= 0) ? y0 : 0;

            if (edgeFlags[i] == 0) {
                int count = spanCounts[k];

                if (((fx1 - fx0) >= 0) ? ((count + 1) & 1) : (count & 1)) {
                    edgeFlags[i] = spanCounts[k] + 1;
                }
            }

            fx1 = ((fx1 - fx0) >> 15) * D_800EA130[y1 - y0];

            if (y1 > 224) {
                y1 = 224;
            }

            edgeFlags[i + 180] = y1;

            while (y0 < 0) {
                ++y0;
                fx0 += fx1;
            }

            do {
                spans[y0 * 32 + spanCounts[y0]++] = fx0 >> 16;
                ++y0;
                fx0 += fx1;
            } while (y0 < y1);
        }

        if (y1 >= y0) {
            continue;
        }

        if ((y0 <= 0) || (y1 >= 224)) {
            continue;
        }

        k = (y1 >= 0) ? y1 : 0;

        if (edgeFlags[i] == 0) {
            int count = spanCounts[k];

            if (((fx0 - fx1) >= 0) ? ((count + 1) & 1) : (count & 1)) {
                edgeFlags[i] = spanCounts[k] + 129;
            }
        }

        fx0 = ((fx0 - fx1) >> 15) * D_800EA130[y0 - y1];

        if (y0 > 224) {
            y0 = 224;
        }

        edgeFlags[i + 180] = y0;

        while (y1 < 0) {
            ++y1;
            fx1 += fx0;
        }

        do {
            spans[y1 * 32 + spanCounts[y1]++] = fx1 >> 16;
            ++y1;
            fx1 += fx0;
        } while (y1 < y0);
    }

    for (i = 10; i < 170; ++i) {
        j = edgeFlags[i];

        if (j == 0) {
            continue;
        }

        k = D_800EA6B0[i];
        startX = tileFlags[k & 0xFF] + tileFlags[k >> 8];

        if (startX < 2) {
            continue;
        }

        k = edges[i];

        if (j & 0x80) {
            k = ((k >> 8) | (k << 8)) & 0xFFFF;
        }

        PROJECT_EDGE_BEGIN(k, posY - startX);
        startX = fx0 >> 16;
        PROJECT_EDGE_END();

        if (y1 <= 0) {
            continue;
        }

        if ((j & 0x7F) == 0x7F) {
            fx0 = startX;
            y1 = edgeFlags[i + 180];
            fx1 >>= 16;

            if (y1 >= 224) {
                y1 = 224;
            }

            if (y0 < 0) {
                y0 = 0;
            }

            for (; y0 < y1; ++y0) {
                for (k = 0; k < spanCounts[y0]; k += 2) {
                    int spanRight = spans[y0 * 32 + k + 1];
                    int spanLeft;
                    int mode;

                    if (fx0 >= spanRight) {
                        continue;
                    }

                    spanLeft = spans[y0 * 32 + k];

                    if (spanLeft >= fx1) {
                        break;
                    }

                    mode = spanLeft < fx0;

                    if (fx1 < spanRight) {
                        mode += 2;
                    }

                    switch (mode) {
                    case 0:
                        spanCounts[y0] -= 2;

                        for (j = k; j < spanCounts[y0]; ++j) {
                            spans[y0 * 32 + j] = spans[y0 * 32 + j + 2];
                        }

                        break;

                    case 1:
                        spans[y0 * 32 + k + 1] = fx0;
                        break;

                    case 2:
                        spans[y0 * 32 + k] = fx1;
                        break;

                    case 3:
                        for (j = spanCounts[y0] - 1; j > k; --j) {
                            spans[y0 * 32 + j + 2] = spans[y0 * 32 + j];
                        }

                        spanCounts[y0] += 2;
                        spans[y0 * 32 + j + 1] = fx0;
                        spans[y0 * 32 + j + 2] = fx1;
                        break;
                    }

                    break;
                }
            }
        } else {
            fx1 = ((fx1 - fx0) >> 15) * D_800EA130[y1 - y0];

            if (y1 > 224) {
                y1 = 224;
            }

            while (y0 < 0) {
                ++y0;
                fx0 += fx1;
            }

            if (j & 1) {
                for (; y0 < y1; ++y0, fx0 += fx1) {
                    for (k = 0; k < spanCounts[y0]; k += 2) {
                        if (spans[y0 * 32 + k + 1] <= (fx0 >> 16)) {
                            continue;
                        }

                        if (spans[y0 * 32 + k] < (fx0 >> 16)) {
                            if (spans[y0 * 32 + k] < startX) {
                                for (j = spanCounts[y0] - 1; j > k; --j) {
                                    spans[y0 * 32 + j + 2] = spans[y0 * 32 + j];
                                }

                                spanCounts[y0] += 2;
                                spans[y0 * 32 + j + 1] = startX;
                                k += 2;
                            }

                            spans[y0 * 32 + k] = fx0 >> 16;
                        }

                        break;
                    }
                }

                y0 = edgeFlags[i + 180];
                fx0 >>= 16;

                for (; y1 < y0; ++y1) {
                    for (k = 0; k < spanCounts[y1]; k += 2) {
                        if (fx0 >= spans[y1 * 32 + k + 1]) {
                            continue;
                        }

                        if (spans[y1 * 32 + k] < fx0) {
                            if (spans[y1 * 32 + k] < startX) {
                                for (j = spanCounts[y1] - 1; j > k; --j) {
                                    spans[y1 * 32 + j + 2] = spans[y1 * 32 + j];
                                }

                                spanCounts[y1] += 2;
                                spans[y1 * 32 + j + 1] = startX;
                                k += 2;
                            }

                            spans[y1 * 32 + k] = fx0;
                        }

                        break;
                    }
                }
            } else {
                for (; y0 < y1; ++y0, fx0 += fx1) {
                    for (k = 0; k < spanCounts[y0]; k += 2) {
                        int spanRight = spans[y0 * 32 + k + 1];

                        if ((fx0 >> 16) >= spanRight) {
                            continue;
                        }

                        if (spans[y0 * 32 + k] < (fx0 >> 16)) {
                            if (startX < spanRight) {
                                for (j = spanCounts[y0] - 1; j > k; --j) {
                                    spans[y0 * 32 + j + 2] = spans[y0 * 32 + j];
                                }

                                spanCounts[y0] += 2;
                                spans[y0 * 32 + j + 2] = startX;
                            }

                            spans[y0 * 32 + k + 1] = fx0 >> 16;
                        }

                        break;
                    }
                }

                y0 = edgeFlags[i + 180];
                fx0 >>= 16;

                for (; y1 < y0; ++y1) {
                    for (k = 0; k < spanCounts[y1]; k += 2) {
                        int spanRight = spans[y1 * 32 + k + 1];

                        if (fx0 >= spanRight) {
                            continue;
                        }

                        if (fx0 >= spans[y1 * 32 + k]) {
                            if (startX < spanRight) {
                                for (j = spanCounts[y1] - 1; j > k; --j) {
                                    spans[y1 * 32 + j + 2] = spans[y1 * 32 + j];
                                }

                                spanCounts[y1] += 2;
                                spans[y1 * 32 + j + 2] = startX;
                            }

                            spans[y1 * 32 + k + 1] = fx0;
                        }

                        break;
                    }
                }
            }
        }
    }

#undef PROJECT_EDGE_BEGIN
#undef PROJECT_EDGE_END

    for (i = 0; i < 9; ++i) {
        for (k = 0; k < 9; ++k) {
            int vy;
            int baseX;
            int tileX;
            int baseZ;
            int tileZ;
            TargetScreenXY* vert;

            j = D_800EB9B8->unk4AB8[k + i * 9];

            if (j == 0) {
                continue;
            }

            startX = 0x38847780 >> j;
            baseX = position->vx >> 7;
            tileX = k - 4;
            x = baseX + tileX;
            baseZ = position->vz >> 7;
            tileZ = i - 4;
            z = baseZ + tileZ;

            fx0 = vs_getXY_2((x + (startX & 1)) << 7, posY);
            y0 = (z + ((startX >> 1) & 1)) << 7;
            gte_ldv0reg_ro(fx0, y0);
            fx0 = vs_getXY_2((x + ((startX >> 2) & 1)) << 7, posY);
            y0 = (z + ((startX >> 3) & 1)) << 7;
            gte_ldv1reg_ro(fx0, y0);
            fx0 = vs_getXY_2((x + ((startX >> 4) & 1)) << 7, posY);
            y0 = (z + ((startX >> 5) & 1)) << 7;
            gte_ldv2reg_ro(fx0, y0);
            gte_rtpt2();
            gte_stsxy0(&((TargetTriWork*)edgeFlags)->verts[0].raw);
            gte_stsxy1(&((TargetTriWork*)edgeFlags)->verts[1].raw);
            gte_stsxy2(&((TargetTriWork*)edgeFlags)->verts[2].raw);

            j = ((TargetTriWork*)edgeFlags)->verts[0].vec.vy;
            startX = j;
            ((TargetTriWork*)edgeFlags)->verts[3].raw =
                ((TargetTriWork*)edgeFlags)->verts[0].raw;
            vy = ((TargetTriWork*)edgeFlags)->verts[1].vec.vy;

            if (vy < j) {
                j = vy;
            }

            if (startX < vy) {
                startX = vy;
            }

            vy = ((TargetTriWork*)edgeFlags)->verts[2].vec.vy;

            if (vy < j) {
                j = vy;
            }

            if (startX < vy) {
                startX = vy;
            }

            if (j < 0) {
                j = 0;
            }

            if (startX > 224) {
                startX = 224;
            }

            for (z = 0, vert = ((TargetTriWork*)edgeFlags)->verts; z < 3; ++vert, ++z) {
                x = vert[0].raw;
                y0 = x >> 16;
                fx0 = (x << 16) + 32768;
                x = vert[1].raw;
                fx1 = (x << 16) + 32768;
                y1 = x >> 16;

                if (y0 < y1) {
                    fx1 = ((fx1 - fx0) >> 15) * D_800EA130[y1 - y0];

                    if (y1 > 224) {
                        y1 = 224;
                    }

                    while (y0 < 0) {
                        ++y0;
                        fx0 += fx1;
                    }

                    for (; y0 < y1; ++y0, fx0 += fx1) {
                        ((TargetTriWork*)((y0 - j) * 4 + edgeFlags))->spans[0].right =
                            fx0 >> 16;
                    }
                } else {
                    fx0 = ((fx0 - fx1) >> 15) * D_800EA130[y0 - y1];

                    if (y0 > 224) {
                        y0 = 224;
                    }

                    while (y1 < 0) {
                        ++y1;
                        fx1 += fx0;
                    }

                    for (; y1 < y0; ++y1, fx1 += fx0) {
                        ((TargetTriWork*)((y1 - j) * 4 + edgeFlags))->spans[0].left =
                            fx1 >> 16;
                    }
                }
            }

            for (z = j; z < startX; ++z) {
                fx0 = ((TargetTriWork*)((z - j) * 4 + edgeFlags))->spans[0].left;
                fx1 = ((TargetTriWork*)((z - j) * 4 + edgeFlags))->spans[0].right;

                for (x = 0; x < spanCounts[z]; x += 2) {
                    int spanRight = spans[z * 32 + x + 1];
                    int spanLeft;
                    int mode;

                    if (fx0 >= spanRight) {
                        continue;
                    }

                    spanLeft = spans[z * 32 + x];

                    if (spanLeft >= fx1) {
                        break;
                    }

                    mode = spanLeft < fx0;

                    if (fx1 < spanRight) {
                        mode += 2;
                    }

                    switch (mode) {
                    case 0:
                        spanCounts[z] -= 2;

                        for (y0 = x; y0 < spanCounts[z]; ++y0) {
                            spans[z * 32 + y0] = spans[z * 32 + y0 + 2];
                        }

                        break;

                    case 1:
                        spans[z * 32 + x + 1] = fx0;
                        break;

                    case 2:
                        spans[z * 32 + x] = fx1;
                        break;

                    case 3:
                        for (y0 = spanCounts[z] - 1; y0 > x; --y0) {
                            spans[z * 32 + y0 + 2] = spans[z * 32 + y0];
                        }

                        spanCounts[z] += 2;
                        spans[z * 32 + y0 + 1] = fx0;
                        spans[z * 32 + y0 + 2] = fx1;
                        break;
                    }

                    break;
                }
            }
        }
    }

    fx0 = (m->m[0][0] * scale + ONE / 2) >> 12;
    y0 = (m->m[2][0] * scale + ONE / 2) >> 12;
    fx1 = (m->m[0][2] * scale + ONE / 2) >> 12;
    y1 = (m->m[2][2] * scale + ONE / 2) >> 12;
    k = 224;
    posY <<= 16;

    for (scale = 0; scale < 32; ++scale) {
        j = D_800EA818[scale + 8];
        startX = D_800EA818[scale];
        x = ((position->vx + ((fx0 * j + y0 * startX + ONE / 2) >> 12)) & 0xFFFF) | posY;
        z = position->vz + ((fx1 * j + y1 * startX + ONE / 2) >> 12);

        gte_ldv0reg_ro(x, z);
        gte_rtps2();
        gte_stsxy(&((TargetRingVertex*)edgeFlags)[scale].sxy.raw);
        gte_stszotz(&((TargetRingVertex*)edgeFlags)[scale].otz.raw);

        if (((TargetRingVertex*)edgeFlags)[scale].sxy.vec.vy < k) {
            k = ((TargetRingVertex*)edgeFlags)[scale].sxy.vec.vy;
            i = scale;
        }
    }

    scale = i;

    while (1) {
        i = (i - 1) & 0x1F;
        fx0 = ((TargetRingVertex*)edgeFlags)[(i + 1) & 0x1F].sxy.raw;
        fx1 = ((TargetRingVertex*)edgeFlags)[i].sxy.raw;
        y0 = fx0 >> 16;
        y1 = fx1 >> 16;

        if ((y0 == y1) || (y1 < 0)) {
            if (i == scale) {
                break;
            }

            continue;
        }

        if ((y1 < y0) || (y0 >= 224)) {
            break;
        }

        fx0 = (fx0 << 16) + 32768;
        fx1 = (fx1 << 16) + 32768;
        fx1 = ((fx1 - fx0) >> 15) * D_800EA130[y1 - y0];

        if (y1 > 224) {
            y1 = 224;
        }

        // BUG: Advances only one row, so the span index can remain negative.
        if (y0 < 0) {
            ++y0;
            fx0 += fx1;
        }

        do {
            z = fx0 >> 16;
            x = spanCounts[y0];

            for (; x > 0; x -= 2) {
                if (spans[y0 * 32 + x - 2] < z) {
                    if (z < spans[y0 * 32 + x - 1]) {
                        spans[y0 * 32 + x - 1] = z;
                    }

                    break;
                }
            }

            spanCounts[y0] = x;
            ++y0;
            fx0 += fx1;
        } while (y0 < y1);
    }

    i = scale;
    prim = vs_scratch.nextPrim;

    while (1) {
        i = (i + 1) & 0x1F;
        fx0 = ((TargetRingVertex*)edgeFlags)[(i - 1) & 0x1F].sxy.raw;
        fx1 = ((TargetRingVertex*)edgeFlags)[i].sxy.raw;
        y0 = fx0 >> 16;
        y1 = fx1 >> 16;

        if ((y0 == y1) || (y1 < 0)) {
            if (i == scale) {
                break;
            }

            continue;
        }

        if ((y1 < y0) || (y0 >= 224)) {
            break;
        }

        j = (((TargetRingVertex*)edgeFlags)[(i - 1) & 0x1F].otz.value << 16) + 32768;
        startX = (((TargetRingVertex*)edgeFlags)[i].otz.value << 16) + 32768;
        startX = ((startX - j) >> 15) * D_800EA130[y1 - y0];
        fx0 = (fx0 << 16) + 32768;
        fx1 = (fx1 << 16) + 32768;
        fx1 = ((fx1 - fx0) >> 15) * D_800EA130[y1 - y0];

        if (y1 > 224) {
            y1 = 224;
        }

        while (y0 < 0) {
            ++y0;
            fx0 += fx1;
            j += startX;
        }

        do {
            z = j >> 16;

            if ((u_int)z < 2048) {
                u_long* ot;

                posY = vs_getRGB0Raw(primLineF2SemiTrans, (y0 >> 1) << 8);
                ot = (u_long*)vs_scratch.depthOt + z;
                z = fx0 >> 16;
                x = spanCounts[y0];

                for (; x > 0; x -= 2) {
                    int left;
                    int right;

                    k = *(int*)&spans[y0 * 32 + x - 2];
                    left = spans[y0 * 32 + x - 2];
                    right = k >> 16;

                    if (left >= right) {
                        continue;
                    }

                    if (left < z) {
                        if (z >= right) {
                            break;
                        }

                        prim->tag = vs_getTag(prim->line, *ot);
                        prim->line.tpage = vs_getTpage(
                            0, 0, clut4Bit, semiTransparencyFull, ditheringOn);
                        prim->line.r0g0b0code = posY;
                        prim->line.x0y0 = vs_getXY_2(z, y0);
                        prim->line.x1y1 = ((u_int)k >> 16) | (y0 << 16);
                        *ot = ((u_long)prim << 8) >> 8;
                        ++prim;
                        break;
                    }

                    prim->tag = vs_getTag(prim->line, *ot);
                    prim->line.tpage =
                        vs_getTpage(0, 0, clut4Bit, semiTransparencyFull, ditheringOn);
                    prim->line.r0g0b0code = posY;
                    prim->line.x0y0 = vs_getXY_2(k, y0);
                    prim->line.x1y1 = ((u_int)k >> 16) | (y0 << 16);
                    *ot = ((u_long)prim << 8) >> 8;
                    ++prim;
                }
            }

            ++y0;
            fx0 += fx1;
            j += startX;
        } while (y0 < y1);
    }

    vs_scratch.nextPrim = prim;
}

void func_800C4650(D_800F19CC_t5* arg0, int arg1)
{
    int i;
    int type;

    for (i = 0; i < arg1; i++, arg0++) {
        type = arg0->unk9;
        if ((type >> 4) == 0) {
            if (func_800C1564(&D_800EB9B8->unk0[1], &arg0->unk0)) {
                func_8009FD5C(type, 0, arg0->unkA);
            } else {
                func_8009FE74(type, arg0->unkA);
            }
        }
    }
}

int vs_battle_mapStickDeadZone(int arg0)
{
    if (arg0 < 64) {
        return arg0 - 64;
    }
    if (arg0 >= 192) {
        return arg0 - 192;
    }
    return 0;
}

int func_800C4734(void)
{
    if ((D_800EB9B8 == NULL) || (D_800EB9B8->unk24.pad != 0)) {
        return 0;
    }
    if ((D_800EB9B8->unk38.pad == 0) || (vs_main_buttonsState & 0x80)) {
        return 1;
    }
    return 2;
}

// Unreferenced empty string that follows the pooled literals.
const char D_800698F4[] = "";

u_short vs_battle_statusStrings[] = {
#include "build/assets/BATTLE/BATTLE.PRG/statusStrings.vsString"
};

// The byte after the status strings, used as the state of func_800C58F8
u_char D_800EABAA = 0;
UNUSED u_char D_800EABAB = 0x80;
