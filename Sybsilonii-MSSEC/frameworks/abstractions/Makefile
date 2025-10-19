
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  HAL Makefile                                                                                 ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SUBDIRS = \
	classes	 				\
	primitives				\
	machine					\
	processor				\
	devices

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

install-driverspace-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}/hal
	${Q}cp -R ${BASEDIR}/include/hal/. ${SYSROOT_INCDIR}/hal/./
