#include "common.h"
#include "31724.h"
#include "32154.h"
#include "vs_inline_c.h"
#include <inline_c.h>
#include <libgpu.h>

#ifdef NON_MATCHING

u_short const D_80040C18[] = { 4096, 4127, 4159, 4190, 4222, 4252, 4283, 4314, 4344, 4374,
    4404, 4434, 4463, 4492, 4521, 4550, 4579, 4608, 4636, 4664, 4692, 4720, 4748, 4775,
    4802, 4830, 4857, 4884, 4910, 4937, 4964, 4990, 5016, 5042, 5068, 5094, 5120, 5145,
    5170, 5196, 5221, 5246, 5271, 5296, 5320, 5345, 5369, 5394, 5418, 5442, 5466, 5490,
    5514, 5538, 5561, 5585, 5608, 5632, 5655, 5678, 5701, 5724, 5747, 5769, 5792, 5815,
    5837, 5860, 5882, 5904, 5926, 5948, 5970, 5992, 6014, 6036, 6058, 6079, 6101, 6122,
    6144, 6165, 6186, 6207, 6228, 6249, 6270, 6291, 6312, 6333, 6353, 6374, 6394, 6415,
    6435, 6456, 6476, 6496, 6516, 6536, 6556, 6576, 6596, 6616, 6636, 6656, 6675, 6695,
    6714, 6734, 6753, 6773, 6792, 6811, 6830, 6850, 6869, 6888, 6907, 6926, 6945, 6963,
    6982, 7001, 7020, 7038, 7057, 7075, 7094, 7112, 7131, 7149, 7168, 7186, 7204, 7222,
    7240, 7258, 7276, 7294, 7312, 7330, 7348, 7366, 7384, 7401, 7419, 7437, 7454, 7472,
    7489, 7507, 7524, 7542, 7559, 7576, 7594, 7611, 7628, 7645, 7662, 7680, 7697, 7714,
    7731, 7747, 7764, 7781, 7798, 7815, 7832, 7848, 7865, 7882, 7898, 7915, 7931, 7948,
    7964, 7981, 7997, 8014, 8030, 8046, 8062, 8079, 8095, 8111, 8127, 8143, 8159, 8175 };

static u_short const D_80040D98[] = { 4096, 4064, 4033, 4003, 3973, 3944, 3916, 3888,
    3861, 3835, 3809, 3783, 3758, 3734, 3710, 3686, 3663, 3640, 3618, 3596, 3575, 3554,
    3533, 3513, 3493, 3473, 3454, 3435, 3416, 3397, 3379, 3361, 3344, 3327, 3310, 3293,
    3276, 3260, 3244, 3228, 3213, 3197, 3182, 3167, 3153, 3138, 3124, 3110, 3096, 3082,
    3069, 3055, 3042, 3029, 3016, 3003, 2991, 2978, 2966, 2954, 2942, 2930, 2919, 2907,
    2896, 2885, 2873, 2862, 2852, 2841, 2830, 2820, 2809, 2799, 2789, 2779, 2769, 2759,
    2749, 2740, 2730, 2721, 2711, 2702, 2693, 2684, 2675, 2666, 2657, 2649, 2640, 2631,
    2623, 2615, 2606, 2598, 2590, 2582, 2574, 2566, 2558, 2550, 2543, 2535, 2528, 2520,
    2513, 2505, 2498, 2491, 2484, 2477, 2469, 2462, 2456, 2449, 2442, 2435, 2428, 2422,
    2415, 2409, 2402, 2396, 2389, 2383, 2377, 2371, 2364, 2358, 2352, 2346, 2340, 2334,
    2328, 2322, 2317, 2311, 2305, 2299, 2294, 2288, 2283, 2277, 2272, 2266, 2261, 2255,
    2250, 2245, 2239, 2234, 2229, 2224, 2219, 2214, 2209, 2204, 2199, 2194, 2189, 2184,
    2179, 2174, 2170, 2165, 2160, 2155, 2151, 2146, 2142, 2137, 2133, 2128, 2124, 2119,
    2115, 2110, 2106, 2102, 2097, 2093, 2089, 2084, 2080, 2076, 2072, 2068, 2064, 2060,
    2056, 2052 };

static u_short sampleRootTable(u_short const* table, int value, int* leadingZeros)
{
    u_int bits = value;
    int count = 32;
    int lz;

    while (bits != 0) {
        --count;
        bits >>= 1;
    }

    lz = count & ~1;
    *leadingZeros = lz;
    return table[((lz < 24) ? (value >> (24 - lz)) : (value << (lz - 24))) - 64];
}

static int normalizeVector(short vx, short vy, short vz, int* outX, int* outY, int* outZ)
{
    u_int sqX = vx * vx;
    u_int sqY = vy * vy;
    u_int sqZ = vz * vz;
    u_int sumSq = sqX + sqY + sqZ;
    int lz;
    int scale;
    int shift;

    if ((sumSq == 0) || ((sumSq >> 31) != 0)) {
        *outX = 0;
        *outY = 0;
        *outZ = 0;
        return 0;
    }

    scale = sampleRootTable(D_80040D98, sumSq, &lz);
    shift = (31 - lz) >> 1;
    *outX = (scale * vx) >> shift;
    *outY = (scale * vy) >> shift;
    *outZ = (scale * vz) >> shift;
    return sumSq;
}

static short clampShort(int value)
{
    if (value < -32768) {
        return -32768;
    }

    if (value > 32767) {
        return 32767;
    }

    return value;
}

static MATRIX* multiplyMatrix3x3(MATRIX* m0, MATRIX* m1, MATRIX* out)
{
    short product[3][3];
    int i;
    int j;

    for (i = 0; i < 3; ++i) {
        for (j = 0; j < 3; ++j) {
            int p0 = m0->m[i][0] * m1->m[0][j];
            int p1 = m0->m[i][1] * m1->m[1][j];
            int p2 = m0->m[i][2] * m1->m[2][j];
            int sum = (p0 >> 12) + (p1 >> 12) + (p2 >> 12)
                    + (((p0 & 0xFFF) + (p1 & 0xFFF) + (p2 & 0xFFF)) >> 12);

            product[i][j] = clampShort(sum);
        }
    }

    for (i = 0; i < 3; ++i) {
        for (j = 0; j < 3; ++j) {
            out->m[i][j] = product[i][j];
        }
    }

    return out;
}

void SetFogNear(long a, long h)
{
    gte_ldcr(0x1400000, 28);
    gte_ldcr((-a * 320) / h, 27);
}

// Looks like this could be Square0
VECTOR* func_80041980(VECTOR* v0, VECTOR* v1)
{
    // The original uses the low 16 bits of v0.
    short vx = v0->vx;
    short vy = v0->vy;
    short vz = v0->vz;

    setVector(v1, vx * vx, vy * vy, vz * vz);
    return v1;
}

void OuterProduct0(VECTOR* v0, VECTOR* v1, VECTOR* v2)
{
    // The original shifts by 12 like OuterProduct12 despite the OuterProduct0 name,
    // and uses the low 16 bits of v0 and v1.
    short x0 = v0->vx;
    short y0 = v0->vy;
    short z0 = v0->vz;
    short x1 = v1->vx;
    short y1 = v1->vy;
    short z1 = v1->vz;

    setVector(v2, (y0 * z1 - z0 * y1) >> 12, (z0 * x1 - x0 * z1) >> 12,
        (x0 * y1 - y0 * x1) >> 12);
}

void DpqColor(CVECTOR* v0, long p, CVECTOR* v1)
{
    gte_ldrgb(v0);
    gte_lddp(p);
    gte_dpcs2();
    gte_strgb(v1);
}

// Looks like this could be InvSquareRoot
void func_80041A1C(int a, int* b, int* c)
{
    int lz;
    int tableValue;

    // The original skips only 0 and -1 (values below -1 read before D_80040D98);
    // negative inputs return early here.
    if (a <= 0) {
        return;
    }

    tableValue = sampleRootTable(D_80040D98, a, &lz);
    *c = (31 - lz) >> 1;
    *b = tableValue;
}

// Looks like this could be VectorNormalS
int func_80041A78(VECTOR* v0, SVECTOR* v1)
{
    int outX;
    int outY;
    int outZ;
    // The original uses the low 16 bits of v0.
    int sumSq = normalizeVector(v0->vx, v0->vy, v0->vz, &outX, &outY, &outZ);

    setVector(v1, outX, outY, outZ);
    return sumSq;
}

long VectorNormal(VECTOR* v0, VECTOR* v1)
{
    int outX;
    int outY;
    int outZ;
    // The original uses the low 16 bits of v0.
    int sumSq = normalizeVector(v0->vx, v0->vy, v0->vz, &outX, &outY, &outZ);

    setVector(v1, outX, outY, outZ);
    return sumSq;
}

long VectorNormalSS(SVECTOR* v0, SVECTOR* v1)
{
    int outX;
    int outY;
    int outZ;
    int sumSq = normalizeVector(v0->vx, v0->vy, v0->vz, &outX, &outY, &outZ);

    setVector(v1, outX, outY, outZ);
    return sumSq;
}

long SquareRoot0(long a)
{
    int lz;
    u_short root;

    // The original skips only 0 and -1 (values below -1 read before D_80040C18);
    // negative inputs return 0 here.
    if (a <= 0) {
        return 0;
    }

    root = sampleRootTable(D_80040C18, a, &lz);
    return (root << ((31 - lz) >> 1)) >> 12;
}

long SquareRoot12(long a)
{
    int lz;
    u_int root;
    int shift;

    // The original skips only 0 and -1 (values below -1 read before D_80040C18);
    // negative inputs return 0 here.
    if (a <= 0) {
        return 0;
    }

    root = sampleRootTable(D_80040C18, a, &lz);
    shift = (19 - lz) >> 1;

    if (shift > 0) {
        return root << shift;
    }

    return root >> -shift;
}

MATRIX* MulMatrix(MATRIX* m0, MATRIX* m1) { return multiplyMatrix3x3(m0, m1, m0); }

// Looks like this could be MulMatrix2
MATRIX* func_80041C68(MATRIX* m0, MATRIX* m1) { return multiplyMatrix3x3(m0, m1, m1); }

#endif
