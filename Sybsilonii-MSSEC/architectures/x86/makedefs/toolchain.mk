.if !defined(BASEDIR) || "${BASEDIR}" == "" 			|| 	\
	 !defined(ARCH) || "${ARCH}" == "" 					||		\
	 !defined(TOOLCHAIN) || "${TOOLCHAIN}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.-include "${BASEDIR}/architectures/${ARCH}/makedefs/toolchains/${TOOLCHAIN}.mk"
