.include "${BASEDIR}/makedefs/tools.mk"
HOST_CC_FLAGS := -I. -I../common -I../libelf -I../libelftc -I../libdwarf ${HOST_CC_FLAGS} -I${BASEDIR}/architectures/${ARCH}/include -D${ARCH_BITS}
${HOST_BINS}: ${HOST_OBJS} ${O}/../libdwarf/libdwarf.a  ${O}/../libelftc/libelftc.a  ${O}/../libelf/libelf.a ${O}/../../libarchive/libarchive.a
.call host-build-application ${.ALLSRC},${.TARGET}
