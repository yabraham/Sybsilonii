
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Userland Makefile                                                                            ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

install-sysroot-headers:
	${Q}cp -RPv ${BASEDIR}/architectures/${ARCH}/include/userland/syscall/./ ${SYSROOT_INCDIR}/machine ${verbose-stderr-redirect}

install-sysroot-libraries:
	${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libuapi.a

.PHONY: libuapi_depends
libuapi_depends: ${O_BASE}/architectures/${ARCH}/userland/uapi/${SUBDIR_USER_OBJS_LIB}

${O}/libuapi.a: libuapi_depends ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libuapi.mri,${SUBDIR_USER_OBJS_LIB},	\
	${BASEDIR}/architectures/${ARCH}/userland/uapi/													\
	.

${O_BASE}/architectures/${ARCH}/userland/uapi/${SUBDIR_USER_OBJS_LIB}:
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR}/architectures/${ARCH}/userland/uapi/
