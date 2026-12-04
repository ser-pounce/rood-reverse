#include "src/SLUS_010.40/libds/libdsInternal.h"

int DsControlF(u_char com, u_char* param) { return DsCommand(com, param, NULL, 0); }

int DsControl(u_char com, u_char* param, u_char* result)
{
    int id = DsCommand(com, param, NULL, 0);
    u_char status;

    if (id == 0) {
        return 0;
    }

    do {
        status = DsSync(id, result);
    } while (status == 0);

    return status == 2;
}

int DsControlB(u_char com, u_char* param, u_char* result)
{
    int id = DsCommand(com, param, NULL, 0);
    u_char status;

    if (id == 0) {
        return 0;
    }

    do {
        status = DsSync(id, result);
    } while (status == 0);

    return status == 2;
}
