
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################
 ##                                                                                               ##
 ##   ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
 ##  █       █  █ █  █  ▄    █       █   █   █   █       █  █  █ █   █   █   █  █ █  █       █       █       █       █
 ##  █  ▄▄▄▄▄█  █▄█  █ █▄█   █  ▄▄▄▄▄█   █   █   █   ▄   █   █▄█ █   █   █   █   █   █  ▄▄▄▄▄█  ▄▄▄▄▄█    ▄▄▄█       █
 ##  █ █▄▄▄▄▄█       █       █ █▄▄▄▄▄█   █   █   █  █ █  █       █   █   █ - █       █ █▄▄▄▄▄█ █▄▄▄▄▄█   █▄▄▄█     ▄▄█
 ##  █▄▄▄▄▄  █▄     ▄█  ▄   ██▄▄▄▄▄  █   █   █▄▄▄█  █▄█  █  ▄    █   █   █ - █   ▄   █▄▄▄▄▄  █▄▄▄▄▄  █    ▄▄▄█    █
 ##   ▄▄▄▄▄█ █ █   █ █ █▄█   █▄▄▄▄▄█ █   █       █       █ █ █   █   █   █   █  █ █  ▄▄▄▄▄█  █▄▄▄▄▄█ █   █▄▄▄█    █▄▄
 ##  █▄▄▄▄▄▄▄█ █▄▄▄█ █▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄█  █▄▄█▄▄▄█▄▄▄█   █▄▄█ █▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█▄▄▄▄▄▄▄█
 ##                                                                                               ##
 ###################################################################################################

.if !defined(__${.PARSEDIR:tA}/${.PARSEFILE}__)
__${.PARSEDIR:tA}/${.PARSEFILE}__ = 1

.if !defined(BASEDIR) || "${BASEDIR}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.if !defined(O_BASE) || "${O_BASE}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.if !defined(ARCH) || "${ARCH}" == ""
.error ${MK_ERR} ERROR: Please define $$ARCH to refer to the target architecture.${MK_RST}
.endif # !ARCH

.include "${BASEDIR}/makedefs/architectures/aliases.mk"

.if !exists(${BASEDIR}/architectures/${ARCH})
.error ${MK_ERR} ERROR: $$ARCH must refer to an existing architecture subdirectory under architectures/ ${MK_RST}
.endif

.-include "${BASEDIR}/architectures/${ARCH}/makedefs/utilities.mk"

ELFCOPY=${O_BASE}/host-tools/binutils/elfcopy/elfcopy
ELFREAD=${O_BASE}/host-tools/binutils/readelf/readelf
ELFDUMP=${O_BASE}/host-tools/binutils/elfdump/elfdump
sh ?= sh
cat ?= cat
grep ?= grep
sed ?= sed
cp ?= cp
mv ?= mv
rm ?= rm
mkdir ?= mkdir
chmod ?= chmod
cmp ?= cmp
find ?= find
truncate ?= truncate
date ?= date
yacc ?= yacc
lex ?= flex
m4 ?= m4
awk ?= awk
wc ?= wc

.macro check-echo
	@tmpfile=${O_BASE}/.tmpfile;																									\
	echo -n > $${tmpfile} 2>&1;																									\
	if test -s $${tmpfile}; then																									\
		echo "Error: The echo utility on this host does not seem to work correctly (i.e. as expected)";		\
		rm -rf $${tmpfile};																											\
		exit 1;																															\
	fi;																																	\
	rm -rf $${tmpfile}
.endmacro

.macro check-sed
	@STR="A43 b";																														\
	STRM=$$(echo $${STR} | sed -E 's/A([[:digit:]]+)[[:space:]]*b/a\1B/');											\
	if test "$${STRM}" != "a43B"; then																							\
		echo "Error: The sed utility on this host does not seem to work correctly (i.e. as expected)";		\
		echo "       Check that the sed supports the extended RE and it is POSIX compliant.";					\
		exit 1;																															\
	fi
.endmacro

.macro check-utilities
.call check-echo
.call check-sed
.endmacro

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
