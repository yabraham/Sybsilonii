U_SRCS =

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/frameworks/posix/. ${SYSROOT_INCDIR} ${verbose-redirect}
	-${Q}cp -RPv ${BASEDIR}/architectures/${ARCH}/include/userland/frameworks/posix/. ${SYSROOT_INCDIR}/posix ${verbose-stderr-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libposix.a

${O}/libposix.a: ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libposix.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
