SRCS = \
	unit_test_moddi3.c	\
	unit_test_divdi3.c

BINS = ${SRCS:S/.c$//g:S/^/testing\//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../../../../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

.macro TOOLCHAIN_execute-assembler
.call TOOLCHAIN_execute-assembler-32bit_protected_mode $1,$2
.endmacro

.macro TOOLCHAIN_execute-c-compiler
.call TOOLCHAIN_execute-compiler-32bit_protected_mode $1,$2
.endmacro

${O_BASE}/testing/architecture/unit_test_moddi3: ${O}/unit_test_moddi3.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/architecture/unit_test_divdi3: ${O}/unit_test_divdi3.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}
