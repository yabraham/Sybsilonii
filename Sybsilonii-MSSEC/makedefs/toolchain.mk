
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
# Makefile.toolchain - Toolchain and cross-compiler
# -------------------------------------------------------------------------------------

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: please define $$BASEDIR to refer to the codebase root directory. ${MK_RST}
.endif

.if !defined(TOOLCHAIN) || "${TOOLCHAIN}" == ""
.error ${MK_ERR} ERROR: please define $$TOOLCHAIN or $$COMPILER to a supported toolchain under makedefs/toolschains. ${MK_RST}
.endif # ${TOOLCHAIN}

.export TOOLCHAIN
.export COMPILER

.if !defined(CROSS_COMPILE) || "${CROSS_COMPILE}" == ""
.ifdef COMPILER
CROSS_COMPILE = ${COMPILER}
.else
.if defined(CONFIG_CROSS_COMPILE) && "${CONFIG_CROSS_COMPILE}" != ""
CROSS_COMPILE = ${CONFIG_CROSS_COMPILE}
.endif # CONFIG_CROSS_COMPILE
.endif # COMPILER
.endif # !CROSS_COMPILE

.export CROSS_COMPILE

.if !exists(${BASEDIR}/makedefs/toolchains/${TOOLCHAIN}.mk)
.error ${MK_ERR} ERROR: Invalid toolchain (${TOOLCHAIN}) - $$TOOLCHAIN must refer to a supported toolchain that is available under makedefs/toolchains/ ${MK_RST}
.endif

# Cross compiling
# ---------------------------------------------------------------------------
# Cross compilation is accomplished by satisfying these two conditions:
# 1 The target architecture or platform should be set ($ARCH or $PLATFORM respectively)
#   either as an environment variable or passing it as a paramter (make ARCH=<ARCH>)
#   (The default architecture is the host where make is executed on).
# 2 The cross compiler should be set ($CROSS_COMPILE) either as an environment variable,
#   passing it as a parameter (make CROSS_COMPILE=<COMPILER>), or definining it in
#   the chosen system configuration file (configurations/<CONFFILE>).
#   PLEASE NOTE: The CROSS_COMPILE variable is actually the prefix of all the
#   executables.
#   (The default value for CROSS_COMPILE depends on the architecture)

TOOLCHAIN_CC_FLAGS	?= ${CONFIG_SYSTEM_TOOLCHAIN_CC_FLAGS}
TOOLCHAIN_CXX_FLAGS	?= ${CONFIG_SYSTEM_TOOLCHAIN_CXX_FLAGS}
TOOLCHAIN_CPP_FLAGS	?= ${CONFIG_SYSTEM_TOOLCHAIN_CPP_FLAGS}
TOOLCHAIN_AS_FLAGS	?= ${CONFIG_SYSTEM_TOOLCHAIN_AS_FLAGS}
TOOLCHAIN_LD_FLAGS	?= ${CONFIG_SYSTEM_TOOLCHAIN_LD_FLAGS}

INCLUDE_DIRS = ${O_BASE}/configurations ${O_BASE}/architectures/${ARCH}/configurations ${O_BASE}/headers
HOST_INCLUDE_DIRS = ${O_BASE}/configurations ${O_BASE}/architectures/${ARCH}/configurations ${O_BASE}/headers
LIBRARY_DIRS = ${O}/lib ${O_BASE}/architectures/${ARCH}/lib
.if defined(PLATFORM) && "${PLATFORM}" != ""
INCLUDE_DIRS += ${BASEDIR}/platforms/${PLATFORM}/include
LIBRARY_DIRS += ${O_BASE}/platforms/${PLATFORM}/lib
.endif

.export SUBDIR_INCLUDE_LIBS
.export SUBDIR_INCLUDE_DIRS

INCLUDE_DIRS += ${BASEDIR}/architectures/${ARCH}/include ${BASEDIR}/include
INCLUDE_DIRS += ${SUBDIR_INCLUDE_DIRS}
LIBRARY_DIRS += ${SUBDIR_LIBRARY_DIRS}

.-include "${BASEDIR}/architectures/${ARCH}/makedefs/toolchain.mk"
.-include "${BASEDIR}/platforms/${PLATFORM}/makedefs/toolchain.mk"
.include "${BASEDIR}/makedefs/toolchains/${TOOLCHAIN}.mk"
.-include "${.CURDIR}/makedefs/toolchains/${TOOLCHAIN}.mk"

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
