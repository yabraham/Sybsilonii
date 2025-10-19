SRCS = \
	assertion.c			\
	processor.c			\
	stacktrace.c		\
	cpuid.c				\
	timer.c				\
	acpi.c				\
	apic.c				\
	pic.c					\
	layout.lds

SUBDIRS = \
	exceptions		\
	interrupts		\
	drivercall		\
	syscall			\
	cpu				\
	timers			\
	apics				\
	pics				\
	thread			\
	vendors

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

#${O}/reloc.la: ${O}/${SUBDIR_OBJS_LIB}

#finish: ${O}/reloc.la
