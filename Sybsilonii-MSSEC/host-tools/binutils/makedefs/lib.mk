.include "${BASEDIR}/makedefs/tools.mk"
HOST_CC_FLAGS := -I. -I../common -I../libelf -I../libelftc -I../libdwarf -I${BASEDIR}/architectures/${ARCH}/include -D${ARCH_BITS} ${HOST_CC_FLAGS}
${HOST_LIBS}: ${HOST_OBJS}
.call host-create-static-library ${.ALLSRC},${.TARGET}
