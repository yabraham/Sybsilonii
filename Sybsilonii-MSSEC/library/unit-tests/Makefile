SRCS = \
	unit_test_typename.c			\
	unit_test_bitmap.c

BINS = ${SRCS:S/.c$//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_typename: ${O}/unit_test_typename.o
.call build-unit-test ${O_BASE}/testing

unit_test_bitmap: ${O}/unit_test_bitmap.o ${O_BASE}/library/bitmap.o ${O_BASE}/memory-management/memory-allocator.o
.call build-unit-test ${O_BASE}/testing
