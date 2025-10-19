
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Master make definitions for kernel loadable module generation.                               ##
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

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly ${MK_RST}
.endif

.if !defined(KDRV) || "${KDRV}" == ""
.error ${MK_ERR} ERROR: Define the kernel driver module filename $$KDRV ${MK_RST}
.endif

# Strip invalid characters from the driver's name
KDRV := ${KDRV:S/ //g:S/-/_/g}

.PHONY: all
all: kdrv-locals

SUBDIR_NAME = ${.CURDIR:S/^${BASEDIR:tA}//g}
SUBDIR_NAME := ${SUBDIR_NAME:S/\///}
SUBDIR_NAME := ${SUBDIR_NAME:S/\/$//}

.if "${SUBDIR_NAME}" == ""
SUBDIR_NAME = .
.endif

.READONLY: SUBDIR_NAME

KDRV_BASEDIR = ${BASEDIR}/kernel/driver
KMOD_BASEDIR=${BASEDIR}/kernel/module

KDRV_PREFIX ?= KDRV
KDRV_INFIX ?= kdrv
KDRV_OBJ_SUFFIX ?= kdrv.bix
KDRV_intermediate_suffix ?= i

KDRV_LINK_DESC_TEXT ?= Building the kernel loadable driver

KDRV_basename = ${KDRV:T:R}
KDRV_intermediate = ${O}/intermediate/${KDRV_basename}.${KDRV_INFIX}${KDRV_intermediate_suffix}.o
KDRV_output_obj = ${O}/${KDRV_basename}.${KDRV_OBJ_SUFFIX}
KDRV_builtin_obj = ${KDRV_output_obj:H}/builtin/${KDRV_output_obj:T}_builtin

#KDRV_depended_libs ?= api kddf

.if !defined(KDRV_SRCS) || "${KDRV_SRCS}" == ""
.error ${MK_ERR} ERROR: The driver module (${KDRV}) has no source files. Please define with KDRV_SRCS in the Makefile ${MK_RST}
.endif

.ifdef KDRV_optional_DEPENDENCIES_FILE
dependencies_file_flag = -DKMOD_DEPENDENCIES_FILE=${KDRV_optional_DEPENDENCIES_FILE}
KDRV_AS_PREPROCESSOR_FLAGS += ${dependencies_file_flag}
.endif
.ifdef KDRV_optional_DESCRIPTION_FILE
description_file_flag = -DKMOD_DESCRIPTION_FILE=${KDRV_optional_DESCRIPTION_FILE}
KDRV_AS_PREPROCESSOR_FLAGS += ${description_file_flag}
.endif
.ifdef KDRV_optional_COPYRIGHT_FILE
copyright_file_flag = -DKMOD_COPYRIGHT_FILE=${KDRV_optional_COPYRIGHT_FILE}
KDRV_AS_PREPROCESSOR_FLAGS += ${copyright_file_flag}
.endif
.ifdef KDRV_optional_LICENSE_FILE
license_file_flag = -DKMOD_LICENSE_FILE=${KDRV_optional_LICENSE_FILE}
KDRV_AS_PREPROCESSOR_FLAGS += ${license_file_flag}
.endif

.include "${BASEDIR}/makedefs/general.mk"
.include "${BASEDIR}/makedefs/recipes.mk"
.include "${BASEDIR}/makedefs/dependencies.mk"
.include "${BASEDIR}/makedefs/driverland.mk"

KDRV_binary = ${O}/intermediate/${KDRV_basename}.bin
KDRV-post-srcfile = ${O}/intermediate/${KDRV_basename}.post.asm
KDRV-post-objfile = ${O}/intermediate/${KDRV_basename}.post.o

KDRV_HDR_obj = ${O}/${KDRV_basename}.hdr.o
KDRV_INIT_obj = ${O}/${KDRV_INIT:S/.c/.${KDRV_INFIX}.o/}
KDRV_src_objs = ${KDRV_OBJS}

.if defined(KDRV_LDS) && "${KDRV_LDS}" != ""
.if "${KDRV_LDS:T}" == "${KDRV_LDS}"
KDRV_LDS_source = ${.CURDIR}/${KDRV_LDS}
.else
KDRV_LDS_source = ${KDRV_LDS:tA}
.endif
.else
KDRV_LDS_source = ${KDRV_BASEDIR}/kdrv.lds
.endif

KDRV_SRC_objs = ${KDRV_SRCS:M*.c} ${KDRV_SRCS:M*.cxx} ${KDRV_SRCS:M*.S}
KDRV_SRC_objs := ${KDRV_SRC_objs:S/.c$/.${KDRV_INFIX}.o/g:S/.cxx$/.${KDRV_INFIX}.o/g:S/.S$/.${KDRV_INFIX}.o/g:S/.y$/.${KDRV_INFIX}.o/g:S/.l$/.${KDRV_INFIX}.o/g:S/.m4$/.${KDRV_INFIX}.o/g}
.call add_directory_prefix KDRV_SRC_objs,${KDRV_SRC_objs},${O}

KDRV_SRC_objs += ${KDRV_OBJS}

.if (!defined(KDRV_SRC_objs) || "${KDRV_SRC_objs}" == "") && "${KDRV_OBJS}" == ""
.error ${MK_ERR} ERROR: The kernel module (${KDRV}) has no object files. Please define with KDRV_SRCS in the Makefile ${MK_RST}
.endif

KDRV_SRC_objs += ${O}/module.${KDRV_INFIX}.o
kdrv-lds = ${O}/${KDRV_basename}.${KDRV_INFIX}.lds

_deps_subdirs=${KDRV_SRC_objs}${kdrv-lds}
.BEGIN:
.call mkdir-subdirectory
.if "${_deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.undef _deps_subdirs

.PHONY: kdrv-locals
kdrv-locals: ${KDRV_output_obj}

#.if !defined(KDRV_DEFER_LINKING) || ${KDRV_DEFER_LINKING} != yes
${KDRV_output_obj}: ${KDRV_HDR_obj} ${KDRV_INIT_obj} ${KDRV_intermediate} ${KDRV_SRC_objs} ${kdrv-lds} ${KDRV_binary} ${KDRV-post-objfile}
.call KDRV_generate-driver-module ${KDRV-post-objfile} ${KDRV_HDR_obj} ${KDRV_INIT_obj} ${KDRV_SRC_objs},${KDRV_output_obj},${kdrv-lds}
#.else
#${KDRV_output_obj}: ${KDRV_HDR_obj} ${KDRV_INIT_obj} ${KDRV_SRC_objs} ${kdrv-lds} ${KDRV_SRC_objs}
#.endif

${KDRV_builtin_obj}: ${KDRV_output_obj}
	@mkdir -p ${.TARGET:H}
	@cp ${KDRV_output_obj} ${.TARGET}
	${Q}${STRIP} -g ${.TARGET}

${KDRV_HDR_obj}: ${KDRV_HDR}
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${KDRV_PREFIX}:CC]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the driver module header ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${.TARGET:T}’${GREEN}${COMPILE_LEGEND_T}${GREEN} from ${FNCOLOR}${.ALLSRC}${RST}${PROMPT_LINE_SUFFIX} "
.call KDRV_compile-c-source-file-quiet ${KDRV_HDR},${.TARGET}

${KDRV_INIT_obj}: ${KDRV_INIT}
.call KDRV_compile-c-source-file-explicit ${KDRV_INIT},${.TARGET}

${KDRV_intermediate}: ${KDRV_SRC_objs} ${kdrv-lds}
.call TOOLCHAIN_KDRV_execute-linker ${KDRV_SRC_objs},${KDRV_intermediate},,,,yes,

${KDRV_binary}: ${KDRV_intermediate}
.call KDRV_generate-binary ${.TARGET},${KDRV_intermediate}

${KDRV-post-srcfile}: ${KDRV_binary}
	${Q}if ! ${O_BASE}/host-tools/checksum/crc64sum ${KDRV_binary} > /dev/null 2>&1; then 																														\
		echo "${MK_ERR} ERROR: Could not produce the CRC64 checksum of driver module ‘${KDRV_binary}’ using the host utility ‘${O_BASE}/host-tools/checksum/crc64sum’ ${MK_RST}"; 	\
		exit 1; 																																																						\
	fi
	${Q}crc64value=`${O_BASE}/host-tools/checksum/crc64sum ${KDRV_binary}`; 														\
	echo "# This file was autogenerated (do not modify it manually)" > ${KDRV-post-srcfile};									\
	echo "# The following is the CRC64 checksum of the driver module ${KDRV_output_obj}:" >> ${KDRV-post-srcfile};		\
	echo ".section .checksum, \"\", @progbits" >> ${KDRV-post-srcfile}; \
	echo ".quad 0x$${crc64value}" >> ${KDRV-post-srcfile}

${KDRV-post-objfile}: ${KDRV-post-srcfile}
.call TOOLCHAIN_execute-assembler ${KDRV-post-srcfile},${.TARGET}

.call define_target_for_source_file KDRV_SRCS,c,${KDRV_INFIX}.o,${O},KDRV_compile-c-source-file-explicit,KDRV_check-c-source-file
.call define_target_for_source_file KDRV_SRCS,cxx,${KDRV_INFIX}.o,${O},KDRV_compile-cxx-source-file-explicit,KDRV_check-cxx-source-file
.call define_target_for_source_file KDRV_SRCS,S,${KDRV_INFIX}.o,${O},KDRV_assemble-source-file-explicit,KDRV_check-assembly-source-file

${O}/module.${KDRV_INFIX}.o: ${KMOD_BASEDIR}/module.S ${KDRV_optional_DESCRIPTION_FILE} ${KDRV_optional_COPYRIGHT_FILE} ${KDRV_optional_LICENSE_FILE}
.call KDRV_assemble-source-file-explicit ${KMOD_BASEDIR}/module.S,${O}/module.${KDRV_INFIX}.o

${kdrv-lds}: ${KDRV_LDS_source}
	-@mkdir -p ${kdrv-lds:H} > /dev/null 2>&1 || echo > /dev/null 2>&1
.call KDRV_preprocess-linker-script-explicit ${.ALLSRC},${kdrv-lds}

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
