
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Utility Mkefile macros.                                                                      ##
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
.error ${MK_ERR} ERROR: This makefile should not be loaded directly ${MK_RST}
.endif

.if !defined(SUBDIR_NAME) || "${SUBDIR_NAME}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly ${MK_RST}
.endif

.if !defined(O) || "${O}" == ""
.error ${MK_ERR} ERROR: The output directory ($$O variable) must be defined! ${MK_RST}
.elif defined(O) && "${O}" == "/"
.error ${MK_ERR} ERROR: The output directory ($$O variable) must not point to the root filesystem! ${MK_RST}
.endif

O := ${O:tA}

# _____________________________________________________________________________________________________
# General macros

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly ${MK_RST}
.endif

.macro mkdir-child-subdirectories-explicit
	@mkdir -p $1;																											\
	for child in dependencies intermediate analysis translation transformation benchmarks; do		\
		mkdir -p $1/$${child} &																							\
	done; wait;
.endmacro

.macro mkdir-subdirectory-explicit
	@mkdir -p $1 > /dev/null 2>&1
.endmacro

.macro mkdir-child-subdirectories
.call mkdir-child-subdirectories-explicit ${O}
.endmacro

.macro mkdir-subdirectory
.call mkdir-subdirectory-explicit ${O}
.endmacro

.macro recurse-subdir
	@${.MAKE} ${.CMDLINEFLAGS} -C $1 $2
.endmacro

.macro recurse-subdirs
.for _subdir in $1
	@${.MAKE} ${.CMDLINEFLAGS} -C ${_subdir} $2
.endfor
.undef _subdir
.endmacro

.macro check-file-exists
	@if ! cat $1 > /dev/null 2>&1; then									\
		echo ERROR: Could not find the kernel module file $1.	;	\
		exit 1																;	\
	fi
.endmacro

# _____________________________________________________________________________________________________
# Target rule macro
#
# $1 - Source files
# $2 - Suffix of source file
# $3 - Suffix of output file
# $4 - Output directory
# $5 - Toolchain macro
# $6 - Checker macro
# $7 - Arguments to toolchain
# $8 - Arguments to checker

####################################################################################################
## TARGET SPECIFICATION MACRO FOR BUILDING SOURCE FILES INTO OBJECTS
####################################################################################################
##
.macro define_target_for_source_file
.for _src in ${$1:M*.$2:O:u}
_target := $4/${_src:T:R}.$3
.if !target(${_target})
.-include "${SRC_DEP_FILES-/${SUBDIR_NAME}/${_src}}"
.if target(${_target})
.call $5 ${_src},$4/${_target:T} $7
.else
${_target}: ${_src}
.call $5 ${_src},$4/${_target:T} $7
.endif
.if !target(${_target:T})
.if "${_target:T}" != "${_src}"
${_target:T}: ${_src}
.call $5 ${_src},$4/${_target:T} $7
.endif # ({_target:T} != ${_src})
.endif # !target({_target:T})
.if !target(${O}/${_target:T})
${O}/${_target:T}: ${_src}
.call $5 ${_src},$4/${_target:T} $7
.endif
.endif # !target
.if defined(C) && ("${C}" == "1" && "${C}" == "y" && "${C}" == "Y" && "${C}" == "yes")
.ifdef $6
.call $6 ${_src} $8
.endif
.endif # (${C},1)
.endfor
.undef _src
.undef _target
.endmacro

####################################################################################################
## TARGET SPECIFICATION MACRO FOR filtering out subdirectories on which no CONFIG_ is defined
####################################################################################################
##
# $1 - The name of a variable that holds the list of subdirectories (the variable without the '$')
# $2 - The name of the output variable (the variable without the '$') of the filtered subdirectories
##
## define_target_for_filtering_files($1) -> $2
##
.macro define_target_for_filtering_files
.undef _allfiles
.if !empty($1)
.for _file_unparsed in ${$1}
_file_depend := ${_file_unparsed:S/:/ /}
_file := ${_file_depend:tw:[1]}
_depend := ${_file_depend:tw:[2]}
.if "${_depend}" == "" || (defined(CONFIG_${_depend}) && ("${CONFIG_${_depend}}" == "yes" || "${CONFIG_${_depend}}" == "1"))
_allfiles := ${_allfiles} ${_file}
.endif
.endfor
$2 := ${_allfiles}
.endif
.undef _allfiles
.undef _file_depend
.undef _file
.undef _depend
.endmacro

.macro define_target_for_filtering_subdirs
.call define_target_for_filtering_files $1,$2
.endmacro

####################################################################################################
## TARGET SPECIFICATION MACRO FOR making and recursing into subdirectories
####################################################################################################
##
# $1 - The name of a variable that holds the list of subdirectories (the variable without the '$')
##
## define_target_for_making_subdirs($1) -> modified($1)
##
.macro define_target_for_making_subdirs
_deps_subdirs=${OBJS}${BINS}${LIBS}${DSO_LIBS}${local_OBJS}${HOST_OBJS}${HOST_BINS}${HOST_LIBS}${HOST_DSO_LIBS}
.if !empty($1)
.for _subdir in ${$1}
_subdir_target := ${_subdir:S/^/__subdir_/}
.PHONY: ${_subdir_target}
${_subdir_target}:
.call mkdir-subdirectory
.if "${_deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.call recurse-subdir ${_subdir}
_subdir_list := ${_subdir_list} ${_subdir_target}
.endfor
$1 := ${_subdir_list}
.endif
.undef _deps_subdirs
.undef _subdir_target
.undef _subdir_list
.endmacro

####################################################################################################
## TARGET SPECIFICATION MACRO FOR BUILDING SOURCE FILES INTO OBJECTS
####################################################################################################
##
.macro define_target_for_aggregated_file
_target := $3
_srcs := ${$1:M*.$2:O:u}
.if !target(${_target})
${_target}: ${_srcs}
.call $4 ${_srcs},${_target} $5
.elif !target(${O}/${_target:T})
${O}/${_target:T}: ${srcs}
.call $4 ${_srcs},${O}/${_target:T} $5
.endif # !target
.undef _target
.undef _srcs
.endmacro

####################################################################################################
## TARGET SPECIFICATION MACRO FOR BUILDING STATIC LIBRARY FILES FROM SUBDIR's OBJECT FILES
####################################################################################################
##
.macro generate_static_subdir_library
.if "${V}" == "2"
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${3:?!="";$3\::}LIB]${RST}${MAGENTA} Generating subdir static objects library ${RST}${BRMAGENTA}‘${SUBDIR_NAME}/${2:T}’${MAGENTA} from ${BRMAGENTA}$1${RST}${MAGENTA}${PROMPT_LINE_SUFFIX}${RST} "
.elif "${V}" != "0"
	@echo ${PROMPT_LINE_PREFIX}" ${YELLOW}[${3:?!="";$3\::}LIB]${RST}${MAGENTA} Generating subdir static objects library ${RST}${BRMAGENTA}‘${SUBDIR_NAME}/${2:T}’${RST}${MAGENTA}${PROMPT_LINE_SUFFIX}${RST} "
.endif # (${V},2,0)
	${Q}${AR} qcs $2 $1 > /dev/null
	${Q}${RANLIB} $2 > /dev/null
.endmacro

####################################################################################################
## TARGET SPECIFICATION MACRO FOR BUILDING STATIC LIBRARY FILES
####################################################################################################
##
.macro generate_static_library
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [${5:?!="";${5}\::}LIB] ${MAGENTA}Creating the static objects library file ${RST}${BRMAGENTA}‘${SUBDIR_NAME}/${1:T}’${RST}${PROMPT_LINE_SUFFIX} "
	@{ rm -f $2 || cat > $2 < /dev/null; } > /dev/null
	@{ rm -f $1 || cat > $1 < /dev/null; } > /dev/null
	@echo 'CREATE $1;' >> $2
	${Q}for _subdir in $4; do																																								\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} MASTER_MRI_FILE=$2 SUBDIR_OBJS_LIB=$3 SUPRESS_BEGIN_TARGET=1 SUPRESS_END_TARGET=1 add_subdir_lib &	\
	done; wait
	@echo 'SAVE;' >> $2
	@echo 'END;' >> $2
	${Q}${AR} -M < $2
	${Q}${RANLIB} $1
.endmacro

####################################################################################################
## TARGET SPECIFICATION MACRO FOR ADDING OUTPUT DIRECTORY PREFIX TO OBJECT TARGETS
####################################################################################################
##
.macro add_directory_prefix
_abspath :=
.for _path in $2
.if "${_path:H}" == ".."
_abspath += ${_path:S,^,$O/,g}
.else
_abspath += ${_path:@v@${v:H}/${v:T}@:S,^.,$3,g}
.endif
.endfor
_abspath := ${_abspath:S,^  *,,:S,  *$,,}
$1 := ${_abspath}
.undef _abspath
.endmacro

.macro generate-binary
.call TOOLCHAIN_generate-binary $1,$2,$3,$4,$5,$6,$7,$8
.endmacro

.macro generate-boot-file
.if "$2" != ""
.call print-prefix-line-file [IMG],Generating ${ARCH} bootstrap binary - ${UNDERLINE}${FNCOLOR}${1:T}${GREEN} from,$2
.else
.call print-prefix-line-file [IMG],Generating ${ARCH} bootstrap binary - ${UNDERLINE}${FNCOLOR}${1:T}${RST},
.endif
.call TOOLCHAIN_generate-boot-file $1,$2,$3,$4,$5,$6,$7,$8
	@chmod 0644 ${1} ${verbose-redirect}
.endmacro

.macro generate-flash-files
.call print-prefix-line-file [IMG],Generating ${ARCH} bootstrap FLASH image - ${UNDERLINE}${FNCOLOR}${1:T}.ihex${GREEN} from,$2
	-@mkdir -p ${1:H}/flash > /dev/null 2>&1
.call TOOLCHAIN_generate-flash-files_IHEX $1,$2,$3,$4,$5,$6,$7,$8
	${Q}chmod 0644 ${1:H}/flash/${1:T}.ihex ${verbose-redirect}
.call print-prefix-line-file [IMG],Generating ${ARCH} bootstrap FLASH image - ${UNDERLINE}${FNCOLOR}${1:T}.srec${GREEN} from,$2
.call TOOLCHAIN_generate-flash-files_SREC $1,$2,$3,$4,$5,$6,$7,$8
	@chmod 0644 ${1:H}/flash/${1:T}.srec ${verbose-redirect}
.endmacro

# $1: The codebase directory.
# $2: The location where the generated system configuration file is to be placed.
.macro generate-system-config-files
	${Q}$2/host-tools/scripts/sysconf2mk $1 $2 ${SYSCONF_MK_FILE} ${ARCH} ${CPU:?${CPU}:-} ${TOOLCHAIN} $3 ${verbose-stderr-redirect}
	${Q}$2/host-tools/scripts/sysconf2Cheader $1 $2 ${SYSCONF_C_FILE} ${ARCH} ${CPU:?${CPU}:-} ${TOOLCHAIN} $3 ${verbose-stderr-redirect}
	@echo "${MK_INFO2}System configuration file was generated successfully in directory ${MK_INFO}${O}/configurations${MK_INFO2}.${MK_RST}"
.if defined(PLATFORM) && "${PLATFORM}" != ""
	@echo "${MK_INFO2}(Target platform is ${MK_INFO}${PRETTY_PLATFORM}${MK_INFO2} based on ‘${MK_INFO}configurations/${CONFIGURATION_FILE}${MK_INFO2}’)${MK_RST}"
.endif
	@echo "${MK_INFO2}(Target architecture is ${MK_INFO}${PRETTY_ARCH}${MK_INFO2} based on the ‘${MK_INFO}configurations/${CONFIGURATION_FILE}${MK_INFO2}’ file)${MK_RST}"
.endmacro

.macro print-execute-failure-message
.error ${MK_ERR} ERROR: Could not execute ‘$1’. Please install it before continuing ${MK_RST}
.endmacro

.macro link-objects-into-relocatable-object
.call link-objects-file-explicit $1,$2,,,,relocatable,,$3
.endmacro

# $1: Output file
.macro prepare-linker-script
	${Q}echo '/* Autogenerated linker script file (DO NOT MODIFY) */' > ${O}/$1.i
	${Q}echo >> ${O}/$1.i
	${Q}echo '#define OUTPUT_DIR ${O:/=}' >> ${O}/$1.i
	${Q}echo '#define OUTPUT_BASEDIR ${O_BASE:/=}' >> ${O}/$1.i
	${Q}echo '#define SUBDIR_OBJS_LIB ${SUBDIR_OBJS_LIB}' >> ${O}/$1.i
	${Q}echo '#define SUBDIR_OBJS_RELOCATABLE ${SUBDIR_OBJS_RELOCATABLE}' >> ${O}/$1.i
	${Q}echo '#define MERGED_SUBDIRS_LIBNAME ${MERGED_SUBDIRS_LIBNAME}' >> ${O}/$1.i
	${Q}echo '#define MERGED_SUBDIRS_RELOCATABLE ${MERGED_SUBDIRS_RELOCATABLE}' >> ${O}/$1.i
	${Q}cat $1 >> ${O}/$1.i
.endmacro

# _____________________________________________________________________________________________________
# Build environment macros

.macro check-environment
.if "${:!echo > /dev/null 2>&1 || echo "error"; exit 0!}"
.call print-execute-failure-message echo
.endif
.if "${:!rmdir ${O_BASE}/.dumdummu/ > /dev/null 2>&1; rm ${O_BASE}/.dumdummu > /dev/null 2>&1; exit 0!}"
.call print-execute-failure-message rm+rmdir
.endif
.if "${:!rm -f ${O_BASE}/.dumdummu > /dev/null 2>&1 || echo "error"; exit 0!}"
.call print-execute-failure-message rm
.endif
.if "${:!rmdir ${O_BASE}/.dumdummu/ > /dev/null 2>&1; rm ${O_BASE}/.dumdummu > /dev/null 2>&1; { mkdir -p ${O_BASE}/.dumdummu/ > /dev/null 2>&1 || echo "error"; }; exit 0!}"
.call print-execute-failure-message mkdir
.endif
.if "${:!mkdir -p ${O_BASE}/.dumdummu/ > /dev/null 2>&1; { rmdir ${O_BASE}/.dumdummu/ || echo "error"; }; exit 0!}"
.call print-execute-failure-message rmdir
.endif
.if "${:!cat < /dev/null > /dev/null 2>&1 || echo "error"; exit 0!}"
.call print-execute-failure-message cat
.endif
.if "${:!echo demo | sed 's/demo/lego/g' > /dev/null 2>&1 || echo "error"; exit 0!}"
.call print-execute-failure-message sed
.endif
.if "${:!echo demo | grep 'demo' > /dev/null 2>&1 || echo "error"; exit 0!}"
.call print-execute-failure-message grep
.endif
.endmacro

.macro check-system-configuration
.if !defined(SYSCONF_C_FILE) || !exists(${SYSCONF_C_FILE})
.error ${MK_ERR} ERROR: The system-wide configuration file ‘${SYSCONF_C_FILE}’ is missing.${MK_RST} ${MK_INFO}Please run ‘make ARCH=<ARCH>|PLATFORM=<PLATFORM> O=<OUTPUT_DIR> config’${MK_RST}
.endif
.endmacro

# _____________________________________________________________________________________________________
# Kernel image generation macro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script
.macro generate-kernel-image-relocatable
.call TOOLCHAIN_execute-linker $1,$2,$3,,,relocatable,$4,$5
.endmacro

.macro generate-kernel-image-final
.call TOOLCHAIN_execute-linker $1,$2,$3,,generate-symbols-map,,,
.endmacro

# _____________________________________________________________________________________________________
# Toolchain invocation macros

#ifeq (${CALL_INSTRUCTION_LIST},)
#.error ${MK_ERR} ERROR: Please define the $$CALL_INSTRUCTION_LIST variable ${MK_RST}
#endif

.macro print-prefix-line-file
.if "$3" != ""
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}" $1 "${RST}${GREEN}$2 ${FNCOLOR}‘${3:T:S/ /,/g}’${GREEN}${PROMPT_LINE_SUFFIX}${RST} "
.else
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}" $1 "${RST}${GREEN}$2${RST}${PROMPT_LINE_SUFFIX} "
.endif
.endmacro

# _____________________________________________________________________________________________________
# Cross-compiling and linking macros

# $1: Source file(s)
# $2: Output file
.macro compile-c-source-file-staged-explicit
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call TOOLCHAIN_execute-preprocessor ${2:H}/analysis/${2:T:R}.i,$1,${$1@${TOOLCHAIN}_CPP_FLAGS}
.endif
.if "${1:M*.S}" != ""
.call compile-c-source-file-from-assembly $1,$2
.call compile-c-source-file $1,$2
.endif
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_execute-c-asm-translator ${2:H}/translation/${2:T:R}.S,${$1@${TOOLCHAIN}_AS_FLAGS}
.if defined(analyze-c-source-file)
.call analyze-c-source-file ${2:H}/analysis/,$1
.endif # defined(analyze-c-source-file)
.if defined(analyze-object-file)
.call analyze-object-file ${2:H}/analysis/,$2
.endif # defined(analyze-object-file)
.endif
.endmacro

.macro compile-c-source-file-staged
.call compile-c-source-file-staged-explicit $1,$2
.endmacro

.macro compile-c-source-file-quiet
.call TOOLCHAIN_execute-c-compiler $1,$2,${$1@${TOOLCHAIN}_CC_FLAGS}
.endmacro

# $1: Source file(s)
# $2: Output file
.macro compile-c-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}  [CC] ${RST}${COMPILE_LEGEND_H}${GREEN}Compiling the C source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.call TOOLCHAIN_execute-preprocessor $1,${2:H}/analysis/${2:T:R}.i,${$1@${TOOLCHAIN}_CPP_FLAGS}
.call TOOLCHAIN_execute-c-asm-translator $1,${2:H}/analysis/${2:T:R}${GENERATED_ASM_FILE_EXT},$1@${TOOLCHAIN}_AS_FLAGS
.endif
.call compile-c-source-file-quiet $1,$2
.if defined(A) && ("${A}" == "y" || "${A}" == "Y" || "${A}" == "1")
.if defined(analyze-c-source-file)
.call analyze-c-source-file ${2:H}/analysis/,$1
.endif # defined(analyze-c-source-file)
.if defined(analyze-object-file)
.call analyze-object-file ${2:H}/analysis/,$2
.endif # defined(analyze-object-file)
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro compile-c-source-file
.call compile-c-source-file-explicit $1,$2
.endmacro

# $1: Source file(s)
# $2: Output file
.macro compile-c-source-file-from-assembly-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [CC] ${RST}${COMPILE_LEGEND_H}${GREEN}Compiling the C source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN} for the host${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [CC] ${RST}${COMPILE_LEGEND_H}${GREEN}Compiling the C source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN} from assembly${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_execute-c-asm-translator ${2:H}/translation/${2:T:R}.S,${$1@${TOOLCHAIN}_AS_FLAGS}
	${Q}cat ${1:M*.S} > ${2:H}/dependencies/${2:T:R}.asm.${DEPENDS_SUFFIX}
.call embed-inline-assembly-code  										\
		${CALL_INSTRUCTION_LIST}, 											\
		${2:H}/dependencies/${2:T:R}.asm.${DEPENDS_SUFFIX}, 		\
		${2:H}/translation/${2:T:R}.S, 									\
		${2:H}/transformation/${2:T:R}.asm
.call TOOLCHAIN_execute-assembler $2,${2:H}/transformation/${2:T:R}.asm,${$1@${TOOLCHAIN}_AS_FLAGS}
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro compile-c-source-file-from-assembly
.call compile-c-source-file-from-assembly-explicit $1,$2
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.if defined(analyze-c-source-file)
.call analyze-c-source-file ${2:H}/analysis/,$1
.endif # defined(analyze-c-source-file)
.if defined(analyze-object-file)
.call analyze-object-file ${2:H}/analysis/,$2
.endif # defined(analyze-object-file)
.endif
.endmacro

# $1: Source file(s)
# $2: Output file
.macro compile-cxx-source-file-staged-explicit
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call TOOLCHAIN_execute-preprocessor ${2:H}/analysis/${2:T:R}.i,$1,${$1@${TOOLCHAIN}_CPP_FLAGS}
.endif
.if "${1:M*.S}" != ""
.call compile-cxx-source-file-from-assembly $1,$2
.call compile-cxx-source $1,$2
.endif
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call TOOLCHAIN_execute-cxx-asm-translator ${2:H}/translation/${2:T:R}.S,${$1@${TOOLCHAIN}_AS_FLAGS}
.call analyze-cxx-source-file ${2:H}/analysis/,$1
.call analyze-object-file ${2:H}/analysis/,$2
.endif
.endmacro

.macro compile-cxx-source-file-staged
.call compile-cxx-source-file-staged-explicit $1,$2
.endmacro

.macro compile-cxx-source-file-quiet
.call TOOLCHAIN_execute-cxx-compiler $1,$2,${$1@${TOOLCHAIN}_CXX_FLAGS}
.endmacro

# $1: Source file(s)
# $2: Output file
.macro compile-cxx-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [CXX] ${RST}${COMPILE_LEGEND_H}${GREEN}Compiling the C++ source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call TOOLCHAIN_execute-preprocessor ${2:H}/analysis/${2:T:R}.i,$1,${$1@${TOOLCHAIN}_CPP_FLAGS}
.call TOOLCHAIN_execute-cxx-asm-translator ${2:H}/analysis/${2:T:R}${GENERATED_ASM_FILE_EXT},${${1}@${TOOLCHAIN}_AS_FLAGS}
.endif
.call compile-cxx-source-file-quiet $1,$2
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call analyze-cxx-source-file ${2:H}/analysis/,$1
.call analyze-object-file ${2:H}/analysis/,$2
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro compile-cxx-source-file
.call compile-cxx-source-file-explicit $1,$2
.endmacro

# $1: Source file(s)
# $2: Output file
.macro compile-cxx-source-file-from-assembly-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [CXX] ${RST}${COMPILE_LEGEND_H}${GREEN}Compiling the C++ source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN} from assembly${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.call TOOLCHAIN_execute-cxx-asm-translator ${2:H}/translation/${2:T:R}.S,${$1@${TOOLCHAIN}_AS_FLAGS}
	${Q}cat ${1:M*.S} > ${2:H}/dependencies/${2:T:R}.asm.${DEPENDS_SUFFIX}
.call embed-inline-assembly-code, 											\
		${CALL_INSTRUCTION_LIST}, 												\
		${2:H}/dependencies/${2:T:R}.asm.${DEPENDS_SUFFIX}, 			\
		${2:H}/translation/${2:T:R}.S, 										\
		${2:H}/transformation/${2:T:R}.asm)
.call TOOLCHAIN_execute-assembler $2,${2:H}/transformation/${2:T:R}.asm,${$1@${TOOLCHAIN}_AS_FLAGS}
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro compile-cxx-source-file-from-assembly
.call compile-cxx-source-file-from-assembly-explicit $1,$2
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call analyze-cxx-source-file ${2:H}/analysis/,$1
.call analyze-object-file ${2:H}/analysis/,$2
.endif
.endmacro

.macro preprocess-assemble-source-file
.call TOOLCHAIN_execute-preprocessor-asm $1,${2:H}/transformation/${2:T:R}.asm,${${1}@${TOOLCHAIN}_CPP_FLAGS}
.endmacro

.macro assemble-source-file-quiet
.call preprocess-assemble-source-file $1,$2,$1
.call TOOLCHAIN_execute-assembler ${2:H}/transformation/${2:T:R}.asm,$2,${$1@${TOOLCHAIN}_AS_FLAGS}
.endmacro

.macro assemble-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}  [AS] ${RST}${COMPILE_LEGEND_H}${GREEN}Compiling the ${print_ARCH:U${ARCH_ISA:S,_,-,g}} assembly file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME:?!=".";${SUBDIR_NAME}:${1:H:T}}/${1:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
.call assemble-source-file-quiet $1,$2
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro assemble-source-file
.call assemble-source-file-explicit $1,$2
.endmacro

.macro link-objects-file-quiet
.call TOOLCHAIN_execute-linker $1,$2,$3,$4,$5,$6,${$1@${TOOLCHAIN}_LD_FLAGS},$7
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Generate map output file? (optional)
# $6: Keep relocatable? (optional, default no)
# $7: Link all objects in all archives? (optional, default no)
.macro link-objects-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}[LINK] ${RST}${GREEN}Linking the object file ${RST}${BGREEN}‘${SUBDIR_NAME}/${2:T}’${RST}${PROMPT_LINE_SUFFIX} "
.call link-objects-file-quiet $1,$2,$3,$4,$5,$6,$7
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro link-objects-file
.call link-objects-file-explicit $1,$2,$3,$4,$5,$6
.endmacro

# $1: Source file(s)
# $2: Output file
# $3: Header files search path (optional)
.macro preprocess-linker-script-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [ldS] ${RST}${GREEN}Processing the linker script file ${RST}${BGREEN}‘${SUBDIR_NAME}/$1’${RST}${PROMPT_LINE_SUFFIX} "
.call preprocess-linker-script-quiet $1,$2,$3
.endmacro

# $1: Source file(s)
# $2: Output file
# $3: Header files search path (optional)
.macro preprocess-linker-script-quiet
.call TOOLCHAIN_execute-preprocessor-linker-script $1,$2,${$1@${TOOLCHAIN}_CPP_FLAGS},${BASEDIR}/kernel/linker,$3
.endmacro

# $1: Source file(s)
# $2: Output file
.macro preprocess-linker-script
.call preprocess-linker-script-explicit $1,$2,$3
.endmacro

# $1: Source file(s)
# $2: Output file
.macro create-static-library-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [AR] ${RST}${DGREEN}Creating the static library file ‘${LGREEN}${SUBDIR_NAME}/${2:T}${DGREEN}’${RST}${PROMPT_LINE_SUFFIX} "
.call create-static-library-quiet $1,$2
.endmacro

.macro create-static-library-quiet
.call TOOLCHAIN_execute-static-librarian $1,$2,${$1@${TOOLCHAIN}_LIB_FLAGS}
.endmacro

.macro create-static-library
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [AR] ${RST}${DGREEN}Creating the static library file ‘${LGREEN}${SUBDIR_NAME}/${2:T}${DGREEN}’${RST}${PROMPT_LINE_SUFFIX} "
.call create-static-library-quiet $1,$2
.call create-object-info-file $1,$2
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro create-object-info-file
.call TOOLCHAIN_execute-symbols-info-util > ${O}/analysis/${2:T}${SYMBOL_INFO_FILE_EXT}
.endmacro

.macro embed-inline-assembly-code
   ${Q}awk -f ${O_BASE}/host-tools/scripts/paste-inline-asm-defs.awk -v call_instructions="$1" -- $2 $3 > $4
.endmacro

.macro build-application-quiet
.call host-link-objects-file-quiet $1
.endmacro

.macro build-application
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}  [LD] ${RST}${DGREEN}Building the shared library ${FNCOLOR}‘${2:T}’${RST}${PROMPT_LINE_SUFFIX} "
.call build-application-quiet
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro compile-lex-source-file
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [lex] ${RST}${COMPILE_LEGEND_H}${GREEN}Generating the C source file ${COMPILE_LEGEND_M}${GREEN}${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${GREEN} from ${FNCOLOR}‘$1’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	${Q}${lex} -d -o $2 $1
.endmacro

.macro compile-yacc-source-file
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [yacc] ${RST}${COMPILE_LEGEND_H}${GREEN}Generating the C source file ${COMPILE_LEGEND_M}${GREEN}${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${GREEN} from ${FNCOLOR}‘$1’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	${Q}${yacc} -d -o $2 $1
.endmacro

.macro compile-m4-source-file
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [m4] ${RST}${COMPILE_LEGEND_H}${GREEN}Generating the C source file ${COMPILE_LEGEND_M}${GREEN}${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${GREEN} from ${FNCOLOR}‘$1’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	${Q}${m4} -I. -DSRCDIR=${.CURDIR} $1 > $2
.endmacro

# _____________________________________________________________________________________________________
# Host tools compiling and linking macros

# $1: Source file(s)
# $2: Output file
.macro host-compile-c-source-file-quiet
.call TOOLCHAIN_execute-host-c-compiler $1,$2,${$1@${TOOLCHAIN}_HOST_CC_FLAGS}
.endmacro

# $1: Source file(s)
# $2: Output file
.macro host-compile-c-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:CC] ${RST}${GREEN}Compiling the C source file ${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN} for the host${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call TOOLCHAIN_execute-host-preprocessor ${2:H}/analysis/${2:T:R}.i,$1,${$1@${TOOLCHAIN}_HOST_CPP_FLAGS}
.endif
.call host-compile-c-source-file-quiet $1,$2
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call TOOLCHAIN_execute-host-preprocessor $1,${2:H}/analysis/${2:T:R}.i,${$1@HOST_CPP_FLAGS}
.call TOOLCHAIN_execute-host-c-asm-translator $1,${2:H}/analysis/${2:T:R}${GENERATED_ASM_FILE_EXT}
.endif
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro host-compile-c-source-file
.call host-compile-c-source-file-explicit $1,$2
.endmacro

# $1: Source file(s)
# $2: Output file
.macro host-compile-cxx-source-file-quiet
.call TOOLCHAIN_execute-host-cxx-compiler $1,$2,${$1@${TOOLCHAIN}_HOST_CXX_FLAGS}
.endmacro

# $1: Source file(s)
# $2: Output file
.macro host-compile-cxx-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:CXX] ${RST}${GREEN}Compiling the C++ source file ${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${GREEN} for the host${RST}${PROMPT_LINE_SUFFIX} "
.if defined(A) && ("${A}" == "1" || "${A}" == "y" || "${A}" == "Y")
.call TOOLCHAIN_execute-host-preprocessor ${2:H}/analysis/${2:T:R}.i,$1,${$1@HOST_CPP_FLAGS}
.call TOOLCHAIN_execute-host-cxx-asm-translator ${2:H}/analysis/${2:T:R}${GENERATED_ASM_FILE_EXT}
.endif
.call host-compile-cxx-source-file-quiet $1,$2
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro host-compile-cxx-source-file
.call host-compile-cxx-source-file-explicit $1,$2
.endmacro

.macro host-link-objects-file-quiet
.call TOOLCHAIN_execute-host-linker,$3,${$1@$HOST_LD_FLAGS}
.endmacro

.macro host-link-objects-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:LINK] ${RST}${GREEN}Linking the host object file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${GREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call host-link-objects-file-quiet $1,$2,$3
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro host-link-objects-file
.call host-link-objects-file-explicit $1,$2,$3
.endmacro

.macro host-build-library-quiet
.call TOOLCHAIN_execute-host-lib-linker $1,$2$,${$1@HOST_LD_FLAGS}
.endmacro

# $1: Source file(s)
# $2: Output file
.macro host-create-static-library-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}[HOST:LIB] ${RST}${DGREEN}Creating the static library file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${DGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call host-create-static-library-quiet $1,$2
.endmacro

.macro host-create-static-library-quiet
.call TOOLCHAIN_execute-host-static-librarian $1,$2,${$3@HOST_LIB_FLAGS}
.endmacro

.macro host-create-static-library
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}[HOST:LIB] ${RST}${DGREEN}Creating the static library file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${DGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call host-create-static-library-quiet $1,$2
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro host-build-library
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:LD] ${RST}${DGREEN}Building the host shared library file ${FNCOLOR}‘${2:T}’${DGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call host-build-library-quiet
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro host-build-application-quiet
.call TOOLCHAIN_execute-host-linker $1,$2,${$1@HOST_LD_FLAGS}
.endmacro

.macro host-build-application
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:LD] ${RST}${DGREEN}Building the host application ${FNCOLOR}‘${2:T}’${DGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call host-build-application-quiet $1,$2,$3
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro host-compile-lex-source-file
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:lex] ${RST}${COMPILE_LEGEND_H}${GREEN}Generating the C source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${GREEN} from ${FNCOLOR}‘${.ALLSRC:T}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	${Q}${lex} -d -o $2 $1 ${verbose-redirect}
.endmacro

.macro host-compile-yacc-source-file
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:yacc] ${RST}${COMPILE_LEGEND_H}${GREEN}Generating the C source file ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${GREEN} from ${FNCOLOR}‘${.ALLSRC}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	${Q}${yacc} -d -o $2 $1 ${verbose-redirect}
.endmacro

.macro host-compile-m4-source-file
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [HOST:m4] ${RST}${COMPILE_LEGEND_H}${GREEN}Generating the C source file ${COMPILE_LEGEND_M}${GREEN}${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${GREEN} from ${FNCOLOR}‘${.ALLSRC}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	${Q}${m4} -I. -DSRCDIR=${.CURDIR} $1 > $2 ${verbose-stderr-redirect}
.endmacro

# _____________________________________________________________________________________________________
# Unit test building

.macro build-unit-test-quiet
.call build-application-quiet
.endmacro

.macro build-unit-test
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW}  [LD] ${RST}${DGREEN}Building the unit-test ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${DGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call host-build-application-quiet $1,$2,$3,$4,$5,$6,$7,$8,$9
	${PRINT_SUCCESS_PROMPT}
.endmacro

# _____________________________________________________________________________________________________
# Static code checking tools

.macro check-c-source-file-quiet
.call execute-c-checker $1,$2
.endmacro

.macro check-c-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [CHK] ${RST}${LGREEN}(${PRETTY_CHECKER}) ${GREEN}Static code analysis of ${FNCOLOR}‘${SUBDIR_NAME}/${1:T}’${LGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call check-c-source-file-quiet $1,$2,$3,$4,$5,$6,$7,$8,$9
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro check-c-source-file
.call check-c-source-file-explicit $1,$2
.endmacro

.macro check-cxx-source-file-quiet
.call execute-cxx-checker $1,$2
.endmacro

.macro check-cxx-source-file-explicit
	@echo ${PROMPT_LINE_PREFIX}"${YELLOW} [CHK] ${RST}${LGREEN}(${PRETTY_CHECKER}) ${GREEN}Static code analysis status: ‘${DBLUE}${SUBDIR_NAME}/${1:T}${LGREEN}’${RST}${PROMPT_LINE_SUFFIX} "
.call check-cxx-source-file-quiet $1,$2,$3,$4,$5,$6,$7,$8,$9
	${PRINT_SUCCESS_PROMPT}
.endmacro

.macro check-cxx-source-file
.call check-cxx-source-file-explicit $1,$2
.endmacro

.macro check-assembly-source-file
.endmacro

.if defined(CALLGRAPHERS_LIST) && "${CALLGRAPHERS_LIST}" != ""

.macro callgraph-c-source-file
	echo ${PROMPT_LINE_PREFIX}"${YELLOW}   [A] ${RST}${LGREEN} ${GREEN}Generating code callgraph for the file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${LGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call execute-callgraphers $1,$2,$3,$4
.endmacro

.macro callgraph-cxx-source-file
	echo ${PROMPT_LINE_PREFIX}"${YELLOW}   [A] ${RST}${LGREEN} ${GREEN}Generating code callgraph for the file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${LGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call execute-callgraphers $1,$2,$3,$4
.endmacro

.endif	# CALLGRAPHERS_LIST

# _____________________________________________________________________________________________________
# Code analysis tools

.if defined(ANALYZERS_LIST) && "${ANALYZERS_LIST}" != ""

.macro analyze-c-source-file
	echo ${PROMPT_LINE_PREFIX}"${YELLOW}   [A] ${RST}${LGREEN} Generating code analysis for the source file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${LGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call execute-analyzers $1,$2,$3,$4
.endmacro

.macro analyze-cxx-source-file
	echo ${PROMPT_LINE_PREFIX}"${YELLOW}   [A] ${RST}${LGREEN} Generating code analysis for the source file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${LGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call execute-analyzers $1,$2,$3,$4
.endmacro

.endif # ANALYZERS_LIST

.if defined(OBJECT_ANALYZERS_LIST) && "${OBJECT_ANALYZERS_LIST}" != ""

.macro analyze-object-file
	echo ${PROMPT_LINE_PREFIX}"${YELLOW}   [A] ${RST}${LGREEN} Generating code analysis for the object file ${FNCOLOR}‘${SUBDIR_NAME}/${2:T}’${LGREEN}${RST}${PROMPT_LINE_SUFFIX} "
.call execute-object-analyzers $1,$2,$3,$4
.endmacro

.endif # OBJECT_ANALYZERS_LIST

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
