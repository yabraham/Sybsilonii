SRCS = \
	unit_test_bits_arithmetic.c				\
	unit_test_bits_manipulation.c				\
	unit_test_binary_digits_count.c			\
	unit_test_bit_parity.c						\
	unit_test_string_functions.c				\
	unit_test_try_catch.c

BINS = $(SRCS:%.c=%)

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_bits_arithmetic: ${O}/unit_test_bits_arithmetic.o \
		${O_BASE}/library/utility/byte_bits_reverse.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_bits_manipulation: ${O}/unit_test_bits_manipulation.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_binary_digits_count: ${O}/unit_test_binary_digits_count.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_bit_parity: ${O}/unit_test_bit_parity.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_string_functions:
#${O_BASE}/testing/unit_test_string_functions: ${O}/unit_test_string_functions.o \
#		${O_BASE}/architectures/${ARCH}/library/${SUBDIR_OBJS_LIB}
#	$(call build-unit-test,${O_BASE}/testing/)

unit_test_try_catch: ${O}/unit_test_try_catch.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_string_functions:
#${O_BASE}/testing/unit_test_string_functions: ${O}/unit_test_string_functions.o \
#		${O_BASE}/architectures/${ARCH}/${SUBDIR_OBJS_LIB}
#	$(call build-unit-test,${O_BASE}/testing/)
