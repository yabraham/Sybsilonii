
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  File name   : Makefile                                                                       ##
 ##  Description : Building recipe for the building kernel loadable module.                       ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SRCS = \
	kmod.c							\
	kmod_status.c					\
	kmod_elf.c						\
	kmod_directory.c				\
	kmodule_lkm_loader.c			\
	kmodule_lkm_linker.c			\
	status.c							\
	init.c

SUBDIRS = \
	template

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"
