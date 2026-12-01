FROM ubuntu:focal AS build
ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates build-essential gcc gcc-multilib wget byacc

WORKDIR /work
RUN wget https://github.com/decompals/old-gcc/releases/download/0.14/b18.tar.gz
RUN tar xzf b18.tar.gz

WORKDIR /work/cdk-gcc-b18

COPY patches /work/patches
RUN patch -u -p1 Makefile.in -i ../patches/Makefile-2.7.2-cdk.in.patch
RUN patch -u -p1 obstack.h -i ../patches/obstack-2.7.2-cdk.h.patch
RUN patch -u -p1 config/mips/mips.h -i ../patches/mipsel-2.7-cdk.patch
RUN patch -su -p1 < ../patches/psx-2.7.2-cdk.patch
RUN sed -i 's/(MASK_GAS+MASK_SOFT_FLOAT)/(MASK_GAS)/' config/mips/psx.h
RUN patch -u -p1 reload1.c -i ../patches/cdk-961023.patch
RUN patch -u -p1 function.c -i ../patches/cdk-961023-function.patch
RUN sed -i s/cygnus-2.7.2-970404/cygnus-2.7.2-961023/ version.c

RUN ./configure \
    --target=mips-sony-psx \
    --prefix=/opt/cross \
    --with-endian-little \
    --with-gnu-as \
    --disable-gprof \
    --disable-gdb \
    --disable-werror \
    --host=i386-pc-linux \
    --build=i386-pc-linux

RUN make --jobs $(nproc) cpp cc1 xgcc cc1plus g++ CFLAGS="-std=gnu89 -m32 -static"

COPY tests /work/tests
RUN ./cc1 -quiet -O2 /work/tests/little_endian.c && grep -E 'lbu\s\$2,0\(\$4\)' /work/tests/little_endian.s
RUN ./cc1 -quiet -O2 /work/tests/section_attribute.c
RUN ./cc1 -quiet -O2 /work/tests/host_wide_int.c && grep -E '# 0x80000000$' /work/tests/host_wide_int.s

RUN mv xgcc gcc
RUN mkdir /build && cp cpp cc1 gcc cc1plus g++ /build/

FROM scratch AS export
COPY --from=build /build/* .
