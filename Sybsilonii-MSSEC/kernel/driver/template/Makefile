
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  File name   : Makefile                                                                       ##
 ##  Description : Building recipe for the example kernel loadable module.                        ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

# The name of the kernel loadable object (mandatory)
KDRV = template

# Textual description of the kernel driver (optional)
KDRV_DESCRIPTION = Simple Kernel Device Driver Template

# Mandatory variables
KDRV_HDR	 = header.c
KDRV_INIT = init.c
KDRV_SRCS = main.c

# Optional linker script (default is ‘kernel/driver/kdrv.lds’)
#KDRV_LDS = template.lds

# Optional module variables
KDRV_optional_DEPENDENCIES_FILE	= DEPENDENCIES
KDRV_optional_DESCRIPTION_FILE	= DESCRIPTION
KDRV_optional_COPYRIGHT_FILE		= COPYRIGHT
KDRV_optional_LICENSE_FILE			= LICENSE

.ifndef DEBUG
# Do not include the template driver into the final image.
add_subdir_kdriver:
.endif

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/driver.mk"
