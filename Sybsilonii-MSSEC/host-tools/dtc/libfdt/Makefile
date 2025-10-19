BASEDIR = ${.CURDIR}/../../..

HOST_SRCS = \
	${BASEDIR}/library/libfdt/fdt.c						\
	${BASEDIR}/library/libfdt/fdt_addresses.c			\
	${BASEDIR}/library/libfdt/fdt_empty_tree.c		\
	${BASEDIR}/library/libfdt/fdt_ro.c					\
	${BASEDIR}/library/libfdt/fdt_rw.c					\
	${BASEDIR}/library/libfdt/fdt_sw.c					\
	${BASEDIR}/library/libfdt/fdt_wip.c					\
	${BASEDIR}/library/libfdt/fdt_overlay.c			\
	${BASEDIR}/library/libfdt/fdt_strerror.c

HOST_LIBS = libfdt.a

.include "${BASEDIR}/makedefs/tools.mk"

HOST_CC_FLAGS += -I ${.CURDIR}/include
${HOST_LIBS}: ${HOST_OBJS}
.call host-create-static-library ${.ALLSRC},${.TARGET}
