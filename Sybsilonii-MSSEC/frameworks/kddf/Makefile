SUBDIRS = \
	interface

SRCS = \
	init.c										\
	kddf_functions.c							\
	kddf_mappings_table.c					\
	layout.lds

.PHONY: install-driverspace-headers
install-driverspace-headers:
	${Q}mkdir -p  ${SYSROOT_INCDIR}/kddf/
	${Q}cp -RP ${BASEDIR}/include/frameworks/kddf/*.h ${SYSROOT_INCDIR}/kddf/ ${verbose-stderr-redirect}

.PHONY: install-driverspace-libraries
install-driverspace-libraries:
	${Q}cp -RPv ${O}/${SUBDIR_OBJS_LIB} ${SYSROOT_LIBDIR}/${drvlibnamePREFIX}kddf${drvlibnameSUFFIX}

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

