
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
KMOD = template

# Textual description of the kernel module (optional)
KMOD_DESCRIPTION = Simple Kernel Module Template

# Mandatory variables
KMOD_HDR	 = header.c
KMOD_INIT = init.c
KMOD_SRCS = main.c

# Optional linker script (default is ‘kernel/module/kmod.lds’)
#KMOD_LDS = template.lds

# Optional kernel module-specific variables
KMOD_optional_DEPENDENCIES_FILE = DEPENDENCIES
KMOD_optional_DESCRIPTION_FILE  = DESCRIPTION
KMOD_optional_COPYRIGHT_FILE	  = COPYRIGHT
KMOD_optional_LICENSE_FILE		  = LICENSE

.ifndef DEBUG
# Do not include the template module into the final image.
add_subdir_kmodule:
.endif

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/module.mk"
