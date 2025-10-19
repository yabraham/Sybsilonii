
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Make cleaning recipes definitions.                                                           ##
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

.if !defined(O) || "${O}" == ""
.error ${MK_ERR} ERROR: The output directory ($$O variable) must be defined! ${MK_RST}
.elif "${O}" == "/"
.error ${MK_ERR} ERROR: The output directory ($$O variable) must not point to the root filesystem! ${MK_RST}
.endif

wildcard_files = *.o *.s *.asm *.bin *.lds

.PHONY: clean
clean:
	@echo "${DBLUE}Removing objects (${LBLUE}${OBJECT_FILES:S/\ /,/g})${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
.if defined(OBJECT_FILES) && "${OBJECT_FILES}" != ""
	-${Q}rm -f ${OBJECT_FILES:@v@${O}/${v}@}
.endif
	@echo "${DBLUE}Removing directory objects library (${LBLUE}${SUBDIR_OBJS_LIB},${SUBDIR_OBJS_RELOCATABLE}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	-${Q}rm -f ${SUBDIR_OBJS_LIB:@v@${O}/${v}@} ${SUBDIR_OBJS_RELOCATABLE:@v@${O}/${v}@}
	@echo "${DBLUE}Removing intermediate files (${LBLUE}(${wildcard_files:Q:S/\ /,/g:S/\\//g})${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	-${Q}rm -f ${wildcard_files:@v@${O}/intermediate/${v}@}
	-${Q}rm -f ${O}/${SUBDIR_BUILD_TIMESTAMP}
	@echo "${DBLUE}Removing application binary files from directory ${WHITE}‘${O}’${RST}... "
.if defined(BINS) && "${BINS}" != ""
	@echo "${DBLUE}Removing binary files ${LBLUE}${BINS}${DBLUE} from directory ${WHITE}‘${O}’${RST}... "
	-${Q}rm -f ${BINS}
.endif
.if defined(HOST_BINS) && "${HOST_BINS}" != ""
	-${Q}for file in ${HOST_BINS}; do																														\
		echo "${DBLUE}Removing local host binary files ${LBLUE}$${file}${DBLUE} from directory ${WHITE}‘${O}’${RST}... ";			\
		rm -f ${O}/$${file} &;																																	\
	done; wait
.endif
.if defined(LOCAL_FILES) && "${LOCAL_FILES}" != ""
	-${Q}for file in $$LOCAL_FILES; do												\
		echo "${DBLUE}Removing the file ${WHITE}‘$${file}’${RST}... ";		\
		rm -f $${file} &;																	\
	done; wait
.endif
.if defined(LOCAL_WILDCARD_FILES) && "${LOCAL_WILDCARD_FILES}" != ""
	-${Q}for files in $$LOCAL_WILDCARD_FILES; do 																				\
		echo "${DBLUE}Removing ${LBLUE}$${files}${DBLUE} files from directory ${WHITE}‘${O}’${RST}... ";		\
		rm -f ${O}/$${files} &;																											\
	done; wait
.endif
	-${Q}rm -f ${O}/translation/*.s
	-${Q}rm -f ${O}/transformation/*.asm
	-${Q}rm -f ${O}/benchmarks/*
.call recurse-subdirs ${SUBDIRS},clean,

.PHONY: distclean
distclean: cleanall-depends cleanall
	@echo "${DBLUE}Removing empty directories hierarchy from directory ${WHITE}‘${O}’${RST}... "
	-${Q}find ${O}/ -depth -empty -type d -exec rmdir {} \; ${silent-redirect} || exit 0
	@echo "${DBLUE}Removing configurations (${LBLUE}*.conf${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	-${Q}rm -f ${O_BASE}/configurations/system_configuration.mk ${O_BASE}/configurations/system_configuration.h ${silent-redirect}
	${Q}find ${O_BASE}/ \( -name \*.bin -or -name \*.elf -or -name \*.img -or -name \*.efi \) -delete
	@echo "${DBLUE}Removing debugging files from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O_BASE}/ \( -name \*.dwo \) -delete
	@echo "${DBLUE}Removing architecture distribution files from directories ${WHITE}${O_BASE}/architectures/${ARCH}/kernel${RST}... "
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/kernel/kernel.bin
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/kernel/kernel.elf
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/kernel/kernel.elf.map
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/kernel/kernel.elf.objdump
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/kernel/layout.lds
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/kernel/Symbols.map
	@echo "${DBLUE}Removing architecture distribution files from directories ${WHITE}${O_BASE}/architectures/${ARCH}/bootstrap${RST}... "
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/bootstrap/*.img
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/bootstrap/*.bootimg
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/bootstrap/*.elf
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/bootstrap/*.elf.map
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/bootstrap/*.asm
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/bootstrap/*.lds
	${Q}${rm} -f ${O_BASE}/architectures/${ARCH}/bootstrap/*.ldsi
	@echo "${DBLUE}Removing distribution files from directories ${WHITE}${O_BASE}/distribution${RST}... "
	${Q}${rm} -rf ${O_BASE}/distribution/virtual_machines
	${Q}${rm} -rf ${O_BASE}/distribution/flash
	${Q}${rm} -rf ${O_BASE}/distribution/UEFI
	${Q}${rm} -f ${O_BASE}/distribution/*

KMOD_OBJ_SUFFIX ?= kmod.bix
KDRV_OBJ_SUFFIX ?= kdrv.bix

.PHONY: cleanall
cleanall:
	@echo "${DBLUE}Removing all object files (${LBLUE}*.o${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O} -name \*.o -and -type f ! -path ${O_BASE}/host-tools/\* -and ! -path ${SYSROOT_DIR}/\* -delete
	@echo "${DBLUE}Removing all static object library files (${LBLUE}${SUBDIR_OBJS_LIB},${SUBDIR_OBJS_RELOCATABLE},*.la,*.lo${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O} \( -name ${SUBDIR_OBJS_LIB} -or -name ${SUBDIR_OBJS_RELOCATABLE} -or -name ${SUBDIR_BUILD_TIMESTAMP} -or -name start_build_time -or -name end_build_time \) -type f ! -path ${O_BASE}/host-tools/\* -and ! -path ${SYSROOT_DIR}/\* -delete
	${Q}find ${O} ! -path ${O_BASE}/host-tools/\* -and ! -path ${SYSROOT_DIR}/\* -and \( -name ${SUBDIR_BUILD_TIMESTAMP} -or -name \*.lo -or -name \*.la -or -name \*.a \) -type f -delete
	@echo "${DBLUE}Removing compiled intermediate files (${LBLUE}*.i,*.s${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O_BASE}/ \( -name \*.i -or -name \*.s -or -name \*.asm -or -name \*.map \) -delete
	@echo "${DBLUE}Removing all librarian configuration files (${LBLUE}*.mri${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O} \( -name *.mri -or -name \*.lds.i -or -name \*.ldsm \) -type f ! -path ${O_BASE}/host-tools/\* ${CLEANALL_VERBOSE} -delete
	@echo "${DBLUE}Removing all linker setup script files (${LBLUE}*.lds,*.ldsi,*.ldsm${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O} \( -name *.lds -or -name \*.lds.i -or -name \*.ldsm \) -type f ! -path ${O_BASE}/host-tools/\* ${CLEANALL_VERBOSE} -delete
	@echo "${DBLUE}Removing intermediate files (${LBLUE}${wildcard_files:Q:S/\ /,/g:S/\\//g}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
.for _suffix in ${wildcard_files}
	${Q}find ${O} \( -name ${_suffix} \) -type f ! -path ${O_BASE}/host-tools/\* ${CLEANALL_VERBOSE} -delete
.endfor
	@echo "${DBLUE}Removing all kernel loadable module object files (${LBLUE}*.${KMOD_OBJ_SUFFIX}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O} \( -name *.${KMOD_OBJ_SUFFIX} -or -name *.${KMOD_OBJ_SUFFIX}_builtin -or -name \*.${KMOD_OBJ_SUFFIX}.map -or -name \*.kmod -or -name \*.kmod.asm -or -name \*.kmodi \) -type f ! -path ${O_BASE}/host-tools/\* ${CLEANALL_VERBOSE} -delete
	@echo "${DBLUE}Removing all kernel loadable device driver files (${LBLUE}*.${KDRV_OBJ_SUFFIX}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O} \( -name *.${KDRV_OBJ_SUFFIX} -or -name *.${KDRV_OBJ_SUFFIX}_builtin -or -name \*.${KDRV_OBJ_SUFFIX}.o.map -or -name \*.kdrv.map -or -name \*.kdrv.asm -or -name \*.kdrv.map \) -type f ! -path ${O_BASE}/host-tools/\* ${CLEANALL_VERBOSE} -delete

.PHONY: cleanall-depends
cleanall-depends:
	@echo "${DBLUE}Removing dependecy files (${LBLUE}*.deps${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O} -name \*.deps -type f ${CLEANALL_VERBOSE} ! -path ${O_BASE}/host-tools/\* -delete

.PHONY: clean-depends
clean-depends:
	@echo "${DBLUE}Removing dependecy files (${LBLUE}*.deps${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}rm -f ${D}/*.deps
.call recurse-subdirs ${SUBDIRS},clean-depends,

.PHONY: clean-debug
clean-debug:
	@echo "${DBLUE}Removing debug files (${LBLUE}${DEBUG_FILES:Q:S/\ /,/g}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
.if "${DEBUG_FILES}" != ""
	${Q}rm -f ${O}/${DEBUG_FILES}
.endif
.call recurse-subdirs ${SUBDIRS},clean-debug,

.PHONY: clean-profiling
clean-profiling:
	@echo "${DBLUE}Removing profiling files (${LBLUE}${PROFILING_FILES:Q:S/\ /,/g}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
.if "${PROFILING_FILES}" != ""
	${Q}rm -f ${O}/${PROFILING_FILES}
.endif
.call recurse-subdirs ${SUBDIRS},clean-profiling,

.PHONY: clean-analysis
clean-analysis:
	@echo "${DBLUE}Removing analysis files (${LBLUE}${ANALYSIS_FILES:Q:S/\ /,/g}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
.if "${ANALYSIS_FILES}" != ""
	${Q}rm -f ${ANALYSIS_FILES:@v@${O}/analysis/${v}@}
.endif
.call recurse-subdirs ${SUBDIRS},clean-analysis,

.PHONY: clean-benchmarks
clean-benchmarks:
	@echo "${DBLUE}Removing benchmark files (${LBLUE}benchmarks/*${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}rm -f ${O}/benchmarks/*
.call recurse-subdirs ${SUBDIRS},clean-benchmarks,

.PHONY: clean-unit-tests
clean-unit-tests:
	@echo "${DBLUE}Removing unit test files from directory ${WHITE}‘${O}/’${RST}... "
	${Q}rm -Rf ${O}/unit-tests/*
.call recurse-subdirs ${SUBDIRS},clean-unit-tests,

.PHONY: clean-performance-tests
clean-performance-tests:
	@echo "${DBLUE}Removing performance test files from directory ${WHITE}‘${O}’${RST}... "
	${Q}rm -Rf ${O}/performance-tests/*
.call recurse-subdirs ${SUBDIRS},clean-performance-tests,

.PHONY: clean-checker
clean-checker:
	@echo "${DBLUE}Removing static code analyzer files (${LBLUE}${CHECKER_FILES:Q:S/\ /,/g}${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
.if "${CHECKER_FILES}" != ""
	${Q}rm -f ${CHECKER_FILES:@v@${O}/analysis/${v}@}
.endif
.call recurse-subdirs ${SUBDIRS},clean-checker,

.PHONY: clean-config
clean-config:
	@echo "${DBLUE}Removing configurations (${LBLUE}*.conf${DBLUE}) from directory ${WHITE}‘${O}’${RST}... "
	${Q}rm -f ${O_BASE}/configurations/system_configuration.mk ${O}/configurations/system_configuration.h

.PHONY: clean-dirs
clean-dirs:
	@echo "${DBLUE}Removing empty directories hierarchy from directory ${WHITE}‘${O}’${RST}... "
	${Q}find ${O}/ -depth -type d -exec rmdir {} \; 2>/dev/null

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
