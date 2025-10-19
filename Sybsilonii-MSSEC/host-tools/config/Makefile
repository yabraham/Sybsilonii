HOST_SRCS = \
	gram.y				\
	scan.l				\
	files.c				\
	hash.c				\
	lint.c				\
	main.c				\
	mkdevsw.c 			\
	mkheaders.c			\
	mkioconf.c			\
	mkmakefile.c		\
	mkswap.c				\
	pack.c				\
	sem.c					\
	crc.c					\
	util.c

HOST_BINS = config

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

CPPFLAGS +=-I${.CURDIR} -I.
CPPFLAGS += -I${NETBSDSRCDIR}/usr.bin/cksum

.ifndef HOSTPROG
LDADD += -lutil
DPADD += ${LIBUTIL}
COPTS.mkheaders.c +=	${GCC_NO_FORMAT_TRUNCATION}
COPTS.sem.c +=	${GCC_NO_FORMAT_TRUNCATION}
.endif
