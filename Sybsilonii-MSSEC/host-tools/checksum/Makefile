HOST_SRCS = \
	crc32_main.c	\
	crc64_main.c

HOST_BINS = \
	crc32sum		\
	crc64sum

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

${O}/crc32.o: ${.CURDIR}/../../library/checksum/crc32.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/crc64.o: ${.CURDIR}/../../library/checksum/crc64.c
.call host-compile-c-source-file ${.OODATE},${.TARGET}

${O}/crc32sum: ${O}/crc32.o ${O}/crc32_main.o
.call host-build-application ${.ALLSRC},${.TARGET}

${O}/crc64sum: ${O}/crc64.o ${O}/crc64_main.o
.call host-build-application ${.ALLSRC},${.TARGET}
