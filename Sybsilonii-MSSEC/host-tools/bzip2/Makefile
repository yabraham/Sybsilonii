HOST_SRCS = \
	bzlib.c			\
	bzip2main.c

HOST_BINS = bzip2

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

${O}/compress.o: ../../library/compression/bzip2/compress.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/decompress.o: ../../library/compression/bzip2/decompress.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/blocksort.o: ../../library/compression/bzip2/blocksort.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/crctable.o: ../../library/compression/bzip2/crctable.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/huffman.o: ../../library/compression/bzip2/huffman.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/randtable.o: ../../library/compression/bzip2/randtable.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

srcobjs = compress.o decompress.o blocksort.o crctable.o huffman.o randtable.o
srcobjs := ${srcobjs:S/^/${O}\//g}

${O}/bzip2: ${srcobjs} ${HOST_SRCS:S/.c$/.o/g:S/.cxx$/.o/g:S/^/${O}\//g}
.call host-build-application ${.ALLSRC},${.TARGET}
