
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Host Tools Makefile                                                                          ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

.NOTPARALLEL:

SUBDIRS = \
	make												\
	makedepend										\
	libarchive										\
	binutils											\
	checksum											\
	patchbin											\
	genksymstab:KERNEL_SYMBOLS					\
	genkmodsdir										\
	genuprogsdir									\
	patch_ksymstab:KERNEL_SYMBOLS				\
	lz4												\
	bzip2

BASEDIR = ${.CURDIR}/..
.include "${BASEDIR}/makedefs/tools.mk"

.PHONY: prepare-environment
prepare-environment:
	@mkdir -p ${O_BASE}/host-tools
	@cp -R ${BASEDIR}/host-tools/scripts ${O_BASE}/host-tools/
	@chmod +x ${O_BASE}/host-tools/scripts/generate-version-string > /dev/null 2>&1
	@chmod +x ${O_BASE}/host-tools/scripts/* > /dev/null 2>&1
	@chmod -x ${O_BASE}/host-tools/scripts/functions > /dev/null 2>&1
