
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Userland Makefile                                                                            ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SRCS = \
	address_space.c		\
	thread.c					\
	init.c					\
	layout.lds

SUBDIRS = \
	program			\
	linker			\
	dynrtld			\
	uapi

.PHONY: prepare-sysroot
prepare-sysroot:
	${Q}mkdir -p ${USERLAND_SYSROOT}/
	${Q}mkdir -p ${USERLAND_SYSROOT}/lib/
	${Q}mkdir -p ${USERLAND_SYSROOT}/include/

BASEDIR = ${.CURDIR}/..
.include "${BASEDIR}/makedefs/subdir.mk"

.PHONY: sysroot
sysroot:
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR} -fmakedefs/Makefile.userland sysroot-headers
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR} -fmakedefs/Makefile.userland sysroot-libraries

install-sysroot-headers:
	-${Q}cp -RPv ${BASEDIR}/include/utilities/stringify.h ${SYSROOT_INCDIR} ${verbose-stderr-redirect}

.PHONY: ustartapp
ustartapp:
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${.TARGET}

SUBDIRS += ustartapp

.PHONY: builtin-userland
builtin-userland: ustartapp ${O}/${SUBDIR_OBJS_RELOCATABLE}
	-${Q}rm -f ${O}/userland.asm > /dev/null
	${Q}cat > ${O}/userland.asm < /dev/null
	${Q}echo '.section .userland.objects, "a", @progbits' >> ${O}/userland.asm
	@echo ${PROMPT_LINE_PREFIX}"${RST} ${GREEN}Collecting all builtin userland programs in the subdirectory ${COMPILE_LEGEND_M}${FNCOLOR}‘${SUBDIR_NAME}’${GREEN}${COMPILE_LEGEND_T}${RST}${PROMPT_LINE_SUFFIX} "
	${Q}for _subdir in ${SUBDIRS}; do																														\
		${.MAKE} ${.CMDLINEFLAGS} -C $${_subdir} MASTER_EMBEDDED_USER_PROGRAMS_FILE=${O}/userland.asm add_subdir_userprogram &	\
	done; wait
.call assemble-source-file-explicit ${O}/userland.asm,${O}/userland.o
	${Q}cat ${O}/userland.asm | grep -E '.incbin' | sed 's/\.incbin[[:space:]]\+//' | xargs ${O_BASE}/host-tools/genuprogsdir/genuprogsdir ${O}/directory.hdr.bin ${verbose-stderr-redirect}
	${Q}echo '.section .userland.directory, "a", @progbits' > ${O}/directory.asm
	${Q}echo '.incbin "${O}/directory.hdr.bin"' >> ${O}/directory.asm
.call assemble-source-file-explicit ${O}/directory.asm,${O}/directory.o
