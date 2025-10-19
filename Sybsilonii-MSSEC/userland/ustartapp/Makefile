
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  File name   : Makefile                                                                       ##
 ##  Description : Building recipe for the initial userspace program (ustartapp).                 ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

UPROGRAM = ustartapp

UPROG_VERSION = 0x100
# Textual description of the user program (optional)
UPROG_DESCRIPTION = Userland startup process

UPROG_HDR = header.c
UPROG_SRCS = \
	main.c 		\
	startup.S

# Optional variables
UPROG_optional_DESCRIPTION_FILE = DESCRIPTION
UPROG_optional_COPYRIGHT_FILE	  = COPYRIGHT
UPROG_optional_LICENSE_FILE	  = LICENSE

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/uprogram.mk"
