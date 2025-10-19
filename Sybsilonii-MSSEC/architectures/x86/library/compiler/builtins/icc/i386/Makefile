SRCS = \
	divdi3.S				\
	moddi3.S				\
	udivdi3.S			\
	umoddi3.S

BASEDIR = ${.CURDIR}/../../../../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

CC_PREPROCESSOR_ASM_FLAGS += -D__i386__

.macro TOOLCHAIN_execute-assembler
.call TOOLCHAIN_execute-assembler-32bit_protected_mode $1,$2,$3,$4,$5,$6,$7,$8
.endmacro

.macro TOOLCHAIN_execute-c-compiler
.call TOOLCHAIN_execute-compiler-32bit_protected_mode $1,$2,$3,$4,$5,$6,$7,$8
.endmacro
