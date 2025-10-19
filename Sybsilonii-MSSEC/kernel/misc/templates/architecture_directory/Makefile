
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  VENDOR ARCHITECTURE architecture Makefile                                                    ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SUBDIRS = \
	configurations/			\
	library/						\
	memory-management/		\
	frameworks/					\
	subsystems/					\
	debugging					\
	machine/						\
	multiprocessor/			\
	abstractions/				\
	kernel/						\
	power-management/			\
	firmwares/					\
	init/							\
	models/						\
	virtualization/			\
	userland						\
	diagnostics/				\
	documentation/

.if defined(PLATFORM) && "$(PLATFORM)" != ""
SUBDIRS += platforms/
.endif

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

.if !defined(ARCH) || "${ARCH}" == ""
.error ${MK_ERR} ERROR: $$ARCH must refer to an existing architecture subdirectory under architectures. ${MK_RST}

.if "${CPU}" != "" && !exists(${BASEDIR}/architectures/${ARCH}/processors/${CPU})
.error ${MK_ERR} ERROR: $$CPU must refer to an existing processor subdirectory under architectures/${ARCH}/processors. ${MK_RST}
.endif
