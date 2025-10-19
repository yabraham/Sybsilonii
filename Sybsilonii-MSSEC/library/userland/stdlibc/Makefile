SUBDIRS = \
	crt						\
	stdlib					\
	stdio						\
	string					\
	sys						\
	atomic					\
	gen						\
	gmon						\
	hash						\
	dlfcn						\
	cdb						\
	mdsum						\
	md							\
	sort						\
	regex						\
	uuid						\
	ld.aout_so				\
	misc						\
	ssp						\
	posix						\
	acl						\
	shmem						\
	quad						\
	thread-stub				\
	gdtoa						\
	tls						\
	isc						\
	net						\
	inet						\
	resolv					\
	nameserver				\
	termios

#ld.elf_so				\

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/libraries/stdlibc/. ${SYSROOT_INCDIR} ${verbose-stderr-redirect}
	-${Q}cp -RPv ${BASEDIR}/architectures/${ARCH}/include/userland/libraries/stdlibc/. ${SYSROOT_INCDIR}/machine/ ${verbose-stderr-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR} 

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libstdc.a
	${Q}ln -sf libstdc.a ${O}/libc.a

.PHONY: libstdc_depends
libstdc_depends:
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR}/architectures/${ARCH}/userland/libraries/stdlibc

${O}/libstdc.a: libstdc_depends ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libstdc.mri,${SUBDIR_USER_OBJS_LIB},	\
			. 																									\
			${BASEDIR}/architectures/${ARCH}/userland/libraries/stdlibc
