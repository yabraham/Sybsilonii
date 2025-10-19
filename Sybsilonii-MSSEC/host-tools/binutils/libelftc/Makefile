HOST_SRCS = \
	elftc_bfdtarget.c				\
	elftc_copyfile.c				\
	elftc_demangle.c				\
	elftc_set_timestamps.c		\
	elftc_string_table.c			\
	libelftc_bfdtarget.c			\
	libelftc_dem_arm.c			\
	libelftc_dem_gnu2.c			\
	libelftc_dem_gnu3.c			\
	libelftc_hash.c				\
	libelftc_vstr.c				\
	${O}/elftc_version.c

HOST_LIBS = libelftc.a

BASEDIR = ${.CURDIR}/../../..
.include "${.CURDIR}/../makedefs/lib.mk"

${O}/elftc_version.c:
	${Q}{																																	\
		VCS_CODE_REV=$$(hg identify -nibt)																					;	\
		VCS_CODE_REV=$$(echo "$$VCS_CODE_REV" | sed 's/[[:space:]]/_/g')											;	\
		${.CURDIR}/make-toolchain-version -t ${O} -h Linux -r $$VCS_CODE_REV -o ${.TARGET} > /dev/null	;	\
	}
