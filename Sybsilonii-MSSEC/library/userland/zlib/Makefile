U_SRCS = \
	adler32.c			\
	compress.c			\
	crc32.c				\
	deflate.c			\
	gzclose.c			\
	gzlib.c				\
	gzread.c				\
	gzwrite.c			\
	infback.c			\
	inffast.c			\
	inflate.c			\
	inftrees.c			\
	trees.c				\
	uncompr.c			\
	zutil.c

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/libraries/zlib/. ${SYSROOT_INCDIR} ${verbose-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/zlib.a

${O}/zlib.a: ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/zlib.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
