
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

.PHONY: all
all: locals

.if !defined(SUBDIR_NAME) || "${SUBDIR_NAME}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.include "${BASEDIR}/makedefs/general.mk"
.include "${BASEDIR}/makedefs/dependencies.mk"

USERLAND_PREFIX ?= USER
USERLAND_INFIX ?= user
USERLAND_OBJ_SUFFIX ?= bix
USERLAND_intermediate_suffix ?= i

# $1: Source file
# $2: Output file
.macro USERLAND_compile-c-source-file-quiet
.call TOOLCHAIN_USERLAND_execute-c-compiler $1,$2
.endmacro

# $1: Source file
# $2: Output file
.macro USERLAND_compile-cxx-source-file-quiet
.call TOOLCHAIN_USERLAND_execute-cxx-compiler $1,$2
.endmacro

.macro USERLAND_compile-c-source-file
.call TOOLCHAIN_USERLAND_execute-c-compiler $1,$2
.endmacro

# $1: Source file
# $2: Output file
.macro USERLAND_compile-c-source-file-explicit
	-@rm -f $2 > /dev/null 2>&1
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${USERLAND_PREFIX}:CC]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the C source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_USERLAND_execute-preprocessor $1,${2:H}/../analysis/${2:T:R}.i ${verbose-redirect}
.call TOOLCHAIN_USERLAND_execute-c-asm-translator $1,${2:H}/../analysis/${2:T:R}${GENERATED_ASM_FILE_EXT} ${verbose-redirect}
.endif
.call TOOLCHAIN_USERLAND_execute-c-compiler $1,$2
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call analyze-c-source-file ${2:H}/../analysis/,$1 ${verbose-redirect}
.call analyze-object-file ${2:H}/../analysis/,$2 ${verbose-redirect}
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro USERLAND_compile-cxx-source-file-explicit
	-@rm -f $2 > /dev/null 2>&1
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}[${USERLAND_PREFIX}:CXX]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the C++ source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_USERLAND_execute-preprocessor $1,${2:H}/../analysis/${2:T:R}.i ${verbose-redirect}
.call TOOLCHAIN_USERLAND_execute-cxx-asm-translator $1,${2:H}/../analysis/${2:T:R}${GENERATED_ASM_FILE_EXT} ${verbose-redirect}
.endif
.call TOOLCHAIN_USERLAND_execute-cxx-source-file $1,$2 ${verbose-redirect}
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call analyze-cxx-source-file ${2:H}/../analysis/,$1 ${verbose-redirect}
.call analyze-object-file ${2:H}/../analysis/,$2 ${verbose-redirect}
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

# $1: Source file
# $2: Output file
.macro USERLAND_assemble-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${USERLAND_PREFIX}:AS]${RST} ${COMPILE_LEGEND_H}${GREEN}Compiling the ${ARCH} assembly file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/$1’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_USERLAND_execute-preprocessor-asm $1,${2:H}/transformation/${2:T:R}.asm ${verbose-redirect}
.call TOOLCHAIN_USERLAND_execute-assembler ${2:H}/transformation/${2:T:R}.asm,$2 ${verbose-redirect}
.endmacro

.macro USERLAND_assemble-source-file
.call USERLAND_assemble-source-file-explicit $1,$2,$3,$4,$5,$6,$7,$8
.endmacro

# $1: Source file
# $2: Output file
.macro USERLAND_preprocess-linker-script-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${USERLAND_PREFIX}:ldS]${RST} ${GREEN}Preparing the linker script file ${FNCOLOR}‘${1:T}’${GREEN} for ${FNCOLOR}${2:T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_USERLAND_execute-preprocessor-linker-script $1,${2:H}/${2:T:R}.lds
.endmacro

.macro USERLAND_compile-lex-source-file
.call compile-lex-source-file $1,$2,$3,$4,$5,$6
.endmacro

.macro USERLAND_compile-yacc-source-file
.call compile-yacc-source-file $1,$2,$3,$5,$5,$6
.endmacro

.macro USERLAND_compile-m4-source-file
.call compile-m4-source-file $1,$2,$3,$4,$5,$6
.endmacro

.macro USERLAND_check-c-source-file
.call check-c-source-file
.endmacro

.macro USERLAND_check-cxx-source-file
.call check-cxx-source-file
.endmacro

.macro USERLAND_check-assembly-source-file
.call check-assembly-source-file
.endmacro

U_SRCS_CGEN = ${U_SRCS:M*.y} ${U_SRCS:M*.l} ${U_SRCS:M*.m4}
U_SRCS_CGEN_OUT := ${U_SRCS_CGEN:S/.y$/.o/g:S/.l$/.o/g:S/.m4$/.o/g}
.call add_directory_prefix U_SRCS_CGEN_OUT,${U_SRCS_CGEN_OUT},${O}

U_CGEN = ${U_SRCS_CGEN:M*.y} ${U_SRCS_CGEN:M*.l} ${U_SRCS_CGEN:M*.m4}
U_CGEN := ${U_CGEN:S/.y$/.c/:S/.l$/.c/:S/.m4$/.c/}
.call add_directory_prefix U_CGEN,${U_CGEN},${O}

objs =
.for _src in ${U_SRCS}
objs += ${_src:S/.c$/.${USERLAND_INFIX}.o/g:S/.cxx$/.${USERLAND_INFIX}.o/g:S/.S$/.${USERLAND_INFIX}.o/g:S/^/${O}\//}
.endfor

objs := ${objs:M*.${USERLAND_INFIX}.o}

U_OBJS := ${objs} ${U_SRCS_CGEN_OUT}
.undef objs

.if defined(U_OBJS) && !empty(U_OBJS)
${O}/${SUBDIR_USER_OBJS_LIB}: ${U_OBJS}
	@mkdir -p ${.TARGET:H}
.call generate_static_subdir_library ${.ALLSRC},${.TARGET},${USERLAND_PREFIX}
.else
.PHONY: ${O}/${SUBDIR_USER_OBJS_LIB}
${O}/${SUBDIR_USER_OBJS_LIB}:
.endif

.ifndef __${.PARSEDIR:tA}/uprogram.mk__
_deps_subdirs=${U_OBJS}${U_BINS}${U_LIBS}${U_DSO_LIBS}
.BEGIN:
.call mkdir-subdirectory
.if "${_deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.undef _deps_subdirs
.endif # !uprogram.mk

.PHONY: locals
locals: ${U_OBJS}

.ifndef SUPRESS_END_TARGET
.if defined(U_OBJS) && !empty(U_OBJS)
.END: ${O}/${SUBDIR_USER_OBJS_LIB}
.endif
.endif # !SUPRESS_END_TARGET

## _______________________________________________________________________________
## TARGET SPECIFICATIONS for Userland Source Files ${U_SRCS}
####################################################################################################

.call define_target_for_source_file U_SRCS,c,${USERLAND_INFIX}.o,${O},USERLAND_compile-c-source-file-explicit,USERLAND_check-c-source-file
.call define_target_for_source_file U_SRCS,cxx,${USERLAND_INFIX}.o,${O},USERLAND_compile-cxx-source-file-explicit,USERLAND_check-cxx-source-file
.call define_target_for_source_file U_SRCS,S,${USERLAND_INFIX}.o,${O},USERLAND_assemble-source-file,USERLAND_check-assembly-source-file
.call define_target_for_source_file U_CGEN,c,o,${O},USERLAND_compile-c-source-file-explicit,USERLAND_check-c-source-file

####################################################################################################
## TARGET SPECIFICATION for automatic userland C code generators
####################################################################################################
.call define_target_for_source_file U_SRCS_CGEN,l,c,${O},USERLAND_compile-lex-source-file,
.call define_target_for_source_file U_SRCS_CGEN,y,c,${O},USERLAND_compile-yacc-source-file,
.call define_target_for_source_file U_SRCS_CGEN,m4,c,${O},USERLAND_compile-m4-source-file,

.include "${BASEDIR}/makedefs/recipes.mk"

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
