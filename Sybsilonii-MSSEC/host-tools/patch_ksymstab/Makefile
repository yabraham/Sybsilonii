HOST_SRCS = patch_ksymstab.c
HOST_BINS = patch_ksymstab

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

DATE_TIME_FMT := '+%A %d %B %Y %T'

patch_ksymstab.c: ${O}/version.h

${O}/version.h:
	@build_seq=`cat ${O_BASE}/.build_seqnumber 2>/dev/null` && \
	build_seq=`echo $$build_seq`;		\
	build_seq=$$(($$build_seq + 1));	\
	${O_BASE}/host-tools/scripts/generate-version-string ${TOOLCHAIN} > ${O}/version.h

HOST_CC_FLAGS := -I${O} -I. -I../binutils/common -I../binutils/libelf -I../binutils/libelftc \
					  -I../binutils/libdwarf -I${BASEDIR}/architectures/${ARCH}/include -D${ARCH_BITS} ${HOST_CC_FLAGS}

KDBG_OBJS = libdwarf/libdwarf.a libelftc/libelftc.a  libelf/libelf.a
KDBG_OBJS := ${KDBG_OBJS:S/^/${O}\/..\/binutils\//g}

${HOST_BINS}: ${HOST_OBJS} ${KDBG_OBJS}
.call host-build-application ${.ALLSRC},${.TARGET}
