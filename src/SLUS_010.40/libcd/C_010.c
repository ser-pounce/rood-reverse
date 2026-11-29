#include <stddef.h>
#include <libcd.h>

extern int StStartFrame;
extern int StEndFrame;
extern int StSTART_FLAG;

void StSetMask(u_long mask, u_long start, u_long end)
{
    StSTART_FLAG = mask;
    StStartFrame = start;
    StEndFrame = end;
}
