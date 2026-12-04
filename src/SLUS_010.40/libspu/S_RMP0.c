#include "libspuInternal.h"

long _spu_rev_startaddr[SPU_REV_MODE_MAX] = {
    0xFFFE, /* SPU_REV_MODE_OFF */
    0xFB28, /* SPU_REV_MODE_ROOM */
    0xFC18, /* SPU_REV_MODE_STUDIO_A */
    0xF6F8, /* SPU_REV_MODE_STUDIO_B */
    0xF204, /* SPU_REV_MODE_STUDIO_C */
    0xEA44, /* SPU_REV_MODE_HALL */
    0xE128, /* SPU_REV_MODE_SPACE */
    0xCFF8, /* SPU_REV_MODE_ECHO */
    0xCFF8, /* SPU_REV_MODE_DELAY */
    0xF880, /* SPU_REV_MODE_PIPE */
};
