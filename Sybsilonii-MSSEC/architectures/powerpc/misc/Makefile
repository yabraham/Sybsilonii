SUBDIRS = ${CPU}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

.if defined(CPU) && ("${CPU}" != "" && !exists(${BASEDIR}/architectures/${ARCH}/models/${CPU}))
.error ${MK_ERR} ERROR: $$CPU must refer to an existing processor subdirectory under architectures/${ARCH}/models. ${MK_RST}
.endif # !(${CPU},)
