U_SRCS = \
	libpe_buffer.c				\
	libpe_coff.c				\
	libpe_dos.c					\
	libpe_init.c				\
	libpe_rich.c				\
	libpe_section.c			\
	libpe_utils.c				\
	pe_buffer.c					\
	pe_cntl.c					\
	pe_coff.c					\
	pe_dos.c						\
	pe_flag.c					\
	pe_init.c					\
	pe_rich.c					\
	pe_section.c				\
	pe_symtab.c					\
	pe_update.c

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/libraries/libpe/. ${SYSROOT_INCDIR} ${verbose-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libpe.a

${O}/libpe.a: ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libpe.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
