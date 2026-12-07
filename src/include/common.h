#pragma once
#include <stddef.h>

#define INCLUDE_CMN(SECTION, FOLDER, NAME)                                               \
    __asm__(".pushsection ." #SECTION ";"                                                \
            ".set push;"                                                                 \
            ".set noat;"                                                                 \
            ".set noreorder;"                                                            \
            ".include \"" FOLDER "/" #NAME ".s\";"                                       \
            ".set pop;"                                                                  \
            ".popsection # maspsx-keep")

#ifdef LEGACY_GCC
#define VS_HIDDEN(name) __asm__(".hidden " #name " # maspsx-keep")
#else
#define VS_HIDDEN(name)                                                                  \
    extern __typeof__(name) name __attribute__((visibility("hidden")))
#endif

#if !defined(PERMUTER) && !defined(OBJDIFF)
#define INCLUDE_ASM(FOLDER, NAME) INCLUDE_CMN(text, FOLDER, NAME)
#define INCLUDE_RODATA(FOLDER, NAME) INCLUDE_CMN(rodata, FOLDER, NAME)
#else
#define INCLUDE_ASM(FOLDER, NAME)
#define INCLUDE_RODATA(FOLDER, NAME)
#endif // PERMUTER && OBJDIFF

#if defined(PERMUTER)
#define __attribute__(x)
#define __asm__(...)
#endif // PERMUTER

// The legacy cc1 does not understand __attribute__, so the build defines LEGACY_GCC and
// the macros expand to nothing. Place them after the storage class, or first in the
// declaration.
#if defined(LEGACY_GCC)
#define UNUSED
#define NORETURN
#else
#define UNUSED __attribute__((unused))
#define NORETURN __attribute__((noreturn))
#endif // LEGACY_GCC
