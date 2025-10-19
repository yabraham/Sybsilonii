SUBDIRS = \
	tables				\
	namespace			\
	parser				\
	events				\
	resources			\
	hardware				\
	dispatcher			\
	executer				\
	utilities

BASEDIR = ${.CURDIR}/../../../../..

.include "${BASEDIR}/makedefs/config.mk"

.if defined(CONFIG_SUBSYSTEM_ACPI_DEBUGGER) && "${CONFIG_SUBSYSTEM_ACPI_DEBUGGER}" == "yes"
SUBDIRS += debugger
.endif

.if defined(CONFIG_SUBSYSTEM_ACPI_DISASSEMBLER) && "${CONFIG_SUBSYSTEM_ACPI_DISASSEMBLER}" == "yes"
SUBDIRS += disassembler
.endif

.include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.inc"
.include "${BASEDIR}/makedefs/subdir.mk"
.-include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.post.inc"
