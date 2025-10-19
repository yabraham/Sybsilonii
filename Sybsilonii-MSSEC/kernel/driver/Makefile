
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  File name   : Makefile                                                                       ##
 ##  Description : Building recipe for the example kernel driver modules.                         ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SRCS = \
	kdrv.c						\
	kdrv_elf.c					\
	layout.lds					\
	namespace.c					\
	address_space.c			\
	symbols.c					\
	thread.c						\
	init.c						\
	status.c

SUBDIRS = \
	template

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

.PHONY: prepare-sysroot
prepare-sysroot:
	${Q}mkdir -p ${DRIVER_SYSROOT}/
	${Q}mkdir -p ${DRIVER_SYSROOT}/lib/
	${Q}mkdir -p ${DRIVER_SYSROOT}/include/

install-driverspace-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}
	${Q}mkdir -p ${SYSROOT_INCDIR}/driver
	${Q}mkdir -p ${SYSROOT_INCDIR}/module/
	${Q}cp -RP ${BASEDIR}/include/types.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/standards.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/assert.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/assertion.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/assembly/ ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/assembler.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/string.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/module/kmod_types.h ${SYSROOT_INCDIR}/module/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/module/kmod_header.h ${SYSROOT_INCDIR}/module/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/driver/kdriver.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/driver/kdrv_types.h ${SYSROOT_INCDIR}/driver/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/driver/kdrv_header.h ${SYSROOT_INCDIR}/driver/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/check_types.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/architecture.h ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/types/ ${SYSROOT_INCDIR} ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/system/ ${SYSROOT_INCDIR} ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/debugging/ ${SYSROOT_INCDIR} ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/debug/ ${SYSROOT_INCDIR} ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/driver/driverland/./ ${SYSROOT_INCDIR}/driver/ ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/utilities/ ${SYSROOT_INCDIR} ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/vectorization/ ${SYSROOT_INCDIR} ${verbose-stderr-redirect}

.PHONY: sysroot
sysroot:
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR} -fmakedefs/Makefile.driver sysroot-headers
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR} -fmakedefs/Makefile.driver sysroot-libraries
