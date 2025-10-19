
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

.PHONY: all
all: kdrv-locals

SUBDIR_NAME = ${.CURDIR:S/^${BASEDIR:tA}//g}
SUBDIR_NAME := ${SUBDIR_NAME:S/\///}
SUBDIR_NAME := ${SUBDIR_NAME:S/\/$//}

.if "${SUBDIR_NAME}" == ""
SUBDIR_NAME = .
.endif

.PHONY: install-driverspace-headers
.PHONY: install-driverspace-libraries

.READONLY: SUBDIR_NAME

.include "${BASEDIR}/makedefs/general.mk"
.include "${BASEDIR}/makedefs/dependencies.mk"

# $1: Source file
# $2: Output file
.macro KDRV_compile-c-source-file-quiet
.call TOOLCHAIN_KDRV_execute-c-compiler $1,$2
.endmacro

# $1: Source file
# $2: Output file
.macro KDRV_compile-cxx-source-file-quiet
.call TOOLCHAIN_KDRV_execute-cxx-compiler $1,$2
.endmacro

# $1: Source file
# $2: Output file
.macro KDRV_compile-c-source-file-explicit
	-@rm -f ${2} > /dev/null 2>&1
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${KDRV_PREFIX}:CC]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the C source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_KDRV_execute-preprocessor $1,${2:H}/../analysis/${2:T:R}.i
.call TOOLCHAIN_KDRV_execute-c-asm-translator $1,${2:H}/../analysis/${2:T:R}${GENERATED_ASM_FILE_EXT}
.endif
.call KDRV_compile-c-source-file-quiet $1,$2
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

.macro KDRV_compile-cxx-source-file-explicit
	-@rm -f ${2} > /dev/null 2>&1
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}[${KDRV_PREFIX}:CXX]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the C++ source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_KDRV_execute-preprocessor $1,${2:H}/../analysis/${2:T:R}.i
.call TOOLCHAIN_KDRV_execute-cxx-asm-translator $1,${2:H}/../analysis/${2:T:R}${GENERATED_ASM_FILE_EXT}
.endif
.call KDRV_compile-cxx-source-file-quiet $1,$2
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call analyze-cxx-source-file ${2:H}/../analysis/,$1
.call analyze-object-file ${2:H}/../analysis/,$2
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

# $1: Source file
# $2: Output file
.macro KDRV_assemble-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${KDRV_PREFIX}:AS]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the ${ARCH} assembly file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_KDRV_execute-preprocessor-asm $1,${2:H}/transformation/${2:T:R}.asm
.call TOOLCHAIN_KDRV_execute-assembler ${2:H}/transformation/${2:T:R}.asm,$2
.endmacro

# $1: Source file
# $2: Output file
.macro KDRV_preprocess-linker-script-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${KDRV_PREFIX}:ldS]${RST} ${GREEN}Preparing the driver linker script file ${FNCOLOR}‘${1:S,^${BASEDIR}/,,}’${GREEN} for ${FNCOLOR}${2:T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_KDRV_execute-preprocessor-linker-script $1,${2:H}/${2:T:R}.lds
.endmacro

# $1: Source object files
# $2: Output file
# $3: Linker input script {optional}
# $4: Start address {optional}
# $5: Map output file {optional}
.macro KDRV_generate-driver-module
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${KDRV_PREFIX}:LINK]${DGREEN} ${KDRV_LINK_DESC_TEXT} ${UNDERLINE}${FNCOLOR}‘${2:T}’${RST}... "
.call TOOLCHAIN_KDRV_execute-linker $1,$2,$3,$4,generate-symbols-map,yes,,
.endmacro

.macro KDRV_generate-binary
.call generate-binary $1,$2,$3,$4,$5,$6,$7,$8
.endmacro

.macro KDRV_check-c-source-file
.call check-c-source-file $1,$2,$3,$4,$5,$6,$7,$8,$9
.endmacro

.macro KDRV_check-cxx-source-file
.call check-cxx-source-file $1,$2,$3,$4,$5,$6,$7,$8,$9
.endmacro

.macro KDRV_check-assembly-source-file
.call check-assembly-source-file
.endmacro

kdrv-objs =
.for _kdrv_src in ${DRV_SRCS}
kdrv-objs += ${O}/${_kdrv_src:S/.c$/.${KDRV_INFIX}.o/g:S/.cxx$/.${KDRV_INFIX}.o/g:S/.S$/.${KDRV_INFIX}.o/g}
.endfor

.if defined(kdrv-objs) && !empty(kdrv-objs)
${O}/${SUBDIR_DRIVER_OBJS_LIB}: ${kdrv-objs}
	@mkdir -p ${.TARGET:H}
.call generate_static_subdir_library ${.ALLSRC},${.TARGET},${KDRV_PREFIX}
.else
.PHONY: ${O}/${SUBDIR_DRIVER_OBJS_LIB}
${O}/${SUBDIR_DRIVER_OBJS_LIB}:
.endif

kdrv-lds = ${O}/${KDRV_basename}.${KDRV_INFIX}.lds

_deps_subdirs=${kdrv-objs}${kdrv-lds}
.BEGIN:
.call mkdir-subdirectory
.if "${_deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.undef _deps_subdirs

.PHONY: kdrv-locals
kdrv-locals: ${kdrv-objs}

.ifndef SUPRESS_END_TARGET
.if defined(kdrv-objs) && !empty(kdrv-objs)
.END: ${O}/${SUBDIR_DRIVER_OBJS_LIB}
.endif
.endif # !SUPRESS_END_TARGET

.call define_target_for_source_file DRV_SRCS,c,${KDRV_INFIX}.o,${O},KDRV_compile-c-source-file-explicit,KDRV_check-c-source-file
.call define_target_for_source_file DRV_SRCS,cxx,${KDRV_INFIX}.o,${O},KDRV_compile-cxx-source-file-explicit,KDRV_check-cxx-source-file
.call define_target_for_source_file DRV_SRCS,S,${KDRV_INFIX}.o,${O},KDRV_assemble-source-file-explicit,KDRV_check-assembly-source-file

${kdrv-lds}: ${KDRV_LDS_source}
	-@mkdir -p ${kdrv-lds:H} > /dev/null 2>&1 || echo > /dev/null 2>&1

.include "${BASEDIR}/makedefs/recipes.mk"

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
