SRCS = \
	rsaddr.c				\
	rscalc.c				\
	rscreate.c			\
	rsinfo.c				\
	rsio.c				\
	rsirq.c				\
	rslist.c				\
	rsmemory.c			\
	rsmisc.c				\
	rsserial.c			\
	rsutils.c			\
	rsxface.c

.ifdef DEBUG
SRCS += \
	rsdump.c				\
	rsdumpinfo.c
.endif

BASEDIR = ${.CURDIR}/../../../../../..
.include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.inc"
.include "${BASEDIR}/makedefs/subdir.mk"
.-include "${BASEDIR}/subsystems/acpi/acpica/makedefs/Makefile.post.inc"
