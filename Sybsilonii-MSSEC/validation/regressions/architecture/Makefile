SRCS = \
	unit_test_arch_alignment.c					\
	unit_test_arch_bits_manipulation.c		\
	unit_test_arch_contexts_switch.c

BINS = $(SRCS:%.c=%)

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_arch_alignment: ${O}/unit_test_arch_alignment.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_arch_bits_manipulation: ${O}/unit_test_arch_bits_manipulation.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_arch_contexts_switch: ${O}/unit_test_arch_contexts_switch.o \
		${O_BASE}/architectures/${ARCH}/hal/machine/builtin-objs-library.lo
	$(call build-unit-test,${O_BASE}/testing/)
