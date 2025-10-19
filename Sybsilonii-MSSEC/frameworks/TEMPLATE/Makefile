U_SRCS =

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/frameworks/<FRAMEWORK>/. ${SYSROOT_INCDIR} ${verbose-redirect}
	-${Q}cp -RPv ${BASEDIR}/architectures/${ARCH}/include/userland/frameworks/<FRAMEWORK>/. ${SYSROOT_INCDIR}/<FRAMEWORK> ${verbose-stderr-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/lib<FRAMEWORK>.a

.PHONY: lib<FRAMEWORK>_depends
lib<FRAMEWORK>_depends:

${O}/lib<FRAMEWORK>.a: lib<FRAMEWORK>_depends ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/lib<FRAMEWORK>.mri,${SUBDIR_USER_OBJS_LIB},	\
			.

${O}/lib<FRAMEWORK>.so: lib<FRAMEWORK>_depends ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_dynamic_library ${.TARGET},${O}/lib<FRAMEWORK>.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
