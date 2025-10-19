SUBDIRS = \
	init

SRCS = \
	acpica_osl_environment.c					\
	acpica_osl_acpi_tables.c					\
	acpica_osl_memory-management.c			\
	acpica_osl_interrupt-handling.c			\
	acpica_osl_synchronization.c				\
	acpica_osl_scheduling.c						\
	acpica_osl_ioports.c							\
	acpica_osl_pci.c								\
	acpica_osl_string.c							\
	acpica_osl_stream_io.c						\
	acpica_osl_debugger.c

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.inc"
.include "${BASEDIR}/makedefs/subdir.mk"
.-include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.post.inc"
