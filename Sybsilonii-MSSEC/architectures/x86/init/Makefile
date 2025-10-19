SUBDIRS = \
	boot			\
	debug

SRCS = \
	init.c

.if defined(ARCH_ISA) && ("${ARCH_ISA}" == "x86_32" || "${ARCH_ISA}" == "i386")
SRCS += \
	kernel_pm32bit_entry.S
.else
SRCS += \
	kernel_lm64bit_entry.S
.endif

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"
