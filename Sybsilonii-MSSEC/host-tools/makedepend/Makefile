HOST_SRCS = \
	main.c			\
	parse.c			\
	include.c		\
	pr.c				\
	cppsetup.c		\
	ifparser.c

HOST_BINS = makedepend

BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/tools.mk"

.if !defined(HOST_CC) || "${HOST_CC}" == ""
.error $(MK_ERR) ERROR: The host compiler variable $$HOST_CC is not defined $(MK_RST)
.endif

HOST_CC_FLAGS += -DHAVE_CONFIG_H -I.  -DOBJSUFFIX=\".o\" -DINCLUDEDIR=\"/usr/include\" 										\
	-Wall -Wpointer-arith -Wmissing-declarations -Wformat=2 -Wstrict-prototypes -Wmissing-prototypes						\
	-Wold-style-definition -Wdeclaration-after-statement -Wunused -Wuninitialized -Wshadow -Wcast-qual						\
	-Werror=implicit -Werror=nonnull -Werror=init-self	-Werror=main -Werror=missing-braces -Werror=sequence-point		\
	-Werror=return-type -Werror=trigraphs -Werror=array-bounds -Werror=write-strings -Werror=address 						\
	-Werror=int-to-pointer-cast -Werror=pointer-to-int-cast -fno-strict-aliasing -O2

.if "${TOOLCHAIN}" != "icc"
HOST_CC_FLAGS += -Wnested-externs -Wbad-function-cast -Wredundant-decls
.endif

${O}/makedepend: ${HOST_SRCS:S/.c$/.o/g:S/.cxx$/.o/g:S/^/${O}\//g}
.call host-build-application ${.ALLSRC},${.TARGET}
