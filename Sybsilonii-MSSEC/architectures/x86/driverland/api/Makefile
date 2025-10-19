.execution_environment = driver

SRCS = \
	drivercall.S

BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

install-driverspace-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}/architecture/
	${Q}cp -RP ${BASEDIR}/architectures/${ARCH}/include/architecture/architecture.h ${SYSROOT_INCDIR}/architecture ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/architectures/${ARCH}/include/architecture/check_arch.h ${SYSROOT_INCDIR}/architecture ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/architectures/${ARCH}/include/architecture/byte.h ${SYSROOT_INCDIR}/architecture ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/architectures/${ARCH}/include/driverland/drivercall/./ ${SYSROOT_INCDIR}/architecture ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/architectures/x86/include/architecture/types.h ${SYSROOT_INCDIR}/architecture ${verbose-stderr-redirect}

install-driverspace-libraries:
	${Q}cp -RPv ${O}/${SUBDIR_DRIVER_OBJS_LIB} ${SYSROOT_LIBDIR}/${drvlibnamePREFIX}api${drvlibnameSUFFIX}
