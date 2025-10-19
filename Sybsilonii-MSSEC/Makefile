
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##   Main Makefile for building Sybsilonii.                                                      ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

.MAKEFLAGS: -r

BASEDIR ?= ${.CURDIR:tA}
.export BASEDIR

.NOTPARALLEL:
.DELETE_ON_ERROR:

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: The root of the codebase could not be determined! ${MK_RST}
.endif

.if make(help)
.include "${BASEDIR}/makedefs/config.mk"
.MAKEFLAGS: -B
help:
	@${.MAKE} -B -j1 -f${BASEDIR}/makedefs/Makefile.help help ${PAGER}
.elif make(config)
COLOR=1
.include "${BASEDIR}/makedefs/console.mk"
.if !defined(O) || "${O}" == ""
.error ${MK_ERR} Please specify the root of the output directory as $$O parameter to make. ${MK_RST}
.endif # !O
config:
	@${.MAKE} -j1 ${.CMDLINE} -f${BASEDIR}/makedefs/Makefile.config config
.else # !make(help) && !make(config)
.DEFAULT: all
.PHONY: all
COLOR=1
.include "${BASEDIR}/makedefs/console.mk"
.if !defined(O) || "${O}" == ""
.error ${MK_ERR} Please specify the root of the output directory as $$O parameter to make. ${MK_RST}
.endif # !O
.PHONY: ${.TARGETS}
all ${.TARGETS}:
	-@mkdir -p ${O}/BUILD > /dev/null || echo > /dev/null 2>&1
	@${.MAKE} ${.CMDLINE} -f${BASEDIR}/makedefs/Makefile.main ${.TARGETS} | tee ${O}/BUILD/build.log
.endif
