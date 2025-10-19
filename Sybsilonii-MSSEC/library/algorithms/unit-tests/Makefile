SRCS = \
	unit_test_binary_search.c

BINS = ${SRCS:S/.c$//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_binary_search: ${O}/unit_test_binary_search.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing
