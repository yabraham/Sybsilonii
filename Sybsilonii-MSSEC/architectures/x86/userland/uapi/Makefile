.execution_environment = userland

SRCS =

.if "${ARCH}" == "x86_64"
SRCS += syscall_x86_64.S
.elif "${ARCH}" == "i386"
SRCS += syscall_i386.S
.else
.error Could not detect the target ABI of the x86 architecture.
.endif

BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

install-sysroot-headers:
	${Q}mkdir -p ${SYSROOT_INCDIR}/machine
	${Q}cp -RP ${BASEDIR}/architectures/${ARCH}/include/userland/syscall/./ ${SYSROOT_INCDIR}/machine ${verbose-stderr-redirect}
