SRCS = \
	unit_test_crc8.c				\
	unit_test_crc16.c				\
	unit_test_crc32.c				\
	unit_test_crc64.c				\
	unit_test_bsdchksum1.c		\
	unit_test_bsdchksum2.c

BINS = ${SRCS:S/.c$//g:S/^/testing\//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

${O_BASE}/testing/unit_test_crc64: ${O}/unit_test_crc64.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_crc32: ${O}/unit_test_crc32.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_crc16: ${O}/unit_test_crc16.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_crc8: ${O}/unit_test_crc8.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_bsdchksum1: ${O}/unit_test_bsdchksum1.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_bsdchksum2: ${O}/unit_test_bsdchksum2.o
.call build-unit-test ${.OODATE},${.TARGET}
