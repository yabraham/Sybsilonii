BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/config.mk"

.if "${CONFIG_KERNEL_DEBUGGING_DWARF}" == "yes"
SUBDIRS += dwarf
.endif

.if "${CONFIG_KERNEL_DEBUGGING_EH_FRAME}" == "yes"
SUBDIRS += eh_frame
.endif

SRCS = \
	assertion.c

.if "${CONFIG_KERNEL_DEBUGGING_STACKTRACE}" == "yes"
SRCS += stacktrace.c
.endif

.include "${BASEDIR}/makedefs/subdir.mk"
