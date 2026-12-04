#include "src/SLUS_010.40/libcd/libcdInternal.h"
#include <libds.h>
#include <stddef.h>

static void stream_ready_callback(u_char status, u_char* result);

int DsRead2(DslLOC* pos, int mode)
{
    if (mode & DslModeStream) {
        void (*oldData)();
        DslCB oldReady;
        int ret;

        if (mode & DslModeSize1) {
            StSkipLoc = 0;
        } else {
            StSkipLoc = 1;
        }

        oldData = DsDataCallback(data_ready_callback);
        oldReady = DsReadyCallback(stream_ready_callback);
        ret = DsPacket(mode, pos, DslReadS, NULL, -1);

        if (ret == 0) {
            DsDataCallback(oldData);
            DsReadyCallback(oldReady);

            return 0;
        }

        return ret;
    }

    return DsPacket(mode, pos, DslReadS, NULL, -1);
}

static void stream_ready_callback(u_char status, u_char* result) { StCdInterrupt(); }
