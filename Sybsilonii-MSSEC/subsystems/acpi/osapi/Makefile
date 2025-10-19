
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
	acpi_objects_evaluation.c				\
	acpi_tables_parsing.c					\
	acpi_tables_enumeration.c				\
	acpi_devices_enumeration.c				\
	acpi_device.c								\
	acpi_printing.c

SUBDIRS = \
	tables		\
	devices

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/subsystems/acpi/makedefs/Makefile.inc"
.include "${BASEDIR}/makedefs/subdir.mk"
