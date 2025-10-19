# SPDX-License-Identifier: GPL-2.0-or-later
#
# Device Tree Compiler
#

#
# Version information will be constructed in this order:
# DTC_VERSION release version as MAJOR.MINOR.PATCH
# LOCAL_VERSION is likely from command line.
# CONFIG_LOCALVERSION from some future config system.
#
DTC_VERSION != cat VERSION.txt
LOCAL_VERSION =
CONFIG_LOCALVERSION =

# Control the assumptions made (e.g. risking security issues) in the code.
# See libfdt_internal.h for details
ASSUME_MASK ?= 0

#CPPFLAGS = -I libfdt -I . -DFDT_ASSUME_MASK=$(ASSUME_MASK)
#WARNINGS = -Wall -Wpointer-arith -Wcast-qual -Wnested-externs -Wsign-compare \
#	-Wstrict-prototypes -Wmissing-prototypes -Wredundant-decls -Wshadow \
#	-Wsuggest-attribute=format -Wwrite-strings
#CFLAGS = -g -Os $(SHAREDLIB_CFLAGS) -Werror $(WARNINGS) $(EXTRA_CFLAGS)

BISON = bison
LEX = flex

#
# Rules for versioning
#

HOST_SRCS = \
	dtc-lexer.l				\
	dtc-parser.y

HOST_BINS = dtc
HOST_BINS += fdtdump
HOST_BINS += fdtget
HOST_BINS += fdtput
HOST_BINS += fdtoverlay

BASEDIR = ${.CURDIR}/../..

.include "Makefile.convert-dtsv0"
#.include "Makefile.dtc"
.include "Makefile.utils"

.include "${BASEDIR}/makedefs/tools.mk"

VERSION_FILE = ${O}/version.h

.BEGIN: ${VERSION_FILE}

HOST_CC_FLAGS += -I ${.CURDIR}/libfdt/include -I libfdt/include -I. -I ${O} -DNO_YAML

.for _target in ${HOST_BINS}
${_target}: ${HOST_OBJS} ${O}/libfdt/libfdt.a
.call host-build-application ${.ALLSRC},${.TARGET}
.endfor

#
# Rules for libfdt
#
LIBFDT_dir = ${O}/libfdt
LIBFDT_archive = $(LIBFDT_dir)/libfdt.a
LIBFDT_include = $(addprefix $(LIBFDT_dir)/,$(LIBFDT_INCLUDES))
LIBFDT_version = $(addprefix $(LIBFDT_dir)/,$(LIBFDT_VERSION))

LIBFDT_dep = $(LIBFDT_archive)

$(LIBFDT_archive): $(addprefix $(LIBFDT_dir)/,$(LIBFDT_OBJS))

.PHONY: libfdt
libfdt: $(LIBFDT_archive)
	${.MAKE} -C libfdt

${VERSION_FILE}: Makefile
	${Q}mkdir -p ${VERSION_FILE:H}
	${Q}echo '#define DTC_VERSION "${DTC_VERSION}"' > ${VERSION_FILE}

DTC_OBJS := $(DTC_OBJS:@v@${O}/${v}@)
FDTDUMP_OBJS := $(FDTDUMP_OBJS:@v@${O}/${v}@)
FDTGET_OBJS := $(FDTGET_OBJS:@v@${O}/${v}@)
FDTPUT_OBJS := $(FDTPUT_OBJS:@v@${O}/${v}@)
FDTOVERLAY_OBJS := $(FDTOVERLAY_OBJS:@v@${O}/${v}@)

${O}/dtc: $(DTC_OBJS)
${O}/fdtdump: $(FDTDUMP_OBJS)

convert-dtsv0: $(CONVERT_OBJS)
	@$(VECHO) LD $@
	$(LINK.c) -o $@ $^

${O}/fdtget:	$(FDTGET_OBJS) $(LIBFDT_dep)
${O}/fdtput:	$(FDTPUT_OBJS) $(LIBFDT_dep)
${O}/fdtoverlay: $(FDTOVERLAY_OBJS) $(LIBFDT_dep)

#
# Testsuite rules
#
TESTS_PREFIX=tests/

TESTS_BIN += dtc
TESTS_BIN += convert-dtsv0
TESTS_BIN += fdtput
TESTS_BIN += fdtget
TESTS_BIN += fdtdump
TESTS_BIN += fdtoverlay
