HOST_SRCS = \
	ar.c 			\
	read.c 		\
	util.c 		\
	write.c 		\
	acpyacc.y 	\
	acplex.l

HOST_BINS = ar

acplex.l: ${O}/acpyacc.h
${O}/acpyacc.h: acpyacc.y

BASEDIR = ${.CURDIR}/../../..
.include "${.CURDIR}/../makedefs/prog.mk"
