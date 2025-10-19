
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  File name   : Makefile                                                                       ##
 ##  Description : Building recipe for the driverspace resident KDDF framework module.            ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

# The name of the kernel loadable object (mandatory)
KMOD = kddi

# Textual description of the kernel module (optional)
KMOD_DESCRIPTION = Kernel Device Driver Interface

# Mandatory variables
KMOD_HDR	 = header.c
KMOD_INIT = init.c
KMOD_SRCS = kddi_functions.c
#KMOD_LDS  = interface.lds

# Optional kernel module-specific variables
KMOD_optional_DEPENDENCIES_FILE = DEPENDENCIES
KMOD_optional_DESCRIPTION_FILE  = DESCRIPTION
KMOD_optional_COPYRIGHT_FILE	  = COPYRIGHT
KMOD_optional_LICENSE_FILE		  = LICENSE

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/module.mk"
