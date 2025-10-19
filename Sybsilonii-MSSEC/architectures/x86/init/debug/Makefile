SRCS = \
	printf.c		\
	wprintf.c

BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

.macro TOOLCHAIN_execute-c-compiler
.call TOOLCHAIN_execute-compiler-64bit_long_mode $1,$2
.endmacro
