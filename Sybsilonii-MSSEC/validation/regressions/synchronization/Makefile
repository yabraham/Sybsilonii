SRCS = \
	unit_test_memory_barriers.c				\
	unit_test_memory_consistency.c

BINS = $(SRCS:%.c=%)

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_memory_barriers: \
		${O}/unit_test_memory_barriers.o ${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.ola
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_memory_consistency: \
		${O}/unit_test_memory_consistency.o ${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.ola
	$(call build-unit-test,${O_BASE}/testing/)
