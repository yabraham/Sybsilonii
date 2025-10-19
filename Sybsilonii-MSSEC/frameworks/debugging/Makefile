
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

SRCS = \
	printf.c			\
	assertion.c

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

.PHONY: install-driverspace-headers
install-driverspace-headers:
	${Q}mkdir -p  ${SYSROOT_INCDIR}/debugging/
	${Q}cp -RP ${BASEDIR}/include/debugging/*.h ${SYSROOT_INCDIR}/debugging/ ${verbose-stderr-redirect}
	${Q}cp -RP ${.CURDIR}/include/printf.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}

.PHONY: install-driverspace-libraries
install-driverspace-libraries:
	${Q}cp -RPv ${O}/${SUBDIR_OBJS_LIB} ${SYSROOT_LIBDIR}/${drvlibnamePREFIX}debugging${drvlibnameSUFFIX}
