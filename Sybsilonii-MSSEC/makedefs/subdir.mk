
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Makefile to be included by each subdirectory participating in the build process.             ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################
 ##                                                                                               ##
 ##   ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
 ##  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
 ##  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
 ##  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
 ##  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
 ##   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
 ##  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█
 ##                                                                                               ##
 ###################################################################################################

.if !defined(__${.PARSEDIR:tA}/${.PARSEFILE}__)
__${.PARSEDIR:tA}/${.PARSEFILE}__ = 1

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: please define $$BASEDIR to refer to the codebase root directory. ${MK_RST}
.endif

.export BASEDIR := ${BASEDIR:tA}
.READONLY: BASEDIR

SUBDIR_NAME = ${.CURDIR:S/^${BASEDIR:tA}//g}
SUBDIR_NAME := ${SUBDIR_NAME:S/\///}
SUBDIR_NAME := ${SUBDIR_NAME:S/\/$//}

.if "${SUBDIR_NAME}" == ""
SUBDIR_NAME = .
.endif

.READONLY: SUBDIR_NAME

_fmt_subdirs =
.for _subdir in ${SUBDIRS}
_fmt_subdirs += ${_subdir:S/\/$//}
.endfor

SUBDIRS := ${_fmt_subdirs}
.undef _fmt_subdirs

.if "${.execution_environment}" == "kernel"
SRCS := ${K_SRCS} ${SRCS}
.undef K_SRCS
.elif "${.execution_environment}" == "system"
S_SRCS := ${S_SRCS} ${SRCS}
.undef SRCS
.elif "${.execution_environment}" == "driver"
DRV_SRCS := ${DRV_SRCS} ${SRCS}
.undef SRCS
.elif "${.execution_environment}" == "userland"
U_SRCS := ${U_SRCS} ${SRCS}
.undef SRCS
.endif

.PHONY: all locals subdirs finish
all: locals subdirs finish
	@:

.PHONY: library builtin
libray builtin: ${O}/${SUBDIR_OBJS_LIB}

help:
.if exists(${.CURDIR}/Makefile.help)
	@${.MAKE} -B -j1 -f${.CURDIR}/Makefile.help ${PAGER}
.else
	@${.MAKE} -B -j1 -f${BASEDIR}/makedefs/Makefile.help ${PAGER}
.endif

.if make(help)
.include "${BASEDIR}/makedefs/config.mk"
.else

.-include "${.CURDIR}/makedefs/Makefile.pre.mk"
.include "${BASEDIR}/makedefs/general.mk"
.include "${BASEDIR}/makedefs/dependencies.mk"
.include "${BASEDIR}/makedefs/driverland.mk"
.include "${BASEDIR}/makedefs/userland.mk"
.include "${BASEDIR}/makedefs/recipes.mk"
.include "${BASEDIR}/makedefs/Makefile.modules"
.-include "${.CURDIR}/makedefs/Makefile.post.mk"

.endif # !target(help)

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
