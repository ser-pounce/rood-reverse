#include <stdarg.h>
#include <stddef.h>
#include <strings.h>

#define LOH(x) (*(short*)&(x))
#define NEXT_ARG(type) (*(*(type**)&args)++)

typedef struct {
    u_int leftJustified : 1;
    u_int prependPlus : 1;
    u_int alternativeForm : 1;
    u_int leadingZeros : 1;
    u_int usePrecision : 1;
    u_int isHalf : 1;
    u_int isLong : 1;
    u_int isLongLong : 1;
    char leadingChar;
    int width;
    int precision;
} PrintfInfo;

static PrintfInfo defaultFormat = { 0 };

int sprintf(char* out, char* f, ...)
{
    char buf[0x200];
    PrintfInfo info;
    va_list args;
    char* hexChars;
    int written;
    int num;
    int len;
    char* bufPtr;
    u_int ch;

    va_start(args, f);

    ch = *f;
    written = 0;

    for (; ch = *f, ch != 0; ++f) {

        if (ch != '%') {
            out[written++] = ch;
            continue;
        }

        info = defaultFormat;

        while (1) {

            ch = *++f;

            if (ch == '-') {
                info.leftJustified = 1;
            } else if (ch == '+') {
                info.prependPlus = 1;
            } else if (ch == ' ') {
                info.leadingChar = ' ';
            } else if (ch == '#') {
                info.alternativeForm = 1;
            } else if (ch == '0') {
                info.leadingZeros = 1;
            } else {
                break;
            }
        }

        if (ch == '*') {

            info.width = NEXT_ARG(int);

            if (info.width < 0) {
                info.width = -info.width;
                info.leftJustified = 1;
            }

            ch = *++f;
        } else {
            while (ch >= '0' && ch <= '9') {
                info.width = (info.width * 10) + (ch - '0');
                ch = *++f;
            }
        }

        if (ch == '.') {

            ch = *++f;

            if (ch == '*') {
                info.precision = NEXT_ARG(int);
                ch = *++f;
            } else {
                while (ch >= '0' && ch <= '9') {
                    info.precision = (info.precision * 10) + (ch - '0');
                    ch = *++f;
                }
            }

            if (info.precision >= 0) {
                info.usePrecision = 1;
            }
        }

        bufPtr = (char*)&args - sizeof(PrintfInfo) - 4;

        if (info.leftJustified) {
            info.leadingZeros = 0;
        }

    conversion:
        switch (ch) {
        case 'h':
            info.isHalf = 1;
            ch = *++f;
            goto conversion;

        case 'l':
            info.isLong = 1;
            ch = *++f;
            goto conversion;

        case 'L':
            info.isLongLong = 1;
            ch = *++f;
            goto conversion;

        case 'd':
        case 'i':
            num = NEXT_ARG(int);

            do {
                if (info.isHalf) {
                    num = (short)num;
                }
            } while (0);

            if (num < 0) {
                num = -num;
                info.leadingChar = '-';
            } else {
                if (info.prependPlus) {
                    do {
                        info.leadingChar = '+';
                    } while (0);
                }
            }

            goto printDec;

        case 'u':
            num = NEXT_ARG(u_int);

            do {
                if (info.isHalf) {
                    num = (u_short)num;
                }
            } while (0);

            info.leadingChar = '\0';

        printDec:
            if (!info.usePrecision) {
                if (info.leadingZeros) {
                    info.precision = info.width;
                    if (info.leadingChar != '\0') {
                        info.precision = info.width - 1;
                    }
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }

            len = 0;

            while (num != 0) {
                *--bufPtr = (num % 10U) + '0';
                num /= 10U;
                len++;
            }

            while (len < info.precision) {
                *--bufPtr = '0';
                len++;
            }

            if (info.leadingChar != '\0') {
                *--bufPtr = info.leadingChar;
                len++;
            }

            break;

        case 'o':
            num = NEXT_ARG(u_int);

            do {
                if (info.isHalf) {
                    num = (u_short)num;
                }
            } while (0);

            if (!info.usePrecision) {
                if (info.leadingZeros) {
                    info.precision = info.width;
                }
                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }

            len = 0;

            while (num != 0) {
                *--bufPtr = (num % 8U) + '0';
                num /= 8U;
                len++;
            }

            if (info.alternativeForm && (len != 0) && (*bufPtr != '0')) {
                do {
                    *--bufPtr = '0';
                    len++;
                } while (0);
            }

            while (len < info.precision) {
                *--bufPtr = '0';
                len++;
            }

            break;

        case 'p':
            info.precision = 8;
            info.usePrecision = 1;
            info.isLong = 1;

        case 'X':
            hexChars = "0123456789ABCDEF";
            goto printHex;

        case 'x':
            hexChars = "0123456789abcdef";

        printHex:
            num = NEXT_ARG(u_int);

            do {
                if (info.isHalf) {
                    num = (u_short)num;
                }
            } while (0);

            if (!info.usePrecision) {
                if (info.leadingZeros) {

                    info.precision = info.width;

                    if (info.alternativeForm) {
                        info.precision = info.width - 2;
                    }
                }

                if (info.precision <= 0) {
                    info.precision = 1;
                }
            }

            len = 0;

            while (num != 0) {
                *--bufPtr = hexChars[num % 16U];
                num /= 16U;
                len++;
            }

            while (len < info.precision) {
                *--bufPtr = '0';
                len++;
            }

            if (info.alternativeForm) {
                do {
                    *--bufPtr = ch;
                    *--bufPtr = '0';
                    len += 2;
                } while (0);
            }

            break;

        case 'c':
            *--bufPtr = *(u_char*)((*(int**)&args)++);
            len = 1;
            break;

        case 's':
            bufPtr = NEXT_ARG(char*);

            if (info.alternativeForm) {

                len = *(u_char*)bufPtr++;

                if (info.usePrecision) {
                    if (info.precision < len) {
                        len = info.precision;
                    }
                }

            } else if (!info.usePrecision) {
                len = strlen(bufPtr);
            } else {
                char* ptr = memchr((u_char*)bufPtr, 0, info.precision);
                len = ptr - bufPtr;

                if (ptr == NULL) {
                    len = info.precision;
                }
            }

            break;

        case 'n':
            bufPtr = NEXT_ARG(char*);

            if (info.isHalf) {
                LOH(*bufPtr) = written;
            } else if (info.isLong) {
                *(long*)bufPtr = written;
            } else {
                *(int*)bufPtr = written;
            }

            continue;

        default:
            if (ch == '%') {
                out[written++] = ch;
                continue;
            } else {
                goto end;
            }
        }

        if (len < info.width && !info.leftJustified) {
            while (len < info.width) {
                out[written++] = ' ';
                info.width--;
            }
        }

        memmove((u_char*)&out[written], (u_char*)bufPtr, len);

        written += len;

        while (len < info.width) {
            out[written++] = ' ';
            len++;
        }
    }

end:
    out[written] = 0;

    return written;
}
