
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

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

SUBDIR_NAME = ${.CURDIR:S/^${BASEDIR:tA}//g}
SUBDIR_NAME := ${SUBDIR_NAME:S/\///}
SUBDIR_NAME := ${SUBDIR_NAME:S/\/$//}

.if "${SUBDIR_NAME}" == ""
SUBDIR_NAME = .
.endif

.READONLY: SUBDIR_NAME

.PHONY: all host-locals subdirs finish
all: host-locals subdirs finish
	@:

.include "${BASEDIR}/makedefs/general.mk"
.include "${BASEDIR}/makedefs/dependencies.mk"

## define_target_for_filtering_files(${HOST_SRCS}) -> ${recipe.HOST_SRCS}
.call define_target_for_filtering_files HOST_SRCS,recipe.HOST_SRCS
HOST_SRCS := ${recipe.HOST_SRCS}

## define_target_for_filtering_subdirs(${SUBDIRS}) -> ${recipe.SUBDIRS}
.call define_target_for_filtering_subdirs SUBDIRS,recipe.SUBDIRS

## define_target_for_making_subdirs(${recipe.SUBDIRS}) -> modified(${recipe.SUBDIRS})
.call define_target_for_making_subdirs recipe.SUBDIRS

.PHONY: subdirs
subdirs: ${recipe.SUBDIRS}

HOST_OBJS = ${HOST_SRCS:M*.c} ${HOST_SRCS:M*.cxx} ${HOST_SRCS:M*.S}
HOST_OBJS := ${HOST_OBJS:S/.c$/.o/g:S/.cxx$/.o/g:S/.S$/.o/g}
HOST_OBJS := ${HOST_OBJS:T}
.call add_directory_prefix HOST_OBJS,${HOST_OBJS},${O}

HOST_SRCS_CGEN = ${HOST_SRCS:M*.y} ${HOST_SRCS:M*.l} ${HOST_SRCS:M*.m4}
HOST_SRCS_CGEN_OUT := ${HOST_SRCS_CGEN:S/.y$/.o/g:S/.l$/.o/g:S/.m4$/.o/g}
.call add_directory_prefix HOST_SRCS_CGEN_OUT,${HOST_SRCS_CGEN_OUT},${O}

.call add_directory_prefix HOST_LIBS,${HOST_LIBS},${O}
.call add_directory_prefix HOST_BINS,${HOST_BINS},${O}

HOST_OBJS := ${HOST_OBJS} ${HOST_SRCS_CGEN_OUT}
HOST_OBJS := ${HOST_OBJS:S,^  *,,:S,  *$,,}

HOST_CGEN = ${HOST_SRCS_CGEN:M*.y} ${HOST_SRCS_CGEN:M*.l} ${HOST_SRCS_CGEN:M*.m4}
HOST_CGEN := ${HOST_CGEN:S/.y$/.c/:S/.l$/.c/:S/.m4$/.c/}
.call add_directory_prefix HOST_CGEN,${HOST_CGEN},${O}

.PHONY: host-locals
host-locals: ${HOST_OBJS} ${HOST_CGEN} ${HOST_BINS} ${HOST_LIBS} ${HOST_DSO_LIBS}

.PHONY: finish
finish: host-locals subdirs

.ifndef SUPRESS_BEGIN_TARGET
deps_subdirs=${HOST_OBJS}${HOST_BINS}${HOST_LIBS}${HOST_DSO_LIBS}
.BEGIN:
.call mkdir-subdirectory
.if "${deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.undef deps_subdirs
.endif # SUPRESS_BEGIN_TARGET

HOST_SRCS := ${recipe.HOST_SRCS}

.if !empty(HOST_SRCS)

####################################################################################################
## TARGET SPECIFICATION for C source code files
####################################################################################################
.call define_target_for_source_file HOST_SRCS,c,o,${O},host-compile-c-source-file,check-c-source-file
.call define_target_for_source_file HOST_CGEN,c,o,${O},host-compile-c-source-file,check-c-source-file

####################################################################################################
## TARGET SPECIFICATION for C++ source code files
####################################################################################################
.call define_target_for_source_file HOST_SRCS,cxx,o,${O},host-compile-cxx-source-file,check-cxx-source-file

####################################################################################################
## TARGET SPECIFICATION for assembly source files
####################################################################################################
.call define_target_for_source_file HOST_SRCS,S,o,${O},host-assemble-source-file,check-assembly-source-file
.call define_target_for_source_file HOST_SRCS,asm,o,${O},host-assemble-source-file,check-assembly-source-file

####################################################################################################
## TARGET SPECIFICATION for automatic C code generators
####################################################################################################
.call define_target_for_source_file HOST_SRCS_CGEN,l,c,${O},host-compile-lex-source-file,
.call define_target_for_source_file HOST_SRCS_CGEN,y,c,${O},host-compile-yacc-source-file,
.call define_target_for_source_file HOST_SRCS_CGEN,m4,c,${O},host-compile-m4-source-file,

.endif # !empty(HOST_SRCS)

.include "${BASEDIR}/makedefs/cleaning.mk"

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
