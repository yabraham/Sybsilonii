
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

# ---------------------------------------------------------------------------------------
# gcc.mk - Toolchain and cross-compiler paramters for the GNU Compilers Collection (GCC)
# ---------------------------------------------------------------------------------------

CC ?= gcc

PRETTY_TOOLCHAIN = GNU Compiler Collection (GCC)
TOOLCHAIN_VERSION != ${CROSS_COMPILE}${CC} --version 2>/dev/null| head -1
TOOLCHAIN_SYSROOT != ${CROSS_COMPILE}${CC} -print-sysroot 2>/dev/null

.export CC			= ${CROSS_COMPILE}gcc
.export CXX			= ${CROSS_COMPILE}g++
.export CPP			= ${CROSS_COMPILE}cpp
.export AS			= ${CROSS_COMPILE}as
.export LD			= ${CROSS_COMPILE}ld
.export OBJCOPY	= ${CROSS_COMPILE}objcopy
.export NM			= ${CROSS_COMPILE}nm
.export READELF	= ${CROSS_COMPILE}readelf
.export SIZE		= ${CROSS_COMPILE}size
.export STRIP		= ${CROSS_COMPILE}strip
.export STRINGS	= ${CROSS_COMPILE}strings
.export AR			= ${CROSS_COMPILE}ar
.export RANLIB		= ${CROSS_COMPILE}ranlib

.export HOST_CC		= gcc
.export HOST_CXX		= g++
.export HOST_CPP		= cpp
.export HOST_AS		= as
.export HOST_LD		= ld
.export HOST_OBJCOPY	= objcopy
.export HOST_NM		= nm
.export HOST_READELF	= readelf
.export HOST_SIZE		= size
.export HOST_STRIP	= strip
.export HOST_STRINGS	= strings
.export HOST_AR		= ar
.export HOST_RANLIB	= ranlib

SUBDIR_CC_MACROS := ${SUBDIR_CC_MACROS:@v@-D${v}@}

NM_FLAGS ?= -p

.if !defined(STANDALONE) || ("${STANDALONE}" != "y" && "${STANDALONE}" != "Y")
NOSTDINC = -nostdinc -nostartfiles -nodefaultlibs
NOSTDLIB = -nostdlib
.endif

CC_STDINC_PATH != ${CC} -print-file-name=include 2>/dev/null
LD_STDLIB_PATH != ${CC} -print-file-name= 2>/dev/null

.if !defined(DISABLE_COMPILER_OPTIMIZATION) || "${DISABLE_COMPILER_OPTIMIZATION}" != "y" && "${DISABLE_COMPILER_OPTIMIZATION}" != "Y"
.if !defined(Z) || "${Z}" == ""
COMPILER_OPTIMIZATION_LEVEL=3
.elif "${Z}" == "MAX"
COMPILER_OPTIMIZATION_LEVEL=3
.else
COMPILER_OPTIMIZATION_LEVEL=${Z}
.endif
CC_COMPILER_FLAGS += -O${COMPILER_OPTIMIZATION_LEVEL} -foptimize-sibling-calls -freorder-blocks -freorder-functions
.else
CC_COMPILER_FLAGS += -O0
.endif # !(${DISABLE_COMPILER_OPTIMIZATION},y)

BASIC_CC_FLAGS = -ansi -pedantic -std=c2x -ffreestanding -static \
					-finline-functions -finline -mabi=sysv -masm=att -fstrict-aliasing

CC_COMPILER_FLAGS += -D__Sybsilonii__
CC_PREPROCESSOR_FLAGS += -D__Sybsilonii__

CC_COMPILER_FLAGS += -fdebug-prefix-map=..=${.CURDIR}/../
CXX_COMPILER_FLAGS += -fdebug-prefix-map=..=${.CURDIR}/../

.if defined(DEBUG) && ("${DEBUG}" == "y" || "${DEBUG}" == "Y")
CPP_DEBUG_FLAGS += -g -DDEBUG=1
CC_DEBUG_FLAGS += -g -DDEBUG=1
CXX_DEBUG_FLAGS = ${CC_DEBUG_FLAGS}
#HOST_CC_DEBUG_FLAGS += -g
AS_DEBUG_FLAGS += -g
.elif "${CONFIG_KERNEL_DEBUGGING}" == "yes"
CPP_DEBUG_FLAGS += -g
CC_DEBUG_FLAGS += -g
CXX_DEBUG_FLAGS = ${CC_DEBUG_FLAGS}
AS_DEBUG_FLAGS += -g
.endif

.if defined(DEBUG_VERBOSE) && ("${DEBUG_VERBOSE}" == "y" || "${DEBUG_VERBOSE}" == "Y")
CPP_DEBUG_FLAGS += -DDEBUG_VERBOSE=y
CC_DEBUG_FLAGS += -DDEBUG_VERBOSE=y
.endif

.if defined(DIAGNOSTICS) && ("${DIAGNOSTICS}" == "y" || "${DIAGNOSTICS}" == "Y")
CPP_DEBUG_FLAGS += -DDIAGNOSTICS=y
CC_DEBUG_FLAGS += -DDIAGNOSTICS=y
.endif

.export DEBUG_SYM_METHOD = embedded

.if defined(PROF) && ("${PROF}" == "y" || "${PROF}" == "Y")
CC_PROFILING_FLAGS += -pg
.endif

.if defined(FUNCTION_TRACE) && ("${FUNCTION_TRACE}" == "y" || "${FUNCTION_TRACE}" == "Y")
TRACE = -DFUNCTION_TRACE
.endif

GCC_FLAG = -D__GCC__
#KERNEL_FLAG := ${KERNEL_FLAG:@v@-D${v}@}
#SYSTEM_FLAG := ${SYSTEM_FLAG:@v@-D${v}@}
#KMOD_FLAG := ${KMOD_FLAG:@v@-D${v}@}
#KDRV_FLAG := ${KDRV_FLAG:@v@-D${v}@}

KERNEL_FLAG := -D__KERNEL__
SYSTEM_FLAG := -D__SYSTEM__
KMOD_FLAG := -D__KMOD__ -D__KERNEL__
KDRV_FLAG := -D__KDRV__ -D__KMOD__ -D__KERNEL__
USER_FLAG := -D__USERLAND__

.if defined(STANDALONE) && ("${STANDALONE}" == "y" || "${STANDALONE}" == "Y")
STANDALONE_FLAGS = -DSTANDALONE
LIBRARY_DIRS = ${TOOLCHAIN_SYSROOT}/lib ${TOOLCHAIN_SYSROOT}/usr/lib ${LIBRARY_DIRS}
.endif

INCLUDE_DIRS := ${BASEDIR}/include/compiler/vendors/gnu ${INCLUDE_DIRS} ${CC_STDINC_PATH}
HOST_INCLUDE_DIRS += ${BASEDIR}/include/compiler/vendors/gnu

CC_INCLUDE_DIR_FLAGS += ${INCLUDE_DIRS:@v@-I${v}@}
LD_LIB_DIR_FLAGS += ${LIBRARY_DIRS:@v@-L${v}@}

.if defined(PLATFORM) && "${PLATFORM}" != ""
PLATFORM_FLAGS = -DPLATFORM=${PLATFORM}
.endif

CC_PREPROCESSOR_FLAGS += -std=c2x -C ${GCC_FLAG} ${KERNEL_FLAG} ${PLATFORM_FLAGS} ${TOOLCHAIN_CPP_FLAGS} 					\
								 ${CPP_DEBUG_FLAGS} ${CC_INCLUDE_DIR_FLAGS} ${TRACE} ${STANDALONE_FLAGS} ${SUBDIR_CC_MACROS}
AS_PREPROCESSOR_FLAGS = ${CC_PREPROCESSOR_FLAGS} -masm=att -mabi=sysv -D__ASSEMBLY__ ${SUBDIR_CC_MACROS}

KMOD_CC_PREPROCESSOR_FLAGS += -std=c2x -C ${GCC_FLAG} ${KMOD_FLAG} ${PLATFORM_FLAGS} ${TOOLCHAIN_CPP_FLAGS} 							\
								 ${CPP_DEBUG_FLAGS} ${CC_INCLUDE_DIR_FLAGS} ${TRACE} ${STANDALONE_FLAGS} ${SUBDIR_CC_MACROS}
KMOD_CC_PREPROCESSOR_FLAGS += ${KMOD_FLAG} -DKMOD="${KMOD}" -DKMOD_DESCRIPTION="${KMOD_DESCRIPTION}"
KMOD_CC_PREPROCESSOR_FLAGS += -DKMOD_INIT=${O}/$(KMOD_INIT:%.c=%.kmod.o)

KMOD_AS_PREPROCESSOR_FLAGS = -masm=att -mabi=sysv -D__ASSEMBLY__
KMOD_AS_PREPROCESSOR_FLAGS += -DKMOD_HDR=${O}/intermediate/${KMOD}.hdr.bin ${KMOD_CC_PREPROCESSOR_FLAGS}
KMOD_AS_PREPROCESSOR_FLAGS += ${dependencies_file_flag} ${description_file_flag} ${copyright_file_flag} ${license_file_flag}

HOST_CC_FLAGS += ${HOST_CC_DEBUG_FLAGS} -D__HOST__ -I${BASEDIR}/host-tools/include -I${CC_STDINC_PATH} -I/usr/include ${HOST_INCLUDE_DIRS:@v@-I${v}@}

CC_FLAGS = ${BASIC_CC_FLAGS}

.ifdef UPROG_optional_DESCRIPTION_FILE
USERLAND_AS_PREPROCESSOR_FLAGS += -DUPROG_DESCRIPTION_FILE=${UPROG_optional_DESCRIPTION_FILE}
.endif
.ifdef UPROG_optional_COPYRIGHT_FILE
USERLAND_AS_PREPROCESSOR_FLAGS += -DUPROG_COPYRIGHT_FILE=${UPROG_optional_COPYRIGHT_FILE}
.endif
.ifdef UPROG_optional_LICENSE_FILE
USERLAND_AS_PREPROCESSOR_FLAGS += -DUPROG_LICENSE_FILE=${UPROG_optional_LICENSE_FILE}
.endif

.if "${CONFIG_KERNEL_DEBUGGING_EH_FRAME}" == "yes"
CC_FLAGS += -funwind-tables -fasynchronous-unwind-tables -Wno-array-bounds
.endif

.if "${CONFIG_COMPILER_OMIT_STACK_FRAME_POINTER}" == "yes"
CC_FLAGS += -fomit-frame-pointer
.elif "${CONFIG_COMPILER_OMIT_STACK_FRAME_POINTER}" == "no"
CC_FLAGS += -fno-omit-frame-pointer
.else
CC_FLAGS += -fomit-frame-pointer
.endif

# TODO: Check why GCC's ProPolice stack protector causes the kernel boot to crash
#.if "${CONFIG_COMPILER_STACK_PROTECTION}" == "yes"
#CC_FLAGS +=  -fstack-protector -fstack-protector-all
#.else
#CC_FLAGS += -fno-stack-protector
#.endif
CC_FLAGS += -fno-stack-protector

.if !defined(RELAX) || ("${RELAX}" != "y" && "${RELAX}" != "Y")
CC_FLAGS += -Wall -Wextra -Werror -Wstrict-aliasing -Wno-unused-parameter -Wcast-align -Wtrampolines -Woverflow
.endif

CC_FLAGS += -z noexecstack

CC_FLAGS += ${NOSTDINC} ${NOSTDLIB} ${CFLAGS}
CC_FLAGS += ${GCC_FLAG} ${TOOLCHAIN_CC_FLAGS} ${LD_LIB_DIR_FLAGS} 				\
				${CC_COMPILER_FLAGS} ${CC_DEBUG_FLAGS} ${CC_PROFILING_FLAGS}		\
				${KERNEL_FLAG} ${PLATFORM_FLAGS} ${TRACE} ${STANDALONE_FLAGS}		\
				${SUBDIR_CC_FLAGS} ${SUBDIR_CC_MACROS}

HOST_CC_FLAGS += ${HOST_CFLAGS}
HOST_CXX_FLAGS += ${HOST_CXXFLAGS}
HOST_LD_FLAGS += ${HOST_LDFLAGS}

KMOD_CC_FLAGS = ${BASIC_CC_FLAGS} ${KMOD_FLAG} ${KMOD_CC_PREPROCESSOR_FLAGS}
KMOD_CC_FLAGS += -z noexecstack

CC_FLAGS += ${CC_INCLUDE_DIR_FLAGS}

.if defined(UNIT_TEST) || ("${UNIT_TEST}" != y && "${UNIT_TEST}" == "Y")
CC_FLAGS += -DUNIT_TEST
HOST_LD_FLAGS += -static
.endif

.ifdef TOOLS_DEBUG && "${TOOLS_DEBUG}" == "y"
TOOLS_DEBUG_FLAG = -g
.endif

HOST_CC_FLAGS += ${TOOLS_DEBUG_FLAG}
HOST_CXX_FLAGS += ${TOOLS_DEBUG_FLAG}
HOST_LD_FLAGS += ${TOOLS_DEBUG_FLAG}

AS_FLAGS = -mmnemonic=att -msyntax=att ${TOOLCHAIN_AS_FLAGS} ${AS_DEBUG_FLAGS}
AS_FLAGS += ${SUBDIR_AS_FLAGS}
AS_FLAGS += ${ASFLAGS}
AS_FLAGS += --debug-prefix-map ..=${.CURDIR:tA}/..

KMOD_AS_FLAGS = ${AS_FLAGS}

LD_FLAGS = ${NOSTDLIB} ${TOOLCHAIN_LD_FLAGS} ${LD_LIB_DIR_FLAGS} -static
LD_FLAGS += ${SUBDIR_LD_FLAGS}
LD_FLAGS += ${LDFLAGS}
LD_FLAGS += --fatal-warnings --no-dynamic-linker
LD_FLAGS += --eh-frame-hdr
LD_FLAGS += -z relro -z now

KMOD_LD_FLAGS = ${LD_FLAGS}

.if defined(V) && "${V}" == "2"
CC_FLAGS += -v
STANDALONE_CC_FLAGS += -v
.endif

#CC_FLAGS += -DOUTPUT_DIRECTORY_SYSTEM_CONFIG_FILE=\"${O_BASE}/configurations/system_configuration.h\"

UNIT_TEST_CC_FLAGS += ${LD_FLAGS}

# ---------------------------------------------------------------------------------------
# Command line parameters for device drivers and frameworks
# ---------------------------------------------------------------------------------------

KDRV_CC_PREPROCESSOR_DEFINES =
KDRV_CC_PREPROCESSOR_DEFINES := ${KDRV_CC_PREPROCESSOR_DEFINES:@v@-D${v}@}

KDRV_LIBRARY_DIRS = ${DRIVER_SYSROOT}/lib
KDRV_LIBRARY_DIRS := ${KDRV_LIBRARY_DIRS:@v@-L${v}@}

KDRV_INCLUDE_DIRS = -I ${DRIVER_SYSROOT}/include -I $(BASEDIR)/include -I ${BASEDIR}/architectures/${ARCH}/include

KDRV_CC_PREPROCESSOR_FLAGS = --sysroot=${DRIVER_SYSROOT} ${GCC_FLAG} ${KDRV_FLAG} ${KDRV_CC_PREPROCESSOR_DEFINES} -DKDRV="${KDRV}" -DKDRV_DESCRIPTION="${KDRV_DESCRIPTION}"
KDRV_CC_PREPROCESSOR_FLAGS += -DKDRV_INIT=${O}/$(KDRV_INIT:%.c=%.kdrv.o)

KDRV_AS_PREPROCESSOR_FLAGS = -masm=att -mabi=sysv -D__ASSEMBLY__
KDRV_AS_PREPROCESSOR_FLAGS += -DKDRV_HDR=${O}/intermediate/${KDRV}.hdr.bin ${KDRV_CC_PREPROCESSOR_FLAGS} ${KDRV_CC_FLAGS}
KDRV_AS_PREPROCESSOR_FLAGS += ${dependencies_file_flag} ${description_file_flag} ${copyright_file_flag} ${license_file_flag}

KDRV_CC_FLAGS = ${BASIC_CC_FLAGS} ${CC_DEBUG_FLAGS} ${KDRV_CC_PREPROCESSOR_FLAGS}
KDRV_CC_FLAGS += ${KDRV_CC_PREPROCESSOR_DEFINES}
KDRV_CC_FLAGS += -D${ARCH_BITS} ${KDRV_INCLUDE_DIRS}
KDRV_CC_FLAGS += ${CC_INCLUDE_DIR_FLAGS}

KDRV_CXX_FLAGS += ${NOSTDINC} ${NOSTDLIB} --sysroot=${DRIVER_SYSROOT} ${CXX_DEBUG_FLAGS}
KDRV_CXX_FLAGS = ${GCC_FLAG} ${KDRV_FLAG} ${KDRV_CC_PREPROCESSOR_DEFINES}

KDRV_LD_FLAGS = ${NOSTDLIB} ${TOOLCHAIN_LD_FLAGS} --sysroot=${DRIVER_SYSROOT} -static
KDRV_LD_FLAGS += ${KDRV_LIBRARY_DIRS}
KDRV_LD_FLAGS += --fatal-warnings --no-dynamic-linker
KDRV_LD_FLAGS += --eh-frame-hdr
KDRV_LD_FLAGS += -z relro -z now

# ---------------------------------------------------------------------------------------
# Command line parameters for userland utilities, libraries and applications
# ---------------------------------------------------------------------------------------

USERLAND_CC_PREPROCESSOR_DEFINES = __LIBPTHREAD_SOURCE__
USERLAND_CC_PREPROCESSOR_DEFINES := ${USERLAND_CC_PREPROCESSOR_DEFINES:@v@-D${v}@}

USERLAND_LIBRARY_DIRS = ${USERLAND_SYSROOT}/lib
USERLAND_LIBRARY_DIRS := ${USERLAND_LIBRARY_DIRS:@v@-L${v}@}

USERLAND_INCLUDE_DIRS = -I ${BASEDIR}/userland/program/ -I ${USERLAND_SYSROOT}/include/

USERLAND_CC_FLAGS = ${NOSTDINC} ${NOSTDLIB} --sysroot=${USERLAND_SYSROOT}
USERLAND_CC_FLAGS += ${GCC_FLAG} ${USER_FLAG} ${CC_DEBUG_FLAGS} ${USERLAND_CC_PREPROCESSOR_DEFINES}
USERLAND_CC_FLAGS += -D${ARCH_BITS} ${USERLAND_INCLUDE_DIRS}
USERLAND_CC_FLAGS += -DUPROGRAM="${UPROGRAM}" -DUPROG_DESCRIPTION="${UPROG_DESCRIPTION}" -DUPROG_VERSION="${UPROG_VERSION}"

USERLAND_CXX_FLAGS += ${NOSTDINC} ${NOSTDLIB} --sysroot=${USERLAND_SYSROOT} ${CXX_DEBUG_FLAGS}
USERLAND_CXX_FLAGS = ${GCC_FLAG} ${USERLAND_CC_PREPROCESSOR_DEFINES}
USERLAND_CXX_FLAGS += -DUPROGRAM="${UPROGRAM}" -DUPROG_DESCRIPTION="${UPROG_DESCRIPTION}" -DUPROG_VERSION="${UPROG_VERSION}"

USERLAND_CC_PREPROCESSOR_FLAGS = --sysroot=${USERLAND_SYSROOT} ${GCC_FLAG} ${USER_FLAG} ${USERLAND_CC_PREPROCESSOR_DEFINES}
USERLAND_CC_PREPROCESSOR_FLAGS += -DUPROGRAM="${UPROGRAM}" -DUPROG_DESCRIPTION="${UPROG_DESCRIPTION}" -DUPROG_VERSION="${UPROG_VERSION}"

USERLAND_AS_PREPROCESSOR_FLAGS = --sysroot=${USERLAND_SYSROOT} ${USERLAND_CC_PREPROCESSOR_FLAGS} -masm=att -mabi=sysv -D__ASSEMBLY__ ${USERLAND_CC_FLAGS}

USERLAND_LD_FLAGS = ${NOSTDLIB} ${TOOLCHAIN_LD_FLAGS} --sysroot=${USERLAND_SYSROOT} -static
USERLAND_LD_FLAGS += ${USERLAND_LIBRARY_DIRS}
USERLAND_LD_FLAGS += --fatal-warnings --no-dynamic-linker
USERLAND_LD_FLAGS += --eh-frame-hdr
USERLAND_LD_FLAGS += -z relro -z now
USERLAND_LD_LIBS += -lc -luapi

# ---------------------------------------------------------------------------------------
# Macros for target and kernel builtin objects generation
# ---------------------------------------------------------------------------------------

# $1: Source C file
# $2: Output file
# $3: Specific source file flags (optional)
.macro TOOLCHAIN_execute-c-compiler
	${Q}${CC} ${CC_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C++ file
# $2: Output file
# $3: Specific source file flags (optional)
.macro TOOLCHAIN_execute-cxx-compiler
	${Q}${CXX} ${CXX_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source assembly file
# $2: Output file
# $3: Specific source file flags (optional)
.macro TOOLCHAIN_execute-assembler
	${Q}${AS} ${AS_FLAGS} $3 -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C/C++ file
# $2: Output file
# $3: Specific source file flags (optional)
.macro TOOLCHAIN_execute-preprocessor
	${Q}${CPP} ${CC_PREPROCESSOR_FLAGS} $3 -E -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source assembly file
# $2: Output file
# $3: Specific source file flags (optional)
.macro TOOLCHAIN_execute-preprocessor-asm
	${Q}${CPP} ${AS_PREPROCESSOR_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -E -o $2 $1 ${verbose-redirect}
	${Q}sed -i "s/^.*:/${O:S/\//\\\//g}\/${2:T:R:S/./\\\\./g}\.o\:/" ${D}/${1:T}.${DEPENDS_SUFFIX} ${verbose-redirect}
.endmacro

# $1: Source linker script file
# $2: Output linker script file
# $3: Specific preprocessor (CPP) option flags (optional)
# $4: Specific preprocessor (CPP) search paths (optional)
.macro TOOLCHAIN_execute-preprocessor-linker-script
.call prepare-linker-script $1
	${Q}${CPP} -D__LINKER_SCRIPT__ -DARCH=${ARCH_ISA} ${CC_PREPROCESSOR_FLAGS} -I${O_BASE}/kernel/linker/ -E ${2:H}/${1:T}.i $3 ${4:?!="";${4:@v@-I${v}@}:} | sed '/^[[:space:]]*$$/d' | sed 's/^[[:space:]]*#\(.*\)/\/\* \1 \*\//' > $2 ${verbose-stderr-redirect}
	-${Q}mkdir -p ${2:H}/analysis > /dev/null 2>&1 || echo > /dev/null 2>&1
	-${Q}mv ${2:H}/${1:T}.i ${2:H}/analysis > /dev/null 2>&1 || echo > /dev/null 2>&1
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Generate map output file? (optional)
# $6: Keep relocatable? (optional, default no)
# $7: Specific source file flags (optional)
# $8: Link all objects in all archives? (optional, default no)
.macro TOOLCHAIN_execute-linker
.if "$2" != "/dev/null"
	${Q}${LD} ${LD_FLAGS} ${6:?=relocatable;-r:} ${3:?!="";-T ${3}:} ${4:?!="";-e ${4}:} ${5:?!="";-Map ${2}.map --cref:} $7 ${GCC_BUILTINS_LIBS} -o $2 ${8:?!="";--whole-archive:} $1 ${verbose-redirect}
	-${Q}mv ${2}.map ${2:H}/analysis/ > /dev/null 2>&1 || echo > /dev/null 2>&1
.endif
.endmacro

.macro TOOLCHAIN_generate-binary
	${Q}${OBJCOPY} -O binary -S $2 $1 ${verbose-redirect}
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Specific source file flags (optional)
.macro TOOLCHAIN_execute-static-librarian
	${Q}${AR} qcs $2 ${AR_FLAGS} $3 $1 && ${RANLIB} $2 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-c-asm-translator
	${Q}${CC} ${CC_FLAGS} $3 -S -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-cxx-asm-translator
	${Q}${CXX} ${CXX_FLAGS} $3 ${AS_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-symbols-info-util
	${Q}${NM} ${NM_FLAGS} $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_generate-boot-file
	${Q}${OBJCOPY} -O binary -S -R .comment -R .note -R .header $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_generate-flash-files_IHEX
	${Q}${OBJCOPY} -O ihex --gap-fill 0xFF -S -R .comment -R .note -R .header $2 ${1:H}/flash/${1:T}.ihex ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_generate-flash-files_SREC
	${Q}${OBJCOPY} -O srec --gap-fill 0xFF -S -R .comment -R .note -R .header $2 ${1:H}/flash/${1:T}.srec ${verbose-redirect}
.endmacro

# ---------------------------------------------------------------------------------------
# Macros for host code generation
# ---------------------------------------------------------------------------------------

.macro TOOLCHAIN_execute-host-c-compiler
	${Q}${HOST_CC} ${HOST_CC_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-host-cxx-compiler
	${Q}${HOST_CXX} ${HOST_CXX_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-host-preprocessor
	${Q}${HOST_CPP} ${HOST_CC_FLAGS} $3 -E -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-host-c-asm-translator
	${Q}${HOST_CC} ${HOST_CC_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-host-cxx-asm-translator
	${Q}${HOST_CXX} ${HOST_CXX_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-host-linker
	${Q}${HOST_CC} ${HOST_LD_FLAGS} $3 -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-host-lib-linker
	${Q}${HOST_CC} ${HOST_LD_FLAGS} $3 -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-host-static-librarian
	${Q}${HOST_AR} qcs $2 ${HOST_AR_FLAGS} $3 $1 && ${HOST_RANLIB} $2 ${verbose-redirect}
.endmacro

# ---------------------------------------------------------------------------------------
# Macros for kernel module generation
# ---------------------------------------------------------------------------------------

.macro TOOLCHAIN_KMOD_execute-c-compiler
	${Q}${CC} ${KMOD_CC_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KMOD_execute-cxx-compiler
	${Q}${CXX} ${KMOD_CXX_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KMOD_execute-assembler
	${Q}${AS} ${KMOD_AS_FLAGS} -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KMOD_execute-preprocessor
	${Q}${CPP} ${KMOD_CC_PREPROCESSOR_FLAGS} -E -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KMOD_execute-preprocessor-asm
	${Q}${CPP} ${KMOD_AS_PREPROCESSOR_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -E -o $2 $1 ${verbose-redirect}
	${Q}sed -i "s/^.*:/${O:S/\//\\\//g}\/${2:T:R:S/./\\\\./g}\.o\:/" ${D}/${1:T}.${DEPENDS_SUFFIX} ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_module_execute-preprocessor-linker-script
	${Q}echo >> $3.i
	${Q}echo '#define OUTPUT_DIR ${O}' >> $3.i
	${Q}echo '#define OUTPUT_BASEDIR ${O_BASE}' >> $3.i
	${Q}echo '#define ${1}_HDR_OBJ ${${1}_HDR_obj}' >> $3.i
	${Q}cat $2 >> $3.i
	${Q}${CPP} ${KMOD_CC_PREPROCESSOR_FLAGS} -I${BASEDIR}/kernel/linker/ -D__LINKER_SCRIPT__ -DARCH=${ARCH_ISA} -E $3.i >> $4
	${Q}sed -Ei '/^[[:space:]]*$$/d' $4
	${Q}sed -Ei 's/^[[:space:]]*#(.*)/\/\* \1 \*\//' $4 ${verbose-stderr-redirect}
	-${Q}mkdir -p ${3:H}/../analysis > /dev/null 2>&1 || echo > /dev/null 2>&1
	-${Q}mv $3.i ${3:H}/../analysis > /dev/null 2>&1 || echo > /dev/null 2>&1
.endmacro

.macro TOOLCHAIN_KMOD_execute-preprocessor-linker-script
	${Q}echo '/* Autogenerated kernel loadable module linker script (DO NOT MODIFY) */' > $2.i
.call TOOLCHAIN_module_execute-preprocessor-linker-script KMOD,$1, $2, ${O}/${2:T}
.endmacro

.macro TOOLCHAIN_KMOD_execute-c-asm-translator
	${Q}${CC} ${KMOD_CC_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Generate map output? (optional)
# $6: Generate build-id? (optional)
.macro TOOLCHAIN_KMOD_execute-linker
.if "$2" != "/dev/null"
	${Q}${LD} ${LD_FLAGS} -r ${3:?!="";-T ${3}:} ${4:?!="";-e ${4}:} ${5:?!="";-Map ${2}.map --cref:} ${6:?!="";--build-id=sha1:--build-id=none} -o $2 $1 ${verbose-redirect}
	-${Q}mv ${2}.map ${2:H}/analysis/ > /dev/null 2>&1 || echo > /dev/null 2>&1
.endif
.endmacro

# ---------------------------------------------------------------------------------------
# Macros for device drivers and frameworks
# ---------------------------------------------------------------------------------------

.macro TOOLCHAIN_KDRV_execute-c-compiler
	${Q}${CC} ${KDRV_CC_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KDRV_execute-cxx-compiler
	${Q}${CXX} ${KDRV_CXX_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KDRV_execute-assembler
	${Q}${AS} ${KDRV_AS_FLAGS} -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KDRV_execute-preprocessor
	${Q}${CPP} ${KDRV_CC_PREPROCESSOR_FLAGS} -E -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KDRV_execute-preprocessor-asm
	${Q}${CPP} ${KDRV_AS_PREPROCESSOR_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -E -o $2 $1 ${verbose-redirect}
	${Q}sed -i "s/^.*:/${O:S/\//\\\//g}\/${2:T:R:S/./\\\\./g}\.o\:/" ${D}/${1:T}.${DEPENDS_SUFFIX} ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_KDRV_execute-preprocessor-linker-script
	${Q}echo '/* Autogenerated kernel loadable driver linker script (DO NOT MODIFY) */' > $2.i
.call TOOLCHAIN_module_execute-preprocessor-linker-script KDRV, $1, $2, ${O}/${2:T}
.endmacro

.macro TOOLCHAIN_KDRV_execute-c-asm-translator
	${Q}${CC} ${KDRV_CC_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Generate map output? (optional)
# $6: Generate build-id? (optional)
.macro TOOLCHAIN_KDRV_execute-linker
.if "$2" != "/dev/null"
	${Q}${LD} ${KDRV_LD_FLAGS} -r ${3:?!="";-T ${3}:} ${4:?!="";-e ${4}:} ${5:?!="";-Map ${2}.map --cref:} ${6:?!="";--build-id=sha1:--build-id=none} -o $2 $1 ${KDRV_LD_LIBS:@v@-l${v}@} ${verbose-redirect}
	-${Q}mv ${2}.map ${2:H}/analysis/ > /dev/null 2>&1 || echo > /dev/null 2>&1
.endif
.endmacro

# ---------------------------------------------------------------------------------------
# Macros for userland utilities, libraries and applications
# ---------------------------------------------------------------------------------------

.PHONY: TOOLCHAIN_install-sysroot-headers
TOOLCHAIN_install-sysroot-headers:
	-${Q}cp -P${V:?>=2;v:} ${TOOLCHAIN_SYSROOT}/include/*.h ${USERLAND_SYSROOT}/include/ ${verbose-stderr-redirect} || echo > /dev/null

.PHONY: TOOLCHAIN_install-sysroot-libraries
TOOLCHAIN_install-sysroot-libraries:
	-${Q}cp -P${V:?>=2;v:} ${TOOLCHAIN_SYSROOT}/lib/*.a ${USERLAND_SYSROOT}/lib/ ${verbose-stderr-redirect} || echo > /dev/null

.macro TOOLCHAIN_USERLAND_execute-c-compiler
	${Q}${CC} ${USERLAND_CC_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_USERLAND_execute-cxx-compiler
	${Q}${CXX} ${USERLAND_CXX_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_USERLAND_execute-assembler
	${Q}${AS} ${USERLAND_AS_FLAGS} -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_USERLAND_execute-preprocessor
	${Q}${CPP} ${USERLAND_CC_PREPROCESSOR_FLAGS} -E -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_USERLAND_execute-preprocessor-asm
	${Q}${CPP} ${USERLAND_AS_PREPROCESSOR_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -E -o $2 $1 ${verbose-redirect}
	${Q}sed -i "s/^.*:/${O:S/\//\\\//g}\/${2:T:R:S/./\\\\./g}\.o\:/" ${D}/${1:T}.${DEPENDS_SUFFIX} ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_USERLAND_execute-preprocessor-linker-script
	${Q}echo '/* Autogenerated linker script (DO NOT MODIFY) */' > ${2:H}/${1:T}.i
	${Q}echo >> ${2:H}/${1:T}.i
	${Q}echo '#define OUTPUT_DIR ${O}' >> ${2:H}/${1:T}.i
	${Q}echo '#define OUTPUT_BASEDIR ${O_BASE}' >> ${2:H}/${1:T}.i
	${Q}echo '#define UPROG_HDR_OBJ ${UPROG_HDR_obj}' >> ${2:H}/${1:T}.i
	${Q}cat $1 >> ${2:H}/${1:T}.i
	${Q}${CPP} -D__LINKER_SCRIPT__ -DARCH=${ARCH_ISA} ${CC_PREPROCESSOR_FLAGS} -E ${2:H}/${1:T}.i | sed '/^[[:space:]]*$$/d' | sed 's/^[[:space:]]*#\(.*\)/\/\* \1 \*\//' > $2 ${verbose-stderr-redirect}
	${Q}mv ${2:H}/${1:T}.i ${O}/intermediate/
.endmacro

.macro TOOLCHAIN_USERLAND_execute-c-asm-translator
	${Q}${CC} ${USERLAND_CC_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Generate map output? (optional)
# $6: Generate build-id? (optional)
.macro TOOLCHAIN_USERLAND_execute-linker
.if "$2" != "/dev/null"
	${Q}${LD} ${USERLAND_LD_FLAGS} ${3:?!="";-T ${3}:} ${4:?!="";-e ${4}:} ${5:?!="";-Map ${2}.map --cref:} ${6:?!="";--build-id=sha1:--build-id=none} -o $2 $1 ${USERLAND_LD_LIBS} ${verbose-redirect}
	-${Q}mv ${2}.map ${2:H}/analysis/ > /dev/null 2>&1 || echo > /dev/null 2>&1
.endif
.endmacro

.macro TOOLCHAIN_check-toolchain
.if "${:!${CC} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C cross-compiler ‘${CC}’ (manually set CC). ${MK_RST}
.endif
.if "${:!${CXX} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C++ cross-compiler ‘${CXX}’ (manually set CXX) ${MK_RST}
.endif
.if "${:!${CPP} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C cross preprocessor ‘${CPP}’ (manually set CPP) ${MK_RST}
.endif
.if "${:!${LD} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C/C++ cross linker ‘${LD}’ (manually set LD) ${MK_RST}
.endif
.if "${:!${HOST_CC} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C local compiler ‘${HOST_CC}’ (manually set HOST_CC) ${MK_RST}
.endif
.if "${:!${HOST_CXX} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C++ local compiler ‘${HOST_CXX}’ (manually set HOST_CXX) ${MK_RST}
.endif
.if "${:!${HOST_CPP} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C local preprocessor ‘${HOST_CPP}’ (manually set HOST_CPP) ${MK_RST}
.endif
.if "${:!${HOST_LD} --version > /dev/null 2>&1 || echo "error"; exit 0!}"
.error ${MK_ERR} ERROR: Cannot execute the C/C++ local linker ‘${HOST_LD}’ (manually set HOST_LD) ${MK_RST}
.endif
.endmacro

.endif # __${.PARSEDIR:tA}/${.PARSEFILE}__ = 1
### Sof (EOF) ######################################################################################
