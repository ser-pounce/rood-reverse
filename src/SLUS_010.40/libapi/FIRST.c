#include <fs.h>
#include <kernel.h>
#include <strings.h>

#define DEVTAB (*(struct device_table**)0x150)
#define DEVTAB_SIZE (*(unsigned int*)0x154)

struct DIRENTRY* firstfile2(char*, struct DIRENTRY*);

static int (*savedFirstfile)();
static signed char deviceName[32];

static int firstfileHook(int* fd, int a1, int a2);

static inline int saveFirstfile(char* name)
{
    struct device_table* d;
    struct device_table* tbl = DEVTAB;
    int n = DEVTAB_SIZE / sizeof(struct device_table);

    for (d = tbl; d < tbl + n; d++) {
        if (d->dt_string != 0 && strcmp(d->dt_string, name) == 0) {
            savedFirstfile = d->dt_firstfile;
            return 1;
        }
    }

    return 0;
}

static inline void setFirstfile(char* name, int (*func)())
{
    struct device_table* d;
    struct device_table* tbl = DEVTAB;
    int n = DEVTAB_SIZE / sizeof(struct device_table);

    for (d = tbl; d < tbl + n; d++) {
        if (d->dt_string != 0 && strcmp(d->dt_string, name) == 0) {
            d->dt_firstfile = func;
            return;
        }
    }
}

struct DIRENTRY* firstfile(char* name, struct DIRENTRY* dir)
{
    signed char* s;
    signed char* p;

    s = (signed char*)name;
    p = deviceName;

    while (*s >= ';') {
        *p++ = *s++;
    }

    *p = 0;

    if (!saveFirstfile((char*)deviceName)) {
        return 0;
    }

    setFirstfile((char*)deviceName, firstfileHook);

    return firstfile2(name, dir);
}

static int firstfileHook(int* fd, int a1, int a2)
{
    if (*fd == 0) {
        *fd = 1;
    }

    setFirstfile((char*)deviceName, savedFirstfile);

    return savedFirstfile(fd, a1, a2);
}
