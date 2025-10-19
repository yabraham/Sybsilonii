
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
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

# -------------------------------------------------------------------------------------
# Makefile.depends - File depenedcies
# -------------------------------------------------------------------------------------

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly ${MK_RST}
.endif

.if !defined(SUBDIR_NAME) || "${SUBDIR_NAME}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly ${MK_RST}
.endif

.if !empty(SRCS)
.for _src in ${SRCS:u}
 _dep_incfile := ${D}/${_src}.${DEPENDS_SUFFIX}
SRC_DEP_FILES-/${SUBDIR_NAME}/${_src} := ${_dep_incfile}
SRC_DEP_FILES-/${SUBDIR_NAME:}/${_src} := ${SRC_DEP_FILES-/${SUBDIR_NAME:}/${_src}:S/\/\//\//g}
.endfor
.endif

.if !empty(KMOD_SRCS)
.for _src in ${KMOD_SRCS:u}
 _dep_incfile := ${D}/${_src}.${DEPENDS_SUFFIX}
SRC_DEP_FILES-/${SUBDIR_NAME}/${_src} := ${_dep_incfile}
SRC_DEP_FILES-/${SUBDIR_NAME:}/${_src} := ${SRC_DEP_FILES-/${SUBDIR_NAME:}/${_src}:S/\/\//\//g}
.endfor
.endif

.if !empty(HOST_SRCS)
.for _src in ${HOST_SRCS:u}
 _dep_incfile := ${D}/${_src}.${DEPENDS_SUFFIX}
HOST_SRC_DEP_FILES-/${SUBDIR_NAME}/${_src} := ${_dep_incfile}
HOST_SRC_DEP_FILES-/${SUBDIR_NAME:}/${_src} := ${HOST_SRC_DEP_FILES-/${SUBDIR_NAME:}/${_src}:S/\/\//\//g}
.endfor
.endif

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
