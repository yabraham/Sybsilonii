
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Intel/AMD x86/x86-64 architecture Makefile                                                   ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SUBDIRS = \
	configurations/			\
	library/						\
	memory-management/		\
	frameworks/					\
	subsystems/					\
	debugging					\
	machine/						\
	multiprocessor/			\
	abstractions/				\
	kernel/						\
	power-management/			\
	firmwares/					\
	init/							\
	virtualization/			\
	driverland/					\
	userland/					\
	diagnostics/				\
	documentation/

.if defined(PLATFORM) && "$(PLATFORM)" != ""
SUBDIRS += platforms/
.endif

BASEDIR = ${.CURDIR}/../..
.export BASEDIR

.if make(help)
.include "${BASEDIR}/makedefs/config.mk"
help:
	@${.MAKE} -B -j1 -f${BASEDIR}/makedefs/Makefile.help help ${PAGER}
	@${.MAKE} -B -j1 -f${.CURDIR}/makedefs/Makefile.help help ${PAGER}
.else

.include "${BASEDIR}/makedefs/subdir.mk"

.ifndef SUPRESS_END_TARGET
.END: ${O}/kernel/layout.lds
${O}/kernel/layout.lds: kernel/layout.lds
.call preprocess-linker-script kernel/layout.lds,${O}/kernel/layout.lds

.export MASTER_CPUS_MODEL_INIT_TABLE	= ${O}/kernel/init/scripts/cpu_models_init_table.lds.inc
.export MASTER_CPUS_MODEL_INIT_CODE		= ${O}/kernel/init/scripts/cpu_models_init_code.lds.inc
.export MASTER_CPUS_MODEL_INIT_DATA 	= ${O}/kernel/init/scripts/cpu_models_init_data.lds.inc
.export MASTER_CPUS_MODEL_INIT_BSS	 	= ${O}/kernel/init/scripts/cpu_models_init_bss.lds.inc

.export MASTER_CPUS_FAMILY_INIT_TABLE	= ${O}/kernel/init/scripts/cpu_families_init_table.lds.inc
.export MASTER_CPUS_FAMILY_INIT_CODE	= ${O}/kernel/init/scripts/cpu_families_init_code.lds.inc
.export MASTER_CPUS_FAMILY_INIT_DATA	= ${O}/kernel/init/scripts/cpu_families_init_data.lds.inc
.export MASTER_CPUS_FAMILY_INIT_BSS		= ${O}/kernel/init/scripts/cpu_families_init_bss.lds.inc

.PHONY: processor_model_specific_init
processor_model_specific_init:
.call print-prefix-line-file [lds],Combining all x86 processor model-specific linker scripts
	@mkdir -p ${MASTER_CPUS_MODEL_INIT_TABLE:H} ${MASTER_CPUS_MODEL_INIT_CODE:H} ${MASTER_CPUS_MODEL_INIT_DATA:H} ${MASTER_CPUS_MODEL_INIT_BSS:H}
	@cat > ${MASTER_CPUS_MODEL_INIT_TABLE} < /dev/null
	@cat > ${MASTER_CPUS_MODEL_INIT_CODE} < /dev/null
	@cat > ${MASTER_CPUS_MODEL_INIT_DATA} < /dev/null
	@cat > ${MASTER_CPUS_MODEL_INIT_BSS} < /dev/null
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${.CURDIR}/models/ processor_model_specific_init

.PHONY: processor_family_specific_init
processor_family_specific_init:
.call print-prefix-line-file [lds],Combining all x86 processor family-specific linker scripts
	@mkdir -p ${MASTER_CPUS_FAMILY_INIT_TABLE:H} ${MASTER_CPUS_FAMILY_INIT_CODE:H} ${MASTER_CPUS_FAMILY_INIT_DATA:H} ${MASTER_CPUS_FAMILY_INIT_BSS:H}
	@cat > ${MASTER_CPUS_FAMILY_INIT_TABLE} < /dev/null
	@cat > ${MASTER_CPUS_FAMILY_INIT_CODE} < /dev/null
	@cat > ${MASTER_CPUS_FAMILY_INIT_DATA} < /dev/null
	@cat > ${MASTER_CPUS_FAMILY_INIT_BSS} < /dev/null
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${.CURDIR}/models/ processor_family_specific_init
.endif # SUPRESS_END_TARGET

.endif
