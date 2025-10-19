U_SRCS = \
	elf.c									\
	elf_begin.c							\
	elf_cntl.c							\
	elf_end.c 							\
	elf_errmsg.c elf_errno.c		\
	elf_data.c							\
	elf_fill.c							\
	elf_flag.c							\
	elf_getarhdr.c						\
	elf_getarsym.c						\
	elf_getbase.c						\
	elf_getident.c						\
	elf_hash.c							\
	elf_kind.c							\
	elf_memory.c						\
	elf_next.c							\
	elf_open.c							\
	elf_rand.c							\
	elf_rawfile.c						\
	elf_phnum.c							\
	elf_shnum.c							\
	elf_shstrndx.c						\
	elf_scn.c							\
	elf_strptr.c						\
	elf_update.c						\
	elf_version.c						\
	gelf_cap.c							\
	gelf_checksum.c					\
	gelf_dyn.c							\
	gelf_ehdr.c							\
	gelf_getclass.c					\
	gelf_fsize.c						\
	gelf_move.c							\
	gelf_phdr.c							\
	gelf_rel.c							\
	gelf_rela.c							\
	gelf_shdr.c							\
	gelf_sym.c							\
	gelf_syminfo.c						\
	gelf_symshndx.c					\
	gelf_xlate.c						\
	libelf_align.c						\
	libelf_allocate.c					\
	libelf_ar.c							\
	libelf_ar_util.c					\
	libelf_checksum.c					\
	libelf_data.c						\
	libelf_ehdr.c						\
	libelf_extended.c					\
	libelf_memory.c					\
	libelf_open.c						\
	libelf_phdr.c						\
	libelf_shdr.c						\
	libelf_xlate.c						\
		\
	elf_types.m4 						\
	libelf_fsize.m4					\
	libelf_msize.m4					\
	libelf_convert.m4

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/libraries/libelf/. ${SYSROOT_INCDIR} ${verbose-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libelf.a

${O}/libelf.a: ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libelf.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
