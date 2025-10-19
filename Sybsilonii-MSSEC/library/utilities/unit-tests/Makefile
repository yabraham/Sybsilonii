SRCS = \
	unit_test_string_integer_conversion.c		\
	unit_test_humanize_number.c

BINS = ${SRCS:S/.c$//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_string_integer_conversion: ${O}/unit_test_string_integer_conversion.o \
		${O_BASE}/library/utilities/string_integer_conversion.o \
		${O_BASE}/architectures/${ARCH}/library/utilities/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_humanize_number: ${O}/unit_test_humanize_number.o \
		${O_BASE}/library/utilities/humanize_number.o \
		${O_BASE}/architectures/${ARCH}/library/utilities/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing
