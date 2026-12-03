#include <stddef.h>
#include <memory.h>

int memcmp(u_char* a, u_char* b, int n)
{
    while (*a == *b) {
        ++a;
        ++b;

        if (--n <= 0) {
            return 0;
        }
    }

    return *a - *b;
}
