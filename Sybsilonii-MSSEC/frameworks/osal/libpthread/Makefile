U_SRCS = \
	call_once.c							\
	cnd.c									\
	mtx.c									\
	pthread_attr.c						\
	pthread_barrier.c					\
	pthread.c							\
	pthread_cancelstub.c				\
	pthread_cond.c						\
	pthread_getcpuclockid.c			\
	pthread_lock.c						\
	pthread_makelwp_netbsd.c		\
	pthread_misc.c						\
	pthread_mutex.c					\
	pthread_once.c						\
	pthread_rwlock.c					\
	pthread_specific.c				\
	pthread_spin.c						\
	pthread_tsd.c						\
	res_state.c							\
	thrd.c								\
	tss.c

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/frameworks/libpthread/. ${SYSROOT_INCDIR} ${verbose-redirect}
	-${Q}cp -RPv ${BASEDIR}/architectures/${ARCH}/include/userland/frameworks/libpthread/. ${SYSROOT_INCDIR}/libpthread ${verbose-stderr-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libpthread.a

${O}/libpthread.a: ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libpthread.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
