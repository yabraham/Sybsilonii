HOST_SRCS = \
	archive.c		\
	ascii.c			\
	binary.c			\
	main.c			\
	sections.c		\
	segments.c		\
	symbols.c

HOST_BINS = elfcopy

HOST_CC_FLAGS := -I. -I../common -I../libelf -I../libelftc -I../libdwarf -I../../libarchive/src

BASEDIR = ${.CURDIR}/../../..
.include "${.CURDIR}/../makedefs/prog.mk"
