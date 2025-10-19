BASEDIR = ${.CURDIR}/..
.include "${BASEDIR}/makedefs/general.mk"
SUBDIRS = ${TOOLCHAIN}
.include "${BASEDIR}/makedefs/subdir.mk"

install-driverspace-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}/compiler/
	${Q}cp -RP ${BASEDIR}/include/compiler/stdarg.h ${SYSROOT_INCDIR}/compiler ${verbose-stderr-redirect}
	${Q}cp -RP ${BASEDIR}/include/compiler/stdkeywords.h ${SYSROOT_INCDIR}/compiler ${verbose-stderr-redirect}
