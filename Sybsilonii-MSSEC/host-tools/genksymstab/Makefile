HOST_SRCS = genksymstab.c
HOST_BINS = genksymstab

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

DATE_TIME_FMT := '+%A %d %B %Y %T'

genksymstab.c: ${O}/version.h

${O}/version.h:
	@build_seq=`cat ${O_BASE}/.build_seqnumber 2>/dev/null` && \
	build_seq=`echo $$build_seq`;		\
	build_seq=$$(($$build_seq + 1));	\
	${O_BASE}/host-tools/scripts/generate-version-string ${TOOLCHAIN} > ${O}/version.h

HOST_CC_FLAGS := -I${O} -I${.CURDIR} -I${.CURDIR}/../binutils/common -I../binutils/libelf -I../binutils/libelftc \
					  -I../binutils/libdwarf -I${BASEDIR}/architectures/${ARCH}/include -D${ARCH_BITS} ${HOST_CC_FLAGS}

srcobjs = ../binutils/libdwarf/libdwarf.a ../binutils/libelftc/libelftc.a  ../binutils/libelf/libelf.a
srcobjs := ${srcobjs:S/^/${O}\//g}

${HOST_BINS}: ${HOST_OBJS} ${srcobjs}
.call host-build-application ${.ALLSRC},${.TARGET}
