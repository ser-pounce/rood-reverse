#include <stddef.h>
#include <memory.h>

void* memmove(u_char* dst, u_char* src, int n)
{
    u_char* d = dst;

    if (d >= src) {
        while (n-- > 0) {
            d[n] = src[n];
        }

        return d;
    }

    while (n-- > 0) {
        *d++ = *src++;
    }

    return d;
}
