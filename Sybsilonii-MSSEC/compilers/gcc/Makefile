SRCS = \
	stack_protection_handler.c

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

install-driverspace-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}/compiler/
	${Q}cp -RP ${BASEDIR}/include/compiler/vendors/gnu/./ ${SYSROOT_INCDIR}/ ${verbose-stderr-redirect}
