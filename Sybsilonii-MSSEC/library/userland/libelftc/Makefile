U_SRCS = \
	elftc_bfdtarget.c						\
	elftc_copyfile.c						\
	elftc_demangle.c						\
	elftc_reloc_type_str.c				\
	elftc_set_timestamps.c				\
	elftc_string_table.c					\
	elftc_timestamp.c						\
	libelftc_bfdtarget.c					\
	libelftc_dem_arm.c					\
	libelftc_dem_gnu2.c					\
	libelftc_dem_gnu3.c					\
	libelftc_hash.c						\
	libelftc_vstr.c

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/userland/libraries/libelftc/. ${SYSROOT_INCDIR} ${verbose-redirect}

install-sysroot-libraries:
	-${Q}cp -RPv ${O}/*.a ${SYSROOT_LIBDIR}

BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

finish: ${O}/libelftc.a

${O}/libelftc.a: ${O}/${SUBDIR_USER_OBJS_LIB}
.call generate_static_library ${.TARGET},${O}/libelftc.mri,${SUBDIR_USER_OBJS_LIB},	\
			.
