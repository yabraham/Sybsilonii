
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Master make definitions for operating system embedded userspace program objects.             ##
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
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.if !defined(UPROGRAM) || "${UPROGRAM}" == ""
.error ${MK_ERR} ERROR: Define the userspace program filename $$UPROGRAM. ${MK_RST}
.endif

.PHONY: all
all: uprog-locals

SUBDIR_NAME = ${.CURDIR:S/^${BASEDIR:tA}//g}
SUBDIR_NAME := ${SUBDIR_NAME:S/\///}
SUBDIR_NAME := ${SUBDIR_NAME:S/\/$//}

.if "${SUBDIR_NAME}" == ""
SUBDIR_NAME = .
.endif

.READONLY: SUBDIR_NAME

UPROG_BASEDIR=${BASEDIR}/userland/program

UPROG_INFIX ?= user
UPROG_OBJ_SUFFIX ?= bix
UPROG_intermediate_suffix ?= i

UPROG_LINK_DESC_TEXT ?= Building userland program

UPROG_basename = ${UPROGRAM:T:R}
UPROG_output_obj = ${O}/${UPROG_basename}.${UPROG_OBJ_SUFFIX}

.include "${BASEDIR}/makedefs/general.mk"
.include "${BASEDIR}/makedefs/recipes.mk"
.include "${BASEDIR}/makedefs/dependencies.mk"
.include "${BASEDIR}/makedefs/userland.mk"

UPROG_binary		 = ${O}/intermediate/${UPROG_basename}.bin
UPROG-post-srcfile = ${O}/intermediate/${UPROG_basename}.post.asm
UPROG-post-objfile = ${O}/intermediate/${UPROG_basename}.post.o

UPROG_HDR_obj	= ${O}/intermediate/${UPROG_basename}.hdr.o
.if "${UPROG_INIT}" != ""
UPROG_INIT_obj = ${O}/${UPROG_INIT:S/.c$/.${UPROG_INFIX}.o/}
.endif
UPROG_src_objs = ${UPROG_OBJS}

uprog-objs =
.for _uprog_src in ${UPROG_SRCS}
uprog-objs += ${_uprog_src:S/.c$/.${UPROG_INFIX}.o/g:S/.cxx$/.${UPROG_INFIX}.o/g:S/.S$/.${UPROG_INFIX}.o/g:S/^/${O}\//}
.endfor

uprog-objs := ${uprog-objs:M*.${UPROG_INFIX}.o}

.if !defined(uprog-objs) || "${uprog-objs}" == ""
.error ${MK_ERR} ERROR: The userspace program (${UPROGRAM}) has no source files. Please define SRCS variable with the source files in the Makefile. ${MK_RST}
.endif

uprog-lds = ${O}/${UPROG_basename}.${UPROG_INFIX}.lds
src-uprog-lds = ${.CURDIR}/${UPROG_basename}.lds
.if !exists(${src-uprog-lds})
src-uprog-lds = ${UPROG_BASEDIR}/uprogram.lds
.endif

.PHONY: uprog-locals
uprog-locals: ${UPROG_output_obj}

# $1: Output file
# $2: Source object files
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Map output file (optional)
.macro UPROG_generate-userspace-program
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${USERLAND_PREFIX}:LINK]${DGREEN} ${UPROG_LINK_DESC_TEXT} ${WHITE}‘${UNDERLINE}${FNCOLOR}${1:T}’${RST}... "
.call TOOLCHAIN_USERLAND_execute-linker $2,$1,$3,$4,generate-symbols-map,gen-build-id,,
.endmacro

${UPROG_output_obj}: ${UPROG_HDR_obj} ${UPROG_INIT_obj} ${uprog-lds} ${uprog-objs}
.call UPROG_generate-userspace-program ${.TARGET},${UPROG_HDR_obj} ${UPROG_INIT_obj} ${uprog-objs} ${UPROG_src_objs},${uprog-lds},,

${uprog-lds}: ${src-uprog-lds}
.call USERLAND_preprocess-linker-script-explicit ${src-uprog-lds},${uprog-lds}

${UPROG_HDR_obj}: ${UPROG_HDR}
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${USERLAND_PREFIX}:CC]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the userland program header ${COMPILE_LEGEND_M}${GREEN}‘${FNCOLOR}${SUBDIR_NAME}/${.TARGET:T}${GREEN}’${COMPILE_LEGEND_T}${GREEN} from ${FNCOLOR}${.ALLSRC}${RST}${PROMPT_LINE_SUFFIX} "
.call USERLAND_compile-c-source-file-quiet ${.OODATE},${.TARGET}
	${Q}${STRIP} ${UPROG_HDR_obj}

_deps_subdirs=${uprog-objs}${UPROG_BINS}${UPROG_LIBS}${UPROG_DSO_LIBS}
.BEGIN:
.call mkdir-subdirectory
.if "${_deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.undef _deps_subdirs

.call define_target_for_source_file UPROG_SRCS,c,${UPROG_INFIX}.o,${O},USERLAND_compile-c-source-file-explicit,USERLAND_check-c-source-file
.call define_target_for_source_file UPROG_SRCS,cxx,${UPROG_INFIX}.o,${O},USERLAND_compile-cxx-source-file-explicit,USERLAND_check-cxx-source-file
.call define_target_for_source_file UPROG_SRCS,S,${UPROG_INFIX}.o,${O},USERLAND_assemble-source-file-explicit,USERLAND_check-assembly-source-file

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
