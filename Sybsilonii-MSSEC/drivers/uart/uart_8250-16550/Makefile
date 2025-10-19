
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  File name   : Makefile                                                                       ##
 ##  Description : Building recipe for the UART RS-232 Serial Port kernel driver.                 ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

# The name of the kernel loadable driver (mandatory)
KDRV = UART-RS232

# Textual description of the kernel driver (if not defined will be set to $KDRV)
KDRV_DESCRIPTION = UART RS-232 Serial Port

# Mandatory variables
KDRV_HDR		= header.c
KDRV_INIT	= init.c
KDRV_SRCS	= main.c

KDRV_DEPENDS = api kddf debugging

# Optional kernel module-specific variables
KDRV_optional_DEPENDENCIES_FILE	= DEPENDENCIES
KDRV_optional_DESCRIPTION_FILE	= DESCRIPTION
KDRV_optional_COPYRIGHT_FILE		= COPYRIGHT
KDRV_optional_LICENSE_FILE			= LICENSE

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/driver.mk"

install-driverspace-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}/devices/
	${Q}cp uart_8250-16550.h ${SYSROOT_INCDIR}/devices
