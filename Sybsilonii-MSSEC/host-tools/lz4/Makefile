HOST_SRCS = lz4main.c
HOST_BINS = lz4

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

${O}/lz4.o: ../../library/compression/lz4/lz4.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/lz4frame.o: ../../library/compression/lz4/lz4frame.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/lz4hc.o: ../../library/compression/lz4/lz4hc.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/xxhash.o: ../../library/compression/lz4/xxhash.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

srcobjs = lz4.o lz4frame.o lz4hc.o xxhash.o
srcobjs := ${srcobjs:S/^/${O}\//g}

${O}/lz4: ${srcobjs} ${HOST_SRCS:S/.c$/.o/g:S/^/${O}\//g}
.call host-build-application ${.ALLSRC},${.TARGET}
