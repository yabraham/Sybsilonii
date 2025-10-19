
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Make configuration and parameters.                                                           ##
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

# _____________________________________________________________________________________________________
# Output directory (absolute or relative)
#

.export BASEDIR := ${BASEDIR:tA}

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: please define $$BASEDIR to refer to the codebase root directory ${MK_RST}
.endif

.export O_BASE := ${O:tA}

SUBDIR_NAME = ${.CURDIR:S/^${BASEDIR:tA}//g}
SUBDIR_NAME := ${SUBDIR_NAME:S/\///}
SUBDIR_NAME := ${SUBDIR_NAME:S/\/$//}

.if "${SUBDIR_NAME}" == ""
SUBDIR_NAME = .
.endif

.READONLY: SUBDIR_NAME

O := ${O_BASE}/${SUBDIR_NAME}
O := ${O:S/\/\//\//g}
O := ${O:S/\/$//}
.export O

.export DESTDIR ?= ${O}

COMBINED_LINKER_SCRIPT_INCLUDE_FILE=${O_BASE}/kernel/linker/kernel_layout.lds.inc

objnamePREFIX =
objnameSUFFIX = .o
libnamePREFIX = lib
libnameSUFFIX = .a
subdirlibnamePREFIX =
subdirlibnameSUFFIX = .lo
DEPENDS_SUFFIX = deps
DEBUG_EXT ?= .debug
PROFILING_EXT ?= .prof
CHECKER_EXT ?= .Trep
SYMBOL_INFO_FILE_EXT ?= .symmap
PREPROCESSOR_OUTPUT_EXT ?= .i
GENERATED_ASM_FILE_EXT ?= .s

drvlibnamePREFIX = ${libnamePREFIX}
drvlibnameSUFFIX = ${libnameSUFFIX}
drvsubdirlibname = ${subdirlibnameSUFFIX}

SUBDIR_OBJS_LIB_BASENAME = subdirobjs

.export SUBDIR_OBJS_LIB ?= ${SUBDIR_OBJS_LIB_BASENAME}${libnameSUFFIX}
.export SUBDIR_OBJS_RELOCATABLE ?= ${SUBDIR_OBJS_LIB_BASENAME}${subdirlibnameSUFFIX}

.export SUBDIR_SYSTEM_OBJS_LIB ?= ${SUBDIR_OBJS_LIB_BASENAME}.sys${libnameSUFFIX}
.export SUBDIR_DRIVER_OBJS_LIB ?= ${SUBDIR_OBJS_LIB_BASENAME}.drv${libnameSUFFIX}
.export SUBDIR_USER_OBJS_LIB ?= ${SUBDIR_OBJS_LIB_BASENAME}.user${libnameSUFFIX}

.export MERGED_SUBDIRS_LIBNAME = ${SUBDIR_OBJS_LIB:R}.merged.${SUBDIR_OBJS_LIB:E}
.export MERGED_SUBDIRS_RELOCATABLE = ${SUBDIR_OBJS_RELOCATABLE:R}.merged.${SUBDIR_OBJS_RELOCATABLE:E}

.export SUBDIR_BUILD_TIMESTAMP = .build_timestamp

.macro set_flags
.if "${$1}" != ""
.if "${$1}" != "1" && "${$1}" != "y" && "${$1}" != "Y" && "${$1}" != "0" && "${$1}" != "n" && "${$1}" != "N"	\
	&& "${$1}" != "yes" && "${$1}" != "YES" && "${$1}" != "NO" && "${$1}" != "no"
.error ${MK_ERR} ERROR: Invalid value for $1 (${$1}). Set $1 to eitehr ‘yes’ or ‘no’. ${MK_RST}
.endif
.if "${$1}" == "1" || "${$1}" == "y" || "${$1}" == "Y" || "${$1}" == "yes" || "${$1}" == "YES"
$1=y
.else
$1=n
.endif
.else
$1=n
.endif
.endmacro

.if "${P}" != "0" && "${P}" != "n" && "${P}" != "N" && "${Q}" != ""
MK_RST ?= [0m
MK_ERR ?= [0m[38;15;41m
MK_INFO ?= [0m[38;5;41m
.endif

.if defined(MACHINE) && "${MACHINE}" != "unknown"
HOST_ARCH = ${MACHINE}
.else
HOST_ARCH != uname -m 2>/dev/null
.endif

.if "${HOST_ARCH}" == ""
.error ${MK_ERR} ERROR: Could not detect the host architecture automatically for host tools build. ${MK_INFO} Please pass $$HOST_ARCH to make manually${MK_RST}
.endif # HOST_ARCH

.export HOST_ARCH

# _____________________________________________________________________________________________________
# General parameters
#

.if "${Z}" == ""
Z=MAX
.elif "${Z}" == "0"
DISABLE_COMPILER_OPTIMIZATION = y
.else
COMPILER_OPTIMIZATION_LEVEL = ${Z}
.endif

.export Z
.export DISABLE_COMPILER_OPTIMIZATION
.export COMPILER_OPTIMIZATION_LEVEL

OBJECT_FILES = *${objnameSUFFIX} *${libnameSUFFIX}
.if "${SYMBOL_INFO_FILE_EXT}," == ""
.error define SYMBOL_INFO_FILE_EXT
.endif
SYMBOLS_INFO_FILES = *${SYMBOL_INFO_FILE_EXT}
.if "${CHECKER_EXT}," == ""
.error define CHECKER_EXT
.endif
CHECKER_FILES = *${CHECKER_EXT} *${CHECKER_EXT}.*
ANALYSIS_FILES = *${SYMBOL_INFO_FILE_EXT} *${PREPROCESSOR_OUTPUT_EXT} *${GENERATED_ASM_FILE_EXT}
PREPROCESSOR_FILES = *${PREPROCESSOR_OUTPUT_EXT}
DEBUG_FILES = *${DEBUG_EXT}
PROFILING_FILES = *${PROFILING_EXT}
UNIT_TEST_FILES = unit_test_*

.export VERSION != cat ${BASEDIR}/VERSION 2>/dev/null

.if !defined(PAGER) || "${PAGER}" == ""
PAGER != echo $$PAGER 2>/dev/null
.if "${PAGER}" == ""
PAGER = | more
.endif
.else
PAGER := | ${PAGER}
.endif

.call set_flags RELAX
.call set_flags COLOR

.if "${P}" != ""
.if "${P}" != "0" && "${P}" != "1" && "${P}" != "2"
.error ${MK_ERR} ERROR: Invalid value for P ($P). Set it to eitehr 0, 1 or 2. ${MK_RST}
.endif
.endif

P=1
.if "${P}" == "2"
COLOR=1
.elif "${P}" == "0"
COLOR=0
.elif "${P}" == "1"
.if "${MAKE_TERMOUT}" == ""
COLOR=1
.else
COLOR=0
.endif
.endif

.export P
.export COLOR

# _____________________________________________________________________________________________________
# Quietness toggle
#
.if defined(Q) && "${Q}" != "@"
.if "${Q}" != "" && "${Q}" != "0" && "${Q}" != "1" && "${Q}" != "y" && "${Q}" != "Y" && "${Q}" != "n" && "${Q}" != "N" && "${Q}" != "@"	\
	&& "${Q}" != "YES" && "${Q}" != "yes" && "${Q}" != "NO" && "${Q}" != "no"
.error ${MK_ERR} ERROR: The given value (${Q}) of $$Q is not valid. Please issue ‘make help’ ${MK_RST}
.endif
silent-redirect = > /dev/null
.else
Q=@
silent-redirect =
.export Q
.endif

.if "${Q}" == ""
NO_MK_COLORS=1
.endif

# _____________________________________________________________________________________________________
# Verbosity toggle
#
.if !defined(V) || "${V}" == ""
V=1
.elif "${V}" != "0" && "${V}" != "1" && "${V}" != "2"
.error ${MK_ERR} ERROR: The given value (${V}) of $$V is not valid. Please issue ‘make help’ ${MK_RST}
.endif

.if "${Q}" != ""
.if ${V} == 0
verbose-redirect = /dev/null 2>&1 || { status=$$?; echo "Failed! (error code is $$status)"; exit $$status; }
verbose-stderr-redirect = 2> /dev/null
.elif ${V} == 1
verbose-redirect = > /dev/null
#verbose-stderr-redirect = 2> /dev/null || { status=$$?; echo "Failed! (error code is $$status)"; exit $$status; }
.endif
.endif

#PROMPT_NL=-n
PROMPT_NL=
.if "${V}" == "1" && "${Q}" == "0"
PROMPT_NL=
.endif

.if "${Q}" != ""
PROMPT_LINE_PREFIX="${PROMPT_NL}"
PROMPT_LINE_INFIX=${LGREEN}■"${MK_RST} "
PROMPT_LINE_SUFFIX=${LGREEN}${BOLD}...${RST}
PROMPT_SECTION_DIVIDER=" - "
#PRINT_SUCCESS_PROMPT=@echo -n "${MK_RST}OK"
.else
PROMPT_LINE_PREFIX="${PROMPT_NL}"
PROMPT_LINE_INFIX=
PROMPT_LINE_SUFFIX=:
PROMPT_SECTION_DIVIDER=
.endif

# _____________________________________________________________________________________________________
# Depenency directory (absolute or relative)
#
.if defined(D) && "${D}" != ""
D := ${D:tA}
.else
D := ${O}/dependencies
.endif

# _____________________________________________________________________________________________________
# Checker (static code analyzer) toggle
#
.if "${C}" == ""
C=0
.elif "${C}" != "0" && "${C}" != "1" && "${C}" != "y" && "${C}" != "Y" && "${C}" != "F"									\
	&& "${C}" != "YES" && "${C}" != "yes" && "${C}" != "n" && "${C}" != "N" && "${C}" != "NO" && "${C}" != "no"
.error ${MK_ERR} ERROR: The given value (${C}) for $$C is not valid. Please issue ‘make help’ ${MK_RST}
.endif

.if "${C}" == "1" || "${C}" == "y" || "${C}" == "Y"
C=1
.endif

# _____________________________________________________________________________________________________
# Static analyzer reports directory (absolute or relative)
#
.if defined(C) && "${C}" == "F"
checker-redirect = > ${O}/analysis/${<:T}${CHECKER_EXT} 2>&1
.else
checker-redirect = ${verbose-stderr-redirect}
.endif

# _____________________________________________________________________________________________________
# Analysis toggle
#
.call set_flags A

.export A

SYSCONF_MK_FILE = ${O_BASE}/configurations/system_configuration.mk
SYSCONF_C_FILE = ${O_BASE}/configurations/system_configuration.h

.if "${.TARGETS}" != "help" && "${.TARGETS}" != "config" && "${.TARGETS}" != "prepare-environment"
.include "${SYSCONF_MK_FILE}"
.endif

# _____________________________________________________________________________________________________
# Common parameters
#

.if !defined(PRETTY_PLATFORM) || "${PRETTY_ARCH}" == ""
PRETTY_ARCH = ${ARCH}
.endif

.if !defined(PRETTY_PLATFORM) || "${PRETTY_PLATFORM}" == ""
PRETTY_PLATFORM = ${PLATFORM}
.endif

.if defined(UNIT_TEST)
STANDALONE = y
UNIT_TEST = y
.if exists(unit-tests/Makefile)
SUBDIRS += unit-tests/
.endif
.endif

DISTBASE			= ${O}/distribution
HOST_TOOLS_DIR	= ${BASEDIR}/host-tools
PATCHES_DIR		= ${BASEDIR}/patches

HOST_TOOLS_BUILD_DIR	!= readlink -e ${O}/build_host-tools || exit 0
BUILD_DIR				!= readlink -e ${O}/build_target_${ARCH} || exit 0
INSTALL_DIR				!= readlink -e ${O}/install_target_${ARCH} || exit 0
IMAGES_DIR				!= readlink -e ${O}/binaries_target_${ARCH} || exit 0
SYSROOT_DIR				= ${O_BASE}/sysroot

USERLAND_SYSROOT = ${O_BASE}/sysroot/user/
DRIVER_SYSROOT = ${O_BASE}/sysroot/driver/

TOOLCHAIN_SYSROOT_DONE_FLAG		= ${SYSROOT_DIR}/.toolchain_sysroot_deployed
KERNEL_MODULES_INSTALL_DONE_FLAG	= ${SYSROOT_DIR}/.kernel_modules_installed
KERNEL_HEADERS_INSTALL_DONE_FLAG	= ${SYSROOT_DIR}/.kernel_headers_installed

VERIFY_DONE_FLAG		= .verify_done
UNPACK_DONE_FLAG		= .unpack_done
PATCH_DONE_FLAG		= .patch_done
PATCH_PRE_FLAG			= .patch_pre_done
PATCH_POST_DONE_FLAG	= .patch_post_done
CONFIG_DONE_FLAG		= .configure_done
BUILD_DONE_FLAG		= .build_done
PREPARE_DONE_FLAG		= .prepare_done
DIST_COPY_DONE_FLAG	= .distcopy_done
INSTALL_DONE_FLAG		= .install_done

stage-complete-msg = @echo "${BWHITE} --- Stage completed successfully ---${RST}"

.call set_flags DEBUG
.call set_flags DEBUG_VERBOSE
.call set_flags DBGV
.call set_flags DIAGNOSTICS
.call set_flags FUNCTION_TRACE
.call set_flags FT
.call set_flags STANDALONE
.call set_flags TOOLS_DEBUG
.call set_flags TOOLS_DEBUG_VERBOSE
.call set_flags PROF

.if "${FT}" == "y"
FUNCTION_TRACE=y
.endif

.if "${DEBUG_VERBOSE}" == "y" || "${DBGV}" == "y"
DEBUG = y
DEBUG_VERBOSE = y
.endif

.if "${DIAGNOSTICS}" == "y"
DIAGNOSTICS = y
DEBUG = y
.endif

.if "${TOOLS_DEBUG_VERBOSE}" == "y"
TOOLS_DEBUG = y
TOOLS_DEBUG_VERBOSE = y
.endif

KERNEL_FLAG	= __KERNEL__
KMOD_FLAG	= __KMOD__ ${KERNEL_FLAG}
SYSTEM_FLAG	= __SYSTEM__
KDRV_FLAG	= __KDRV__ __KMOD__
USER_FLAG	= __USERLAND__

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
