
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  ACPI Subsystem Makefile                                                                      ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SRCS = \
	address_space.c				\
	subsystem.c						\
	status.c							\
	layout.lds

SUBDIRS = \
	osapi			\
	osl			\
	acpica

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/subsystems/acpi/makedefs/Makefile.inc"
.include "${BASEDIR}/makedefs/subdir.mk"
.-include "${BASEDIR}/subsystems/acpi/makedefs/Makefile.post.inc"
