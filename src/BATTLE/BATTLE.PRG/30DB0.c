#include "common.h"
#define VS_30DB0_INCLUDE
#include "30DB0Private.h"
#include "146CPrivate.h"
#include "2842C.h"
#include "38C1CPrivate.h"
#include "40564Private.h"
#include "44F14Private.h"
#include "4DEA8Private.h"
#include "6E4CCPrivate.h"
#include "7DDDCPrivate.h"
#include "battleUnk.h"
#include "entity.h"
#include "src/SLUS_010.40/31724.h"
#include "src/SLUS_010.40/32154.h"
#include "src/SLUS_010.40/cd.h"
#include "src/SLUS_010.40/clut.h"
#include "src/SLUS_010.40/gameState.h"
#include "src/SLUS_010.40/memory.h"
#include "src/SLUS_010.40/sound.h"
#include "build/src/include/lbas.h"
#include "gpu.h"
#include "scratch.h"
#include "tilePosition.h"
#undef VS_30DB0_INCLUDE
#include <libgte.h>
#include <libetc.h>
#include <libds.h>
#include <memory.h>

typedef struct {
    u_char unk0[0x30];
    int* unk30;
} func_8004644C_t;

int func_8009998C(vs_ObjectData*);
void func_80099E7C(void*, int, int, int, int);
void* func_8009A028(int* arg0, void* arg1, int arg2);
int loadWep(vs_ObjectData*);
int parseWep(vs_ObjectData*);
int loadShp(vs_ObjectData*);
int parseShp(vs_ObjectData*);
int func_8009BE5C(vs_ObjectData*);
int loadSeq(vs_ObjectData*);
int loadEtm(vs_ObjectData*);
void loadMaterialPalette(int index, int material);
void func_8009CAEC(vs_ShpModel* arg0, int arg1);
static int getPitchToTarget(vs_ShpModel*, SVECTOR*);
void func_8009E700(int, int);
int func_8009F794(Cube* arg0);
void setActorSfxOverride(int, SfxOverride*);
void func_8009FD38(vs_ShpModel* arg0);
void func_800A06B8(vs_ShpModel*, int);
void getBoneMatrix(int actorSlot, int bone, MATRIX* matrix, u_long* length);

#define SHP(x) (VS_##x##_SHP_LBA - VS_00_SHP_LBA)
#define SHP_SZ(x) (VS_##x##_SHP_SIZE / (SECTOR_SIZE * 4))
#define NONE 0x0000
#define ESQ(x) (VS_E##x##_ESQ_LBA - VS_E001_ESQ_LBA)
#define ESQ_SZ(x) (VS_E##x##_ESQ_SIZE / (SECTOR_SIZE * 4))
#define ETM(x) (VS_E##x##_ETM_LBA - VS_E001_ETM_LBA)
#define ETM_SZ(x) (VS_E##x##_ETM_SIZE / (SECTOR_SIZE * 4))
#define WEP(x) (VS_##x##_WEP_LBA - VS_01_WEP_LBA)
#define WEP_SZ(x) (VS_##x##_WEP_SIZE / (SECTOR_SIZE * 4))
#define CCBT(x) (VS_00CCBT##x##_SEQ_LBA - VS_00CCBT1_SEQ_LBA)
#define CCBT_SZ(x) (VS_00CCBT##x##_SEQ_SIZE / (SECTOR_SIZE * 4))
#define BTB_LBA_OFFSET(x, y) (VS_00BT##x##B##y##_SEQ_LBA - VS_00BT1B00_SEQ_LBA)
#define BTB_SECTOR_SIZE(x, y) (VS_00BT##x##B##y##_SEQ_SIZE / (SECTOR_SIZE * 4))
#define BTB(x) { BTB_LBA_OFFSET(x, 00), BTB_LBA_OFFSET(x, 01), BTB_LBA_OFFSET(x, 02), BTB_LBA_OFFSET(x, 03) }
#define BTB_SZ(x) { BTB_SECTOR_SIZE(x, 00), BTB_SECTOR_SIZE(x, 01), BTB_SECTOR_SIZE(x, 02), BTB_SECTOR_SIZE(x, 03) }

static u_short shpLbaOffsets[] = { SHP(00), SHP(01), SHP(02), SHP(03), SHP(04), SHP(05),
    SHP(06), SHP(07), SHP(08), SHP(09), SHP(0A), SHP(0B), SHP(0C), SHP(0D), SHP(0E),
    SHP(0F), SHP(10), SHP(11), SHP(12), SHP(13), SHP(14), SHP(15), SHP(16), SHP(17),
    SHP(18), SHP(19), SHP(1A), SHP(1B), SHP(1C), SHP(1D), SHP(1E), SHP(1F), SHP(20),
    SHP(21), SHP(22), SHP(23), SHP(24), SHP(25), SHP(26), SHP(27), SHP(28), SHP(29),
    SHP(2A), SHP(2B), SHP(2C), SHP(2D), SHP(2E), SHP(2F), SHP(30), SHP(31), SHP(32),
    SHP(33), SHP(34), SHP(35), SHP(36), SHP(37), SHP(38), SHP(39), SHP(3A), SHP(3B),
    SHP(3C), SHP(3D), SHP(3E), SHP(3F), SHP(40), SHP(41), SHP(42), SHP(43), SHP(44),
    SHP(45), NONE, SHP(47), SHP(48), SHP(49), SHP(4A), SHP(4B), SHP(4C), NONE, SHP(4E),
    SHP(4F), SHP(50), SHP(51), SHP(52), NONE, SHP(54), NONE, NONE, NONE, SHP(58), SHP(59),
    SHP(5A), SHP(5B), SHP(5C), SHP(5D), SHP(5E), SHP(5F), SHP(60), SHP(61), SHP(62),
    SHP(63), SHP(64), SHP(65), SHP(66), SHP(67), SHP(68), SHP(69), SHP(6A), SHP(6B),
    SHP(6C), SHP(6D), SHP(6E), SHP(6F), SHP(70), SHP(71), SHP(72), SHP(73), SHP(74),
    SHP(75), SHP(76), SHP(77), SHP(78), SHP(79), SHP(7A), SHP(7B), SHP(7C), SHP(7D),
    SHP(7E), NONE, SHP(80), SHP(81), SHP(82), SHP(83), SHP(84), SHP(85), SHP(86), SHP(87),
    SHP(88), SHP(89), SHP(8A), SHP(8B), SHP(8C), SHP(8D), SHP(8E), SHP(8F), SHP(90),
    SHP(91), SHP(92), SHP(93), SHP(94), SHP(95), SHP(96), SHP(97), SHP(98), SHP(99),
    SHP(9A), SHP(9B), SHP(9C), SHP(9D), SHP(9E), SHP(9F), SHP(A0), SHP(A1), SHP(A2),
    SHP(A3), SHP(A4), SHP(A5), SHP(A6), SHP(A7), SHP(A8), SHP(A9), SHP(AA), SHP(AB),
    SHP(AC), SHP(AD), SHP(AE), SHP(AF), SHP(B0), SHP(B1), SHP(B2), SHP(B3), SHP(B4),
    SHP(B5), SHP(B6), SHP(B7), SHP(B8), SHP(B9), SHP(BA), SHP(BB), SHP(BC), SHP(BD),
    SHP(BE), SHP(BF), SHP(C0), SHP(C1), SHP(C2), SHP(C3), SHP(C4), SHP(C5), SHP(C6),
    SHP(C7), SHP(C8), SHP(C9), SHP(CA), SHP(CB), SHP(CC), SHP(CD), SHP(CE), SHP(CF),
    SHP(D0), NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE };

static u_char shpSectorSizes[] = { SHP_SZ(00), SHP_SZ(01), SHP_SZ(02), SHP_SZ(03),
    SHP_SZ(04), SHP_SZ(05), SHP_SZ(06), SHP_SZ(07), SHP_SZ(08), SHP_SZ(09), SHP_SZ(0A),
    SHP_SZ(0B), SHP_SZ(0C), SHP_SZ(0D), SHP_SZ(0E), SHP_SZ(0F), SHP_SZ(10), SHP_SZ(11),
    SHP_SZ(12), SHP_SZ(13), SHP_SZ(14), SHP_SZ(15), SHP_SZ(16), SHP_SZ(17), SHP_SZ(18),
    SHP_SZ(19), SHP_SZ(1A), SHP_SZ(1B), SHP_SZ(1C), SHP_SZ(1D), SHP_SZ(1E), NONE,
    SHP_SZ(20), SHP_SZ(21), SHP_SZ(22), SHP_SZ(23), SHP_SZ(24), SHP_SZ(25), SHP_SZ(26),
    SHP_SZ(27), SHP_SZ(28), SHP_SZ(29), SHP_SZ(2A), SHP_SZ(2B), SHP_SZ(2C), SHP_SZ(2D),
    SHP_SZ(2E), SHP_SZ(2F), SHP_SZ(30), SHP_SZ(31), SHP_SZ(32), SHP_SZ(33), SHP_SZ(34),
    SHP_SZ(35), SHP_SZ(36), SHP_SZ(37), SHP_SZ(38), SHP_SZ(39), SHP_SZ(3A), SHP_SZ(3B),
    SHP_SZ(3C), SHP_SZ(3D), SHP_SZ(3E), SHP_SZ(3F), SHP_SZ(40), SHP_SZ(41), SHP_SZ(42),
    SHP_SZ(43), SHP_SZ(44), SHP_SZ(45), NONE, SHP_SZ(47), SHP_SZ(48), SHP_SZ(49),
    SHP_SZ(4A), SHP_SZ(4B), SHP_SZ(4C), NONE, SHP_SZ(4E), SHP_SZ(4F), SHP_SZ(50),
    SHP_SZ(51), SHP_SZ(52), NONE, SHP_SZ(54), NONE, NONE, NONE, SHP_SZ(58), SHP_SZ(59),
    SHP_SZ(5A), SHP_SZ(5B), SHP_SZ(5C), SHP_SZ(5D), SHP_SZ(5E), SHP_SZ(5F), SHP_SZ(60),
    SHP_SZ(61), SHP_SZ(62), SHP_SZ(63), SHP_SZ(64), SHP_SZ(65), SHP_SZ(66), SHP_SZ(67),
    SHP_SZ(68), SHP_SZ(69), SHP_SZ(6A), SHP_SZ(6B), SHP_SZ(6C), SHP_SZ(6D), SHP_SZ(6E),
    SHP_SZ(6F), SHP_SZ(70), SHP_SZ(71), SHP_SZ(72), SHP_SZ(73), SHP_SZ(74), SHP_SZ(75),
    SHP_SZ(76), SHP_SZ(77), SHP_SZ(78), SHP_SZ(79), SHP_SZ(7A), SHP_SZ(7B), SHP_SZ(7C),
    SHP_SZ(7D), SHP_SZ(7E), NONE, SHP_SZ(80), SHP_SZ(81), SHP_SZ(82), SHP_SZ(83),
    SHP_SZ(84), SHP_SZ(85), SHP_SZ(86), SHP_SZ(87), SHP_SZ(88), SHP_SZ(89), SHP_SZ(8A),
    SHP_SZ(8B), SHP_SZ(8C), SHP_SZ(8D), SHP_SZ(8E), SHP_SZ(8F), SHP_SZ(90), SHP_SZ(91),
    SHP_SZ(92), SHP_SZ(93), SHP_SZ(94), SHP_SZ(95), SHP_SZ(96), SHP_SZ(97), SHP_SZ(98),
    SHP_SZ(99), SHP_SZ(9A), SHP_SZ(9B), SHP_SZ(9C), SHP_SZ(9D), SHP_SZ(9E), SHP_SZ(9F),
    SHP_SZ(A0), SHP_SZ(A1), SHP_SZ(A2), SHP_SZ(A3), SHP_SZ(A4), SHP_SZ(A5), SHP_SZ(A6),
    SHP_SZ(A7), SHP_SZ(A8), SHP_SZ(A9), SHP_SZ(AA), SHP_SZ(AB), SHP_SZ(AC), SHP_SZ(AD),
    SHP_SZ(AE), SHP_SZ(AF), SHP_SZ(B0), SHP_SZ(B1), SHP_SZ(B2), SHP_SZ(B3), SHP_SZ(B4),
    SHP_SZ(B5), SHP_SZ(B6), SHP_SZ(B7), SHP_SZ(B8), SHP_SZ(B9), SHP_SZ(BA), SHP_SZ(BB),
    SHP_SZ(BC), SHP_SZ(BD), SHP_SZ(BE), SHP_SZ(BF), SHP_SZ(C0), SHP_SZ(C1), SHP_SZ(C2),
    SHP_SZ(C3), SHP_SZ(C4), SHP_SZ(C5), SHP_SZ(C6), SHP_SZ(C7), SHP_SZ(C8), SHP_SZ(C9),
    SHP_SZ(CA), SHP_SZ(CB), SHP_SZ(CC), SHP_SZ(CD), SHP_SZ(CE), SHP_SZ(CF), SHP_SZ(D0),
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE };

static u_char D_800E8960[] = { 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,
    0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20, 0x21, 0x22, 0x23, 0x24, 0x25,
    0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30, 0x31, 0x32, 0x33,
    0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3A, 0x3C, 0x3D, 0x3E, 0x3F, 0x40, 0x41,
    0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F,
    0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D,
    0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B,
    0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
    0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F, 0x80, 0x81, 0x82, 0x83, 0x84, 0x81, 0x81, 0x81,
    0x81, 0x81, 0x81, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95,
    0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3,
    0xA4, 0xA5, 0xA6, 0xA7, 0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB0, 0xB1,
    0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD,
    0xCE, 0xCF, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7, 0xD8, 0xD9, 0xDA, 0xDB,
    0xDC, 0xDD, 0xDE, 0xDF, 0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xE8, 0xE9,
    0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7,
    0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF };

static u_short esqLbaOffsets[] = { NONE, ESQ(001), ESQ(002), ESQ(003), ESQ(004), ESQ(005),
    ESQ(006), ESQ(007), ESQ(008), ESQ(009), ESQ(00A), ESQ(00B), ESQ(00C), ESQ(00D),
    ESQ(00E), ESQ(00F), ESQ(010), ESQ(011), ESQ(012), ESQ(013), ESQ(014), ESQ(015),
    ESQ(016), ESQ(017), ESQ(018), ESQ(019), ESQ(01A), ESQ(01B), ESQ(01C), ESQ(01D),
    ESQ(01E), ESQ(01F), ESQ(020), ESQ(021), ESQ(022), ESQ(023), ESQ(024), ESQ(025),
    ESQ(026), ESQ(027), ESQ(028), ESQ(029), ESQ(02A), ESQ(02B), ESQ(02C), ESQ(02D),
    ESQ(02E), ESQ(02F), ESQ(030), ESQ(031), ESQ(032), ESQ(033), ESQ(034), ESQ(035),
    ESQ(036), ESQ(037), ESQ(038), ESQ(039), ESQ(03A), ESQ(03B), ESQ(03C), ESQ(03D),
    ESQ(03E), ESQ(03F), ESQ(040), ESQ(041), ESQ(042), ESQ(043), ESQ(044), ESQ(045),
    ESQ(046), ESQ(047), ESQ(048), ESQ(049), ESQ(04A), ESQ(04B), ESQ(04C), ESQ(04D),
    ESQ(04E), ESQ(04F), ESQ(050), ESQ(051), ESQ(052), ESQ(053), ESQ(054), ESQ(055),
    ESQ(056), ESQ(057), ESQ(058), ESQ(059), ESQ(05A), ESQ(05B), ESQ(05C), ESQ(05D),
    ESQ(05E), ESQ(05F), ESQ(060), ESQ(061), NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE };

static u_char esqSectorSizes[] = { NONE, ESQ_SZ(001), ESQ_SZ(002), ESQ_SZ(003),
    ESQ_SZ(004), ESQ_SZ(005), ESQ_SZ(006), ESQ_SZ(007), ESQ_SZ(008), ESQ_SZ(009),
    ESQ_SZ(00A), ESQ_SZ(00B), ESQ_SZ(00C), ESQ_SZ(00D), ESQ_SZ(00E), ESQ_SZ(00F),
    ESQ_SZ(010), ESQ_SZ(011), ESQ_SZ(012), ESQ_SZ(013), ESQ_SZ(014), ESQ_SZ(015),
    ESQ_SZ(016), ESQ_SZ(017), ESQ_SZ(018), ESQ_SZ(019), ESQ_SZ(01A), ESQ_SZ(01B),
    ESQ_SZ(01C), ESQ_SZ(01D), ESQ_SZ(01E), ESQ_SZ(01F), ESQ_SZ(020), ESQ_SZ(021),
    ESQ_SZ(022), ESQ_SZ(023), ESQ_SZ(024), ESQ_SZ(025), ESQ_SZ(026), ESQ_SZ(027),
    ESQ_SZ(028), ESQ_SZ(029), ESQ_SZ(02A), ESQ_SZ(02B), ESQ_SZ(02C), ESQ_SZ(02D),
    ESQ_SZ(02E), ESQ_SZ(02F), ESQ_SZ(030), ESQ_SZ(031), ESQ_SZ(032), ESQ_SZ(033),
    ESQ_SZ(034), ESQ_SZ(035), ESQ_SZ(036), ESQ_SZ(037), ESQ_SZ(038), ESQ_SZ(039),
    ESQ_SZ(03A), ESQ_SZ(03B), ESQ_SZ(03C), ESQ_SZ(03D), ESQ_SZ(03E), ESQ_SZ(03F),
    ESQ_SZ(040), ESQ_SZ(041), ESQ_SZ(042), ESQ_SZ(043), ESQ_SZ(044), ESQ_SZ(045),
    ESQ_SZ(046), ESQ_SZ(047), ESQ_SZ(048), ESQ_SZ(049), ESQ_SZ(04A), ESQ_SZ(04B),
    ESQ_SZ(04C), ESQ_SZ(04D), ESQ_SZ(04E), ESQ_SZ(04F), ESQ_SZ(050), ESQ_SZ(051),
    ESQ_SZ(052), ESQ_SZ(053), ESQ_SZ(054), ESQ_SZ(055), ESQ_SZ(056), ESQ_SZ(057),
    ESQ_SZ(058), ESQ_SZ(059), ESQ_SZ(05A), ESQ_SZ(05B), ESQ_SZ(05C), ESQ_SZ(05D),
    ESQ_SZ(05E), ESQ_SZ(05F), ESQ_SZ(060), ESQ_SZ(061), NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE };

static u_short etmLbaOffsets[] = { NONE, ETM(001), ETM(002), ETM(003), ETM(004), ETM(005),
    ETM(006), ETM(007), ETM(008), ETM(009), ETM(00A), ETM(00B), ETM(00C), NONE, ETM(00E),
    ETM(00F), ETM(010), ETM(011), ETM(012), ETM(013), ETM(014), ETM(015), ETM(016),
    ETM(017), NONE, NONE, ETM(01A), ETM(01B), NONE, ETM(01D), ETM(01E), ETM(01F), NONE,
    ETM(021), NONE, NONE, ETM(024), NONE, NONE, ETM(027), ETM(028), ETM(029), ETM(02A),
    NONE, NONE, NONE, ETM(02E), ETM(02F), ETM(030), ETM(031), ETM(032), ETM(033),
    ETM(034), ETM(035), ETM(036), ETM(037), ETM(038), NONE, ETM(03A), ETM(03B), NONE,
    NONE, ETM(03E), ETM(03F), NONE, ETM(041), ETM(042), ETM(043), ETM(044), ETM(045),
    ETM(046), ETM(047), ETM(048), ETM(049), ETM(04A), ETM(04B), ETM(04C), ETM(04D),
    ETM(04E), ETM(04F), ETM(050), ETM(051), ETM(052), ETM(053), ETM(054), ETM(055),
    ETM(056), ETM(057), ETM(058), ETM(059), ETM(05A), ETM(05B), ETM(05C), ETM(05D),
    ETM(05E), NONE, ETM(060), ETM(061), NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE };

static u_char etmSectorSizes[] = { NONE, ETM_SZ(001), ETM_SZ(002), ETM_SZ(003),
    ETM_SZ(004), ETM_SZ(005), ETM_SZ(006), ETM_SZ(007), ETM_SZ(008), ETM_SZ(009),
    ETM_SZ(00A), ETM_SZ(00B), ETM_SZ(00C), NONE, ETM_SZ(00E), ETM_SZ(00F), ETM_SZ(010),
    ETM_SZ(011), ETM_SZ(012), ETM_SZ(013), ETM_SZ(014), ETM_SZ(015), ETM_SZ(016),
    ETM_SZ(017), NONE, NONE, ETM_SZ(01A), ETM_SZ(01B), NONE, ETM_SZ(01D), ETM_SZ(01E),
    ETM_SZ(01F), NONE, ETM_SZ(021), NONE, NONE, ETM_SZ(024), NONE, NONE, ETM_SZ(027),
    ETM_SZ(028), ETM_SZ(029), ETM_SZ(02A), NONE, NONE, NONE, ETM_SZ(02E), ETM_SZ(02F),
    ETM_SZ(030), ETM_SZ(031), ETM_SZ(032), ETM_SZ(033), ETM_SZ(034), ETM_SZ(035),
    ETM_SZ(036), ETM_SZ(037), ETM_SZ(038), NONE, ETM_SZ(03A), ETM_SZ(03B), NONE, NONE,
    ETM_SZ(03E), ETM_SZ(03F), NONE, ETM_SZ(041), ETM_SZ(042), ETM_SZ(043), ETM_SZ(044),
    ETM_SZ(045), ETM_SZ(046), ETM_SZ(047), ETM_SZ(048), ETM_SZ(049), ETM_SZ(04A),
    ETM_SZ(04B), ETM_SZ(04C), ETM_SZ(04D), ETM_SZ(04E), ETM_SZ(04F), ETM_SZ(050),
    ETM_SZ(051), ETM_SZ(052), ETM_SZ(053), ETM_SZ(054), ETM_SZ(055), ETM_SZ(056),
    ETM_SZ(057), ETM_SZ(058), ETM_SZ(059), ETM_SZ(05A), ETM_SZ(05B), ETM_SZ(05C),
    ETM_SZ(05D), ETM_SZ(05E), NONE, ETM_SZ(060), ETM_SZ(061), NONE, NONE, NONE, NONE,
    NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE, NONE };

static u_short wepLbaOffsets[] = { NONE, WEP(01), WEP(02), WEP(03), WEP(04), WEP(05),
    WEP(06), WEP(07), WEP(08), WEP(09), WEP(0A), WEP(0B), WEP(0C), WEP(0D), WEP(0E),
    WEP(0F), WEP(10), WEP(11), WEP(12), WEP(13), WEP(14), WEP(15), WEP(16), WEP(17),
    WEP(18), WEP(19), WEP(1A), WEP(1B), WEP(1C), WEP(1D), WEP(1E), WEP(1F), WEP(20),
    WEP(21), WEP(22), WEP(23), WEP(24), WEP(25), WEP(26), WEP(27), WEP(28), WEP(29),
    WEP(2A), WEP(2B), WEP(2C), WEP(2D), WEP(2E), WEP(2F), WEP(30), WEP(31), WEP(32),
    WEP(33), WEP(34), WEP(35), WEP(36), WEP(37), WEP(38), WEP(39), WEP(3A), WEP(3B),
    WEP(3C), WEP(3D), WEP(3E), WEP(3F), WEP(40), WEP(41), WEP(42), WEP(43), WEP(44),
    WEP(45), WEP(46), WEP(47), WEP(48), WEP(49), WEP(4A), WEP(4B), WEP(4C), WEP(4D),
    WEP(4E), WEP(4F), WEP(50), WEP(51), WEP(52), WEP(53), WEP(54), WEP(55), WEP(56),
    WEP(57), WEP(58), WEP(59), WEP(5A), WEP(5B), WEP(5C), WEP(5D), WEP(5E), WEP(5F),
    WEP(60), WEP(61), WEP(62), WEP(63), WEP(64), WEP(65), WEP(66), WEP(67), WEP(68),
    WEP(69), WEP(6A), WEP(6B), WEP(6C), WEP(6D), WEP(6E), WEP(6F), WEP(70), WEP(71),
    WEP(72), WEP(73), WEP(74), WEP(75), WEP(76), WEP(77), WEP(78), WEP(79), WEP(7A),
    WEP(7B), WEP(7C), WEP(7D), WEP(7E), WEP(7F) };

static u_char wepSectorSizes[] = { NONE, WEP_SZ(01), WEP_SZ(02), WEP_SZ(03), WEP_SZ(04),
    WEP_SZ(05), WEP_SZ(06), WEP_SZ(07), WEP_SZ(08), WEP_SZ(09), WEP_SZ(0A), WEP_SZ(0B),
    WEP_SZ(0C), WEP_SZ(0D), WEP_SZ(0E), WEP_SZ(0F), WEP_SZ(10), WEP_SZ(11), WEP_SZ(12),
    WEP_SZ(13), WEP_SZ(14), WEP_SZ(15), WEP_SZ(16), WEP_SZ(17), WEP_SZ(18), WEP_SZ(19),
    WEP_SZ(1A), WEP_SZ(1B), WEP_SZ(1C), WEP_SZ(1D), WEP_SZ(1E), WEP_SZ(1F), WEP_SZ(20),
    WEP_SZ(21), WEP_SZ(22), WEP_SZ(23), WEP_SZ(24), WEP_SZ(25), WEP_SZ(26), WEP_SZ(27),
    WEP_SZ(28), WEP_SZ(29), WEP_SZ(2A), WEP_SZ(2B), WEP_SZ(2C), WEP_SZ(2D), WEP_SZ(2E),
    WEP_SZ(2F), WEP_SZ(30), WEP_SZ(31), WEP_SZ(32), WEP_SZ(33), WEP_SZ(34), WEP_SZ(35),
    WEP_SZ(36), WEP_SZ(37), WEP_SZ(38), WEP_SZ(39), WEP_SZ(3A), WEP_SZ(3B), WEP_SZ(3C),
    WEP_SZ(3D), WEP_SZ(3E), WEP_SZ(3F), WEP_SZ(40), WEP_SZ(41), WEP_SZ(42), WEP_SZ(43),
    WEP_SZ(44), WEP_SZ(45), WEP_SZ(46), WEP_SZ(47), WEP_SZ(48), WEP_SZ(49), WEP_SZ(4A),
    WEP_SZ(4B), WEP_SZ(4C), WEP_SZ(4D), WEP_SZ(4E), WEP_SZ(4F), WEP_SZ(50), WEP_SZ(51),
    WEP_SZ(52), WEP_SZ(53), WEP_SZ(54), WEP_SZ(55), WEP_SZ(56), WEP_SZ(57), WEP_SZ(58),
    WEP_SZ(59), WEP_SZ(5A), WEP_SZ(5B), WEP_SZ(5C), WEP_SZ(5D), WEP_SZ(5E), WEP_SZ(5F),
    WEP_SZ(60), WEP_SZ(61), WEP_SZ(62), WEP_SZ(63), WEP_SZ(64), WEP_SZ(65), WEP_SZ(66),
    WEP_SZ(67), WEP_SZ(68), WEP_SZ(69), WEP_SZ(6A), WEP_SZ(6B), WEP_SZ(6C), WEP_SZ(6D),
    WEP_SZ(6E), WEP_SZ(6F), WEP_SZ(70), WEP_SZ(71), WEP_SZ(72), WEP_SZ(73), WEP_SZ(74),
    WEP_SZ(75), WEP_SZ(76), WEP_SZ(77), WEP_SZ(78), WEP_SZ(79), WEP_SZ(7A), WEP_SZ(7B),
    WEP_SZ(7C), WEP_SZ(7D), WEP_SZ(7E), WEP_SZ(7F) };

static u_char D_800E8E80[] = { 0x01, 0x00, 0x01, 0x00, 0x01, 0x01, 0x00, 0x01, 0x00, 0x01,
    0x02, 0x02, 0x02, 0x02, 0x02, 0x02 };

static u_short ccbtLbaOffsets[] = { CCBT(1), CCBT(2), CCBT(3), CCBT(4), CCBT(5), CCBT(6),
    CCBT(7), CCBT(8), CCBT(9), CCBT(A) };

static u_char ccbtSectorSizes[] = { CCBT_SZ(1), CCBT_SZ(2), CCBT_SZ(3), CCBT_SZ(4),
    CCBT_SZ(5), CCBT_SZ(6), CCBT_SZ(7), CCBT_SZ(8), CCBT_SZ(9), CCBT_SZ(A) };

static u_short btbLbaOffsets[][4] = {
    BTB(1),
    BTB(2),
    BTB(3),
    BTB(4),
    BTB(5),
    BTB(6),
    BTB(7),
    BTB(8),
    BTB(9),
    BTB(A),
};

static u_char btbSectorSizes[][4] = {
    BTB_SZ(1),
    BTB_SZ(2),
    BTB_SZ(3),
    BTB_SZ(4),
    BTB_SZ(5),
    BTB_SZ(6),
    BTB_SZ(7),
    BTB_SZ(8),
    BTB_SZ(9),
    BTB_SZ(A),
};

u_char vs_battle_loadObjectDataState = 0;
u_char D_800E8F29 = 0;
u_char loadShpState = 0;
u_char D_800E8F2B = 0;
u_char D_800E8F2C = 0;
u_char loadEtmState = 0;

short D_800E8F30[] = { 0, 1, 0, 1, 2, 1, 2, 1, 10, 0, 10, 0, 10, 0, 10, 0, 11, 0, 11, 0,
    11, 0, 11, 0, 13, 1, 13, 1, 13, 1, 13, 1, 14, 1, 14, 1, 14, 1, 14, 1, 15, 1, 15, 1,
    15, 1, 15, 1 };

u_char D_800E8F90[] = { 2, 3, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1, 2, 3, 0, 1,
    2, 3 };

static u_char D_800E8FA8[] = { 0, 0, 64, 0, 128, 0, 0, 32, 64, 32, 128, 32 };

// Cube model lookup
static ModelBlobHeader* D_800E8FB4[] = { &D_800E930C.header, &D_800E9740.header,
    &D_800E98B4.header };

u_char D_800E8FC0 = 0;
static int D_800E8FC4 = 0;
static u_char weaponMaterialPaletteMap[] = { 0, 5, 6, 1, 0, 2, 3, 4 };

u_char D_800E8FD0[] = { 0x06, 0x0F, 0x10, 0x09, 0x0A, 0x07, 0x0C, 0x11, 0x12, 0x0B, 0x04,
    0x0D, 0x0E, 0x13, 0x08, 0x05, 0x02, 0x08, 0x14, 0x0C, 0x0D, 0x03, 0x09, 0x15, 0x16,
    0x0E, 0x00, 0x0A, 0x0B, 0x17, 0x0F, 0x01, 0x03, 0x10, 0x17, 0x04, 0x05, 0x00, 0x11,
    0x14, 0x15, 0x06, 0x01, 0x12, 0x13, 0x16, 0x07, 0x02, 0x01, 0x04, 0x15, 0x10, 0x11,
    0x02, 0x05, 0x16, 0x17, 0x12, 0x03, 0x06, 0x07, 0x14, 0x13, 0x00, 0x00, 0x0C, 0x16,
    0x08, 0x09, 0x01, 0x0D, 0x17, 0x14, 0x0A, 0x02, 0x0E, 0x0F, 0x15, 0x0B, 0x03, 0x04,
    0x09, 0x12, 0x0F, 0x0C, 0x05, 0x0A, 0x13, 0x10, 0x0D, 0x06, 0x0B, 0x08, 0x11, 0x0E,
    0x07 };

static u_char D_800E9030[] = { 0x00, 0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x03, 0x01, 0x00, 0x00,
    0x03, 0x02, 0x00, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x01, 0x03, 0x00, 0x00, 0x02,
    0x03, 0x00, 0x00, 0x03, 0x03, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x03, 0x01, 0x00,
    0x00, 0x00, 0x01, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x02, 0x01, 0x00, 0x01, 0x02,
    0x00, 0x00, 0x01, 0x03, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00,
    0x02, 0x00, 0x00, 0x00, 0x02, 0x01, 0x00, 0x00, 0x02, 0x02, 0x00, 0x00, 0x02, 0x03,
    0x00, 0x00 };

static u_char weaponCategorySfx[] = { 0x00, 0x5D, 0x39, 0x39, 0x5F, 0x5F, 0x5F, 0x5F,
    0x5F, 0x61, 0x63, 0x00 };

static u_char D_800E909C[] = { 0x00, 0x6B, 0x6F, 0x6F, 0x5F, 0x5F, 0x5F, 0x5F, 0x5F, 0x6D,
    0x63, 0xFE };

void* wepFileData;
int wepFileLoaded;
vs_CdFile wepFile;
vs_CdQueueSlot* wepCdSlot;
void* wepFileEpilog;
void* shpDataBuf;
int shpAllocated;
vs_CdFile shpFile;
vs_CdQueueSlot* shpCdSlot;
u_char* D_800F22B4;
u_char D_800F22B8;
int D_800F22BC;
int D_800F22C0;
int D_800F22C4;
void* D_800F22C8;
UNUSED u_char D_800F22CC[4];
int D_800F22D0;
vs_CdFile D_800F22D8;
vs_CdQueueSlot* D_800F22E0;
u_char* D_800F22E4;
UNUSED u_char D_800F22E8[20];
u_short* etmData;
vs_CdFile etmFile;
vs_CdQueueSlot* etmFileCdSlot;
vs_ObjectData vs_battle_objectDataSlots[16];
u_char D_800F2450[8];
D_800F2458_t D_800F2458;
char D_800F4448[224];
void* D_800F4528[4];
vs_ShpModel* vs_battle_shpModels[17];
int D_800F457C;
int D_800F4580;
vs_WepModel* vs_battle_wepModels[20];
int D_800F45D8;
Cube* vs_battle_cubes[16];
WepModelOffsets* vs_battle_commonWepBuffs[2];
short D_800F4628[4][16];
TexInfo D_800F46A8[24];
void* D_800F4768;
TexInfo vs_battle_wepTextures[20];
char* D_800F4810[4][16];
MATRIX D_800F4910;
void* D_800F4930;
short D_800F4938[4][16];
MATRIX D_800F49B8;
int D_800F49D8;
char D_800F49DC;
u_int D_800F49E0;
char D_800F49E4;

int vs_battle_getEmptyObjectDataSlot(void)
{
    int i;

    for (i = 0; i < 16; ++i) {
        if (vs_battle_objectDataSlots[i].dataType == objectDataNone) {
            return i;
        }
    }

    return -1;
}

inline int vs_battle_populateDataSlot(vs_ObjectData* objectData)
{
    int i;
    int slot;
    vs_ObjectData* dst;

    for (i = 0; i < 16; ++i) {
        if (vs_battle_objectDataSlots[i].dataType == objectDataNone) {
            slot = i;
            goto found;
        }
    }

    slot = -1;

found:
    if (slot == -1) {
        return -1;
    }

    dst = &vs_battle_objectDataSlots[slot];
    *dst = *objectData;
    return slot;
}

int vs_battle_processObjectDataQueue(void)
{
    int i;
    int ret;
    vs_ObjectData* slot = vs_battle_objectDataSlots;

    D_800F4580 = VSync(1);

    switch (slot->dataType) {
    case objectDataNone:
        return 0;
    case objectDataLoadShp:
        ret = loadShp(slot);
        break;
    case objectDataLoadWep:
        ret = loadWep(slot);
        break;
    case objectDataLoadSeq:
        ret = func_8009BE5C(slot);
        break;
    case objectDataParseShp:
        ret = parseShp(slot);
        break;
    case objectDataParseWep:
        ret = parseWep(slot);
        break;
    case objectDataCube:
        ret = func_8009998C(slot);
        break;
    case objectDataParseSeq:
        ret = loadSeq(slot);
        break;
    case objectDataLoadEtm:
        ret = loadEtm(slot);
        break;
    default:
        return -1;
    }

    D_800F4580 = VSync(1) - D_800F4580;

    if (loadShpState == 2) {
        if (D_800E8FC4 < D_800F4580) {
            D_800E8FC4 = D_800F4580;
            D_800F45D8 = slot->dataType;
            D_800F457C = loadShpState;
        }
    }

    if (ret == -1) {
        return 1;
    }

    for (i = 1; i < 15; ++i) {
        vs_main_memcpy(&vs_battle_objectDataSlots[i - 1], &vs_battle_objectDataSlots[i],
            sizeof vs_battle_objectDataSlots[i]);
    }

    vs_battle_objectDataSlots[i - 1].dataType = objectDataNone;

    return ret < 0 ? -1 : 1;
}

void func_80099854(int arg0)
{
    vs_ObjectData objectData;
    vs_ObjectData* src;
    int i;
    int slot;
    vs_ObjectData* dst;

    if (arg0 == 0) {
        return;
    }

    src = &objectData;
    src->dataType = objectDataLoadSeq;
    src->index = 0;
    src->param.seqType = seqTypeChainAbility;
    src->material = arg0;

    for (i = 0; i < 16; ++i) {
        if (vs_battle_objectDataSlots[i].dataType == objectDataNone) {
            slot = i;
            goto found;
        }
    }

    slot = -1;

found:
    if (slot != -1) {
        dst = &vs_battle_objectDataSlots[slot];
        *dst = *src;
    }
}

int func_80099900(vs_ObjectData* arg0)
{
    int i;

    for (i = 0; i < 16; ++i) {
        if ((i != arg0->index)
            && ((vs_battle_cubes[i] != NULL)
                && (vs_battle_cubes[i]->cubeState.cubeType == arg0->param.cubeType))) {
            arg0->dataAddr = i;
            return 1;
        }
    }
    return 0;
}

void func_80099960(void* arg0) { vs_main_memcpy(&D_800F4448, arg0, 0xE0); }

int func_8009998C(vs_ObjectData* arg0)
{
    Cube* temp_a0;
    int temp_s0;
    int j;
    int var_v0_2;
    u_short* var_s0;
    int i;
    Cube* s1;
    ModelBlobHeader* blob;

    if (vs_battle_cubes[arg0->index] != NULL) {
        return -3;
    }

    s1 = vs_battle_cubes[arg0->index] = arg0->unk4;

    if (s1 == NULL) {
        return -2;
    }

    memset(s1, 0, 0x178);

    for (i = 0; i < 16; ++i) {
        if ((i != arg0->index) && (vs_battle_cubes[i] != NULL)
            && (vs_battle_cubes[i]->cubeState.cubeType == arg0->param.cubeType)) {
            arg0->dataAddr = i;
            var_v0_2 = 1;
            goto exit;
        }
    }
    var_v0_2 = 0;
exit:
    if (var_v0_2 != 0) {
        vs_main_memcpy(s1, vs_battle_cubes[arg0->dataAddr], 0x178);
    } else {
        blob = D_800E8FB4[D_800E919C[arg0->param.cubeType]];
        *(int*)&s1->unk0 = *(int*)&blob->counts;
        *(int*)&s1->unk0.nQuads = *(int*)&blob->counts.nQuads;
        temp_s0 = blob->polyCount;
        s1->unk0.unk68 = func_8009A028(NULL, blob + 1, blob->size);

        if (s1->unk0.unk68 == NULL) {
            return -2;
        }

        blob = s1->unk0.unk68->polyOffset;
        j = arg0->param.cubeType;

        if (j >= 6) {
            j = 5;
        }

        func_80099E7C(blob, temp_s0, 1, D_800E8FA8[j * 2], D_800E8FA8[j * 2 + 1]);
    }

    var_s0 = s1->unk12C;

    s1->unk0.unkF = arg0->index;
    s1->cubeState.cubeType = arg0->param.cubeType;

    vs_main_memcpy(var_s0, (s1->cubeState.cubeType * 32) + D_800F4448, sizeof s1->unk12C);
    vs_main_loadClut(var_s0, 0xD, s1->unk0.unkF * 0x10, 0x10);

    s1->cubeState.carrierActorSlot = actorSlotNone;
    s1->unk0.unk12 = actorSlotNone;

    if (s1->cubeState.cubeType == cubeCounter) {
        s1->cubeState.pushesRemaining = arg0->unk11;
    }

    *(int*)&s1->unk0.unk54 = 0x808080;
    s1->unk0.unk2C = 0x40;
    s1->unk0.unk2E = 0x40;
    s1->unk0.unk30 = 0x40;
    s1->unk0.unk1A = 0;
    s1->unk0.unk64.unk0 = 0;
    s1->unk0.disabled = 1;
    s1->unk0.visible = 0;
    memcpy(&s1->unk0.currentTile, &arg0->unkC, sizeof(s1->unk0.currentTile));
    s1->unk0.currentTile.extra = 0;
    s1->unk0.position.vx = (s1->unk0.currentTile.x << 7) + 0x40;
    s1->unk0.position.vz = (s1->unk0.currentTile.z << 7) + 0x40;
    s1->unk0.position.vy =
        func_800A6EE8(&s1->unk0.position, 0, 0, 1) - (arg0->variant << 7);
    setCubeOrientation(arg0->index, arg0->material);
    func_800E6898(s1);
    s1->cubeState.magnetState = 0;

    if (s1->cubeState.cubeType > cubeCarry) {

        for (j = 0; j < arg0->index; ++j) {
            temp_a0 = vs_battle_cubes[j];
            if ((temp_a0 != NULL)
                && VS_TILE_EQ(temp_a0->unk0.currentTile, s1->unk0.currentTile)
                && (temp_a0->unk0.position.vy == (s1->unk0.position.vy + 0x80))
                && (temp_a0->cubeState.cubeType > cubeCarry)) {
                if (temp_a0->cubeState.cubeType != s1->cubeState.cubeType) {
                    s1->cubeState.magnetState = 1;
                } else {
                    s1->cubeState.magnetState = 2;
                    s1->unk0.position.vy = s1->unk0.position.vy - 0x80;
                    func_800E6898(s1);
                }
                break;
            }
        }
    }
    return 0;
}

int func_80099D6C(int actorSlot)
{
    vs_ObjectData sp10;
    Cube* temp_s0;
    int i;
    int found;

    if (actorSlot >= 16) {
        return -1;
    }

    temp_s0 = vs_battle_cubes[actorSlot];

    if (temp_s0 == NULL) {
        return -1;
    }

    if (temp_s0->unk0.nBones == 0) {
        return -1;
    }

    sp10.index = actorSlot;
    sp10.param.cubeType = temp_s0->cubeState.cubeType;

    for (i = 0; i < 16; ++i) {
        vs_ObjectData* a2 = &sp10;
        if ((i != a2->index) && (vs_battle_cubes[i] != NULL)
            && (vs_battle_cubes[i]->cubeState.cubeType == a2->param.cubeType)) {
            a2->dataAddr = i;
            found = 1;
            goto exit;
        }
    }

    found = 0;

exit:
    if (!found) {
        vs_main_freeHeap(temp_s0->unk0.unk68);
    }

    func_800E68A0(temp_s0);
    vs_battle_cubes[actorSlot] = NULL;
    return 0;
}

void func_80099E7C(void* arg0, int arg1, int arg2, int arg3, int arg4)
{
    u_char* p = arg0;
    int i;
    int j;
    int count;

    if (arg2 == 0) {
        for (i = 0; i < arg1; ++i) {
            if (*p == 0x24) {
                p += 0xA;
                count = 3;
            } else {
                p += 0xC;
                count = 4;
            }

            for (j = 0; j < count; ++j) {
                p[0] += arg3;
                p[1] += arg4;
                p += 2;
            }
        }
    } else {
        for (i = 0; i < arg1; ++i) {
            if (p[11] == 0x34) {
                p[6] += arg3;
                p[7] += arg4;
                p += 0x14;
                count = 2;
            } else {
                p += 0x18;
                count = 4;
            }

            for (j = 0; j < count; ++j) {
                p[0] += arg3;
                p[1] += arg4;
                p += 2;
            }
        }
    }
}

int func_80099FA8(vs_ObjectData* objData)
{
    int i;
    int index = objData->index;

    for (i = 0; i < 20; ++i) {
        if (i != index) {
            vs_WepModel* model = vs_battle_wepModels[i];
            if ((model != NULL) && (model->actorSlot || (index < 4))
                && (model->modelId == objData->fileId)) {
                objData->dataAddr = i;
                return 1;
            }
        }
    }
    return 0;
}

void* func_8009A028(int* arg0, void* arg1, int arg2)
{
    if (arg0 == NULL) {
        arg0 = vs_main_allocHeap(arg2);
    }

    memcpy(arg0, arg1, arg2);

    arg0[12] += (u_long)arg0;
    arg0[13] += (u_long)arg0;
    arg0[14] += (u_long)arg0;
    arg0[15] += (u_long)arg0;

    return arg0;
}

int loadWep(vs_ObjectData* arg0)
{
    int wepData;
    int found;
    int wepFileSize;
    int i;

    if ((arg0->fileId == 0) || (arg0->fileId >= 0x80)) {
        return 0;
    }

    switch (loadShpState) {
    case 0:
        for (i = 0; i < 20; ++i) {
            if ((i != arg0->index) && (vs_battle_wepModels[i] != NULL)
                && ((vs_battle_wepModels[i]->actorSlot) || (arg0->index < 4))
                && (vs_battle_wepModels[i]->modelId == arg0->fileId)) {
                arg0->dataAddr = i;
                found = 1;
                goto exit;
            }
        }
        found = 0;
    exit:
        if (found != 0) {
            wepFileLoaded = 0;
            break;
        }

        wepFileLoaded = 1;
        // Fallthrough

    default:
        wepFileSize = wepSectorSizes[arg0->fileId];
        wepFileSize <<= 0xB;
        wepFileData = vs_main_allocHeapR(wepFileSize);
        arg0->dataAddr = (u_long)wepFileData;

        if (wepFileData == NULL) {
            return -2;
        }

        loadShpState = 1;
        wepFile.lba = wepLbaOffsets[arg0->fileId] + VS_01_WEP_LBA;
        wepFile.size = wepFileSize;
        wepCdSlot = vs_main_allocateCdQueueSlot(&wepFile);
        vs_main_cdEnqueue(wepCdSlot, (void*)arg0->dataAddr);
        // Fallthrough

    case 1:
        if (wepCdSlot->state != 4) {
            return -1;
        }
        vs_main_freeCdQueueSlot(wepCdSlot);
        loadShpState = 2;
        return -1;
    case 2:
        break;
    }

    wepData = parseWep(arg0);

    if (wepData == -1) {
        return -1;
    }

    if (wepFileLoaded != 0) {
        wepFileLoaded = 0;
        vs_main_freeHeapR(wepFileData);
    }

    loadShpState = 0;
    return wepData;
}

int parseWep(vs_ObjectData* objectData)
{
    u_char* pData;
    WepModelOffsets* buf;
    WepModelOffsets* dst;
    RECT rect;
    int i;
    int j;
    int n;
    u_int texW;
    int w;
    int texU;
    int count; /* block-copy unit size, then reused as the primitives count */
    int size; /* model-data byte size, then reused for the texture-format marker byte */
    int texV; /* 0xE0 texture VRAM-Y: the clut V-offset, also stored to rect.y */

    vs_WepModel* model = vs_battle_wepModels[objectData->index];

    u_char* data =
        (u_char*)objectData->dataAddr; /* parse cursor walking the weapon-model file */

    if (D_800E8F29 == 0) {
        if (model == NULL) {
            vs_battle_wepModels[objectData->index] = objectData->unk4;
            model = vs_battle_wepModels[objectData->index];

            if (model == NULL) {
                return -2;
            }

            memset(model, 0, sizeof *model);
            model->texSlot = 0xFF;
        }

        if (model->nBones != 0) {
            return -3;
        }

        if ((u_long)data < 20) {
        copySlot:
            /* copy model from an already-loaded slot */
            vs_main_memcpy(model, vs_battle_wepModels[(u_long)data], sizeof *model);

            if (model->texSlot != 0xFF) {
                ++vs_battle_wepTextures[model->texSlot].refCount;
                if (model->isWideTexture) {
                    ++vs_battle_wepTextures[model->texSlot + 1].refCount;
                }
            }

            if (objectData->index < 4) {
                data = (void*)model->offsets;

                if (objectData->index < 2) {
                    buf = vs_battle_commonWepBuffs[objectData->index];
                    model->offsets = buf;
                } else {
                    buf = vs_main_allocHeap(sizeof *buf);
                    model->offsets = buf;
                }

                vs_main_memcpy(buf, data, sizeof *buf);

                /* dst doubles as the relocation delta for the copied pointers */
                dst = (WepModelOffsets*)((u_long)buf - (u_long)data);
                buf->texturesOffset += (u_long)dst;
                buf->vertexGroupsOffset += (u_long)dst;
                buf->verticesOffset += (u_long)dst;
                buf->polygonsOffset += (u_long)dst;
            }

            model->clutSlotOffset =
                objectData->unk11 + (objectData->param.actorSlot << 1) + 16;

            loadMaterialPalette(objectData->index, objectData->material);

            model->unk11 = 64;
            model->unk8_4 = 0;
            model->unk8_6 = 0;
            model->unk13 = 0;
            model->actorSlot = objectData->param.actorSlot;
            model->unkC = objectData->unk11;
            model->unkD =
                findBoneIndex(objectData->param.actorSlot, objectData->unk11, 0);
            D_800E8F29 = 0;

            return 0;
        } else {
            int found;
            for (j = 0; j < 20; j++) {
                if (j != objectData->index) {
                    vs_WepModel* other = vs_battle_wepModels[j];
                    if ((other != NULL) && ((other->actorSlot) || (objectData->index < 4))
                        && (other->modelId == objectData->fileId)) {
                        objectData->dataAddr = j;
                        found = 1;
                        goto haveFound;
                    }
                }
            }
            found = 0;
        haveFound:
            if (found) {
                data = (u_char*)objectData->dataAddr;
                goto copySlot;
            }
            model->modelId = objectData->fileId;
        }
    } else if (D_800E8F29 == 1) {
        data = wepFileEpilog;
        texV = 0xE0; /* clut V offset; also lands in rect.y on the parse path */
        goto fixPrims;
    }

    data += 4;
    *(int*)&model->nBones = *(int*)data;
    *(int*)&model->nQuads = *(int*)(data + 4);

    data += 8;
    size = *(int*)data;

    data += 4;
    buf = NULL;

    if (objectData->index == 0) {
        buf = vs_battle_commonWepBuffs[0];
    } else if (objectData->index == 1) {
        buf = vs_battle_commonWepBuffs[1];
    }

    dst = buf;

    if (dst == NULL) {
        dst = vs_main_allocHeap(size);
    }

    memcpy(dst, data, size);

    dst->texturesOffset += (u_long)dst;
    dst->vertexGroupsOffset += (u_long)dst;
    dst->verticesOffset += (u_long)dst;
    dst->polygonsOffset += (u_long)dst;
    model->offsets = dst;

    if (dst == NULL) {
        return -2;
    }

    data += size;
    data += 5;

    texW = *data;
    texW *= 2;

    data += 2;

    /* size is reused here for the 1-byte texture-format marker */
    size = *data++;

    if ((int)texW < 65) {
        model->isWideTexture = 0;
        for (i = 0; i < 20; i++) {
            if (vs_battle_wepTextures[i].refCount == 0) {
                vs_battle_wepTextures[i].refCount = 1;
                break;
            }
        }
        if (i == 20) {
            return -2;
        }
    } else {
        model->isWideTexture = 1;
        for (i = 0; i < 20; i += 2) {
            if ((vs_battle_wepTextures[i].refCount == 0)
                && (vs_battle_wepTextures[i + 1].refCount == 0)) {
                vs_battle_wepTextures[i].refCount = 1;
                vs_battle_wepTextures[i + 1].refCount = 1;
                break;
            }
        }
        if (i >= 20) {
            return -2;
        }
    }

    model->texSlot = i;
    model->clutSlotOffset = objectData->unk11 + (objectData->param.actorSlot << 1) + 16;

    if (size == 96) {
        w = 32;
        count = 64;
        model->isDoubleClut = 1;
        model->nClutColors = 96;
    } else {
        w = 16;
        count = 32;
        model->isDoubleClut = 0;
        model->nClutColors = 48;
    }

    vs_main_memcpy(model->unk440, data, w * 2);

    data += w * 2;

    for (i = 0; i < 7; i++) {
        vs_main_memcpy(model->palettes[i], data, count * 2);
        data += count * 2;
    }

    texU = (model->texSlot / 2) * 64 + (model->texSlot & 1) * 32;
    texV = 0xE0; /* same 0xE0 register the clut path adds to V coords */

    setRECT(&rect, texU, texV, texW / 2, 32);
    LoadImage(&rect, (void*)data);

    data += texW * 32;
    D_800E8F29 = 1;
    wepFileEpilog = data;

    return -1;

fixPrims:
    count = model->nOther + model->nTriangles + model->nQuads;
    pData = (void*)model->offsets->polygonsOffset;
    texU = (model->texSlot & 1) * 64;

    for (n = 0; n < count; n++) {
        int vertices = 4;
        int k;

        if (*pData == primPolyFT3) {
            pData += 10;
            vertices = 3;
        } else {
            pData += 12;
        }

        // Update uv coords to match the loaded slot
        for (k = 0; k < vertices; pData += 2, ++k) {
            pData[0] += texU;
            pData[1] += texV;
        }
    }

    memcpy(model->unkBoneInfo, data, model->nBones * 8);
    loadMaterialPalette(objectData->index, objectData->material);

    model->unk11 = 64;
    model->unk8_4 = 0;
    model->unk8_6 = 0;
    model->unk13 = 0;
    model->actorSlot = objectData->param.actorSlot;
    model->unkC = objectData->unk11;
    model->unkD = findBoneIndex(objectData->param.actorSlot, objectData->unk11, 0);
    D_800E8F29 = 0;

    return 0;
}

void loadMaterialPalette(int index, int material)
{
    int count;
    int offset;
    int palette;
    vs_WepModel* model = vs_battle_wepModels[index];

    do {
    } while (0);

    offset = 32;
    model->material = material;
    palette = weaponMaterialPaletteMap[material];

    if (model->isDoubleClut) {
        count = 64;
    } else {
        offset = 16;
        count = 32;
    }

    vs_main_memcpy(&model->unk440[offset], &model->palettes[palette], count * 2);
    vs_main_memcpy(&model->unk500, model->unk440, sizeof model->unk500);
    vs_main_loadClut(model->unk500, (model->clutSlotOffset >> 1) + 4,
        ((model->clutSlotOffset & 1) * 48) + 160, offset + count);
}

int vs_battle_unloadWep(int index)
{
    vs_ObjectData objData;
    int i;
    vs_WepModel* model = vs_battle_wepModels[index];

    if ((model == NULL) || (model->nBones == 0)) {
        return -1;
    }

    if (model->actorSlot) {
        objData.index = index;
        objData.fileId = model->modelId;

        if (index >= 4) {
            int var_v0;
            vs_ObjectData* obj = &objData;

            for (i = 0; i < 20; ++i) {
                if ((i != obj->index) && ((vs_battle_wepModels[i] != NULL))
                    && ((vs_battle_wepModels[i]->actorSlot) || (obj->index < 4))
                    && (vs_battle_wepModels[i]->modelId == obj->fileId)) {
                    obj->dataAddr = i;
                    var_v0 = 1;
                    goto exit;
                }
            }

            var_v0 = 0;
        exit:
            if (var_v0 == 0) {
                vs_main_freeHeap(model->offsets);
            }
        } else {
            vs_main_freeHeap(model->offsets);
        }
    }

    --vs_battle_wepTextures[model->texSlot].refCount;

    if (model->isWideTexture) {
        --vs_battle_wepTextures[model->texSlot + 1].refCount;
    }

    vs_battle_wepModels[index] = NULL;
    return 0;
}

inline int func_8009AC24(vs_ObjectData* arg0)
{
    int i;

    for (i = 0; i < 17; ++i) {
        if ((i != arg0->index)
            && ((vs_battle_shpModels[i] != NULL)
                && (vs_battle_shpModels[i]->unk6E6 == arg0->fileId))) {
            arg0->dataAddr = i;
            return 1;
        }
    }
    return 0;
}

int loadShp(vs_ObjectData* arg0)
{
    int shpData;
    int found;
    int i;
    int shpFileSize;

    switch (loadShpState) {
    case 0:
        if (arg0->fileId == 0x7F) {
            shpAllocated = 0;
            break;
        }

        for (i = 0; i < 17; ++i) {
            if ((i != arg0->index) && ((vs_battle_shpModels[i] != NULL))
                && (vs_battle_shpModels[i]->unk6E6 == arg0->fileId)) {
                arg0->dataAddr = i;
                found = 1;
                goto exit;
            }
        }
        found = 0;
    exit:
        if (found != 0) {
            shpAllocated = 0;
            break;
        }
        shpAllocated = 1;
        // Fallthrough

    default:
        shpFileSize = shpSectorSizes[arg0->fileId];

        if (shpFileSize == 0) {
            arg0->fileId = 0;
            shpFileSize = shpSectorSizes[0];
        }

        shpFileSize <<= 0xB;
        shpDataBuf = vs_main_allocHeapR(shpFileSize);
        arg0->dataAddr = (u_long)shpDataBuf;

        if (shpDataBuf == NULL) {
            return -2;
        }

        loadShpState = 1;
        shpFile.lba = shpLbaOffsets[arg0->fileId] + VS_00_SHP_LBA;
        shpFile.size = shpFileSize;
        shpCdSlot = vs_main_allocateCdQueueSlot(&shpFile);

        vs_main_cdEnqueue(shpCdSlot, (void*)arg0->dataAddr);
    case 1:
        if (shpCdSlot->state != 4) {
            return -1;
        }

        vs_main_freeCdQueueSlot(shpCdSlot);
        loadShpState = 2;

        return -1;

    case 2:
        break;
    }

    shpData = parseShp(arg0);

    if (shpData == -1) {
        return -1;
    }

    if (shpAllocated != 0) {
        shpAllocated = 0;
        vs_main_freeHeapR(shpDataBuf);
    }

    loadShpState = 0;
    return shpData;
}

int parseShp(vs_ObjectData* object)
{
    RECT rect;
    vs_ObjectData queued;
    vs_ShpModel* actor;
    D_800F4538_unk68* model;
    u_char* data;
    u_char* pData;
    int size;
    int i;
    int j;
    int n;
    int lo;
    int hi;
    int vertices;
    int k;
    int corner;
    int texV;

    if (D_800E8F29 == 0) {
        if (object->index == 0 && object->fileId == 6) {
            data = (u_char*)object->dataAddr;
            actor = vs_battle_shpModels[0];
            data += 0xF4;
            size = *(int*)data;
            data += size + 4;
            data += 4;
            i = *(int*)data;
            D_800F22B8 = actor->unk0.unkE;
            D_800F22C0 = 0x80;
            D_800F22C4 = 0x80;
            data += i + 4;
            data += 8;
            vs_main_memcpy(actor->unk11A4, data, D_800F22B8 * 4);
            setRECT(&rect, D_800E8F30[actor->unk5BB * 2] * 64,
                D_800E8F30[actor->unk5BB * 2 + 1] * 256 + D_800E8F90[actor->unk5BB] * 64,
                D_800F22C0 / 2, D_800F22C4);
            LoadImage(&rect, (u_long*)(data + D_800F22B8 * 4));
            object->variant = 0;
            goto setupPalettes;
        }

        actor = vs_battle_shpModels[object->index];

        if (actor == NULL) {
            vs_battle_shpModels[object->index] = object->unk4;
            actor = vs_battle_shpModels[object->index];

            if (actor == NULL) {
                return -2;
            }

            memset(actor, 0, sizeof *actor);
            actor->unk5BB = 0xFF;
            actor->unk0.unk12 = actorSlotNone;
        }

        if (object->fileId == 0x7F) {
            actor->unk6E6 = 0x7F;
            actor->unk0.unkF = object->index;
            actor->unk640 = 0x40;
            actor->unk642 = 10000;
            func_8009D468(actor->unk0.unkF);
            actor->unk0.disabled = 0;
            func_800A30A0(actor->unk0.unkF, (func_80089888_t*)&object->unkC, 0, 1);
            D_800E8F29 = 0;
            return 0;
        }

        if (object->dataAddr < 17) {
        copyShared:
            vs_main_memcpy(actor, vs_battle_shpModels[object->dataAddr], sizeof *actor);

            if (actor->unk5B0_5 && actor->unk5BB != 0xFF) {
                for (i = 0; i < actor->unk0.unk8_4 + 1; ++i) {
                    ++D_800F46A8[actor->unk5BB + i].refCount;
                }
            }

            actor->unk0.currentTile = object->unkC;

            if (actor->unk5AC_27) {
                D_800F22B8 = 0xA0;
            } else {
                D_800F22B8 = 0x10;
            }

            goto setupPalettes;
        }

        if (func_8009AC24(object)) {
            goto copyShared;
        }

        actor->unk6E6 = object->fileId;
        data = (u_char*)object->dataAddr;
    } else if (D_800E8F29 == 1) {
        actor = vs_battle_shpModels[object->index];
        goto fixUVs;
    }

    data += 4;
    actor->unk0.currentTile = object->unkC;
    actor->unk0.disabled = 1;
    *(int*)&actor->unk0.nBones = *(int*)data;
    *(int*)&actor->unk0.nQuads = *(int*)(data + 4);
    data += 8;
    vs_main_memcpy(actor->texMapOverlays, data, 0xE8);
    data += 232;
    size = *(int*)data;
    data += 4;
    model = vs_main_allocHeap(size);
    memcpy(model, data, size);
    model->akaoOffset += (u_long)model;
    model->groupOffset += (u_long)model;
    model->vertexOffset += (u_long)model;
    model->polyOffset += (u_long)model;
    actor->unk0.unk68 = model;

    if (model == NULL) {
        return -2;
    }

    data += size;

    queued.dataType = objectDataParseSeq;
    queued.index = object->index;
    queued.dataAddr = (u_long)data;
    queued.fileId = 0xFF;
    queued.param.seqType = seqTypeActor;
    loadSeq(&queued);
    data += 4;

    i = *(int*)data;
    data += 4;
    data += i;
    size = *(int*)data;
    actor->unk5B0_5 = 1;
    data += 4;

    if (size == 4) {
        vs_ShpModel* other;

        size = *(int*)data;

        for (i = 0; i < 17; ++i) {
            other = vs_battle_shpModels[i];

            if (other != NULL && other->unk6E6 == size) {
                break;
            }
        }

        actor->unk0.unkE = other->unk0.unkE;
        D_800F22B8 = actor->unk0.unkE;
        vs_main_memcpy(actor->unk11A4, other->unk11A4, D_800F22B8 * 4);
        actor->unk5BB = other->unk5BB;
        actor->unk0.gouraudShaded = other->unk0.gouraudShaded;
        actor->unk5B0_5 = 0;
        actor->unk5AC_27 = 1;
        goto fixUVs;
    }

    D_800F22BC = *data;
    actor->unk5AC_27 = D_800F22BC;
    actor->unk0.gouraudShaded = D_800F22BC >> 4;
    ++data;
    D_800F22C0 = *data++ * 2;
    D_800F22C4 = *data++ * 2;
    D_800F22B8 = *data++;
    actor->unk0.unkE = D_800F22B8;

    n = D_800F22C4 / 64;

    if (D_800F22C0 == 0x100) {
        n = 8;
    }

    actor->unk0.unk8_4 = n - 1;

    if (object->index == 1 || object->index == 16) {
        lo = 12;
        hi = 20;
    } else {
        lo = (n >= 3) * 4;
        hi = 12;
    }

    switch (n) {
    case 1:
    case 2:
        for (i = lo; i < hi; i += n) {
            if (D_800F46A8[i].refCount == 0) {
                break;
            }
        }
        if (i == hi) {
            goto fallback;
        }
        break;

    case 3:
    case 4:
        for (i = lo; i < hi; ++i) {
            for (j = 0; j < n; ++j) {
                if (D_800F46A8[i + j].refCount != 0) {
                    break;
                }
            }
            if (j == n) {
                goto found;
            }
            if (((i + n) & 3) == 0) {
                i += n - 1;
            }
        }

        goto fallback;

    case 8:
        for (i = lo; i < hi; ++i) {
            if (D_800F46A8[i].refCount != 0) {
                break;
            }
        }
        if (i != hi) {
        fallback:
            if (func_8007DFF0(31, 1, 4) == 0) {
                actor->unk5BB = 0;
                actor->unk0.unk8_4 = 0;
                ++D_800F46A8[0].refCount;
                goto setupPalettes;
            }

            i = 20;
        } else {
            i = lo;
        }
        break;
    }

found:
    for (j = 0; j < n; ++j) {
        D_800F46A8[i + j].refCount = 1;
    }

    actor->unk5BB = i;

    if (actor->unk5AC_27) {
        D_800F46A8[actor->unk5BB].tpage |= 0x80;
    } else {
        D_800F46A8[actor->unk5BB].tpage &= ~0x180;
    }

    vs_main_memcpy(actor->unk11A4, data, D_800F22B8 * 4);
    data += D_800F22B8 * 4;
    setRECT(&rect, D_800E8F30[actor->unk5BB * 2] * 64,
        D_800E8F30[actor->unk5BB * 2 + 1] * 256 + D_800E8F90[actor->unk5BB] * 64,
        D_800F22C0 / 2, D_800F22C4);
    LoadImage(&rect, (u_long*)data);
    data += D_800F22C0 * D_800F22C4;
    D_800E8F29 = 1;
    D_800F22B4 = data;
    return -1;

fixUVs:
    j = actor->unk0.nOther + actor->unk0.nTriangles + actor->unk0.nQuads;
    pData = actor->unk0.unk68->polyOffset;
    texV = D_800E8F90[actor->unk5BB] * 64;

    switch (actor->unk0.gouraudShaded) {
    case 0:
        for (k = 0; k < j; ++k) {
            vertices = 4;

            if (*pData == primPolyFT3) {
                pData += 10;
                vertices = 3;
            } else {
                pData += 12;
            }
            for (corner = 0; corner < vertices; pData += 2, ++corner) {
                pData[0] += 0;
                pData[1] += texV;
            }
        }
        break;

    default:
        for (k = 0; k < j; ++k) {
            if (pData[11] == 0x34) {
                pData[6] += 0;
                pData[7] += texV;
                pData += 20;
                vertices = 2;
            } else {
                pData += 24;
                vertices = 4;
            }
            for (corner = 0; corner < vertices; pData += 2, ++corner) {
                pData[0] += 0;
                pData[1] += texV;
            }
        }
    }

setupPalettes:
    vs_main_memcpy(actor->unk1424, actor->unk11A4[object->variant], D_800F22B8 * 2);
    vs_main_memcpy(actor->unk1424 + 0xA0, actor->unk1424, D_800F22B8 * 2);
    vs_main_memcpy(actor->unk16A4, actor->unk1424, D_800F22B8 * 2);

    if (object->index == 16) {
        vs_main_loadClut(actor->unk1424, 0x17, 0, D_800F22B8);
        actor->unk6E8 = D_800F46A8[1].clut1;
        actor->unk6EA = D_800F46A8[1].clut1;
    } else {
        vs_main_loadClut(actor->unk1424, object->index + 4, 0, D_800F22B8);
        vs_main_loadClut(actor->unk1424, object->index + 0x16, 0, D_800F22B8);
        actor->unk6E8 = D_800F46A8[object->index].clut0;
        actor->unk6EA = D_800F46A8[object->index].clut1;
    }

    if (object->index == 0 && object->fileId == 6) {
        return 0;
    }

    actor->unk0.unkF = object->index;
    actor->unk0.unk10 = object->variant;
    actor->unk0.unk8_7 = 1;
    actor->unk0.unk9_0 = 0;
    actor->unk6E5 = 13;
    actor->unk5D4 = NULL;
    actor->unk5D8 = NULL;
    actor->unk5DC[3] = NULL;
    actor->unk5B4 = 0;
    actor->unk5B5 = 0;
    actor->unk5B6 = 0;
    actor->unk5B3 = 0;
    actor->unk5B1 = 0;
    actor->unk5BC = 0;
    actor->unk6DC = 0;
    actor->unk0.weaponDrawn = 0;
    actor->unk5AC_18 = 0;
    actor->unk5AC_8 = 0;
    actor->unk5C2 = 8;
    actor->unk5C0 = 0x20;
    actor->unk0.unk2C = ONE;
    actor->unk0.unk2E = ONE;
    actor->unk0.unk30 = ONE;
    actor->unk5B2 = 1;
    actor->unk0.unkC_0 = 0;
    actor->unk0.unkC_4 = 0;
    actor->unk5AC_11 = 0;
    actor->unk0.unk9_7 = 1;
    *(int*)&actor->unk6F0 = 0;
    actor->unk648_0 = 800;
    *(int*)&actor->unk0.unk54 = 0x808080;
    *(int*)&actor->unk0.unk58 = 0x404040;
    actor->unk183C = D_800F2458.scale.vx;

    for (i = 0; i < actor->unk0.nBones; ++i) {
        Bone* bone = &actor->unk0.unk68->skeleton[i];

        if (bone->unk8 >= 3 && bone->unk8 < 7) {
            u_short* joint = actor->unk1880[bone->unk8 - 3];

            joint[1] = 0;
            joint[0] = bone->unkA;
        }
    }

    for (i = 0; i < 4; ++i) {
        D_800F4538_unk181C* state = &actor->unk181C[i];
        D_800F4538_unk61C* bounds = &actor->unk61C[i];

        state->x = bounds->x;
        state->y = bounds->y;
        state->dx = bounds->unk4;
        state->dy = bounds->unk5;
        state->interval = bounds->unk7;
        state->timer = 0;
    }

    actor->unk5DC[0] = NULL;
    actor->unk5DC[1] = NULL;

    for (i = 0; i < 3; ++i) {
        if (D_800F4528[i] != NULL) {
            func_8009CAEC(actor, i);
        }
    }

    setActorSway(object->index, 0);
    func_8009D468(actor->unk0.unkF);
    actor->unk0.unk13 = 0;
    actor->unk0.unk9_5 = 0;

    if (object->param.actorSlot == actorSlotNone) {
        func_800A30A0(
            object->index, (func_80089888_t*)&object->unkC, 0, object->material);
        actor->unk0.unk12 = actorSlotNone;
    } else if (object->unk11 == 0xFC) {
        actor->unk0.unk12 = object->param.actorSlot;
        actor->unk0.unk13 = 0xFC;
        vs_battle_shpModels[actor->unk0.unk12]->unk17FD = object->index;
        vs_battle_shpModels[actor->unk0.unk12]->unk6F4.x = 0;
        vs_battle_shpModels[actor->unk0.unk12]->unk6F4.y = 0;
        vs_battle_shpModels[actor->unk0.unk12]->unk6F4.z = 0;
        vs_battle_shpModels[actor->unk0.unk12]->unk6F4.otDepth = 8;
    } else {
        actor->unk0.unk12 = actorSlotNone;
        attachActor(object->index, object->param.actorSlot, object->unk11, 0);
    }

    D_800E8F29 = 0;
    return 0;
}

inline int func_8009BD90(vs_ObjectData* arg0)
{
    vs_ShpModel* temp_v1;
    int var_a2;
    int t1 = vs_battle_shpModels[arg0->index]->unk6E6;
    for (var_a2 = (arg0->index >= 2) * 2; var_a2 < 17; ++var_a2) {
        if (var_a2 != arg0->index) {
            temp_v1 = vs_battle_shpModels[var_a2];
            if ((temp_v1 != NULL) && (temp_v1->unk6E6 == t1)) {
                if ((arg0->fileId == 0 && temp_v1->unk5D4 != 0)
                    || (arg0->fileId != 0 && temp_v1->unk5B1 == arg0->fileId)) {
                    arg0->dataAddr = var_a2;
                    return 1;
                }
            }
        }
    }
    return 0;
}

int func_8009BE5C(vs_ObjectData* object)
{
    vs_ObjectData queued;
    vs_ShpModel* actor = vs_battle_shpModels[object->index];
    u_int sectors;
    ShpHeader* header;
    int result;
    int model;

    switch (loadShpState) {
    case 0:
        switch (object->param.seqType) {
        case seqTypeActor:
            if (object->index != 0 && func_8009BD90(object)) {
                D_800F22D0 = 0;
                goto parse;
            }

            D_800F22D0 = 1;
            break;

        case seqTypeEffect:
        case seqTypeEffectTextured:
            D_800F22D0 = 0;
            break;

        default:
            D_800F22D0 = 1;
            break;
        }
        // Fallthrough

    default:
        switch (object->param.seqType) {
        case seqTypeActor:
            header = (ShpHeader*)actor->texMapOverlays;
            sectors = header->btSeqSizes[object->fileId] >> 11;

            if (!sectors) {
                return 0;
            }

            D_800F22C8 = vs_main_allocHeapR(sectors << 11);
            object->dataAddr = (u_long)D_800F22C8;

            if (!D_800F22C8) {
                return -2;
            }

            D_800F22D8.lba = header->btSeqLbas[object->fileId];

            if (object->index == 0 && (model = object->fileId) != 0) {
                queued.dataType = objectDataLoadSeq;
                queued.index = 0;
                queued.param.seqType = seqTypeChainAbility;
                queued.material = model;
                vs_battle_populateDataSlot(&queued);
            }
            break;

        case seqTypeEffect:
        case seqTypeEffectTextured:
            sectors = esqSectorSizes[object->fileId];

            if (!sectors) {
                return -2;
            }

            D_800F22C8 = vs_main_allocHeap(sectors << 11);
            object->dataAddr = (u_long)D_800F22C8;

            if (!D_800F22C8) {
                return -2;
            }

            D_800F22D8.lba = esqLbaOffsets[object->fileId] + VS_E001_ESQ_LBA;
            break;

        case seqTypeChainAbility:
            sectors = ccbtSectorSizes[object->material - 1];
            D_800F22C8 = vs_main_allocHeapR(sectors << 11);
            object->dataAddr = (u_long)D_800F22C8;

            if (!D_800F22C8) {
                return -2;
            }

            D_800F22D8.lba = ccbtLbaOffsets[object->material - 1] + VS_00CCBT1_SEQ_LBA;
            break;

        case seqTypeBreakArt:
        special:
            sectors = btbSectorSizes[object->material - 1][object->fileId];

            if (!sectors) {
                sectors = btbSectorSizes[1][0];
                object->material = 2;
                object->fileId = 0;
            }

            D_800F22C8 = vs_main_allocHeapR(sectors << 11);
            object->dataAddr = (u_long)D_800F22C8;

            if (!D_800F22C8) {
                return -2;
            }

            D_800F22D8.lba =
                btbLbaOffsets[object->material - 1][object->fileId] + VS_00BT1B00_SEQ_LBA;
            break;

        case seqTypeSpecialAttack:
            if (object->fileId == 0) {
                return 0;
            }

            --object->fileId;

            if (actor->unk6E6 == 2) {
                goto special;
            }

            sectors = actor->spSeqSizes[object->fileId] >> 11;

            if (!sectors) {
                return -2;
            }

            D_800F22D8.lba = actor->spSeqLbas[object->fileId];
            D_800F22C8 = vs_main_allocHeapR(sectors << 11);
            object->dataAddr = (u_long)D_800F22C8;

            if (!D_800F22C8) {
                return -2;
            }
            break;
        }

        D_800F22D8.size = sectors << 11;
        loadShpState = 1;
        D_800F22E0 = vs_main_allocateCdQueueSlot(&D_800F22D8);
        vs_main_cdEnqueue(D_800F22E0, (void*)object->dataAddr);
        // Fallthrough

    case 1:
        if (D_800F22E0->state != 4) {
            return -1;
        }

        vs_main_freeCdQueueSlot(D_800F22E0);
        loadShpState = 2;
        return -1;

    case 2:
    parse:
        result = loadSeq(object);

        if (result == -1) {
            return -1;
        }
        if (D_800F22D0) {
            D_800F22D0 = 0;
            vs_main_freeHeapR(D_800F22C8);
        }

        loadShpState = 0;
        return result;
    }
}

inline void func_8009C378(func_8009C378_t* arg0, func_8009C378_t* arg1)
{
    vs_main_memcpy(arg0, arg1, 0x7800);
    arg0->unk0 -= (u_long)arg1;
    arg0->unk4 -= (u_long)arg1;
    arg0->unk0 += (u_long)arg0;
    arg0->unk4 += (u_long)arg0;
}

int loadSeq(vs_ObjectData* object)
{
    UNUSED int _[2];
    vs_ShpModel* actor;
    vs_ShpModel* source;
    func_8009C378_t* seq;
    int size;
    int count;
    int slot;
    int i;

    switch (D_800E8F2B) {
    case 0:
        D_800F22E4 = (u_char*)object->dataAddr;
        // Fallthrough

    default:
        if (object->param.seqType == seqTypeActor) {
            actor = vs_battle_shpModels[object->index];

            if (object->fileId != 0 && func_8009BD90(object)) {
                D_800F22E4 = (u_char*)object->dataAddr;
            }
            if (object->fileId == 0) {
                if ((u_long)D_800F22E4 < 17) {
                    source = vs_battle_shpModels[(u_long)D_800F22E4];
                    actor->unk5B4 = source->unk5B4;
                    actor->unk5D4 = source->unk5D4;
                    return 0;
                }

                actor->unk5B4 = *D_800F22E4;
                D_800F22E4 += 4;
                size = *(int*)D_800F22E4;
                D_800F22E4 += 4;

                if (size & 3) {
                    size += (4 - size) & 3;
                }

                seq = vs_main_allocHeap(size);

                if (seq == NULL) {
                    return -2;
                }

                actor->unk5D4 = seq;
            } else if (object->fileId == 0xFF) {
                D_800F22E4 += 4;
                size = *(int*)D_800F22E4;
                D_800F22E4 += 4;

                if (size & 3) {
                    size += (4 - size) & 3;
                }

                seq = vs_main_allocHeap(size);

                if (seq == NULL) {
                    return -2;
                }

                actor->unk5D0 = seq;
            } else if ((u_long)D_800F22E4 < 17) {
                source = vs_battle_shpModels[(u_long)D_800F22E4];
                actor->unk5B5 = source->unk5B5;
                seq = source->unk5D8;

                if (object->index >= 2) {
                    actor->unk5D8 = seq;
                    actor->unk5B1 = object->fileId;
                    return 0;
                }
                if (actor->unk0.unkF == 0) {
                    seq = D_800F4930;
                } else if (D_800F22E4 == 0) {
                    seq = vs_main_allocHeap(0x7800);
                } else {
                    actor->unk5D8 = seq;
                    actor->unk5B1 = object->fileId;
                    return 0;
                }

                func_8009C378(seq, source->unk5D8);
                actor->unk5D8 = seq;
                actor->unk5B1 = object->fileId;
                return 0;
            } else {
                actor->unk5B5 = *D_800F22E4;
                D_800F22E4 += 2;
                size = *(u_short*)D_800F22E4;
                D_800F22E4 += 2;

                if (size != 0 && size != actor->unk0.nBones) {
                    return 0;
                }

                size = *(int*)D_800F22E4;
                D_800F22E4 += 4;

                if (size & 3) {
                    size += (4 - size) & 3;
                }
                if (actor->unk0.unkF != 0) {
                    seq = vs_main_allocHeap(size);

                    if (seq == NULL) {
                        return -2;
                    }
                } else {
                    seq = D_800F4930;
                }

                actor->unk5D8 = seq;
                actor->unk5B1 = object->fileId;
            }

        copy:
            vs_main_memcpy(seq, D_800F22E4, size);
            seq->unk0 += (u_long)seq;
            seq->unk4 += (u_long)seq;
            return 0;
        } else if (object->param.seqType == seqTypeChainAbility) {
            D_800F22E4 += 4;
            size = *(int*)D_800F22E4;
            D_800F22E4 += 4;

            if (size & 3) {
                size += (4 - size) & 3;
            }

            seq = D_800F4768;
            goto copy;
        } else if (object->param.seqType == seqTypeBreakArt
                   || object->param.seqType == seqTypeSpecialAttack) {
            actor = vs_battle_shpModels[object->index];
            actor->unk5B6 = *D_800F22E4;
            D_800F22E4 += 4;
            size = *(int*)D_800F22E4;
            D_800F22E4 += 4;

            if (size & 3) {
                size += (4 - size) & 3;
            }

            seq = vs_main_allocHeap(size);

            if (seq == NULL) {
                return -2;
            }

            actor->unk5DC[3] = seq;
            goto copy;
        } else {
            slot = object->index - 1;
            D_800F2450[slot] = 0;

            if (D_800F4528[slot] != NULL) {
                return -2;
            }

            D_800F4528[slot] = D_800F22E4;
            count = *(int*)D_800F22E4;
            D_800F22E4 += 4;

            for (i = 0; i < count; ++i) {
                D_800F4628[slot][i] = *(u_short*)D_800F22E4;
                D_800F22E4 += 4;
            }
            for (i = 0; i < count; ++i) {
                D_800F4938[slot][i] = *(u_short*)D_800F22E4;
                D_800F22E4 += 4;
            }

            D_800F4628[slot][i] = -1;

            for (i = 0; i < count; ++i) {
                D_800F4810[slot][i] = *(char**)D_800F22E4;
                D_800F22E4 += 4;
            }
            for (i = 0; i < count; ++i) {
                D_800F4810[slot][i] += (u_long)D_800F22E4;
                seq = (func_8009C378_t*)(D_800F4810[slot][i] + 8);
                seq->unk0 += (u_long)(D_800F4810[slot][i] + 8);
                seq->unk4 += (u_long)(D_800F4810[slot][i] + 8);
            }

            D_800F4810[slot][i] = (char*)-1;

            for (i = 0; i < 17; ++i) {
                if (vs_battle_shpModels[i] != NULL) {
                    func_8009CAEC(vs_battle_shpModels[i], slot);
                }
            }
            if (object->param.seqType == seqTypeEffect) {
                return 0;
            }

            D_800E8F2B = 1;
        }
        // Fallthrough

    case 1:
        if (loadEtm(object) == -1) {
            return -1;
        }

        D_800E8F2B = 0;
        return 0;
    }
}

void func_8009CAEC(vs_ShpModel* arg0, int arg1)
{
    int i = 0;
    int id;
    char* p;

    while (1) {
        if (D_800F4628[arg1][i] == -1) {
            goto tail;
        }
        if (D_800F4628[arg1][i] == D_800E8960[arg0->unk6E6]) {
            p = D_800F4810[arg1][i];
            p += 8;
            break;
        }
        if (D_800F4628[arg1][i] == arg0->unk6E6) {
            p = D_800F4810[arg1][i];
            p += 8;
            break;
        }
        ++i;
    }
    arg0->unk5DC[arg1] = p;
tail:
    for (i = 0; (id = D_800F4628[arg1][i]) != -1; ++i) {
        if (id == arg0->unk6E6) {
            arg0->unk183E[arg1] = D_800F4938[arg1][i];
            return;
        }
    }
    arg0->unk183E[arg1] = 0xFF;
}

int func_8009CC20(int index, int arg1)
{
    vs_ObjectData objectData;
    vs_ShpModel* actor;
    int i;

    switch (arg1) {
    case seqTypeActor:
        if (index >= 17) {
            return -1;
        }

        actor = vs_battle_shpModels[index];

        if (actor == NULL) {
            return -1;
        }
        if (actor->unk5D8 == NULL) {
            return 0;
        }
        if (index != 0) {
            objectData.index = index;
            objectData.fileId = actor->unk5B1;

            if (index == 1 && actor->unk6E6 == 0) {
                vs_main_freeHeap(actor->unk5D8);
            } else if (!func_8009BD90(&objectData)) {
                vs_main_freeHeap(actor->unk5D8);
            }
        }

        actor->unk5D8 = NULL;
        actor->unk5B1 = 0;
        actor->unk5B5 = 0;
        break;

    case seqTypeEffect:
    case seqTypeEffectTextured:
        --index;

        for (i = 0; i < 17; ++i) {
            actor = vs_battle_shpModels[i];

            if (actor != NULL) {
                actor->unk5DC[index] = NULL;
            }
        }

        i = func_8009D208(index + 1);

        if (i < 0) {
            return i;
        }
        if (D_800F4528[index] != NULL) {
            vs_main_freeHeap(D_800F4528[index]);
        }

        D_800F4528[index] = NULL;
        break;

    case seqTypeBreakArt:
    case seqTypeSpecialAttack:
        actor = vs_battle_shpModels[index];

        if (actor == NULL) {
            return -1;
        }
        if (actor->unk5DC[3] == NULL) {
            return 0;
        }

        vs_main_freeHeap(actor->unk5DC[3]);
        actor->unk5DC[3] = NULL;
        actor->unk5B6 = 0;
        break;
    }

    return 0;
}

int func_8009CE9C(u_int arg0)
{
    int i;

    if (arg0 - 1 >= 3) {
        return -1;
    }

    for (i = 0; i < 17; ++i) {
        vs_ShpModel* temp_s0 = vs_battle_shpModels[i];
        if ((temp_s0 != NULL) && *((u_char*)temp_s0 + D_800E8F2C + 0x183E) != 0xFF
            && (*((u_char*)temp_s0 + arg0 + 0x183D) == 0xFF)) {
            if (temp_s0->unk180C[0].unk1 >= 2) {
                func_800AB098(temp_s0, 0, 0);
            }
            if (temp_s0->unk180C[1].unk1 >= 2) {
                func_800AB098(temp_s0, 1, 0);
            }
        }
    }
    D_800E8F2C = arg0 - 1;
    return 0;
}

int func_8009CFA0(void) { return D_800E8F2C + 1; }

int func_8009CFB0(int actorSlot)
{
    vs_ObjectData sp10;
    vs_ShpModel* temp_s1;
    int i;

    if (actorSlot >= 0x11) {
        return -1;
    }

    temp_s1 = vs_battle_shpModels[actorSlot];

    if (temp_s1 == NULL) {
        return -1;
    }

    if (temp_s1->unk6E6 != 0x7F) {
        vs_ObjectData* a2;
        int var_v0;
        sp10.index = actorSlot;
        sp10.fileId = temp_s1->unk6E6;
        a2 = &sp10;

        for (i = 0; i < 17; ++i) {
            if ((i != a2->index) && ((vs_battle_shpModels[i] != NULL))
                && (vs_battle_shpModels[i]->unk6E6 == a2->fileId)) {
                a2->dataAddr = i;
                var_v0 = 1;
                goto exit;
            }
        }

        if (i >= 17) {
            var_v0 = 0;
        }
    exit:
        if (var_v0 == 0) {
            vs_main_evictBankSfx(0x180, temp_s1->unk0.unk68->akaoOffset, 0);
            vs_main_freeHeap(temp_s1->unk0.unk68);
            vs_main_freeHeap(temp_s1->unk5D0);
        }

        if (temp_s1->unk5D4 != 0) {
            for (i = 0; i < 17; ++i) {
                if ((i != actorSlot) && ((vs_battle_shpModels[i] != NULL))
                    && (vs_battle_shpModels[i]->unk5D4 == temp_s1->unk5D4)) {
                    goto exit2;
                }
            }
            if (i >= 17) {
                vs_main_freeHeap(temp_s1->unk5D4);
            }
        }
    exit2:

        func_8009CC20(actorSlot, 0);

        if (actorSlot < 10) {
            vs_battle_unloadWep(actorSlot * 2);
            vs_battle_unloadWep(actorSlot * 2 | 1);
        }

        if (temp_s1->unk5B0_5) {
            for (i = 0; i < (temp_s1->unk0.unk8_4 + 1); ++i) {
                --D_800F46A8[temp_s1->unk5BB + i].refCount;
            }

            if (temp_s1->unk5BB == 20) {
                func_8007E0A8(31, 1, 4);
            }
        }
    }
    vs_battle_shpModels[actorSlot] = NULL;
    return 0;
}

int func_8009D208(int arg0)
{
    if (D_800F2450[arg0 - 1] != 0) {
        func_800AB2AC(arg0 - 1);
        if (func_8007E0A8(D_800F2450[arg0 - 1], 1, 4) == 0) {
            return -3;
        }
        D_800F2450[arg0 - 1] = 0;
    }
    return 0;
}

int loadEtm(vs_ObjectData* objdata)
{
    RECT rect;
    int fileSize;
    int sectorSize;
    int h;

    switch (loadEtmState) {
    default:
        loadEtmState = 1;
        sectorSize = etmSectorSizes[objdata->fileId];
        if (sectorSize == 0) {
            loadEtmState = 0;
            return -2;
        } else {
            fileSize = sectorSize << 0xB;
            etmData = vs_main_allocHeapR(fileSize);
            if (etmData == NULL) {
                return -2;
            }

            etmFile.lba = etmLbaOffsets[objdata->fileId] + VS_E001_ETM_LBA;
            etmFile.size = fileSize;
            etmFileCdSlot = vs_main_allocateCdQueueSlot(&etmFile);
            vs_main_cdEnqueue(etmFileCdSlot, etmData);
        }
        // fallthrough
    case 1:
        if (etmFileCdSlot->state != 4) {
            return -1;
        }

        vs_main_freeCdQueueSlot(etmFileCdSlot);

        if (D_800F2450[objdata->index - 1] != 0) {
            if (func_8007E0A8(D_800F2450[objdata->index - 1], 1, 4) == 0) {
                return -3;
            }
            D_800F2450[objdata->index - 1] = 0;
        }

        if (func_8007DFF0(objdata->unk11, 1, 4) == 0) {
            return -2;
        }

        D_800F2450[objdata->index - 1] = objdata->unk11;
        ++etmData;
        h = *etmData;
        ++etmData;
        setRECT(&rect, (objdata->unk11 & 0xF) << 6, 256, 64, h);
        LoadImage(&rect, (void*)etmData);
        loadEtmState = 2;
        return -1;

    case 2:
        vs_main_freeHeapR(etmData - 2);
        loadEtmState = 0;
        return 0;
    }
}

void func_8009D458(void) { }

void func_8009D460(void) { }

void func_8009D468(int arg0)
{
    SfxOverride sp10;
    int var_a2;
    D_800F4538_unk1864* s0;
    vs_ShpModel* temp_s1 = vs_battle_shpModels[arg0];

    if (temp_s1 != NULL) {
        temp_s1->unk0.unk2C = 0x1000;
        temp_s1->unk0.unk2E = 0x1000;
        temp_s1->unk0.unk30 = 0x1000;
        temp_s1->unk17FC = -2;
        temp_s1->unk0.unk11 = 0;
        temp_s1->unk5C8 = 0;
        temp_s1->unk0.unk18 = 0;
        *(int*)&temp_s1->unk0.unk24 = 0;
        *(int*)&temp_s1->unk0.unk28 = 0;
        temp_s1->unk0.unk1A = 0;
        temp_s1->unk0.unk16 = 0;
        temp_s1->unk0.unk14 = 0;
        temp_s1->unk0.unkA_0 = 0;
        temp_s1->unk5AC_0 = 0;
        temp_s1->unk0.unkB_0 = 0;
        temp_s1->unk0.unkB_4 = 0;
        func_8009FD38(temp_s1);
        if (D_800F2450[D_800E8F2C] != 0) {
            func_800AB098(temp_s1, 0, 0);
            func_800AB098(temp_s1, 1, 0);
        }
        temp_s1->unk1802[0] = 0;
        temp_s1->unk180C[0].unk0_0 = 0;
        temp_s1->unk5AC_21 = 0;
        temp_s1->unk180C[1].unk0_0 = 0;
        temp_s1->unk5AC_22 = 0;
        setActorLightColor(arg0, NULL);
        if (temp_s1->unk17FD == 1) {
            temp_s1->unk17FD = 0;
        }
        temp_s1->unk0.unk9_7 = 1;
        sp10.mode = sfxOverrideOff;
        setActorsSfxOverride(arg0, &sp10);
        temp_s1->unk5BE = 4;
        temp_s1->unk17FF = 0;
        temp_s1->unk0.unk64.unk0 = 0;
        temp_s1->unk1860 = 0;
        temp_s1->unk0.unkC_0 = 0;
        temp_s1->unk0.unkC_4 = 0;
        temp_s1->unk0.unkA_3 = 0;
        temp_s1->unk0.unk9_6 = 0;
        temp_s1->unk5AC_3 = 0;
        temp_s1->unk0.unk9_0 = 0;
        var_a2 = 0x62;
        if (arg0 == 0) {
            var_a2 = 1;
        }
        vs_battle_setActorAnimation(arg0, var_a2, 0, 0);
        temp_s1->unk6E0 = 0;
        temp_s1->unk6EC = 0;
        temp_s1->unk6EE = 0;
        temp_s1->unk6EF = 0;
        temp_s1->unk1846 = 0;
        temp_s1->inactive = 0;
        temp_s1->unk0.disabled = 1;
        temp_s1->unk0.visible = 1;
        temp_s1->unk0.animated = 1;
        temp_s1->unk5AC_15 = 0;
        s0 = &temp_s1->unk1864;
        memset(s0, 0, sizeof *s0);
        s0->unkC = temp_s1->shadowRadiusExpandRate;
        s0->unkE = temp_s1->shadowRadiusShrinkRate;
        memset(&temp_s1->unk1848, 0, sizeof temp_s1->unk1848);
    }
}

void func_8009D6F4(void)
{
    int i;

    for (i = 0; i < 17; ++i) {
        vs_ShpModel* actor = vs_battle_shpModels[i];
        if (actor == NULL) {
            continue;
        }

        if (actor->unk5AC_3) {
            actor->unk5AC_3 = 0;
        }

        actor->unk0.unk11 = 0;
        actor->unk5AC_20 = 0;
        actor->unk0.unkC_0 = 0;
        actor->unk0.unkC_4 = 0;
        actor->unk0.unkA_3 = 0;
        actor->unk0.unk9_6 = 0;
        actor->unk5AC_15 = 0;
        actor->unk0.unkA_0 = 0;
        memset(&actor->unk1848, 0, sizeof actor->unk1848);
    }
}

/**
 * Starts or stops a slight swaying of an actor.
 * @param amplitude Sway angle at its peak, in 1/4096 of a full turn, 0 to stop.
 */
void setActorSway(int actorSlot, int amplitude)
{
    vs_ShpModel* temp_a2 = vs_battle_shpModels[actorSlot];
    if (temp_a2 != NULL) {
        if (amplitude == 0) {
            temp_a2->unk5AC_21 = 0;
        } else {
            temp_a2->unk1802[0] = 0;
            temp_a2->unk5AC_21 = 1;
            temp_a2->unk1802[1] = amplitude * 2;
            temp_a2->unk5AC_22 = 0;
        }
    }
}

void func_8009D854(int arg0)
{
    if (vs_battle_shpModels[arg0] != NULL) {
        vs_battle_shpModels[arg0]->unk5AC_18 = 1;
    }
}

void func_8009D88C(int arg0)
{
    int i;
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (temp_a0 == NULL) {
        return;
    }

    for (i = 0; i < 2; ++i) {
        vs_WepModel* model = vs_battle_wepModels[temp_a0->unk0.unkF * 2 + i];
        if ((model != NULL) && (model->unkD != 0)) {
            if (model->unk8_4) {
                model->unk11 = 0x40;
                model->unk12 = 0x40;
            } else {
                model->unk11 = 0;
                model->unk12 = 0;
            }
            model->unk13 = 0;
        }
    }
}

void func_8009D934(int arg0, int arg1, int arg2)
{
    int var_s2;
    int temp_s1;

    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (temp_s0 == NULL) {
        return;
    }

    if (arg2 == 2) {
        int i;
        temp_s0->unk0.weaponDrawn = arg1;

        for (i = 0; i < 2; ++i) {
            vs_WepModel* temp_v1 = vs_battle_wepModels[arg0 * 2 + i];
            if (temp_v1 != NULL) {
                if (arg1 != 0) {
                    temp_v1->unk11 = 0x40;
                    temp_v1->unk12 = 0x40;
                    temp_v1->unk8_4 = 1;
                } else {
                    temp_v1->unk11 = 0;
                    temp_v1->unk12 = 0;
                    temp_v1->unk8_4 = 0;
                }
            }
        }
        return;
    }

    var_s2 = 5;

    if (arg2 != 0) {
        var_s2 = 16;
        temp_s1 = weaponCategorySfx[temp_s0->unk5B1];
    } else {
        temp_s1 = D_800E909C[temp_s0->unk5B1];
    }

    if (getEventState() == eventRunning) {
        temp_s0->unk0.weaponDrawn = arg1;
        vs_battle_setActorAnimation(arg0, 1, 0, 16);
        return;
    }

    if (arg1 != temp_s0->unk0.weaponDrawn) {
        if (arg1 == 0) {

            if (temp_s0->unk6E6 == 0) {
                func_800AE6C0(temp_s0, temp_s1 + 1, 0);
            }

            vs_battle_setActorAnimation(arg0, (arg2 * 2) + 10, 0, var_s2);

            temp_s0->unk5AC_20 = 1;
            temp_s0->unk0.weaponDrawn = 0;

            queueActorAnimation(arg0, 1, 16, 0);
        } else {

            if (temp_s0->unk6E6 == 0) {
                func_800AE6C0(temp_s0, (int)temp_s1, 0);
            }

            temp_s0->unk0.weaponDrawn = arg1;

            vs_battle_setActorAnimation(arg0, (arg2 * 2) + 9, 0, var_s2);

            temp_s0->unk5AC_20 = 1;

            queueActorAnimation(arg0, 1, 16, 0);
        }
    }
}

// Plays the sound of an actor drawing (sheathe = 0) or sheathing (sheathe = 1) its weapon
void playWeaponSfx(int actor, int sheathe)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[actor];
    if (temp_a0 != NULL) {
        func_800AE6C0(temp_a0, weaponCategorySfx[temp_a0->unk5B1] + sheathe, 0);
    }
}

/**
 * Cancels the movement command of an actor and clears its movement state.
 * @param actorSlot Actor slot.
 */
void cancelActorMotion(int actorSlot)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    if (actor != NULL) {
        resetActorMotionState(actorSlot);
        actor->unk0.unk1A = 0;
        actor->unk0.unk18 = 0;
        *(int*)&actor->unk0.unk34 = 0;
    }
}

/**
 * Clears the flags and phase that the movement code keeps for an actor.
 * @param actorSlot Actor slot.
 */
void resetActorMotionState(int actorSlot)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];

    if (actor == NULL) {
        return;
    }

    actor->unk0.unk11 = 0;
    actor->unk0.unkA_0 = 0;
    actor->unk5AC_20 = 0;
    actor->unk0.unkB_4 = 0;
    actor->unk0.unkA_3 = 0;
    actor->unk0.unk9_6 = 0;
}

void func_8009DD00(int arg0, SVECTOR* arg1, int arg2)
{
    int _[2];
    vs_ShpModel* temp_s0;
    int temp_v0;
    int var_a1;

    temp_s0 = vs_battle_shpModels[arg0];
    if (temp_s0 != NULL) {
        temp_s0->unk0.unk3E = getRelativeYawToTarget(temp_s0, arg1);
        temp_s0->unk0.unk18 = 0xA;
        if (temp_s0->unk63C >= 0x81U) {
            temp_s0->unk0.unk18 = 0x14;
        }

        temp_v0 = getPitchToTarget(temp_s0, arg1);

        if (temp_v0 >= -0xE4) {
            var_a1 = 0x49;
            if (temp_v0 >= 0xAC) {
                var_a1 = 0x4A;
                if ((temp_v0 >= 0x301) && (arg2 == 0) && (temp_s0->unk6E6 == 0x28)) {
                    var_a1 = 0x4E;
                }
            }
        } else {
            var_a1 = 0x48;
        }

        vs_battle_setActorAnimation(arg0, var_a1, 0, 6);
        func_8009FD38(temp_s0);
    }
}

void func_8009DDF4(int arg0, SVECTOR* arg1)
{
    UNUSED int _[3];
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (temp_s0->unk0.weaponDrawn
        && ((temp_s0->unk0.unkF == 0)
            || (!temp_s0->unk0.unkA_5 && !temp_s0->unk0.unkA_6
                && ((temp_s0->unk0.unkA_0 != 2)) && (temp_s0->unk0.unkA_0 != 3)))) {
        int var_s1;
        int var_a1;
        int temp_v0;

        if (temp_s0->unk63C < 0x80) {
            temp_s0->unk0.unk3E = getRelativeYawToTarget(temp_s0, arg1);
            temp_s0->unk0.unk18 = 4;
            var_s1 = 8;
        } else {
            var_s1 = 4;
        }

        temp_v0 = getPitchToTarget(temp_s0, arg1);
        var_a1 = 0x4F;

        if (temp_v0 >= -0xE4) {
            var_a1 = 0x50;
            if (temp_v0 >= 0xAC) {
                var_a1 = 0x51;
            }
        }

        vs_battle_setActorAnimation(arg0, var_a1, 0, var_s1);
        func_8009FD38(temp_s0);
    }

    if (temp_s0->unk0.unkF == 0) {
        if (temp_s0->unk0.unkA_0 != 3) {
            temp_s0->unk0.unkA_0 = 0;
        }
        temp_s0->unk0.unk11 = 0;
    }
}

void func_8009DF3C(int arg0, int arg1)
{
    u_short* frames[2];
    vs_ShpModel* temp_s2 = vs_battle_shpModels[arg0];

    int var_s0 = 0;
    int var_s1 = 0;

    if (temp_s2->unk0.unkF == 0) {
        return;
    }

    switch (arg1) {
    case actorPoseNone:
        var_s0 = 6;
        break;
    case actorPoseDormant:
        var_s0 = 0xC6;
        break;
    case actorPoseDormantAlt:
        var_s0 = 0xC8;
        break;
    case actorPoseRouse:
        var_s0 = temp_s2->animationId;
        if ((var_s0 != 0xC6) && (var_s0 != 0xC8)) {
            return;
        }
        ++var_s0;
        var_s1 = 8;
        func_800AD494(temp_s2, var_s0, frames);

        if (frames[0] == NULL) {
            var_s0 = 6;
            var_s1 = 0x10;
        }
        break;
    }

    vs_battle_setActorAnimation(arg0, var_s0, 0, var_s1);
    if (arg1 < actorPoseRouse) {
        vs_main_memcpy(&temp_s2->unk704, &temp_s2->unkC54, sizeof temp_s2->unk704);
    }
}

void func_8009E070(int arg0, SVECTOR* arg1, int arg2)
{
    int var_s1;
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    switch (arg2) {
    case 1:
    case 2:
    case 3:
    case 4:
        var_s1 = arg2 + 0x5F;
        break;
    case 5:
        var_s1 = 0x1E;
        break;
    case 6:
        var_s1 = 0x1C;
        if (temp_s0->unk5AC_3) {
            var_s1 = 1;
        }

        if ((temp_s0->unk0.unkA_0 == 3) || (temp_s0->unk0.unkA_3 == 2)) {
            return;
        }
        break;
    case 7:
        var_s1 = 0x1D;
        break;
    default:
        return;
    }

    temp_s0->unk0.unk3E = getRelativeYawToTarget(temp_s0, arg1);
    temp_s0->unk0.unk18 = 0xA;
    temp_s0->unk1846 = 0;
    temp_s0->unk5AC_20 = 1;
    vs_battle_setActorAnimation(arg0, var_s1, 0, 6);
    temp_s0->unk6E0 = 0;
}

int getRelativeYawToTarget(vs_ShpModel* arg0, SVECTOR* arg1)
{
    int temp_a0;
    int temp_a1;
    int var_v1;
    int var_v0;

    if (arg1 == NULL) {
        return 0;
    }

    temp_a1 = arg1->vx - arg0->unk0.position.vx;
    temp_a0 = arg1->vz - arg0->unk0.position.vz;

    if ((temp_a1 == 0) && (temp_a0 == 0)) {
        var_v1 = arg0->unk0.facing;
    } else {
        var_v1 = (0xC00 - ratan2(temp_a0, temp_a1)) & 0xFFF;
    }

    var_v1 -= arg0->unk0.facing;

    if (var_v1 >= 0x801) {
        var_v0 = var_v1 - 0x1000;
    } else {
        var_v0 = var_v1;
        if (var_v1 < -0x800) {
            var_v0 = var_v1 + 0x1000;
        }
    }

    return var_v0;
}

static int getPitchToTarget(vs_ShpModel* arg0, SVECTOR* arg1)
{
    SVECTOR sp10;
    int var_s0;
    int var_v1;

    if (arg1 == NULL) {
        return 0;
    }

    var_s0 = arg1->vx - arg0->unk0.position.vx;
    var_s0 = var_s0 * var_s0;
    var_v1 = arg1->vz - arg0->unk0.position.vz;

    if (var_s0 < 0) {
        var_s0 = -var_s0;
    }

    var_v1 = var_v1 * var_v1;

    if (var_v1 < 0) {
        var_v1 = -var_v1;
    }

    var_s0 = SquareRoot0(var_s0 + var_v1);
    func_800A1AF8(arg0->unk0.unkF, 0, &sp10, 0);
    return ratan2(arg1->vy - sp10.vy, var_s0);
}

void func_8009E2E0(int arg0, SVECTOR* arg1, int arg2)
{
    u_char sp10[2] = { 0x55, 0x58 };
    u_char sp18[2] = { 0x57, 0x59 };
    u_short* frames;
    int angle;
    int diff;
    int anim;
    vs_ShpModel* actor = vs_battle_shpModels[arg0];

    if (actor == NULL) {
        return;
    }

    if (arg2 == 0) {
        if (arg1 != NULL) {
            int dx = arg1->vx - actor->unk0.position.vx;
            int dz = arg1->vz - actor->unk0.position.vz;

            if (dx == 0 && dz == 0) {
                angle = actor->unk0.facing;
            } else {
                angle = (0xC00 - ratan2(dz, dx)) & 0xFFF;
            }

            angle -= actor->unk0.facing;

            if (angle > ONE / 2) {
                angle -= ONE;
            } else if (angle < -ONE / 2) {
                angle += ONE;
            }

            diff = angle;
        } else {
            diff = 0;
        }

        actor->unk0.unk3E = diff;
        actor->unk0.unk18 = 10;

        if (actor->unk63C > 0x80) {
            actor->unk0.unk18 = 20;
        }
    }

    anim = sp10[arg2];

    if (actor->unk0.weaponDrawn) {
        anim += 100;
    }

    func_800AD494(actor, anim, &frames);

    if (frames == NULL) {
        anim = sp18[arg2];
        if (actor->unk0.weaponDrawn) {
            anim += 100;
        }
    }

    vs_battle_setActorAnimation(arg0, anim, 0, 6);
    func_8009FD38(actor);
}

int func_8009E480(void)
{
    if (vs_battle_shpModels[0]->animationId == 0x63) {
        return 1;
    }
    return vs_battle_shpModels[0]->animationId == 0xC7;
}

int func_8009E4B0(int arg0)
{
    vs_ShpModel* temp_a1 = vs_battle_shpModels[arg0];

    if (temp_a1 == NULL) {
        if (vs_battle_cubes[arg0] == NULL) {
            return -1;
        }
        return 0;
    }

    if ((temp_a1->unk0.unk9_0 != 0) && (temp_a1->unk0.unk9_0 != 5)
        && (temp_a1->unk0.unk9_0 != 11)) {
        return 1;
    }

    if (!temp_a1->unkC54.unk548_16) {
        int temp_a0 = temp_a1->animationId;
        if (temp_a0 >= 100) {
            temp_a0 -= 100;

            if ((temp_a0 - 9) < 4U) {
                return 1;
            }

            if (temp_a0 == 0x1C) {
                return 1;
            }

            if ((temp_a0 - 0x62) < 4U) {
                return 0;
            }
            if (temp_a0 >= 0x40) {
                return 1;
            }
            temp_a1 = vs_battle_shpModels[arg0];
            return 0;
        }

        if (temp_a0 == 0x1C) {
            return 1;
        }
        if (temp_a0 == 0x3B) {
            return 1;
        }
        if ((temp_a0 - 0x40) < 7U) {
            return 1;
        }
        if ((temp_a0 - 0x55) < 7U) {
            return 1;
        }
        if (temp_a0 == 0x5E) {
            return 1;
        }
    }
    return 0;
}

void func_8009E5C4(int actorSlot)
{
    if ((vs_battle_shpModels[actorSlot]->animationId != 0x63)
        && (vs_battle_shpModels[actorSlot]->animationId != 0xC7)) {
        func_8009E700(actorSlot, 1);
    }
}

void func_8009E614(int arg0) { func_8009E700(arg0, 6); }

void func_8009E634(vs_ShpModel* arg0)
{
    int temp_v1_2;
    int var_a0;
    int var_a2;
    int var_a3;

    var_a0 = 1;

    if (arg0->unk0.unkF == 0) {
        if ((arg0->animationId - 0x4F) >= 4U) {
            if (((arg0->animationId - 0x47) >= 4U) && (arg0->animationId != 0x4C)) {
                return;
            }
        } else {
            var_a0 = 2;
        }

        temp_v1_2 = arg0->unk0.facing + 0x200;
        temp_v1_2 &= 0xFFF;
        temp_v1_2 /= 1024;

        var_a2 = 0;
        var_a3 = 0;

        if (temp_v1_2 < 2) {
            var_a0 = -var_a0;
        }

        if (temp_v1_2 & 1) {
            var_a2 = var_a0;
        } else {
            var_a3 = var_a0;
        }

        func_800E4C28(
            arg0->unk0.currentTile.x + var_a2, arg0->unk0.currentTile.z + var_a3);
    }
}

void func_8009E700(int actorSlot, int animation)
{
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    int baseAnimation;
    int distance;

    if (actor == NULL) {
        Cube* object = vs_battle_cubes[actorSlot];

        if (object != NULL && (object->unk0.unk1A == 0xF9 || object->unk0.unk1A == 0xFF)
            && object->cubeState.animFrame == 0) {
            object->unk0.unk1A = 0;
        }

        return;
    }

    if (actor->animationId == 198 || actor->animationId == 200) {
        return;
    }

    if (actor->unk0.unkF == 0 && actor->unk0.unkA_3 == 1 && !actor->unk0.unk9_6) {
        return;
    }

    if (actor->unk0.unkA_0 >= 2 || actor->unk0.unkB_4 == 2 || actor->unk0.unkB_4 == 5) {
        goto resetState;
    }

    if (actor->unk0.unkB_0 == 3) {
        func_800A2C48(actor);
    } else if (actor->unk0.unkB_0 != 0) {
        goto resetState;
    }

    if (actor->unk0.unkA_3 == 2) {
        if (actor->unk0.unk18 != 0 || actor->unk0.unk1A != 0) {
            actor->unk0.unk1A = 0;
            actor->unk0.unk18 = 0;
            addVector(&actor->unk0.position, &actor->unk0.unk34);
            actor->unk0.facing += actor->unk0.unk3E;
        }

        goto resetState;
    }

    if (actor->unk0.unk9_0 != 0) {
        goto resetState;
    }

    baseAnimation = actor->animationId;

    if (baseAnimation > 100) {
        baseAnimation -= 100;
    }

    if (baseAnimation == 98) {
        goto resetState;
    }

    distance = 1;

    if (actor->unk0.unkF == 0) {
        int reactionAnimation = actor->animationId;

        if ((reactionAnimation >= 79 && reactionAnimation <= 82)
            || (reactionAnimation >= 71 && reactionAnimation <= 74)
            || reactionAnimation == 76) {
            int direction;
            int tileDx;
            int tileDz;

            if (reactionAnimation >= 79 && reactionAnimation <= 82) {
                distance = 2;
            }

            direction = actor->unk0.facing + ONE / 8;
            direction &= 0xFFF;
            direction /= ONE / 4;
            tileDx = 0;
            tileDz = 0;

            if (direction < 2) {
                distance = -distance;
            }

            if (direction & 1) {
                tileDx = distance;
            } else {
                tileDz = distance;
            }

            func_800E4C28(
                actor->unk0.currentTile.x + tileDx, actor->unk0.currentTile.z + tileDz);
        }
    }

    if (actor->unk5AC_3) {
        vs_battle_setActorAnimation(actor->unk0.unkF, 75, 0, 12);
    } else {
        vs_battle_setActorAnimation(actorSlot, animation, 0, 16);
        actor->unk1846 = 0;
    }

resetState:
    if (actor->unk0.unkA_3 != 2) {
        actor->unk0.unkA_3 = 0;
    }

    actor->unk5C8 = 0;
    actor->unk0.unk18 = 0;
    actor->unk0.unk1A = 0;
    actor->unk0.unk9_6 = 0;
    func_800A0ABC(actorSlot);
}

void func_8009EA14(int arg0, SVECTOR* arg1)
{
    SVECTOR sp10;
    vs_ShpModel* temp_s1;
    int temp_a0;
    int temp_a1;
    int var_s0;
    int temp_v1;
    int temp_v1_2;
    int var_s4;
    int var_v1;
    int var_v1_2;
    u_int var_v0;

    // var_s4 = saved_reg_s4;

    temp_s1 = vs_battle_shpModels[arg0];

    if (temp_s1 != NULL) {

        var_s0 = 0x5B;

        if (!(temp_s1->unk5AC_3)) {
            if (arg0 == 0) {

                var_v1 = 0;

                if (arg1 != NULL) {

                    var_s0 = arg1->vx - temp_s1->unk0.position.vx;
                    var_s0 *= var_s0;
                    temp_v1 = arg1->vz - temp_s1->unk0.position.vz;

                    if (var_s0 < 0) {
                        var_s0 = -var_s0;
                    }

                    var_v1_2 = temp_v1 * temp_v1;

                    if (var_v1_2 < 0) {
                        var_v1_2 = -var_v1_2;
                    }

                    var_s0 = SquareRoot0(var_s0 + var_v1_2);
                    func_800A1AF8(temp_s1->unk0.unkF, 0, &sp10, 0);
                    var_v1 = ratan2(arg1->vy - sp10.vy, var_s0);
                }

                var_s0 = 0x45;

                if (var_v1 >= -0xE4) {
                    var_s0 = 0x44;
                    if (var_v1 < 0xAC) {
                        goto block_11;
                    }
                }
            } else {
            block_11:
                temp_v1_2 = 0;

                if (arg1 != NULL) {

                    temp_a1 = arg1->vx - temp_s1->unk0.position.vx;
                    temp_a0 = arg1->vz - temp_s1->unk0.position.vz;

                    if ((temp_a1 == 0) && (temp_a0 == 0)) {
                        temp_v1_2 = temp_s1->unk0.facing;
                    } else {
                        temp_v1_2 = (0xC00 - ratan2(temp_a0, temp_a1)) & 0xFFF;
                    }

                    temp_v1_2 = temp_v1_2 - temp_s1->unk0.facing;

                    if (temp_v1_2 > 0x800) {
                        temp_v1_2 = temp_v1_2 - 0x1000;
                    } else {
                        if (temp_v1_2 < -0x800) {
                            temp_v1_2 = temp_v1_2 + 0x1000;
                        }
                    }
                }

                var_v0 = temp_v1_2 + 0x200;
                var_s0 = 0x40;

                if (var_v0 >= 0x801) {
                    var_s0 = 0x42;
                }
            }
        }

        if (temp_s1->unk0.unkA_3 == 2) {
            if (temp_s1->unk0.unkC_0) {
                func_8008C49C(temp_s1->unk0.unkC_0 - 2, -1);
                temp_s1->unk0.unkC_0 = 0;
            }
            var_s0 = 0x3B;
        } else {
            if (temp_s1->unk0.unkB_0 == 3) {
                func_800A2C48(temp_s1);
            }
            temp_s1->unk0.unk18 = 0;
            if (temp_s1->unk0.unkF == 0) {
                temp_s1->unk0.unk11 = 0;
                temp_s1->unk0.unkA_3 = 0;
                temp_s1->unk0.unk9_6 = 0;
                temp_s1->unk0.unkA_0 = 0;
                var_s4 = 0;
            } else {
                var_s4 = 8;
            }
        }
        func_800A525C(temp_s1);
        temp_s1->unk6E3 = 0xFF;
        vs_battle_setActorAnimation(arg0, var_s0, 0, var_s4);
        func_8009FD38(temp_s1);
    }
}

void func_8009EC9C(int arg0, SVECTOR* arg1, int arg2, int arg3)
{
    SVECTOR sp10;
    int dx;
    int dz;
    int z;
    int zz;
    int dist;
    int pitch;
    int angle;
    int turn;
    int anim;
    vs_ShpModel* actor = vs_battle_shpModels[arg0];

    if (actor == NULL) {
        return;
    }

    anim = D_800E8E80[arg2] * 6 + 0xCA;

    if (arg1 == NULL) {
        pitch = 0;
    } else {
        dist = arg1->vx - actor->unk0.position.vx;
        dist = dist * dist;
        z = arg1->vz - actor->unk0.position.vz;

        if (dist < 0) {
            dist = -dist;
        }

        zz = z * z;

        if (zz < 0) {
            zz = -zz;
        }

        dist = SquareRoot0(dist + zz);
        func_800A1AF8(actor->unk0.unkF, 0, &sp10, 0);
        pitch = ratan2(arg1->vy - sp10.vy, dist);
    }

    if (pitch >= -0xE4) {
        if (pitch >= 0xAC) {
            anim += 4;
        } else {
            anim += 2;
        }
    }

    if (arg3 == 1) {
        D_800F49D8 = arg3;
    }

    D_800F49D8 ^= 1;
    anim += D_800F49D8;

    if (arg1 == NULL) {
        turn = 0;
    } else {
        dx = arg1->vx - actor->unk0.position.vx;
        dz = arg1->vz - actor->unk0.position.vz;

        if ((dx == 0) && (dz == 0)) {
            angle = actor->unk0.facing;
        } else {
            angle = (ONE * 3 / 4 - ratan2(dz, dx)) & 0xFFF;
        }

        angle -= actor->unk0.facing;

        if (angle > ONE / 2) {
            angle -= ONE;
        } else if (angle < -ONE / 2) {
            angle += ONE;
        }
        turn = angle;
    }

    actor->unk0.unk3E = turn;
    actor->unk0.unk18 = 0xA;
    vs_battle_setActorAnimation(arg0, anim, 0, 8);
}

void func_8009EE9C(int arg0, SVECTOR* arg1, int arg2)
{
    UNUSED int _[3];
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (temp_s0->unk0.weaponDrawn
        && ((temp_s0->unk0.unkF == 0)
            || (!temp_s0->unk0.unkA_5 && !temp_s0->unk0.unkA_6
                && (temp_s0->unk0.unkA_0 != 2) && (temp_s0->unk0.unkA_0 != 3)))) {
        int temp_v0;
        int var_a1;
        int var_s1;

        if (temp_s0->unk63C < 0x80) {
            temp_s0->unk0.unk3E = getRelativeYawToTarget(temp_s0, arg1);
            temp_s0->unk0.unk18 = 4;
            var_s1 = 8;
        } else {
            var_s1 = 4;
        }

        temp_v0 = getPitchToTarget(temp_s0, arg1);
        var_a1 = 0x4F;

        if (temp_v0 >= -0xE4) {
            var_a1 = 0x50;
            if (temp_v0 >= 0xAC) {
                var_a1 = 0x51;
            }
        }

        vs_battle_setActorAnimation(arg0, var_a1, 0, var_s1);
        func_8009FD38(temp_s0);
    }

    if (temp_s0->unk0.unkF == 0) {
        if (temp_s0->unk0.unkA_0 != 3) {
            temp_s0->unk0.unkA_0 = 0;
        }
        temp_s0->unk0.unk11 = 0;
    }

    func_8006C84C(arg0);
}

void func_8009EFEC(int actorSlot, SVECTOR* target, int mode)
{
    u_short* found;
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];
    int value;

    if (mode == 0) {
        int facingDelta;

        if (target != NULL) {
            int dx = target->vx - actor->unk0.position.vx;
            int dz = target->vz - actor->unk0.position.vz;
            int angle = (dx == 0 && dz == 0) ? actor->unk0.facing
                                             : (ONE * 3 / 4 - ratan2(dz, dx)) & 0xFFF;

            angle -= actor->unk0.facing;

            if (angle > ONE / 2) {
                angle -= ONE;
            } else if (angle < -ONE / 2) {
                angle += ONE;
            }

            facingDelta = angle;
        } else {
            facingDelta = 0;
        }

        actor->unk0.unk3E = facingDelta;
        actor->unk0.unk18 = 10;

        if (actor->unk63C >= 0x80) {
            actor->unk0.unk18 = 20;
        }

        func_800AD494(actor, 0xBF, &found);
        value = 0xBF;

        if (found == NULL) {
            value = 0xC1;
        }

        vs_battle_setActorAnimation(actorSlot, value, 0, 8);
        func_8009FD38(actor);
    } else if (mode == 1) {
        func_800AD494(actor, 0xFF, &found);

        if (found == NULL) {
            vs_ShpModel* fallbackActor = vs_battle_shpModels[actorSlot];

            if (fallbackActor != NULL) {
                int pitch;
                int reactionAnimation;

                fallbackActor->unk0.unk3E = getRelativeYawToTarget(fallbackActor, target);
                fallbackActor->unk0.unk18 = 10;

                if (fallbackActor->unk63C > 0x80) {
                    fallbackActor->unk0.unk18 = 20;
                }

                pitch = getPitchToTarget(fallbackActor, target);
                reactionAnimation = 0x48;

                if (pitch >= -228) {
                    reactionAnimation = 0x49;

                    if (pitch >= 172) {
                        reactionAnimation = 0x4A;
                    }
                }

                vs_battle_setActorAnimation(actorSlot, reactionAnimation, 0, 6);
                func_8009FD38(fallbackActor);
            }
        } else {
            SVECTOR origin;
            int verticalAngle = 0;

            if (target != NULL) {
                value = target->vx - actor->unk0.position.vx;
                value = value * value;
                verticalAngle = target->vz - actor->unk0.position.vz;

                if (value < 0) {
                    value = -value;
                }

                verticalAngle = verticalAngle * verticalAngle;

                if (verticalAngle < 0) {
                    verticalAngle = -verticalAngle;
                }

                value = SquareRoot0(value + verticalAngle);
                func_800A1AF8(actor->unk0.unkF, 0, &origin, 0);
                verticalAngle = ratan2(target->vy - origin.vy, value);
            }

            if (verticalAngle < -228) {
                D_800F49E4 = 0;
            } else if (verticalAngle >= 172) {
                D_800F49E4 = 2;
            } else {
                D_800F49E4 = 1;
            }

            vs_battle_setActorAnimation(actorSlot, 0xFF, 0, 8);
        }
    }
}

void func_8009F298(int arg0, SVECTOR* arg1, int arg2)
{
    u_short* frames;

    func_8009EFEC(arg0, arg1, arg2);
    if (arg2 == 1) {
        func_800AD494(vs_battle_shpModels[arg0], 0xFE, &frames);

        if (frames != NULL) {
            queueActorAnimation((int)arg0, 0xFE, 8, 0);
        }
    }
}

void startActorDeath(int actorSlot, void* context, int animate)
{
    u_short* found;
    vs_ShpModel* actor = vs_battle_shpModels[actorSlot];

    if (actor != NULL) {
        if (actor->unk0.unkA_0 || actor->unk0.unkA_5 || actor->unk0.unkA_3 == 2) {
            if (actor->unk0.unkC_0) {
                func_8008C49C(actor->unk0.unkC_0 - 2, -1);
                actor->unk0.unkC_0 = 0;
            }

            actor->unk0.unk1A = 0;
            actor->unk0.unk34.vx = 0;
            actor->unk0.unk34.vz = 0;

            if (actor->unk0.unkF != 0 || actor->unk0.unkA_0 != 3
                || actor->unk0.unk34.vy <= 0) {
                actor->unk0.unk34.vy = -6;
            }

            actor->unk181A = 0;
            actor->unk0.unkA_0 = 3;
        }

        if (animate != 0) {
            int animationId = 0x46;

            if (actor->unk5AC_3) {
                animationId = 0x3A;
            }

            func_800AD494(actor, 0xAB, &found);

            if (found != NULL && actor->unk0.unkA_0 == 0) {
                animationId = 0x47;
            }

            vs_battle_setActorAnimation(actorSlot, animationId, 0, 6);
            func_8009FD38(actor);
            actor->unk0.unk9_0 = 1;
        } else {
            actor->unk0.unk9_0 = 2;
        }

        if (actor->unk17FD >= 2) {
            startActorDeath(actor->unk17FD, context, animate);
        }
    } else {
        Cube* object = vs_battle_cubes[actorSlot];

        if (object != NULL) {
            object->unk0.unk1A = 0xF7;
            object->cubeState.animFrame = 0;
            func_800AE7D8(object, 50, 0);
        }
    }
}

void func_8009F530(int actorSlot)
{
    vs_ShpModel* temp_v0_2;
    int temp_s4;
    int temp_v0;
    int i;
    Cube* temp_s0 = vs_battle_cubes[actorSlot];

    temp_s0->cubeState.isDestroyed = 1;
    temp_s4 = func_800A91DC(temp_s0->unk0.currentTile.x, temp_s0->unk0.currentTile.z, 0);
    temp_v0 = func_8009F794(temp_s0);

    if (temp_v0 != -1) {
        Cube* temp_s1 = vs_battle_cubes[temp_v0];
        temp_s1->unk0.unk34.vy = 0;
        temp_s1->unk0.unk1A = 0xFC;
        func_800E68A0(temp_s1);

        if (temp_s1->cubeState.magnetState == 2) {
            func_800E68A0(temp_s1);
        }

        for (i = 0; i < 16; ++i) {
            temp_s0 = vs_battle_cubes[i];
            if ((temp_s0 != NULL) && (temp_s0 != temp_s1) && !(temp_s0->unk0.disabled)) {
                temp_s0->cubeState.carrierActorSlot = actorSlotNone;
                if ((temp_s0->unk0.unk1A == 0) && !(temp_s0->cubeState.isDestroyed)
                    && (temp_s0->unk0.unk12 == actorSlotNone)
                    && (temp_s0->unk0.currentTile.x == temp_s1->unk0.currentTile.x)) {

                    if (temp_s0->unk0.currentTile.surface
                        == temp_s1->unk0.currentTile.surface) {
                        if ((temp_s0->unk0.currentTile.z == temp_s1->unk0.currentTile.z)
                            && (temp_s0->unk0.position.vy <= temp_s1->unk0.position.vy)) {
                            temp_s0->cubeState.carrierActorSlot = temp_v0;
                        }
                    }
                }
            }
        }
    }

    i = 0;

    while ((temp_v0_2 = func_800A3C00(vs_battle_cubes[temp_s4], i))) {

        if ((temp_v0_2->unk0.unkA_0) != 3) {
            *(int*)&temp_v0_2->unk0.unk34 = 0;
            *(int*)&temp_v0_2->unk0.unk34.vz = 0;
            temp_v0_2->unk0.unkA_0 = 3;
            if (temp_v0_2->unk0.unkF != 0) {
                temp_v0_2->unk181A = 1;
                temp_v0_2->unk1814 = temp_v0_2->unk0.currentTile.x;
                temp_v0_2->unk1818 = temp_v0_2->unk0.currentTile.z;
            }
            temp_v0_2->unk0.unk11 = 4;
        }

        i = temp_v0_2->unk0.unkF + 1;
        temp_v0_2->unk0.unkA_3 = 0;
        temp_v0_2->unk0.unk9_6 = 0;
        temp_v0_2->unk5AC_28 = 0;

        if (i == 1) {
            i = 2;
        }
    }
}

int func_8009F794(Cube* arg0)
{
    Cube* other;
    int otherHeight;
    int bestHeight;
    int i;
    int bestIndex;
    vs_TilePosition tile;

    bestHeight = -0x7530;
    bestIndex = -1;
    tile = arg0->unk0.currentTile;

    for (i = 0; i < 16; ++i) {
        other = vs_battle_cubes[i];
        if ((other != NULL) && !(other->unk0.disabled) && (other->unk0.unk1A == 0)
            && !(other->cubeState.isDestroyed) && (other->unk0.unk12 == actorSlotNone)
            && VS_TILE_EQ(tile, other->unk0.currentTile)) {
            otherHeight = other->unk0.position.vy;
            if ((arg0->unk0.position.vy >= otherHeight) && (bestHeight < otherHeight)) {
                bestHeight = otherHeight;
                bestIndex = i;
            }
        }
    }
    return bestIndex;
}

int func_8009F858(int arg0)
{
    Cube* temp_a0 = vs_battle_cubes[arg0];

    if (temp_a0 == NULL) {
        return -1;
    }

    if (temp_a0->cubeState.cubeType != cubeCounter) {
        return -1;
    }

    return temp_a0->cubeState.pushesRemaining;
}

void func_8009F898(int arg0, int arg1, int arg2)
{
    vs_WepModel* model = vs_battle_wepModels[arg0 * 2];

    if (model != NULL) {
        model->unk5C0 = arg2;
        model->unk8_6 = arg1;
    }
}

int func_8009F8DC(int arg0)
{
    u_char* temp_s2;
    int temp_v0;
    int temp_s1;
    D_800F4538_unkC54* s0 = &vs_battle_shpModels[arg0]->unkC54;

    temp_s1 = s0->unk542;
    temp_s2 = s0->unk544;
    temp_v0 = func_800AD714(vs_battle_shpModels[arg0], s0, 3);
    s0->unk542 = temp_s1;
    s0->unk544 = temp_s2;
    return temp_v0;
}

void vs_battle_setActorEdgeHighlight(
    int arg0, int arg1, EdgeHighlight* arg2, CVECTOR* arg3)
{
    vs_ShpModel* temp_t0 = vs_battle_shpModels[arg0];

    if (temp_t0 != NULL) {
        temp_t0->unk17FD = arg1;
        if (arg1 != 0) {
            *(int*)&temp_t0->unk6F4 = *(int*)arg2;
            temp_t0->unk6F8 = *arg3;
        }
    }
}

void setActorsSfxOverride(int arg0, SfxOverride* arg1)
{
    int i;

    if (arg0 == -1) {
        for (i = 0; i < 17; ++i) {
            setActorSfxOverride(i, arg1);
        }
    } else {
        setActorSfxOverride(arg0, arg1);
    }
}

void setActorSfxOverride(int arg0, SfxOverride* arg1)
{
    int temp_a2;
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (temp_s0 == NULL) {
        return;
    }

    temp_a2 = arg1->mode;

    if (temp_a2 == sfxOverrideOff) {
        temp_s0->unk17E4.pan = 0;
        temp_s0->unk17E4.volume = 0;
    } else if (temp_a2 == sfxOverrideSet) {
        if (arg1->duration == 0) {
            temp_s0->unk17E4 = *arg1;
        } else {
            int sp10;
            int sp14;
            int temp_v1;

            temp_s0->unk17E8 = *arg1;
            temp_s0->unk17E4.duration = arg1->duration;
            temp_v1 = temp_s0->unk17E4.mode;

            if (temp_v1 == sfxOverrideOff) {
                getActorSfxPanVolume(arg0, &sp10, &sp14, arg0);
                temp_s0->unk17E4.pan = sp10;
                temp_s0->unk17E4.volume = sp14;
            } else if (temp_v1 == temp_a2) {
                getActorSfxPanVolume(arg0, &sp10, &sp14, arg0);
                if (temp_s0->unk17E4.pan == 0) {
                    temp_s0->unk17E4.pan = sp10;
                }
                if (temp_s0->unk17E4.volume == 0) {
                    temp_s0->unk17E4.volume = sp14;
                }
            } else if (temp_v1 == sfxOverrideMute) {
                temp_s0->unk17E4.pan = 0x80;
                temp_s0->unk17E4.volume = temp_a2;
            }
            if (arg1->pan == 0) {
                temp_s0->unk17E4.pan = 0;
            }
            if (arg1->volume == 0) {
                temp_s0->unk17E4.volume = 0;
            }
        }
    }
    temp_s0->unk17E4.mode = arg1->mode;
}

void func_8009FB64(VECTOR* arg0)
{
    int i;
    VECTOR* scale = &D_800F2458.scale;

    *scale = *arg0;

    for (i = 0; i < 17; ++i) {
        if (vs_battle_shpModels[i] != NULL) {
            vs_battle_shpModels[i]->unk183C = D_800F2458.scale.vx;
        }
    }
}

int setActorMoveAnimation(int arg0, int arg1)
{
    UNUSED int _[2];
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (temp_a0 == NULL) {
        return -1;
    }

    if (arg1 == -1) {
        temp_a0->unk6E5 = 0xD;
    } else {
        temp_a0->unk6E5 = arg1;
    }

    return 0;
}

int func_8009FC20(int arg0, int* arg1)
{
    UNUSED int _[2];
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (temp_a0 == NULL) {
        return -1;
    }

    *arg1 = temp_a0->unk6E5;

    return 0;
}

int setActorLook(int arg0, int arg1, SVECTOR* arg2, int arg3)
{
    UNUSED int _[2];
    vs_ShpModel* temp_s0 = vs_battle_shpModels[arg0];

    if (temp_s0 == NULL) {
        return -1;
    }

    if (findBoneIndex(arg0, 2, 3) < 0) {
        return -2;
    }

    temp_s0->unk17FC = arg1;
    if (arg2 == NULL) {
        temp_s0->unk17F4.vx = temp_s0->unk0.unk16;
        temp_s0->unk17F4.vy = temp_s0->unk0.unk14;
    } else {
        temp_s0->unk17F4 = *arg2;
    }
    if (arg3 == -1) {
        func_8009FD38(temp_s0);
    } else {
        temp_s0->unk17F4.pad = arg3;
    }
    return 0;
}

void func_8009FD38(vs_ShpModel* arg0)
{
    arg0->unk17F4.pad = 30;
    if (arg0->unk63C > 128) {
        arg0->unk17F4.pad = 20;
    }
}

int func_8009FD5C(int arg0, int arg1, int arg2)
{
    UNUSED int _[2];
    Cube* temp_t0;
    D_800F4538_unk64* var_s0;
    vs_ShpModel* temp_a3 = vs_battle_shpModels[arg0];

    if (temp_a3 != NULL) {
        var_s0 = &temp_a3->unk0.unk64;
    } else {
        temp_t0 = vs_battle_cubes[arg0];
        if (temp_t0 == NULL) {
            return -1;
        }
        var_s0 = &temp_t0->unk0.unk64;
    }

    if (var_s0->unk0 == 0) {
        var_s0->unk1 = 0;
        var_s0->unk2 = (var_s0->unk2 & 0xFC) | (arg1 & 1);
        if (temp_a3 != NULL) {
            vs_main_loadClut(temp_a3->unk1424, temp_a3->unk0.unkF + 0x16, 0, 0xA0);
        } else {
            vs_main_loadClut(temp_t0->unk12C, 0x1F, temp_t0->unk0.unkF * 16, 16);
        }
    }

    if (arg2 == -1) {
        var_s0->unk0 = 0xFF;
    } else {
        if (arg2 >= 8u) {
            return -2;
        }
        var_s0->unk0 |= 1 << (7 - arg2);
    }
    return 0;
}

int func_8009FE74(int arg0, int arg1)
{
    vs_ShpModel* temp_v0 = vs_battle_shpModels[arg0];
    u_char* a0;

    if (temp_v0 == NULL) {
        if (vs_battle_cubes[arg0] == NULL) {
            return -1;
        }
        a0 = (u_char*)vs_battle_cubes[arg0] + 0x64;
    } else {
        a0 = (u_char*)temp_v0 + 0x64;
    }

    if (arg1 == -1) {
        *a0 = 0;
    } else {
        int v1;
        if (arg1 > 7u) {
            return -2;
        }
        v1 = ((1 << (7 - arg1)) ^ 0xFF);
        *a0 &= v1;
    }
    return 0;
}

void attachActor(int arg0, int arg1, int arg2, int arg3)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (arg1 != -1) {
        if (temp_a0->unk0.unk12 != actorSlotNone) {
            if (vs_battle_shpModels[temp_a0->unk0.unk12] != NULL) {
                --vs_battle_shpModels[temp_a0->unk0.unk12]->unk5AC_4;
            }
        }
        temp_a0->unk0.unk12 = arg1;
        temp_a0->unk0.unk13 = arg2;
    }
    *(int*)&temp_a0->unk0.position.vx = 0;
    *(int*)&temp_a0->unk0.position.vz = 0;
    temp_a0->unk0.unk1A = 0;
    *(int*)&temp_a0->unk0.unk24 = 0;
    *(int*)&temp_a0->unk0.unk28 = 0;
    temp_a0->unk0.unk18 = 0;
    temp_a0->unk0.unk9_5 = 1;
}

int detachActor(int arg0, int arg1)
{
    UNUSED int _[2];

    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];
    int temp_v1 = temp_a0->unk0.unk12;

    if (temp_v1 == actorSlotNone) {
        return -2;
    }

    if ((temp_v1 > 16) || (vs_battle_shpModels[temp_v1]->unk0.nBones == 0)) {
        return -1;
    }

    temp_a0->unk0.unk9_5 = 0;
    // BUG: no return value, in practice it isn't read by the only caller.
}

int func_800A0024(int arg0, vs_ActorPosition* arg1)
{
    Cube* temp_s0;
    int var_v0_2;

    // BUG: Check performed on garbage
    if (temp_s0 == 0) {
        return -1;
    }

    temp_s0 = vs_battle_cubes[arg0];

    if (temp_s0->unk0.unk12 != actorSlotNone) {
        return -1;
    }

    if ((temp_s0->cubeState.isDestroyed)) {
        return -1;
    }

    if (temp_s0->unk0.unk1A != 0) {
        return -1;
    }

    arg1->tile = temp_s0->unk0.currentTile;
    arg1->tile.extra = temp_s0->cubeState.orientation;
    var_v0_2 =
        func_800A6EE8(&temp_s0->unk0.position, 0, 0, 0) - temp_s0->unk0.position.vy;
    if (var_v0_2 < 0) {
        var_v0_2 += 0x7F;
    }
    arg1->tile.surface = var_v0_2 >> 7;
    memcpy(&arg1->position.vx, &temp_s0->unk0.position.vx, 4);
    memcpy(&arg1->position.vz, &temp_s0->unk0.position.vz, 4);
    return 0;
}

int setCubeOrientation(int actorSlot, int orientation)
{
    Cube* obj = vs_battle_cubes[actorSlot];

    if ((obj == NULL) || (obj->cubeState.cubeType >= cubePush)) {
        return -1;
    }

    obj->cubeState.orientation = orientation;
    orientation *= 4;
    VS_SCRATCH_AT(D_1F80035C_t*, 0x35C)->rotation.vx =
        D_800E9030[orientation] * (ONE / 4);
    VS_SCRATCH_AT(D_1F80035C_t*, 0x35C)->rotation.vy =
        D_800E9030[orientation + 1] * (ONE / 4);
    VS_SCRATCH_AT(D_1F80035C_t*, 0x35C)->rotation.vz =
        D_800E9030[orientation + 2] * (ONE / 4);
    RotMatrixYXZ_gte(&VS_SCRATCH_AT(D_1F80035C_t*, 0x35C)->rotation, &obj->bones[4]);
    obj->unk0.unk18 = 0;
    *(int*)&obj->unk0.unk24 = 0;
    *(int*)&obj->unk0.unk28 = 0;
    return 0;
}

int queueActorAnimation(int arg0, int arg1, int arg2, int arg3)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (temp_a0 == NULL) {
        return -1;
    }

    temp_a0->unk6E0 = arg1;
    temp_a0->unk6E1 = arg2;
    temp_a0->unk6E2 = arg3;

    return 0;
}

int vs_battle_setActorAnimation(
    int actorSlot, int animation, UNUSED int arg2, int blendFrames)
{
    u_short* frames;
    vs_ShpModel* actor;
    int keepFlag15;
    int anim;
    void* found;

    if (animation == 0) {
        return 0;
    }

    actor = vs_battle_shpModels[actorSlot];

    if (actor == NULL) {
        return -1;
    }
    if (actor->inactive) {
        return 0;
    }

    actor->unk5AC_16 = 0;

    if (actor->unk5AC_23) {
        func_800AE47C(actor);
    }

    actor->unk5AC_23 = 0;
    keepFlag15 = 0;

    if (animation == 25 || animation == 26) {
        keepFlag15 = 1;
    }
    if (!keepFlag15) {
        actor->unk5AC_15 = 0;
    }

    actor->unk1804[0].overlay = 0;
    actor->unk1804[1].overlay = 0;
    func_800AAD4C(actorSlot, 1, 1, 1);
    func_800AC500(actor);

    if (actor->unk5AC_15 && !keepFlag15) {
        actor->unk5AC_15 = 0;
    }

    anim = animation;
    actor->unk5B0_3 = 0;

    if (anim < 100) {
        if (actor->unk0.unkA_5) {
            if (anim == 1 || anim == 6) {
                anim = 8;
            }
        } else if (actor->unk0.unkA_0 == 3) {
            if (anim == 1) {
                anim = 48;

                if (actor->unk0.unkA_6) {
                    anim = 35;
                }
            }
        } else if (actor->unk0.unkA_6) {
            if (anim == 1) {
                anim = 31;
            } else if (anim == 13) {
                anim = 32;
            }
        }
        if (actor->unk0.weaponDrawn) {
            anim += 100;
        } else if (actor->unk5AC_3) {
            if (anim == 1) {
                anim = 75;
            } else if (anim == 13) {
                anim = 84;

                if (actor->animationId == anim) {
                    return 0;
                }
            } else if (anim == 84) {
                if (actor->animationId == anim) {
                    return 0;
                }
            }
        }
    }

    actor->unk5AC_20 = 0;

    if (!actor->unk0.weaponDrawn && (anim == 36 || anim == 39)) {
        actor->unk0.unkA_3 = 1;
    setHeading:
        actor->unk1800 = (actor->unk0.facing + actor->unk0.unk3E) & 0xFFF;
    } else if (!actor->unk0.weaponDrawn && (anim == 41 || anim == 59)) {
        actor->unk0.unkA_3 = 2;
        goto setHeading;
    } else if (actor->unk0.unk34.vx == 0 && actor->unk0.unk34.vy == 0
               && actor->unk0.unk34.vz == 0) {
        actor->unk0.unkA_3 = 0;
        actor->unk0.unk9_6 = 0;
    }

retry:
    found = func_800AD494(actor, anim, &frames);

    if (found == 0 || frames == NULL) {
        actor->unk5AC_15 = 0;

        if (anim == 0) {
            return;
        }

        anim = 0;
        goto retry;
    }

    actor->animationId = anim;

    if (getEventState() == eventRunning || actor->unk187C != found
        || D_800F49DC != actor->unk6E3) {
        actor->unk6E3 = D_800F49DC;
        actor->unk187C = found;
        actor->unk5BC = *frames;
        func_800AD008(actor, &actor->unkC54);
        actor->unk6E0 = 0;
        func_800A06B8(actor, blendFrames);

        if (actor->unk63C >= 0x80) {
            blendFrames *= 2;
        }
        if (blendFrames >= 2) {
            actor->unk5CD = blendFrames;
            actor->unk5CC = 1;
        } else {
            actor->unk5CD = 0;
            actor->unk5CC = 0;
        }
    }

    return 0;
}

int setActorAnimationFromFrame(int arg0, int arg1, int arg2, int arg3)
{
    vs_ShpModel* temp_s0;

    int v0 = vs_battle_setActorAnimation(arg0, arg1, 0, arg2);

    if (v0 < 0) {
        return v0;
    }

    if (arg3 == 0) {
        return 0;
    }

    arg3 -= vs_gametime_vblanksPerFrame / 2;
    temp_s0 = vs_battle_shpModels[arg0];

    if (arg3 > 0) {
        temp_s0->unk5B2 = arg3;
        func_800AFA28(temp_s0, &temp_s0->unkC54, 1);
    }

    temp_s0->unk5B2 = 1;

    return 0;
}

void func_800A06B8(vs_ShpModel* arg0, int arg1)
{
    D_800F4538_unk1864* a2 = &arg0->unk1864;
    a2->unk5 = 0;
    if (arg1 == 0) {
        a2->unkC = arg0->shadowRadiusExpandRate;
        a2->unkE = arg0->shadowRadiusShrinkRate;
        a2->unk8 = 0;
    } else {
        a2->unk10 = arg0->shadowRadiusExpandRate - a2->unkC;
        a2->unk12 = arg0->shadowRadiusShrinkRate - a2->unkE;
        a2->unkA = -a2->unk8;
    }
    a2->unk4 = arg1;
    a2->unk5 = arg1;
}

int func_800A071C(int arg0, CVECTOR* arg1)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (temp_a0 != NULL) {
        arg1->r = temp_a0->unk6F2;
        arg1->g = temp_a0->unk6F1;
        arg1->b = temp_a0->unk6F0;
        return 0;
    }
    return -1;
}

int func_800A0768(int arg0, CVECTOR* arg1)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (temp_a0 != NULL) {
        temp_a0->unk6F2 = arg1->r;
        temp_a0->unk6F1 = arg1->g;
        temp_a0->unk6F0 = arg1->b;
        return 0;
    }
    return -1;
}

int func_800A07B4(int arg0, CVECTOR* arg1)
{
    if (vs_battle_shpModels[arg0] == NULL) {
        return -1;
    }

    *arg1 = vs_battle_shpModels[arg0]->unk0.unk58;
    return 0;
}

int setActorLightColor(int arg0, CVECTOR* arg1)
{
    vs_ShpModel* temp_a2 = vs_battle_shpModels[arg0];

    if (temp_a2 == NULL) {
        return -1;
    }

    if (arg1 == NULL) {
        temp_a2->unk5AC_8 = 0;
    } else {
        temp_a2->unk5AC_8 = 1;
        temp_a2->unk0.unk58 = *arg1;
    }

    return 0;
}

void func_800A0870(int arg0) { D_800E8FC0 = arg0; }

void vs_battle_setActorFlags(int actorSlot, int flags)
{
    vs_ShpModel* temp_t0 = vs_battle_shpModels[actorSlot];

    if (temp_t0 == NULL) {
        Cube* temp_a0 = vs_battle_cubes[actorSlot];
        if (temp_a0 != NULL) {
            temp_a0->unk0.disabled = (flags & 1) ^ 1;
            temp_a0->unk0.visible = flags >> 1;
        }
    } else {
        vs_WepModel* model;
        int new_var;

        temp_t0->unk0.disabled = (flags & 1) ^ 1;
        temp_t0->unk0.visible = flags >> 1;
        temp_t0->unk0.animated = flags >> 2;
        temp_t0->unk0.unk9_7 = flags >> 6;

        model = vs_battle_wepModels[actorSlot * 2];
        new_var = (flags >> 11) & 1;
        if (model != NULL) {
            model->unk8_4 = new_var;
        }

        model = vs_battle_wepModels[actorSlot * 2 + 1];
        new_var = (flags >> 12) & 1;
        if (model != NULL) {
            model->unk8_4 = new_var;
        }

        if (temp_t0->unk17FD >= 2) {
            vs_battle_setActorFlags(temp_t0->unk17FD, flags);
        }
    }
}

void setActorInactiveFlag(int actorSlot, int inactive)
{
    if (vs_battle_shpModels[actorSlot] != NULL) {
        vs_battle_shpModels[actorSlot]->inactive = inactive;
    }
}

void func_800A0A1C(int arg0, int arg1)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];
    if (vs_battle_shpModels[arg0] != NULL) {
        temp_a0->unk5AC_9 = arg1;
        temp_a0->unk5AC_11 = arg1 >> 1;
    }
}

int func_800A0A74(int arg0)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];
    if (temp_a0 != NULL) {
        int var_v1 = temp_a0->unk5AC_9;
        if ((temp_a0->unk5AC_11)) {
            var_v1 |= 2;
        }
        return var_v1;
    }
}

void func_800A0ABC(int arg0)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];
    if (temp_a0 != NULL) {
        temp_a0->unk1840 = 0;
        temp_a0->unk1846 = 0;
        temp_a0->unk5AC_15 = 0;
    }
}

void func_800A0AFC(int arg0, int arg1, int arg2)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];
    if (temp_a0 != NULL) {
        temp_a0->unk5BA = arg1 / ONE;
        temp_a0->unk5B9 = arg2 / ONE;
        if (arg1 >= arg2) {
            temp_a0->unk5B9 = 0xFF;
        }
    }
}

void func_800A0B5C(int arg0, int arg1, int arg2)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];

    if (temp_a0 == NULL) {
        return;
    }

    if (arg1 < 0) {
        arg1 = 1;
    }
    temp_a0->unk5C2 = arg1;

    if (arg2 < 0) {
        arg2 = 1;
    }
    temp_a0->unk5C0 = arg2;
}

void func_800A0BA0(int arg0, int* arg1, int* arg2)
{
    vs_ShpModel* temp_a0 = vs_battle_shpModels[arg0];
    if (temp_a0 != 0) {
        *arg1 = temp_a0->unk5C2;
        *arg2 = temp_a0->unk5C0;
    }
}

u_int vs_battle_getActorFlags(int actorSlot)
{
    vs_ShpModel* temp_a1 = vs_battle_shpModels[actorSlot];

    D_800F49E0 = 0;

    if (temp_a1 == NULL) {
        Cube* temp_v1 = vs_battle_cubes[actorSlot];
        if (temp_v1 != NULL) {
            if (!(temp_v1->unk0.disabled)) {
                D_800F49E0 = 1;
            }
            if (temp_v1->unk0.visible) {
                D_800F49E0 |= 2;
            }
        }
    } else {
        D_800F49E0 = 0x8000;
        if (!(temp_a1->unk0.disabled)) {
            D_800F49E0 = 0x8001;
        }
        if (temp_a1->unk0.visible) {
            D_800F49E0 |= 2;
        }
        if (temp_a1->unk0.animated) {
            D_800F49E0 |= 4;
        }
        if (temp_a1->unk5AC_0) {
            D_800F49E0 = D_800F49E0 | 0x18;
        } else {
            if (temp_a1->unk0.unk1A != 0u) {
                D_800F49E0 |= 8;
            }
            if (temp_a1->unk0.unk18 != 0) {
                D_800F49E0 = D_800F49E0 | 0x10;
            }
        }
        if (temp_a1->unk5C8 != 0) {
            D_800F49E0 |= 0x20;
        }
        if (temp_a1->unk0.unk9_7) {
            D_800F49E0 |= 0x40;
        }
        if (temp_a1->unkC54.unk548_16) {
            D_800F49E0 |= 0x08000080;
        }
        if (temp_a1->unkC54.unk548_17) {
            D_800F49E0 |= 0x100;
        }
        if (temp_a1->unk5AC_4) {
            D_800F49E0 |= 0x200;
        }
        if (temp_a1->unk0.unk12 != actorSlotNone) {
            D_800F49E0 |= 0x400;
        }
        if ((vs_battle_wepModels[temp_a1->unk0.unkF * 2] != NULL)
            && (vs_battle_wepModels[temp_a1->unk0.unkF * 2]->unk8_4)) {
            D_800F49E0 |= 0x800;
        }
        if (((vs_battle_wepModels + 1)[temp_a1->unk0.unkF * 2] != NULL)
            && ((vs_battle_wepModels + 1)[temp_a1->unk0.unkF * 2]->unk8_4)) {
            D_800F49E0 |= 0x1000;
        }
        if (temp_a1->inactive) {
            D_800F49E0 |= 0x2000;
        }
        if (temp_a1->unk0.unkA_0) {
            D_800F49E0 |= 0x4000;
        }
        if (temp_a1->unk0.unkC_0) {
            D_800F49E0 |= (temp_a1->unk0.unkC_0) << 0x10;
        }
        if (temp_a1->unk5AC_3) {
            D_800F49E0 |= 0x80000;
        }
        if ((temp_a1->animationId - 0x47) < 0xEU) {
            D_800F49E0 |= 0x80000;
        }
        if (temp_a1->unk0.unkA_3) {
            D_800F49E0 |= 0x100000;
        }
        if (temp_a1->unk0.unkA_5) {
            D_800F49E0 |= 0x200000;
        }
        if (temp_a1->unk5AC_28) {
            D_800F49E0 |= 0x400000;
        }
        if (temp_a1->unk5AC_16) {
            D_800F49E0 |= 0x08000000;
        }
        if ((temp_a1->unk0.unk9_0) && (temp_a1->unk0.unk9_0 < 6)) {
            D_800F49E0 |= 0x01000000;
        }
        if ((temp_a1->unk0.unkB_0) && (temp_a1->unk0.unkB_0 < 3U)) {
            D_800F49E0 |= 0x02000000;
        }
        if (temp_a1->unk0.unkB_4) {
            D_800F49E0 |= 0x04000000;
        }
        if (temp_a1->unk5AC_9) {
            D_800F49E0 |= 0x08000000;
        }
        if ((temp_a1->unk0.unkB_0) >= 3U) {
            D_800F49E0 |= 0x10000000;
        }
        if ((temp_a1->unk0.unkA_3) == 1) {
            D_800F49E0 |= 0x20000000;
        }
        if (temp_a1->unk0.unk9_6) {
            D_800F49E0 |= 0x40000000;
        }
    }
    return D_800F49E0;
}

int vs_battle_getActorPosition(int actorSlot, vs_ActorPosition* position)
{
    EntityBase* var_v1 = getEntityBase(actorSlot);

    if (var_v1 == NULL) {
        return -1;
    }

    position->tile = var_v1->currentTile;
    memcpy(&position->position.vx, &var_v1->position.vx, 4);
    memcpy(&position->position.vz, &var_v1->position.vz, 4);
    position->position.pad = var_v1->facing;
    return 0;
}

/**
 * Gets the matrix and length of one of an actor's bones, by bone id.
 * @param actorSlot Actor slot.
 * @param id Bone id, see findBoneIndex.
 * @param matrix Receives the bone's matrix.
 * @param length Receives the bone's length.
 * @return 0, or a negative value if the bone isn't found.
 */
int getBoneMatrixById(int actorSlot, int id, MATRIX* matrix, u_long* length)
{
    int bone = findBoneIndex(actorSlot, id, 0);

    if (bone < 0) {
        return bone;
    }

    getBoneMatrix(actorSlot, bone, matrix, length);

    return 0;
}

/**
 * Gets the matrix and length of one of an actor's bones, by bone index.
 * @param actorSlot Actor slot.
 * @param bone Bone index.
 * @param matrix Receives the bone's matrix.
 * @param length Receives the bone's length.
 */
void getBoneMatrix(int actorSlot, int bone, MATRIX* matrix, u_long* length)
{
    EntityBase* actor = getEntityBase(actorSlot);

    if (actor == NULL) {
        return;
    }

    *matrix = getEntityBones(actor)[bone];
    *length = actor->unk68->skeleton[bone].length;
}

/**
 * Gets the position on the screen of a point on an actor.
 * @param actorSlot Actor slot.
 * @param id Bone id, see findBoneIndex, or actorPointAboveHead.
 * @param screenXyz Receives the screen x, y and depth.
 * @param point Which point along the bone, see getBoneScreenPosition. Not used for
 * actorPointAboveHead.
 * @return 0, or a negative value if there is no such actor or bone, or if the actor is
 * hidden and the point is actorPointAboveHead.
 */
int getActorScreenPoint(int actorSlot, int id, SVECTOR* screenXyz, int point)
{
    long screenXy;
    long p;
    long flag;
    int bone;
    int result;

    if (id == actorPointAboveHead) {
        short* new_var;
        unsigned int new_var2;
        vs_ShpModel* actor = vs_battle_shpModels[actorSlot];

        if (actor == NULL) {
            Cube* object = vs_battle_cubes[actorSlot];
            if (object == NULL) {
                return -1;
            }
            screenXyz->vx = object->unk0.position.vx;
            screenXyz->vz = object->unk0.position.vz;
            screenXyz->vy = object->unk0.position.vy - 0xC0;
        } else {
            if (actor->unk0.unkB_0) {
                return -1;
            }
            screenXyz->vx = actor->unk0.position.vx;
            screenXyz->vz = actor->unk0.position.vz;
            screenXyz->vy = actor->unk0.position.vy - actor->unk646;
        }

        SetRotMatrix(&VS_SCRATCH->viewMatrix);
        SetTransMatrix(&VS_SCRATCH->viewMatrix);
        screenXyz->vz = RotTransPers(screenXyz, &screenXy, &p, &flag);
        screenXyz->vx = screenXy;
        new_var = &((short*)(&screenXy))[1];
        new_var2 = *new_var;
        screenXyz->vy = new_var2;

        return 0;
    }

    bone = findBoneIndex(actorSlot, id, 0);
    p = bone;

    if (bone < 0) {
        return bone;
    }

    result = getBoneScreenPosition(actorSlot, bone, (int*)screenXyz, point);
    p = result;
    if (result < 0) {
        return result;
    }
    return 0;
}

int func_800A13EC(int arg0, int arg1, int* arg2, int arg3)
{
    int var_v0 = getBoneScreenPosition(arg0, arg1, arg2, arg3);

    if (var_v0 < 0) {
        return var_v0;
    }

    return 0;
}

VS_HIDDEN(D_800E8F90);
VS_HIDDEN(D_800F2458);
VS_HIDDEN(D_800F49E4);
VS_HIDDEN(func_80099960);
VS_HIDDEN(func_80099D6C);
VS_HIDDEN(func_8009CE9C);
VS_HIDDEN(func_8009CFA0);
VS_HIDDEN(func_8009D208);
VS_HIDDEN(func_8009D458);
VS_HIDDEN(func_8009D6F4);
VS_HIDDEN(setActorSway);
VS_HIDDEN(func_8009D854);
VS_HIDDEN(func_8009D88C);
VS_HIDDEN(playWeaponSfx);
VS_HIDDEN(cancelActorMotion);
VS_HIDDEN(resetActorMotionState);
VS_HIDDEN(func_8009DD00);
VS_HIDDEN(func_8009DDF4);
VS_HIDDEN(func_8009DF3C);
VS_HIDDEN(func_8009E070);
VS_HIDDEN(getRelativeYawToTarget);
VS_HIDDEN(func_8009E2E0);
VS_HIDDEN(func_8009E480);
VS_HIDDEN(func_8009E4B0);
VS_HIDDEN(func_8009E5C4);
VS_HIDDEN(func_8009EA14);
VS_HIDDEN(func_8009EC9C);
VS_HIDDEN(func_8009EE9C);
VS_HIDDEN(func_8009EFEC);
VS_HIDDEN(func_8009F298);
VS_HIDDEN(startActorDeath);
VS_HIDDEN(func_8009F530);
VS_HIDDEN(func_8009F858);
VS_HIDDEN(func_8009F898);
VS_HIDDEN(func_8009F8DC);
VS_HIDDEN(setActorsSfxOverride);
VS_HIDDEN(setActorMoveAnimation);
VS_HIDDEN(setActorLook);
VS_HIDDEN(func_8009FD5C);
VS_HIDDEN(func_8009FE74);
VS_HIDDEN(attachActor);
VS_HIDDEN(detachActor);
VS_HIDDEN(func_800A0024);
VS_HIDDEN(setCubeOrientation);
VS_HIDDEN(queueActorAnimation);
VS_HIDDEN(setActorAnimationFromFrame);
VS_HIDDEN(func_800A0870);
VS_HIDDEN(setActorInactiveFlag);
VS_HIDDEN(func_800A0A1C);
VS_HIDDEN(func_800A0A74);
VS_HIDDEN(func_800A0ABC);
VS_HIDDEN(func_800A0AFC);
VS_HIDDEN(getBoneMatrixById);
VS_HIDDEN(getActorScreenPoint);
VS_HIDDEN(func_8009E614);
VS_HIDDEN(D_800E8FD0);
VS_HIDDEN(wepFileData);
VS_HIDDEN(wepFileLoaded);
VS_HIDDEN(wepFile);
VS_HIDDEN(wepCdSlot);
VS_HIDDEN(wepFileEpilog);
VS_HIDDEN(shpDataBuf);
VS_HIDDEN(shpAllocated);
VS_HIDDEN(shpFile);
VS_HIDDEN(shpCdSlot);
VS_HIDDEN(D_800F22B4);
VS_HIDDEN(D_800F22B8);
VS_HIDDEN(D_800F22BC);
VS_HIDDEN(D_800F22C0);
VS_HIDDEN(D_800F22C4);
VS_HIDDEN(D_800F22C8);
VS_HIDDEN(D_800F22CC);
VS_HIDDEN(D_800F22D0);
VS_HIDDEN(D_800F22D8);
VS_HIDDEN(D_800F22E0);
VS_HIDDEN(D_800F22E4);
VS_HIDDEN(D_800F22E8);
VS_HIDDEN(etmData);
VS_HIDDEN(etmFile);
VS_HIDDEN(etmFileCdSlot);
VS_HIDDEN(D_800F4448);
VS_HIDDEN(D_800F457C);
VS_HIDDEN(D_800F4580);
VS_HIDDEN(D_800F45D8);
VS_HIDDEN(D_800F4628);
VS_HIDDEN(D_800F4810);
VS_HIDDEN(D_800F4938);
VS_HIDDEN(D_800F49D8);
VS_HIDDEN(D_800F49E0);
