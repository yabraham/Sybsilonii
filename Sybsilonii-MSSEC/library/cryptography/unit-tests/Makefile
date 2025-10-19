SRCS = \
	unit_test_md4.c				\
	unit_test_md5.c				\
	unit_test_sha1.c				\
	unit_test_sha2.c				\
	unit_test_Whirlpool.c		\
	unit_test_gost.c

BINS = ${SRCS:S/.c$//g:S/^/testing\//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

${O_BASE}/testing/unit_test_md4: ${O}/../md4.o ${O}/unit_test_md4.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_md5: ${O}/../md5.o ${O}/unit_test_md5.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_sha1: ${O}/../sha1.o ${O}/unit_test_sha1.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_sha2: ${O}/../sha2.o ${O}/unit_test_sha2.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_Whirlpool: ${O}/../Whirlpool.o ${O}/unit_test_Whirlpool.o
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_gost: ${O}/../gost.o ${O}/unit_test_gost.o
.call build-unit-test ${.OODATE},${.TARGET}
