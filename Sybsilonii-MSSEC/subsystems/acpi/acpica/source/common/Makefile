SRCS =	\
	ahids.c				\
	ahpredef.c			\
	ahtable.c			\
	dmtbinfo1.c			\
	dmtbinfo2.c			\
	dmtbinfo3.c			\
	dmtbinfo.c

.if defined(ACPI_ASL_COMPILER) && "${ACPI_ASL_COMPILER}" == "yes"
SRCS += \
	ahuuids.c			\
	cmfsize.c			\
	dmextern.c			\
	dmrestag.c			\
	dmswitch.c			\
	dmtable.c			\
	dmtables.c			\
	dmtbdump1.c			\
	dmtbdump2.c			\
	dmtbdump3.c			\
	dmtbdump.c			\
	getopt.c
.endif # ACPI_ASL_COMPILER

BASEDIR = ${.CURDIR}/../../../../..
.include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.inc"
.include "${BASEDIR}/makedefs/subdir.mk"
.-include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.post.inc"
