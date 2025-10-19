SUBDIRS = \
	uart_8250-16550

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

install-driverspace-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}/classes/
	${Q}cp uart.h ${SYSROOT_INCDIR}/classes/
