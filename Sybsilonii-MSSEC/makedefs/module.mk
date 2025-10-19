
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

.if !defined(KMOD) || "${KMOD}" == ""
.error ${MK_ERR} ERROR: Define the kernel module filename $$KMOD ${MK_RST}
.endif

# Strip invalid characters from the module's name
KMOD := ${KMOD:S/ //g:S/-/_/g}

.PHONY: all
all: kmod-locals

SUBDIR_NAME = ${.CURDIR:S/^${BASEDIR:tA}//g}
SUBDIR_NAME := ${SUBDIR_NAME:S/\///}
SUBDIR_NAME := ${SUBDIR_NAME:S/\/$//}

.if "${SUBDIR_NAME}" == ""
SUBDIR_NAME = .
.endif

.READONLY: SUBDIR_NAME

KMOD_BASEDIR=${BASEDIR}/kernel/module

KMOD_PREFIX ?= KMOD
KMOD_INFIX ?= kmod
KMOD_OBJ_SUFFIX ?= kmod.bix
KMOD_intermediate_suffix ?= i

KMOD_LINK_DESC_TEXT ?= Building the kernel loadable module

# $1: Source file
# $2: Output file
.macro KMOD_compile-c-source-file-quiet
.call TOOLCHAIN_KMOD_execute-c-compiler $1,$2
.endmacro

# $1: Source file
# $2: Output file
.macro KMOD_compile-cxx-source-file-quiet
.call TOOLCHAIN_KMOD_execute-cxx-compiler $1,$2
.endmacro

# $1: Source file
# $2: Output file
.macro KMOD_compile-c-source-file-explicit
	-@rm -f ${2} > /dev/null 2>&1
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${KMOD_PREFIX}:CC]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the C source file ${COMPILE_LEGEND_M}${GREEN}‘${FNCOLOR}${SUBDIR_NAME}/${1:T}${GREEN}’${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_KMOD_execute-preprocessor $1,${2:H}/../analysis/${2:T:R}.i
.call TOOLCHAIN_KMOD_execute-c-asm-translator $1,${2:H}/../analysis/${2:T:R}${GENERATED_ASM_FILE_EXT}
.endif
.call KMOD_compile-c-source-file-quiet $1,$2
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.if defined(analyze-c-source-file)
.call analyze-c-source-file ${2:H}/../analysis/,$1
.endif # defined(analyze-c-source-file)
.if defined(analyze-object-file)
.call analyze-object-file ${2:H}/../analysis/,$2
.endif # defined(analyze-object-file)
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro KMOD_compile-cxx-source-file-explicit
	-@rm -f ${2} > /dev/null 2>&1
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}[${KMOD_PREFIX}:CXX]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the C++ source file ${COMPILE_LEGEND_M}${GREEN}‘${FNCOLOR}${SUBDIR_NAME}/${1:T}${GREEN}’${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_KMOD_execute-preprocessor $1,${2:H}/../analysis/${2:T:R}.i
.call TOOLCHAIN_KMOD_execute-cxx-asm-translator $1,${2:H}/../analysis/${2:T:R}${GENERATED_ASM_FILE_EXT}
.endif
.call KMOD_compile-cxx-source-file-quiet $1,$2
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call analyze-cxx-source-file ${2:H}/../analysis/,$1
.call analyze-object-file ${2:H}/../analysis/,$2
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

# $1: Source file
# $2: Output file
.macro KMOD_assemble-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${KMOD_PREFIX}:AS]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the ${ARCH} assembly file ${COMPILE_LEGEND_M}${GREEN}‘${FNCOLOR}${SUBDIR_NAME}/${1:T}${GREEN}’${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_KMOD_execute-preprocessor-asm $1,${2:H}/transformation/${2:T:R}.asm
.call TOOLCHAIN_KMOD_execute-assembler ${2:H}/transformation/${2:T:R}.asm,$2
.endmacro

# $1: Source file
# $2: Output file
.macro KMOD_preprocess-linker-script-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${KMOD_PREFIX}:ldS]${RST} ${GREEN}Preparing the kernel module linker script file ‘${FNCOLOR}${1:S,^${BASEDIR}/,,}${GREEN}’${GREEN} for ${FNCOLOR}${2:T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_KMOD_execute-preprocessor-linker-script $1,${2:H}/${2:T:R}.lds
.endmacro

# $1: Source object files
# $2: Output file
# $3: Linker input script {optional}
# $4: Start address {optional}
# $5: Map output file {optional}
.macro KMOD_generate-kernel-module
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${KMOD_PREFIX}:LINK]${DGREEN} ${KMOD_LINK_DESC_TEXT} ‘${UNDERLINE}${FNCOLOR}${2:T}${DGREEN}’${RST}... "
.call TOOLCHAIN_KMOD_execute-linker $1,$2,$3,$4,generate-symbols-map,yes,,
.endmacro

.macro KMOD_generate-binary
.call generate-binary $1,$2,$3,$4,$5,$6,$7,$8
.endmacro

.macro KMOD_check-c-source-file
.call check-c-source-file $1,$2,$3,$4,$5,$6,$7,$8,$9
.endmacro

.macro KMOD_check-cxx-source-file
.call check-cxx-source-file $1,$2,$3,$4,$5,$6,$7,$8,$9
.endmacro

.macro KMOD_check-assembly-source-file
.call check-assembly-source-file
.endmacro

KMOD_basename = ${KMOD:T:R}
KMOD_intermediate = ${O}/intermediate/${KMOD_basename}.${KMOD_INFIX}${KMOD_intermediate_suffix}.o
KMOD_output_obj = ${O}/${KMOD_basename}.${KMOD_OBJ_SUFFIX}
KMOD_builtin_obj = ${KMOD_output_obj}_builtin
KMOD_builtin_obj = ${KMOD_output_obj:H}/builtin/${KMOD_output_obj:T}_builtin

.if (!defined(KMOD_SRCS) || "${KMOD_SRCS}" == "") && "${KMOD_OBJS}" == ""
.error ${MK_ERR} ERROR: The kernel module (${KMOD}) has no source files. Please define with KMOD_SRCS in the Makefile ${MK_RST}
.endif

.ifdef KMOD_optional_DEPENDENCIES_FILE
dependencies_file_flag = -DKMOD_DEPENDENCIES_FILE=${KMOD_optional_DEPENDENCIES_FILE}
KMOD_AS_PREPROCESSOR_FLAGS += ${dependencies_file_flag}
.endif
.ifdef KMOD_optional_DESCRIPTION_FILE
description_file_flag = -DKMOD_DESCRIPTION_FILE=${KMOD_optional_DESCRIPTION_FILE}
KMOD_AS_PREPROCESSOR_FLAGS += ${description_file_flag}
.endif
.ifdef KMOD_optional_COPYRIGHT_FILE
copyright_file_flag = -DKMOD_COPYRIGHT_FILE=${KMOD_optional_COPYRIGHT_FILE}
KMOD_AS_PREPROCESSOR_FLAGS += ${copyright_file_flag}
.endif
.ifdef KMOD_optional_LICENSE_FILE
license_file_flag = -DKMOD_LICENSE_FILE=${KMOD_optional_LICENSE_FILE}
KMOD_AS_PREPROCESSOR_FLAGS +=  ${license_file_flag}
.endif

.include "${BASEDIR}/makedefs/general.mk"
.include "${BASEDIR}/makedefs/recipes.mk"
.include "${BASEDIR}/makedefs/dependencies.mk"

KMOD_binary = ${O}/intermediate/${KMOD_basename}.bin
KMOD-post-srcfile = ${O}/intermediate/${KMOD_basename}.post.asm
KMOD-post-objfile = ${O}/intermediate/${KMOD_basename}.post.o

KMOD_HDR_obj = ${O}/${KMOD_basename}.hdr.o
KMOD_INIT_obj = ${O}/${KMOD_INIT:S/.c/.${KMOD_INFIX}.o/}

.if defined(KMOD_LDS) && "${KMOD_LDS}" != ""
.if "${KMOD_LDS:T}" == "${KMOD_LDS}"
KMOD_LDS_source = ${.CURDIR}/${KMOD_LDS}
.else
KMOD_LDS_source = ${KMOD_LDS:tA}
.endif
.else
KMOD_LDS_source = ${KMOD_BASEDIR}/kmod.lds
.endif

KMOD_SRC_objs = ${KMOD_SRCS:M*.c} ${KMOD_SRCS:M*.cxx} ${KMOD_SRCS:M*.S}
KMOD_SRC_objs := ${KMOD_SRC_objs:S/.c$/.${KMOD_INFIX}.o/g:S/.cxx$/.${KMOD_INFIX}.o/g:S/.S$/.${KMOD_INFIX}.o/g:S/.y$/.${KMOD_INFIX}.o/g:S/.l$/.${KMOD_INFIX}.o/g:S/.m4$/.${KMOD_INFIX}.o/g}
.call add_directory_prefix KMOD_SRC_objs,${KMOD_SRC_objs},${O}

KMOD_SRC_objs += ${KMOD_OBJS}

.if (!defined(KMOD_SRC_objs) || "${KMOD_SRC_objs}" == "") && "${KMOD_OBJS}" == ""
.error ${MK_ERR} ERROR: The kernel module (${KMOD}) has no object files. Please define with KMOD_SRCS in the Makefile ${MK_RST}
.endif

KMOD_SRC_objs += ${O}/module.${KMOD_INFIX}.o
kmod-lds = ${O}/${KMOD_basename}.${KMOD_INFIX}.lds

_deps_subdirs=${KMOD_SRC_objs}${kmod-lds}
.BEGIN:
.call mkdir-subdirectory
.if "${_deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.undef _deps_subdirs

.PHONY: kmod-locals
kmod-locals: ${KMOD_output_obj} ${KMOD_binary}

${KMOD_output_obj}: ${KMOD_HDR_obj} ${KMOD_INIT_obj} ${KMOD_intermediate} ${KMOD_SRC_objs} ${kmod-lds} ${KMOD_binary} ${KMOD-post-objfile}
.call KMOD_generate-kernel-module ${KMOD-post-objfile} ${KMOD_HDR_obj} ${KMOD_INIT_obj} ${KMOD_SRC_objs},${KMOD_output_obj},${kmod-lds}

${KMOD_builtin_obj}: ${KMOD_output_obj}
	@mkdir -p ${.TARGET:H}
	@cp ${KMOD_output_obj} ${.TARGET}
	${Q}${STRIP} -g ${.TARGET}

${KMOD_HDR_obj}: ${KMOD_HDR}
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${KMOD_PREFIX}:CC]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the kernel module header ${COMPILE_LEGEND_M}${GREEN}‘${FNCOLOR}${SUBDIR_NAME}/${.TARGET:T}${GREEN}’${COMPILE_LEGEND_T}${GREEN} from ${FNCOLOR}${.ALLSRC}${RST}${PROMPT_LINE_SUFFIX} "
.call KMOD_compile-c-source-file-quiet ${KMOD_HDR},${.TARGET}
	${Q}${STRIP} ${.TARGET}

${KMOD_INIT_obj}: ${KMOD_INIT}
.call KMOD_compile-c-source-file-explicit ${KMOD_INIT},${.TARGET}

${KMOD_intermediate}: ${KMOD_SRC_objs} ${kmod-lds}
.call TOOLCHAIN_KMOD_execute-linker ${KMOD_SRC_objs},${KMOD_intermediate},,,,yes,

${KMOD_binary}: ${KMOD_intermediate}
.call KMOD_generate-binary ${.TARGET},${KMOD_intermediate}

${KMOD-post-srcfile}: ${KMOD_binary}
	${Q}if ! ${O_BASE}/host-tools/checksum/crc64sum ${KMOD_binary} > /dev/null 2>&1; then 																														\
		echo "${MK_ERR} ERROR: Could not produce the CRC64 checksum of kernel module ‘${KMOD_binary}’ using the host utility ‘${O_BASE}/host-tools/checksum/crc64sum’ ${MK_RST}"; 	\
		exit 1; 																																																						\
	fi
	${Q}crc64value=`${O_BASE}/host-tools/checksum/crc64sum ${KMOD_binary}`; 														\
	echo "# This file was autogenerated (do not modify it manually)" > ${KMOD-post-srcfile};									\
	echo "# The following is the CRC64 checksum of the kernel module ${KMOD_output_obj}:" >> ${KMOD-post-srcfile};		\
	echo ".section .checksum, \"\", @progbits" >> ${KMOD-post-srcfile}; \
	echo ".quad 0x$${crc64value}" >> ${KMOD-post-srcfile}

${KMOD-post-objfile}: ${KMOD-post-srcfile}
.call TOOLCHAIN_execute-assembler ${KMOD-post-srcfile},${.TARGET}

.call define_target_for_source_file KMOD_SRCS,c,${KMOD_INFIX}.o,${O},KMOD_compile-c-source-file-explicit,KMOD_check-c-source-file
.call define_target_for_source_file KMOD_SRCS,cxx,${KMOD_INFIX}.o,${O},KMOD_compile-cxx-source-file-explicit,KMOD_check-cxx-source-file
.call define_target_for_source_file KMOD_SRCS,S,${KMOD_INFIX}.o,${O},KMOD_assemble-source-file-explicit,KMOD_check-assembly-source-file

${O}/module.${KMOD_INFIX}.o: ${KMOD_BASEDIR}/module.S ${KMOD_optional_DESCRIPTION_FILE} ${KMOD_optional_COPYRIGHT_FILE} ${KMOD_optional_LICENSE_FILE}
.call KMOD_assemble-source-file-explicit ${KMOD_BASEDIR}/module.S,${O}/module.${KMOD_INFIX}.o

${kmod-lds}: ${KMOD_LDS_source}
	-@mkdir -p ${kmod-lds:H} > /dev/null 2>&1 || echo > /dev/null 2>&1
.call KMOD_preprocess-linker-script-explicit ${.ALLSRC},${kmod-lds}

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
