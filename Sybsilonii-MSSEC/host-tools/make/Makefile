HOST_SRCS = \
	variable.c			\
	buffer.c				\
	conditional.c		\
	compatiblity.c		\
	hash.c				\
	list.c				\
	parse.c				\
	string.c				\
	directory.c			\
	job.c					\
	suffix.c				\
	target.c				\
	for.c					\
	macro.c				\
	archive.c			\
	main.c				\
	make.c				\
	make_malloc.c		\
	metachar.c			\
	trace.c				\
	utilities.c

HOST_BINS = make

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

${O}/make: ${HOST_SRCS:S/.c$/.o/g:S/^/${O}\//g}
.call host-build-application ${.ALLSRC},${.TARGET}
