SRCS = \
	unit_test_hal_io.c

BINS = ${SRCS:S/.c$//g:S/^/testing\//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

${O_BASE}/testing/unit_test_hal_io: ${O}/unit_test_hal_io.o \
		${O_BASE}/libraries/type-descriptors/object_type_descriptor.o  \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}
