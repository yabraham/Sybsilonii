
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Architectures Makefile                                                                       ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

BASEDIR = ${.CURDIR}/..

.include "${BASEDIR}/makedefs/console.mk"
.if !make(help)
.-include "${BASEDIR}/makedefs/architectures/aliases.mk"
.endif

SUBDIRS = ${ARCH}/

.if !make(help)
.if !defined(ARCH) || "${ARCH}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly ${MK_RST}
.endif
.endif # !help

.include "${BASEDIR}/makedefs/subdir.mk"
