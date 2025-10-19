U_SRCS = \
	blocksort.c					\
	bzlib.c						\
	compress.c					\
	crctable.c					\
	decompress.c				\
	huffman.c					\
	randtable.c					\
	spewG.c						\
	unzcrash.c

#	bzip2.c						\
	bzip2recover.c				\

install-sysroot-headers:
	${Q}cp -RPv ${BASEDIR}/include/userland/libraries/libbz2/. ${SYSROOT_INCDIR} ${verbose-redirect}

install-sysroot-libraries:
	${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libbz2.a

${O}/libbz2.a: ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libbz2.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
