.if defined(PLATFORM) && "${PLATFORM}" != ""
.if exists(architectures/${ARCH}/platforms/${PLATFORM}/)
.-include "${BASEDIR}/architectures/${ARCH}/platforms/${PLATFORM}/features.mk"
.-include "${BASEDIR}/architectures/${ARCH}/platforms/${PLATFORM}/toolchains/${TOOLCHAIN}.mk"
.else
.error ${MK_ERR} ERROR: $$PLATFORM must refer to an existing platform subdirectory under architectures/${ARCH}/platforms/. ${MK_RST}
.endif
.endif

PLATFORM_INIT_CODE = ${O}/init/scripts/platform_init_code.lds.i
PLATFORM_INIT_DATA = ${O}/init/scripts/platform_init_data.lds.i

.if defined(CONFIG_PLATFORM) && "${CONFIG_PLATFORM}" != ""
platform_deps += ${PLATFORM_INIT_CODE}
platform_deps += ${PLATFORM_INIT_DATA}
.endif

####################################################################
## platform_specific_init
####################################################################

.ifmake platform_specific_init

.if !defined(MASTER_PLATFORM_INIT_CODE) || "${MASTER_PLATFORM_INIT_CODE}" == ""
.error The $$MASTER_PLATFORM_INIT_CODE variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_FAMILY_INIT_CODE

.if !defined(MASTER_PLATFORM_INIT_DATA) || "${MASTER_PLATFORM_INIT_DATA}" == ""
.error The $$MASTER_PLATFORM_INIT_DATA variable must be defined for ‘processor_model_specific_init’ target.
.endif # !MASTER_CPUS_FAMILY_INIT_DATA

.PHONY: platform_specific_init
platform_specific_init:
.if exists(${O}/init/platform_init.o)
	${Q}mkdir -p ${PLATFORM_INIT_CODE:H}
	${Q}mkdir -p ${PLATFORM_INIT_DATA:H}
	${Q}echo ${O}/init/platform_init.o > ${PLATFORM_INIT_CODE}
	${Q}cp ${PLATFORM_INIT_CODE} ${PLATFORM_INIT_DATA}
	${Q}sed -Ei 's/\.o$$/\.o(\.text \.text\.\* \.rodata \.rodata\.\*);/' ${PLATFORM_INIT_CODE}
	${Q}sed -Ei 's/\.o$$/\.o(\.data \.data\.\* \.bss \.bss\.\*);/' ${PLATFORM_INIT_DATA}
	${Q}cat ${PLATFORM_INIT_CODE} >> ${MASTER_PLATFORM_INIT_CODE}
	${Q}cat ${PLATFORM_INIT_DATA} >> ${MASTER_PLATFORM_INIT_DATA}
.endif
.if defined(SUBDIRS) && "${SUBDIRS}" != ""
	${Q}for _subdir in ${SUBDIRS}; do										\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} platform_init &		\
	done; wait
.endif # SUBDIRS

.endif # platform_specific_init
