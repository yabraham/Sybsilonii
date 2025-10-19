SRCS = \
	unit_test_atomic_load_store.c							\
	unit_test_atomic_add_subtract.c						\
	unit_test_atomic_increment_decrement.c				\
	unit_test_atomic_bitops.c								\
	unit_test_atomic_exchange.c							\
	unit_test_atomic_compare_exchange.c					\
	unit_test_atomic_counter.c								\
	unit_test_atomic_pointer.c								\
	unit_test_compare_and_swap.c

BINS = $(SRCS:%.c=%)

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_atomic_load_store: ${O}/unit_test_atomic_load_store.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_atomic_add_subtract: ${O}/unit_test_atomic_add_subtract.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_atomic_increment_decrement: ${O}/unit_test_atomic_increment_decrement.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_atomic_bitops: ${O}/unit_test_atomic_bitops.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_atomic_exchange: ${O}/unit_test_atomic_exchange.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_atomic_compare_exchange: ${O}/unit_test_atomic_compare_exchange.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo -lpthread
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_atomic_counter: ${O}/unit_test_atomic_counter.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_atomic_pointer: ${O}/unit_test_atomic_pointer.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_compare_and_swap: ${O}/unit_test_compare_and_swap.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)
