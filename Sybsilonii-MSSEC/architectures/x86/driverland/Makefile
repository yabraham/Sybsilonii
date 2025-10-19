.execution_environment = driver

SUBDIRS = \
	api

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

install-driverspace-headers:
	${Q}cp -RP ${BASEDIR}/architectures/x86/include/architecture/types.h ${SYSROOT_INCDIR}/architecture ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/architectures/x86/include/architecture/vectorization/./ ${SYSROOT_INCDIR}/architecture ${verbose-stderr-redirect}
