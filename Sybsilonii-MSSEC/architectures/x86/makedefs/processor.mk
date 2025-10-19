.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.if defined(CPU) && "${CPU}" != ""
.if !defined(VENDOR) || "${VENDOR}" == ""
.error ${MK_ERR} ERROR: $$VENDOR must refer to an existing processor vendor subdirectory under architectures/${ARCH}/models. ${MK_RST}
.else
.if exists(${BASEDIR}/architectures/${ARCH}/models/${VENDOR}/${CPU})
.-include "${BASEDIR}/architectures/${ARCH}/models/${VENDOR}/${CPU}/aliases.mk"
.-include "${BASEDIR}/architectures/${ARCH}/models/${VENDOR}/${CPU}/features.mk"
.-include "${BASEDIR}/architectures/${ARCH}/models/${VENDOR}/${CPU}/toolchains/${TOOLCHAIN}.mk"
.else
.error ${MK_ERR} ERROR: $$CPU must refer to an existing processor subdirectory under architectures/${ARCH}/models/${VENDOR}. ${MK_RST}
.endif
.endif
.endif

.include "${BASEDIR}/makedefs/macros.mk"

CPUS_FAMILY_INIT_TABLE	= ${O}/init/scripts/cpu_families_init_table.lds.inc
CPUS_FAMILY_INIT_CODE	= ${O}/init/scripts/cpu_families_init_code.lds.inc
CPUS_FAMILY_INIT_DATA	= ${O}/init/scripts/cpu_families_init_data.lds.inc
CPUS_FAMILY_INIT_BSS		= ${O}/init/scripts/cpu_families_init_bss.lds.inc

CPUS_MODEL_INIT_TABLE	= ${O}/init/scripts/cpu_models_init_table.lds.inc
CPUS_MODEL_INIT_CODE		= ${O}/init/scripts/cpu_models_init_code.lds.inc
CPUS_MODEL_INIT_DATA 	= ${O}/init/scripts/cpu_models_init_data.lds.inc
CPUS_MODEL_INIT_BSS	 	= ${O}/init/scripts/cpu_models_init_bss.lds.inc

####################################################################
## processor_model_specific_init
####################################################################

.ifmake processor_model_specific_init

.if !defined(MASTER_CPUS_MODEL_INIT_TABLE) || "${MASTER_CPUS_MODEL_INIT_TABLE}" == ""
.error The $$MASTER_CPUS_MODEL_INIT_TABLE variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_MODEL_INIT_TABLE

.if !defined(MASTER_CPUS_MODEL_INIT_CODE) || "${MASTER_CPUS_MODEL_INIT_CODE}" == ""
.error The $$MASTER_CPUS_MODEL_INIT_CODE variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_MODEL_INIT_CODE

.if !defined(MASTER_CPUS_MODEL_INIT_DATA) || "${MASTER_CPUS_MODEL_INIT_DATA}" == ""
.error The $$MASTER_CPUS_MODEL_INIT_DATA variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_MODEL_INIT_DATA

.if !defined(MASTER_CPUS_MODEL_INIT_BSS) || "${MASTER_CPUS_MODEL_INIT_BSS}" == ""
.error The $$MASTER_CPUS_MODEL_INIT_BSS variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_MODEL_INIT_BSS

.PHONY: processor_model_specific_init
processor_model_specific_init:
.if exists(${O}/init/cpu_model_init_table.o) && exists(${O}/init/cpu_model_init_functions.o)
.if "${V}" == "2"
.call print-prefix-line-file [lds],Generating x86 linker script for processor model ${.CURDIR:T}
.endif
	${Q}mkdir -p ${CPUS_MODEL_INIT_TABLE:H} ${CPUS_MODEL_INIT_CODE:H} ${CPUS_MODEL_INIT_DATA:H} ${CPUS_MODEL_INIT_BSS:H}
	${Q}echo ${O}/init/cpu_model_init_table.o > ${CPUS_MODEL_INIT_TABLE}
	${Q}echo ${O}/init/cpu_model_init_functions.o > ${CPUS_MODEL_INIT_CODE}
	${Q}cp ${CPUS_MODEL_INIT_CODE} ${CPUS_MODEL_INIT_DATA}
	${Q}cp ${CPUS_MODEL_INIT_DATA} ${CPUS_MODEL_INIT_BSS}
	${Q}sed -Ei 's/\.o$$/\.o(\.rodata \.rodata\.\* \.data \.data\.\*);/' ${CPUS_MODEL_INIT_TABLE}
	${Q}sed -Ei 's/\.o$$/\.o(\.text \.text\.\* \.rodata \.rodata\.\*);/' ${CPUS_MODEL_INIT_CODE}
	${Q}sed -Ei 's/\.o$$/\.o(\.data \.data\.\*);/' ${CPUS_MODEL_INIT_DATA}
	${Q}sed -Ei 's/\.o$$/\.o(\.bss \.bss\.\*);/' ${CPUS_MODEL_INIT_BSS}
	${Q}cat ${CPUS_MODEL_INIT_TABLE} >> ${MASTER_CPUS_MODEL_INIT_TABLE}
	${Q}cat ${CPUS_MODEL_INIT_CODE} >> ${MASTER_CPUS_MODEL_INIT_CODE}
	${Q}cat ${CPUS_MODEL_INIT_DATA} >> ${MASTER_CPUS_MODEL_INIT_DATA}
	${Q}cat ${CPUS_MODEL_INIT_BSS} >> ${MASTER_CPUS_MODEL_INIT_BSS}
.endif
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do															\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} processor_model_specific_init &	\
	done; wait
.endif # SUBDIRS

.endif # processor_model_specific_init

####################################################################
## processor_family_specific_init
####################################################################

.ifmake processor_family_specific_init

.if !defined(MASTER_CPUS_FAMILY_INIT_TABLE) || "${MASTER_CPUS_FAMILY_INIT_TABLE}" == ""
.error The $$MASTER_CPUS_FAMILY_INIT_TABLE variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_FAMILY_INIT_TABLE

.if !defined(MASTER_CPUS_FAMILY_INIT_CODE) || "${MASTER_CPUS_FAMILY_INIT_CODE}" == ""
.error The $$MASTER_CPUS_FAMILY_INIT_CODE variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_FAMILY_INIT_CODE

.if !defined(MASTER_CPUS_FAMILY_INIT_DATA) || "${MASTER_CPUS_FAMILY_INIT_DATA}" == ""
.error The $$MASTER_CPUS_FAMILY_INIT_DATA variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_FAMILY_INIT_DATA

.if !defined(MASTER_CPUS_FAMILY_INIT_BSS) || "${MASTER_CPUS_FAMILY_INIT_BSS}" == ""
.error The $$MASTER_CPUS_FAMILY_INIT_BSS variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_FAMILY_INIT_BSS

.PHONY: processor_family_specific_init
processor_family_specific_init:
.if exists(${O}/init/cpu_family_init_table.o) && exists(${O}/init/cpu_family_init_functions.o)
.if "${V}" == "2"
.call print-prefix-line-file [lds],Generating x86 linker script for processor family ${.CURDIR:T}
.endif
	${Q}mkdir -p ${CPUS_FAMILY_INIT_TABLE:H} ${CPUS_FAMILY_INIT_CODE:H} ${CPUS_FAMILY_INIT_DATA:H} ${CPUS_FAMILY_INIT_BSS:H}
	${Q}echo ${O}/init/cpu_family_init_table.o > ${CPUS_FAMILY_INIT_TABLE}
	${Q}echo ${O}/init/cpu_family_init_functions.o > ${CPUS_FAMILY_INIT_CODE}
	${Q}cp ${CPUS_FAMILY_INIT_CODE} ${CPUS_FAMILY_INIT_DATA}
	${Q}cp ${CPUS_FAMILY_INIT_DATA} ${CPUS_FAMILY_INIT_BSS}
	${Q}sed -Ei 's/\.o$$/\.o(\.rodata \.rodata\.\* \.data \.data\.\*);/' ${CPUS_FAMILY_INIT_TABLE}
	${Q}sed -Ei 's/\.o$$/\.o(\.text \.text\.\* \.rodata \.rodata\.\*);/' ${CPUS_FAMILY_INIT_CODE}
	${Q}sed -Ei 's/\.o$$/\.o(\.data \.data\.\*);/' ${CPUS_FAMILY_INIT_DATA}
	${Q}sed -Ei 's/\.o$$/\.o(\.bss \.bss\.\*);/' ${CPUS_FAMILY_INIT_BSS}
	${Q}cat ${CPUS_FAMILY_INIT_TABLE} >> ${MASTER_CPUS_FAMILY_INIT_TABLE}
	${Q}cat ${CPUS_FAMILY_INIT_CODE} >> ${MASTER_CPUS_FAMILY_INIT_CODE}
	${Q}cat ${CPUS_FAMILY_INIT_DATA} >> ${MASTER_CPUS_FAMILY_INIT_DATA}
	${Q}cat ${CPUS_FAMILY_INIT_BSS} >> ${MASTER_CPUS_FAMILY_INIT_BSS}
.endif
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do															\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} processor_family_specific_init &	\
	done; wait
.endif # SUBDIRS

.endif # processor_family_specific_init
