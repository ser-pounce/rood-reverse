#include "libpadInternal.h"

#define RCNT2_COUNT ((volatile u_short*)0x1F801120)
#define RCNT2_MODE ((volatile u_short*)0x1F801124)
#define RCNT2_TARGET ((volatile u_short*)0x1F801128)

u_int rc2Start;
u_int rc2Wait;

void setRC2wait(int count)
{
    rc2Start = *RCNT2_COUNT;
    rc2Wait = count;
}

int chkRC2wait(void)
{
    u_int now = *RCNT2_COUNT;

    if (now < rc2Start) {
        if (*RCNT2_TARGET != 0) {
            now += *RCNT2_TARGET;
        } else {
            now += 0x10000;
        }
    }

    if (*RCNT2_MODE & 0x200) {
        return now - rc2Start >= rc2Wait;
    }

    return (now - rc2Start) / 8 >= rc2Wait;
}
