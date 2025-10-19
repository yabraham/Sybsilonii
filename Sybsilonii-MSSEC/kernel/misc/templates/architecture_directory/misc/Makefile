SUBDIRS = ${CPU}
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"
.if "${CPU}" != ""
.if defined($(shell ls -d ${BASEDIR}/architectures/${ARCH}/processors/${CPU} 2>/dev/null)) && "$(shell ls -d ${BASEDIR}/architectures/${ARCH}/processors/${CPU} 2>/dev/null)" == ""
.error ERROR: $$CPU must refer to an existing processor subdirectory under architectures/${ARCH}/processors)
.endif
.endif # !(${CPU},)
