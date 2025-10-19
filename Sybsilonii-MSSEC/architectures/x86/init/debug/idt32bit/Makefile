override ARCH=i386

SRCS = \
	debug_IDT.c			\
	exceptions.S

BASEDIR = ${.CURDIR}/../../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

.macro TOOLCHAIN_execute-c-compiler
.call TOOLCHAIN_execute-compiler-32bit_x86_64_protected_mode $1,$2,$3,$4,$5,$6,$7,$8
.endmacro
