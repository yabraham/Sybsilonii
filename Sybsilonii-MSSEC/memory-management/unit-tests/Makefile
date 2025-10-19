SRCS = \
	unit_test_address_space.c		\
	unit_test_memory_page.c			\
	unit_test_memalloc_align.c		\
	unit_test_memmove.c				\
	unit_test_mmio.c

BINS = ${SRCS:S/.c$//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_address_space: ${O}/unit_test_address_space.o				\
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_memory_page: ${O}/unit_test_memory_page.o					\
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_memalloc_align: ${O}/unit_test_memalloc_align.o			\
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_memmove: ${O}/unit_test_memmove.o								\
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_mmio: ${O}/unit_test_mmio.o
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing
