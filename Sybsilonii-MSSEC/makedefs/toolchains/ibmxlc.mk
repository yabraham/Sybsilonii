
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
 ##  ▄▄▄▄▄▄▄ ▄▄   ▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄ ▄▄▄     ▄▄▄▄▄▄▄ ▄▄    ▄ ▄▄▄ ▄▄▄     ▄▄▄ ▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄ ▄▄▄▄▄▄▄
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

# ---------------------------------------------------------------------------------------
# ibmxlc.mk - Toolchain and cross-compiler paramters for the IBM(X) XL C/C++ compiler
# ---------------------------------------------------------------------------------------

.if !defined(__${.PARSEFILE:S,^,${O}/,}__)
__${.PARSEFILE:S,^,${O}/,}__ = 1

PRETTY_TOOLCHAIN = IBM(R) XL C/C++
TOOLCHAIN_VERSION = $(shell $(CROSS_COMPILE)$(CC) --version 2>/dev/null| head -1)
TOOLCHAIN_SYSROOT =

export CC		= $(CROSS_COMPILE)xlc
export CXX		= $(CROSS_COMPILE)icpc
export CPP		= $(CROSS_COMPILE)xlc
export AS		= $(CROSS_COMPILE)xlc
export LD		= $(CROSS_COMPILE)ld
export OBJCOPY	= $(CROSS_COMPILE)objcopy
export NM		= $(CROSS_COMPILE)nm
export READELF	= $(CROSS_COMPILE)readelf
export SIZE		= $(CROSS_COMPILE)size
export STRIP	= $(CROSS_COMPILE)strip
export STRINGS	= $(CROSS_COMPILE)strings
export AR		= $(CROSS_COMPILE)ar
export RANLIB	= $(CROSS_COMPILE)ranlib

SUBDIR_CC_MACROS = $(addprefix -D,$(SUBDIR_CC_MACROS))

NM_FLAGS ?= -p

ifneq ($(STANDALONE),y)
NOSTDINC = -nostdinc
NOSTDLIB = -nostartfiles -nostdlib -nodefaultlibs
.endif

CC_STDINC_PATH = $(shell $(CC) -print-file-name=include 2>/dev/null)
LD_STDLIB_PATH = $(shell $(CC) -print-file-name= 2>/dev/null)
CC_INCLUDE_DIR_FLAGS += -I$(CC_STDINC_PATH) -I$(O_BASE)/configurations
LD_LIB_DIR_FLAGS += -L$(BASEDIR)/external/lib

CC_COMPILER_FLAGS=-L$(LD_STDLIB_PATH)
ifneq ($(DISABLE_COMPILER_OPTIMIZATION),y)
CC_COMPILER_FLAGS += -O3
.endif

CC_COMPILER_FLAGS += -D__Sybsilonii__
CC_PREPROCESSOR_FLAGS += -D__Sybsilonii__

ifeq ($(DEBUG),y)
CC_DEBUG_FLAGS += -g
.endif

ifeq ($(DIAGNOSTICS),y)
CPP_DEBUG_FLAGS += -DDIAGNOSTICS=1
CC_DEBUG_FLAGS += -DDIAGNOSTICS=1
.endif

ifeq ($(PROFILING),y)
CC_PROFILING_FLAGS += -pg
.endif

ifeq ($(FUNCTION_TRACE),y)
override TRACE = -DFUNCTION_TRACE
.endif

ifeq ($(STANDALONE),y)
STANDALONE_FLAGS = -DSTANDALONE
else
KERNEL_FLAG = -D__KERNEL__
LD_LIB_DIR_FLAGS += -L$(TOOLCHAIN_SYSROOT)/lib -L$(TOOLCHAIN_SYSROOT)/usr/lib -L$(BASEDIR)/external/lib
.endif

ifneq ($(PLATFORM),)
CC_INCLUDE_DIR_FLAGS += -I$(BASEDIR)/platforms/$(PLATFORM)/include
LD_LIB_DIR_FLAGS += -L$(O_BASE)/platforms/$(PLATFORM)
.endif
CC_INCLUDE_DIR_FLAGS += -I$(BASEDIR)/architectures/$(ARCH)/include -I$(BASEDIR)/include -I$(BASEDIR)/external/include \
								-I$(BASEDIR)/include/compiler/vendors/ibm

ifeq ($(PROFILING),y)
CC_PROFILING_FLAGS += -pg
.endif

ifeq ($(STANDALONE),y)
STANDALONE_FLAGS = -DSTANDALONE
else
KERNEL_FLAG = -D__KERNEL__
LD_LIB_DIR_FLAGS += -L$(TOOLCHAIN_SYSROOT)/lib -L$(TOOLCHAIN_SYSROOT)/usr/lib -L$(BASEDIR)/external/lib
.endif

ifneq ($(PLATFORM),)
CC_INCLUDE_DIR_FLAGS += -I$(BASEDIR)/platforms/$(PLATFORM)/include
LD_LIB_DIR_FLAGS += -L$(O_BASE)/platforms/$(PLATFORM)
.endif
CC_INCLUDE_DIR_FLAGS += -I$(BASEDIR)/architectures/$(ARCH)/include -I$(BASEDIR)/include -I$(BASEDIR)/external/include \
								-I$(BASEDIR)/include/compiler/vendors/ibm
LD_LIB_DIR_FLAGS += -L$(O_BASE)/architectures/$(ARCH)

CC_PREPROCESSOR_FLAGS += $(KERNEL_FLAG) $(TOOLCHAIN_CPP_FLAGS) $(CC_INCLUDE_DIR_FLAGS) $(TRACE)	\
								 $(STANDALONE_FLAGS) $(SUBDIR_CC_MACROS)

CC_FLAGS = -ansi -pedantic -std=c2x -ffreestanding -static -finline-functions -finline
ifneq ($(RELAX),y)
CC_FLAGS += -Wall -Werror
.endif
CC_FLAGS += $(NOSTDINC) $(NOSTDLIB) $(CFLAGS) $(KERNEL_FLAG)
CC_FLAGS +=	$(TOOLCHAIN_CC_FLAGS) $(CC_PREPROCESSOR_FLAGS) $(CC_COMPILER_FLAGS) $(CC_DEBUG_FLAGS) \
				$(CC_PROFILING_FLAGS) $(SUBDIR_CC_MACROS)

ifeq ($(UNIT_TEST),y)
CC_FLAGS += -DUNIT_TEST
.endif

AS_FLAGS = $(TOOLCHAIN_AS_FLAGS) $(CC_PREPROCESSOR_FLAGS)

LD_FLAGS = $(TOOLCHAIN_LD_FLAGS) $(LD_LIB_DIR_FLAGS)

ifeq ($(V),2)
CC_FLAGS += -v
STANDALONE_CC_FLAGS += -v
.endif

UNIT_TEST_CC_FLAGS += $(LD_FLAGS)

CFLAGS	+= $(CC_FLAGS)
CXXFLAGS	+= $(CFLAGS)
ASFLAGS	+= $(AS_FLAGS)
LDFLAGS	+= $(NOSTDLIB) $(TOOLCHAIN_LD_FLAGS) $(LD_LIB_DIR_FLAGS)
CPPFLAGS	+= $(CFLAGS)

# $1: Source C file
# $2: Output file
# $3: Specific source file flags (optional)
define execute-c-compiler
	$(CC) $(CC_FLAGS) $3 -MMD -MF $(D)/$1.$(DEPENDS_SUFFIX) -c -o $2 $1
endef

# $1: Source C++ file
# $2: Output file
# $3: Specific source file flags (optional)
define execute-cxx-compiler
	$(CXX) $(CC_FLAGS) $3 -MMD -MF $(D)/$1.$(DEPENDS_SUFFIX) -c -o $2 $1
endef

# $1: Source assembly file
# $2: Output file
# $3: Specific source file flags (optional)
define execute-assembler
	$(AS) $(AS_FLAGS) $3 -o $(1) $(2)
endef

# $1: Source C/C++ file
# $2: Output file
# $3: Specific source file flags (optional)
define execute-preprocessor
	$(CPP) $(CC_PREPROCESSOR_FLAGS) $3 -E -o $(1) $(2)
endef

# $1: Source object library files
# $2: Output file
# $3: Specific source file flags (optional)
define execute-linker
	$(LD) $(LD_FLAGS) $3 -MMD -MF $(D)/$1.$(DEPENDS_SUFFIX) -E -o $2 $1
endef

# $1: Source object and library files
# $2: Output file
# $3: Specific source file flags (optional)
define execute-static-librarian
	$(AR) qcs $(1) $(AR_FLAGS) $3 $2 $(sort $^) && $(RANLIB) $2
endef

define execute-c-asm-translator
	$(CC) $(CC_FLAGS) $(AS_FLAGS) -S -o $(1) $1
endef

define execute-cxx-asm-translator
	$(CXX) $(CXX_FLAGS) $(AS_FLAGS) -S -o $(1) $1
endef

define execute-symbols-info-util
	$(NM) $(NM_FLAGS) $2
endef

define check-toolchain
	$(if $(shell $(CC) --version 2>/dev/null),, $(error $(MK_ERR) ERROR: Cannot execute the C compiler ‘$(CC)’ (manually set CC) $(MK_RST)))
	$(if $(shell $(CXX) --version 2>/dev/null),, $(error $(MK_ERR) ERROR: Cannot execute the C++ compiler ‘$(CXX)’ (manually set CXX) $(MK_RST)))
	$(if $(shell $(CPP) --version 2>/dev/null),, $(error $(MK_ERR) ERROR: Cannot execute the C preprocessor ‘$(CPP)’ (manually set CPP) $(MK_RST)))
	$(if $(shell $(LD) --version 2>/dev/null),, $(error $(MK_ERR) ERROR: Cannot execute the C/C++ linkder ‘$(LD)’ (manually set LD) $(MK_RST)))
endef

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
