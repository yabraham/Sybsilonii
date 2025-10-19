
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  ARM architecture Makefile                                                                    ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SUBDIRS = \
	configurations/			\
	init/							\
	library/						\
	memory-management/		\
	frameworks					\
	subsystems					\
	machine/						\
	abstractions/				\
	system-devices/			\
	power-management/			\
	processor					\
	firmwares/					\
	models/						\
	virtualization/			\
	bootstrap/					\
	diagnostics/				\
	documentation/				\
	miscellaneous/

.if "${.TARGETS}" == "help"
help:
	@${.MAKE} -j1 -f${.CURDIR}/makedefs/Makefile.help help ${PAGER}
.else

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

.if defined(CPU) && ("${CPU}" != "" && !exists(${BASEDIR}/architectures/${ARCH}/models/${CPU}))
.error ${MK_ERR} ERROR: $$CPU must refer to an existing processor subdirectory under architectures/${ARCH}/models. ${MK_RST}
.endif

.endif
