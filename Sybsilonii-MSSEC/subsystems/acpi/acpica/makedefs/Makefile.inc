.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} The Makefile BASEDIR parameter must be defined to point to the base directory. ${MK_RST}
.endif

.include "${BASEDIR}/makedefs/config.mk"

SUBDIR_INCLUDE_DIRS = ${BASEDIR}/subsystems/acpi/acpica/source/include
SUBDIR_INCLUDE_DIRS += ${BASEDIR}/subsystems/acpi/osl/include
