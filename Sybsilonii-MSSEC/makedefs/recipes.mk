
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Master make recipes definitions.                                                             ##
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

# _______________________________________________________________________________________________
# General make recipes for building object files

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

DEPENDENCIES=
.if target(dependencies)
DEPENDENCIES = dependencies .WAIT
.endif

DEFAULT=
.if target(default)
DEFAULT = default
.endif

.MAIN: ${DEPENDENCIES} all ${DEFAULT}

.undef DEFAULT
.undef DEPENDENCIES

.export O_SUBDIRS = ${SUBDIRS:@v@${O}/${v}@}

## define_target_for_filtering_files(${SRCS}) -> ${recipe.SRCS}
.call define_target_for_filtering_files SRCS,recipe.SRCS
SRCS := ${recipe.SRCS}

## define_target_for_filtering_files(${local_SRCS}) -> ${recipe.local_SRCS}
.call define_target_for_filtering_files local_SRCS,recipe.local_SRCS
local_SRCS := ${recipe.local_SRCS}

OBJS = ${SRCS:M*.c} ${SRCS:M*.cxx} ${SRCS:M*.S}
OBJS := ${OBJS:S/.c$/.o/g:S/.cxx$/.o/g:S/.S$/.o/g:S/.y$/.o/g:S/.l$/.o/g:S/.m4$/.o/g}
.call add_directory_prefix OBJS,${OBJS},${O}

local_OBJS = ${local_SRCS:M*.S} ${local_SRCS:M*.c} ${local_SRCS:M*.cxx}
local_OBJS := ${local_OBJS:S/.S$/.o/g:S/.c$/.o/g:S/.cxx$/.o/g}
.call add_directory_prefix local_OBJS,${local_OBJS},${O}

LDSCRS = ${SRCS:M*.lds}
.call add_directory_prefix LDSCRS,${LDSCRS},${O}

HELP_FILE = ${BASEDIR}/makedefs/Makefile.help
CHECK_FILES = ${SRCS:S/.c$/.c${CHECKER_EXT}/g:@v@{O}/analysis/${v}@}

.if "${DEBUG}" == "y"
.if "${DEBUG_VERBOSE}" == "y"
COMPILE_LEGEND = dbgv
.else
COMPILE_LEGEND = dbg
.endif
.endif

.if "${FUNCTION_TRACE}" == "y"
.if "${DEBUG}" == "y"
COMPILE_LEGEND += +
.endif
COMPILE_LEGEND += trace
.endif

.if "${COMPILE_LEGEND}" != ""
#COMPILE_LEGEND := ${RST}(${COMPILE_LEGEND})
COMPILE_LEGEND := ${LGREEN}(${COMPILE_LEGEND})${RST}
.else
COMPILE_LEGEND =
.endif

COMPILE_LEGEND_H = ${COMPILE_LEGEND}
COMPILE_LEGEND := ${COMPILE_LEGEND:ts}
.if "${COMPILE_LEGEND}" != ""
COMPILE_LEGEND +=
.endif

check-toolchain:
	@echo "${.MAKE}: ${BBLUE}Checking the ${YELLOW}${PRETTY_TOOLCHAIN} ${TOOLCHAIN_VERSION}${BBLUE} toolchain is properly installed...  ${RST}"
.call TOOLCHAIN_check-toolchain

check-checker:
.if defined(C) && "${C}" != "" && "${C}" != "n" && "${C}" != "N" && "${C}" != "0"
	@echo "${.MAKE}: ${BBLUE}Checking the static code analyzer ${YELLOW}${PRETTY_CHECKER} ${CHECKER_VERSION}${BBLUE} is properly installed...  ${RST}"
.call check-checker
.endif # C

check-configuration:
	@echo "${.MAKE}: ${BBLUE}Checking the configuration at ${YELLOW}"${O_BASE}"${BBLUE} is proper...  ${RST}"
#.call check-configuration

.PHONY: locals
locals: ${OBJS} ${local_OBJS} ${BINS} ${LIBS} ${LDSCRS}

.PHONY: host-locals
host-locals: ${HOST_OBJS} ${HOST_BINS} ${HOST_LIBS} ${HOST_DSO_LIBS}

## define_target_for_filtering_subdirs(${SUBDIRS}) -> ${recipe.SUBDIRS}
.call define_target_for_filtering_subdirs SUBDIRS,recipe.SUBDIRS

SUBDIRS := ${recipe.SUBDIRS}

## define_target_for_making_subdirs(${recipe.SUBDIRS}) -> modified(${recipe.SUBDIRS})
.call define_target_for_making_subdirs recipe.SUBDIRS

.PHONY: subdirs
subdirs: ${recipe.SUBDIRS}

finish_targets :=
.if defined(OBJS) && !empty(OBJS)
finish_targets += ${O}/${SUBDIR_OBJS_LIB}
.if !defined(NO_SUBDIR_OBJS_RELOCATABLE) || ("${NO_SUBDIR_OBJS_RELOCATABLE}" != "y" && "${NO_SUBDIR_OBJS_RELOCATABLE}" != "Y" && "${NO_SUBDIR_OBJS_RELOCATABLE}" != "1" && "${NO_SUBDIR_OBJS_RELOCATABLE}" != "yes")
finish_targets += ${O}/${SUBDIR_OBJS_RELOCATABLE}
.endif # SUBDIR_OBJS_RELOCATABLE
.endif # SUBDIR_OBJS_LIB

.PHONY: finish
finish: host-locals locals subdirs

_deps_subdirs=${OBJS}${BINS}${LIBS}${DSO_LIBS}${local_OBJS}${HOST_OBJS}${HOST_BINS}${HOST_LIBS}${HOST_DSO_LIBS}${_local_deps_subdirs}

.PHONY: output-directory
output-directory:
.call mkdir-subdirectory
.if "${_deps_subdirs:S, ,,g}" != ""
.call mkdir-child-subdirectories
.endif
.undef _deps_subdirs

.PHONY: compile
compile: ${OBJS} ${SUBDIRS}

.PHONY: recompile
recompile:
	@${.MAKE} ${.CMDLINEFLAGS} cleanall
	@${.MAKE} ${.CMDLINEFLAGS} all

.ifndef SUPRESS_BEGIN_TARGET
.BEGIN: output-directory
.endif # SUPRESS_BEGIN_TARGET

.ifndef SUPRESS_END_TARGET
.if !make(clean*)
.END: ${O}/${SUBDIR_BUILD_TIMESTAMP} ${finish_targets}
.endif # !make(clean*)
.endif # SUPRESS_END_TARGET

.if !target(help)
help:
.if exists(${.CURDIR}/Makefile.help)
	@${.MAKE} -B -j1 -f${.CURDIR}/Makefile.help
.else
	@${.MAKE} -B -j1 -f${BASEDIR}/makedefs/Makefile.help
.endif
.endif # !target(help)

####################################################################
## add_subdir_lib
####################################################################

.ifmake add_subdir_lib

.if !defined(MASTER_MRI_FILE) || "${MASTER_MRI_FILE}" == ""
.error The $$MASTER_MRI_FILE variable must be defined for ‘add_subdir_lib’ target.
.endif # !MASTER_MRI_FILE

.if !defined(SUBDIR_OBJS_LIB) || "${SUBDIR_OBJS_LIB}" == ""
.error The $$SUBDIR_OBJS_LIB variable must be defined for ‘add_subdir_lib’ target.
.endif # !SUBDIR_OBJS_LIB

.PHONY: _depend_subdir_libs
_depend_subdir_libs:
.for _subdir_lib in ${SUBDIRS:@v@${v}/${SUBDIR_OBJS_LIB}@}
	@{ < ${O}/${_subdir_lib}; } > /dev/null 2>&1 || ${.MAKE} ${.CMDLINEFLAGS} -C ${_subdir_lib:H} ${O}/${_subdir_lib}
.endfor
.undef _subdir_lib

.PHONY: add_subdir_lib
add_subdir_lib: _depend_subdir_libs
	@{ < ${O}/${SUBDIR_OBJS_LIB}; } > /dev/null 2>&1 && { echo ${O}/${SUBDIR_OBJS_LIB} | sed 's/^/ADDLIB /' | sed 's/$$/;/' >> ${MASTER_MRI_FILE}; } || echo > /dev/null
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do										\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} add_subdir_lib &	\
	done; wait
.endif # SUBDIRS

.endif # add_subdir_lib

####################################################################
## add_subdir_kmodule
####################################################################

.ifmake add_subdir_kmodule

.if !target(add_subdir_kmodule)

.if !defined(MASTER_EMBEDDED_KMODULES_FILE) || "${MASTER_EMBEDDED_KMODULES_FILE}" == ""
.error The $$MASTER_EMBEDDED_KMODULES_FILE variable must be defined for ‘add_subdir_kmodule’ target.
.endif # !MASTER_EMBEDDED_KMODULES_FILE

.PHONY: add_subdir_kmodule
add_subdir_kmodule: ${KMOD_builtin_obj}
.if defined(KMOD_builtin_obj) && "${KMOD_builtin_obj}" != ""
.for _kmod_outobj in ${KMOD_builtin_obj}
	@echo ${PROMPT_LINE_PREFIX}"${RST}  ● ${GREEN}Adding the kernel module ${COMPILE_LEGEND_M}${FNCOLOR}‘${_kmod_outobj:S,^${O_BASE},,}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} " ${silent-redirect}
.call check-file-exists ${_kmod_outobj}
	${Q}echo ${_kmod_outobj} | sed 's/^/.incbin "/' | sed 's/$$/"/' >> ${MASTER_EMBEDDED_KMODULES_FILE}
.endfor
.undef _kmod_outobj
.endif
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do											\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} add_subdir_kmodule &	\
	done; wait
.endif # KMOD_builtin_obj

.endif # !target(add_subdir_kmodule)

.endif # add_subdir_kmodule

####################################################################
## add_subdir_kdriver
####################################################################

.ifmake add_subdir_kdriver

.if !target(add_subdir_kdriver)

.if !defined(MASTER_EMBEDDED_KDRIVERS_FILE) || "${MASTER_EMBEDDED_KDRIVERS_FILE}" == ""
.error The $$MASTER_EMBEDDED_KDRIVERS_FILE variable must be defined for ‘add_subdir_kdriver’ target.
.endif # !MASTER_EMBEDDED_KDRIVERS_FILE

.PHONY: add_subdir_kdriver
add_subdir_kdriver: ${KDRV_builtin_obj}
.if defined(KDRV_builtin_obj) && "${KDRV_builtin_obj}" != ""
# Relink the driver module so that required static libraries (such as libapi.a) could be linked in now.
# Trigger (re-)linking by touching or removing the module object file.
	@rm -f ${KDRV_output_obj} || touch ${KDRV_output_obj} || { echo "ERROR: Could not relink the kernel driver module file ${KDRV_output_obj}."; exit 1; }
	${Q}${MAKE} ${.CMDLINEFLAGS} KDRV_LD_LIBS="${KDRV_DEPENDS}" ${KDRV_builtin_obj}
.for _kdrv_outobj in ${KDRV_builtin_obj}
	@echo ${PROMPT_LINE_PREFIX}"${RST}  ● ${GREEN}Adding the device driver module ${COMPILE_LEGEND_M}${FNCOLOR}‘${_kdrv_outobj:S,^${O_BASE},,}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} " ${silent-redirect}
.call check-file-exists ${_kdrv_outobj}
	@echo ${_kdrv_outobj} | sed 's/^/.incbin "/' | sed 's/$$/"/' >> ${MASTER_EMBEDDED_KDRIVERS_FILE}
.endfor
.undef _kdrv_outobj
.endif # SUBDIRS
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do											\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} add_subdir_kdriver &	\
	done; wait
.endif # KDRV_builtin_obj

.endif # !target(add_subdir_kdriver)

.endif # add_subdir_kdriver

####################################################################
## add_subdir_userprogram
####################################################################

.ifmake add_subdir_userprogram

.if !defined(MASTER_EMBEDDED_USER_PROGRAMS_FILE) || "${MASTER_EMBEDDED_USER_PROGRAMS_FILE}" == ""
.error The $$MASTER_EMBEDDED_USER_PROGRAMS_FILE variable must be defined for ‘add_subdir_userprogram’ target.
.endif # MASTER_EMBEDDED_USER_PROGRAMS_FILE

.PHONY: add_subdir_userprogram
add_subdir_userprogram:
.if defined(UPROG_output_obj) && "${UPROG_output_obj}" != ""
.for _uprog_output_obj in ${UPROG_output_obj}
.if exists(${_uprog_output_obj})
	@echo ${_uprog_output_obj} | sed 's/^/.incbin "/' | sed 's/$$/"/' >> ${MASTER_EMBEDDED_USER_PROGRAMS_FILE}
.endif # exists(${_uprog_output_obj})
.endfor
.undef _uprog_output_obj
.endif # defined(UPROG_output_obj)
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do												\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} add_subdir_userprogram &	\
	done; wait
.endif # SUBDIRS

.endif # add_subdir_userprogram

####################################################################
## add_subdir_linker_scripts
####################################################################

.ifmake add_subdir_linker_scripts

.if !defined(MASTER_LINKER_SCRIPT_FILE) || "${MASTER_LINKER_SCRIPT_FILE}" == ""
.error ${MK_ERR} The $$MASTER_LINKER_SCRIPT_FILE variable must be defined for ‘add_subdir_linker_scripts’ target. ${MK_RST}
.endif # !MASTER_LINKER_SCRIPT_FILE

.PHONY: add_subdir_linker_scripts
add_subdir_linker_scripts:
.if exists(${O}/layout.lds)
	@echo ${O}/layout.lds | sed 's/^/#include "/' | sed 's/$$/"/' >> ${MASTER_LINKER_SCRIPT_FILE}
.endif # exists(${O}/layout.lds)
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do													\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} add_subdir_linker_scripts &	\
	done; wait
.endif # SUBDIRS

.endif # add_subdir_linker_scripts

#################################################################################################################################

.if !target(${O}/${SUBDIR_OBJS_LIB})
.if defined(OBJS) && "${OBJS}" != ""
${O}/${SUBDIR_OBJS_LIB}: ${OBJS}
	@mkdir -p ${.TARGET:H}
.call generate_static_subdir_library ${.ALLSRC},${.TARGET}
.else
.PHONY: ${O}/${SUBDIR_OBJS_LIB}
${O}/${SUBDIR_OBJS_LIB}:
.endif
.endif

.if defined(OBJS) && "${OBJS}" != ""
${O}/${SUBDIR_OBJS_RELOCATABLE}: ${OBJS}
	@mkdir -p ${.TARGET:H}
.call link-objects-into-relocatable-object ${.ALLSRC},${.TARGET}
.endif

${O}/${SUBDIR_BUILD_TIMESTAMP}!
	-@mkdir -p ${O} > /dev/null 2>&1
	@date > ${O}/${SUBDIR_BUILD_TIMESTAMP}

####################################################################
## install-sysroot-headers
####################################################################

.ifmake install-sysroot-headers

.if !defined(SYSROOT_INCDIR) || "${SYSROOT_INCDIR}" == ""
.error The $$SYSROOT_INCDIR variable must be defined for ‘install-sysroot-headers’ target.
.endif # !SYSROOT_INCDIR

.if !defined(SRC_INCDIR) || "${SRC_INCDIR}" == ""
.error The $$SRC_INCDIR variable must be defined for ‘install-sysroot-headers’ target.
.endif # !SRC_INCDIR

.if !target(install-sysroot-headers)
.PHONY: install-sysroot-headers
install-sysroot-headers:
	${Q}for _subdir in ${SUBDIRS}; do								\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} ${.TARGET} &	\
	done; wait
.endif # !target(install-sysroot-headers)

.endif # make(install-sysroot-headers)

####################################################################
## install-sysroot-libraries
####################################################################

.ifmake install-sysroot-libraries

.if !defined(SYSROOT_LIBDIR) || "${SYSROOT_LIBDIR}" == ""
.error The $$SYSROOT_LIBDIR variable must be defined for ‘install-sysroot-libraries’ target.
.endif # !SYSROOT_LIBDIR

.if !target(install-sysroot-libraries)
.PHONY: install-sysroot-libraries
install-sysroot-libraries:
	${Q}for _subdir in ${SUBDIRS}; do								\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} ${.TARGET} &	\
	done; wait
.endif # !target(install-sysroot-libraries)

.endif # install-sysroot-libraries

####################################################################
## install-driverspace-headers
####################################################################

.ifmake install-driverspace-headers

.if !defined(SYSROOT_INCDIR) || "${SYSROOT_INCDIR}" == ""
.error The $$SYSROOT_INCDIR variable must be defined for ‘install-driverspace-headers’ target.
.endif # !SYSROOT_INCDIR

.if !target(install-driverspace-headers)
.PHONY: install-driverspace-headers
install-driverspace-headers:
	${Q}for _subdir in ${SUBDIRS}; do								\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} ${.TARGET} &	\
	done; wait
.endif # !target(install-driverspace-headers)

.endif # make(install-driverspace-headers)

####################################################################
## install-driverspace-libraries
####################################################################

.ifmake install-driverspace-libraries

.if !defined(SYSROOT_LIBDIR) || "${SYSROOT_LIBDIR}" == ""
.error The $$SYSROOT_LIBDIR variable must be defined for ‘install-driverspace-libraries’ target.
.endif # !SYSROOT_LIBDIR

.if !target(install-driverspace-libraries)
.PHONY: install-driverspace-libraries
install-driverspace-libraries:
	${Q}for _subdir in ${SUBDIRS}; do								\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} ${.TARGET} &	\
	done; wait
.endif # !target(install-driverspace-libraries)

.endif # make(install-driverspace-libraries)

## _______________________________________________________________________________
## TARGET SPECIFICATIONS for Source Files ${SRCS}
####################################################################################################

####################################################################################################
## TARGET SPECIFICATIONS for C source code files
####################################################################################################
.call define_target_for_source_file SRCS,c,o,${O},compile-c-source-file,check-c-source-file

####################################################################################################
## TARGET SPECIFICATIONS for C++ source code files
####################################################################################################
.call define_target_for_source_file SRCS,cxx,o,${O},compile-cxx-source-file,check-cxx-source-file

####################################################################################################
## TARGET SPECIFICATIONS for assembly source files
####################################################################################################
.call define_target_for_source_file SRCS,S,o,${O},assemble-source-file,check-assembly-source-file
.call define_target_for_source_file SRCS,asm,o,${O},assemble-source-file,check-assembly-source-file

####################################################################################################
## TARGET SPECIFICATIONS for linker scripts
####################################################################################################
.call define_target_for_source_file SRCS,lds,lds,${O},preprocess-linker-script,

####################################################################################################
## TARGET SPECIFICATIONS for C code analyzers
####################################################################################################
.call define_target_for_source_file SRCS,c,c${CHECKER_EXT},${O}/analysis,check-c-source-file-explicit,

####################################################################################################
## TARGET SPECIFICATIONS for C++ code analyzers
####################################################################################################
.call define_target_for_source_file SRCS,cxx,cxx${CHECKER_EXT},${O}/analysis,check-cxx-source-file-explicit,

####################################################################################################
## TARGET SPECIFICATIONS for automatic C code generators
####################################################################################################
.call define_target_for_source_file SRCS_CGEN,l,c,${O},compile-lex-source-file,check-c-source-file-explicit
.call define_target_for_source_file SRCS_CGEN,y,c,${O},compile-yacc-source-file,check-c-source-file-explicit
.call define_target_for_source_file SRCS_CGEN,m4,c,${O},compile-m4-source-file,check-c-source-file-explicit

## _________________________________________________________________________________________________
## END OF TARGET SPECIFICATIONS for Source Files ${SRCS}
####################################################################################################

.if "1" == "0"

${O}/analysis/%.c${CHECKER_EXT} :: output-directory .WAIT %.c
.call check-c-source-file-explicit ${.OODATE},${.TARGET}

${O}/analysis/%.cxx${CHECKER_EXT} :: output-directory .WAIT %.cxx
.call check-cxx-source-file-explicit ${.OODATE},${.TARGET}

%.c${CHECKER_EXT} :: output-directory .WAIT %.c
.call check-c-source-file-explicit ${.OODATE},${O}/${.TARGET}

%.cxx${CHECKER_EXT} :: output-directory .WAIT %.cxx
.call check-cxx-source-file-explicit ${.OODATE},${O}/${.TARGET}

.PHONY: check
check: ${CHECK_FILES}
.call recurse-subdirs ${SUBDIRS},check

.PHONY: analyze
analyze: ${SRCS}
.for src in ${SRCS:M*.c}
.call analyze-c-source-file ${O}/analysis/,${src}
.endfor
.for src in ${SRCS:M*.cxx}
.call analyze-cxx-source-file ${O}/analysis/,${src}
.call recurse-subdirs ${SUBDIRS},analyze
.endfor

.PHONY: callgraph
callgraph: ${SRCS}
.for src in ${SRCS:M*.c}
.call callgraph-c-source-file ${O}/analysis/,${src}
.endfor
.for src in ${SRCS:M*.cxx}
.call callgraph-cxx-source-file ${O}/analysis/,${src}
.call recurse-subdirs ${SUBDIRS},callgraph
.endfor

.endif

####################################################################
## Special utility targets
####################################################################

.PHONY: print-sources
print-sources:
.if "${SRCS}" != ""
	@echo ${SRCS}
.else
	@dummy=
.endif

.PHONY: print-sources-recursive
print-sources-recursive:
.if "${SUBDIRS}" != ""
.call recurse-subdirs ${SUBDIRS},print-sources-recursive
.endif
.if "${SRCS}" != ""
	@echo ${SRCS}
.else
	@dummy=
.endif

.PHONY: print-objects
print-objects:
.if "${OBJS}" != ""
	@echo ${OBJS}
.else
	@dummy=
.endif

.PHONY: print-objects-recursive
print-objects-recursive:
.if "${SUBDIRS}" != ""
.call recurse-subdirs ${SUBDIRS},print-objects-recursive
.endif
.if "${OBJS}" != ""
	@for obj in ${OBJS}; do echo $${obj}; done
.else
	@dummy=
.endif

.PHONY: print-libraries
print-libraries:
.if "${LIBS}" != ""
	@echo ${LIBS}
.else
	@dummy=
.endif

.PHONY: print-libraries-recursive
print-libraries-recursive:
.if "${SUBDIRS}" != ""
.call recurse-subdirs ${SUBDIRS},print-libraries-recursive
.endif
.if "${LIBS}" != ""
	@echo ${LIBS}
.else
	@dummy=
.endif

.include "${BASEDIR}/makedefs/cleaning.mk"

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
