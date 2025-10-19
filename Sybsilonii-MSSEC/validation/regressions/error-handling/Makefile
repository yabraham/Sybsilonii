
SRCS = \
	unit_test_error_info.c

BINS = $(SRCS:%.c=%)

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_error_info: ${O}/unit_test_error_info.o \
		${O_BASE}/library/data-structures/stack.o	\
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.ola ${O_BASE}/memory-management/builtin-objs-library.ola
	$(call build-unit-test,${O_BASE}/testing/)
