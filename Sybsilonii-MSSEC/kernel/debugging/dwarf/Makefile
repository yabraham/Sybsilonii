SRCS = \
	dwarf_common.c

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/config.mk"

.if defined(CONFIG_KERNEL_DEBUGGING_DWARF_FRAME) && "${CONFIG_KERNEL_DEBUGGING_DWARF_FRAME}" == "yes"
SRCS += dwarf_callframe.c
.endif

.if defined(CONFIG_KERNEL_DEBUGGING_DWARF_LINE) && "${CONFIG_KERNEL_DEBUGGING_DWARF_LINE}" == "yes"
SRCS += dwarf_lineinfo.c
.endif

.if defined(CONFIG_KERNEL_DEBUGGING_DWARF_STR) && "${CONFIG_KERNEL_DEBUGGING_DWARF_STR}" == "yes"
#SRCS += dwarf_strtable.c
.endif

.include "${BASEDIR}/makedefs/subdir.mk"
