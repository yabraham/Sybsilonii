# The name of the kernel loadable driver (mandatory)
KDRV = PCI

# Textual description of the kernel driver (if not defined will be set to $KDRV)
KDRV_DESCRIPTION = PCI Root Controller Driver

# Mandatory variables
KDRV_HDR	 = header.c
KDRV_INIT = init.c
KDRV_SRCS = \
	bus.c			\
	classes.c	\
	device.c		\
	ecam.c		\
	slot.c

KDRV_DEPENDS = api kddf debugging

# Optional kernel module-specific variables
KDRV_optional_DEPENDENCIES_FILE	= DEPENDENCIES
KDRV_optional_DESCRIPTION_FILE	= DESCRIPTION
KDRV_optional_COPYRIGHT_FILE		= COPYRIGHT
KDRV_optional_LICENSE_FILE			= LICENSE

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/driver.mk"

SUBDIRS = \
	controllers				\
	switches					\
	power-management
