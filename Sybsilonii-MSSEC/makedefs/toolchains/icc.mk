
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
# icc.mk - Toolchain and cross-compiler paramters for the Intel(R) C/C++ Compiler (ICC)
# ---------------------------------------------------------------------------------------

PRETTY_TOOLCHAIN = Intel(R) C/C++ Compiler
TOOLCHAIN_VERSION != ${CROSS_COMPILE}${CC} --version 2>/dev/null| head -1

.if "${ARCH}" != "x86"
.error ${MK_ERR} The ${PRETTY_TOOLCHAIN} can only be used on Intel/AMD x86 and x86-64 architectures. ${MK_RST}
.endif

.export CC			= icc
.export CXX			= icpc
.export CPP			= icc
.export AS			= ${CROSS_COMPILE}as
.export LD			= icc
.export OBJCOPY	= ${CROSS_COMPILE}objcopy
.export NM			= ${CROSS_COMPILE}nm
.export READELF	= ${CROSS_COMPILE}readelf
.export SIZE		= ${CROSS_COMPILE}size
.export STRIP		= ${CROSS_COMPILE}strip
.export STRINGS	= ${CROSS_COMPILE}strings
.export AR			= ${CROSS_COMPILE}ar
.export RANLIB		= ${CROSS_COMPILE}ranlib

.export HOST_CC		= icc
.export HOST_CXX		= icpc
.export HOST_CPP		= icc
.export HOST_AS		= as
.export HOST_LD		= icc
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

.if "${STANDALONE}" != "y"
#NOSTDINC = -nostdinc
NOSTDLIB = -nostartfiles -nostdlib -nodefaultlibs
.endif

CC_STDINC_PATH != ${CC} -print-file-name=include 2>/dev/null
LD_STDLIB_PATH != ${CC} -print-file-name= 2>/dev/null

CC_INCLUDE_DIR_FLAGS += -I${O_BASE}/configurations CC_STDINC_PATH:@v@-I@${v}@}
LD_LIB_DIR_FLAGS += -L${BASEDIR}/external/lib ${LD_STDLIB_PATH:@v@-I@${v}@}

.if "${DISABLE_COMPILER_OPTIMIZATION}" != "y"
CC_COMPILER_FLAGS += -O3
.endif

CC_COMPILER_FLAGS += -D__Sybsilonii__
CC_PREPROCESSOR_FLAGS += -D__Sybsilonii__

.if "${DEBUG} == "y"
CC_DEBUG_FLAGS += -g
.endif

.if "${DIAGNOSTICS}" == "y"
CPP_DEBUG_FLAGS += -DDIAGNOSTICS=1
CC_DEBUG_FLAGS += -DDIAGNOSTICS=1
.endif

.if "${PROFILING}" == "y"
CC_PROFILING_FLAGS += -pg
.endif

.if "${FUNCTION_TRACE}" == "y"
override TRACE = -DFUNCTION_TRACE
.endif

.if "${STANDALONE}" == "y"
STANDALONE_FLAGS = -DSTANDALONE
else
KERNEL_FLAG = -D__KERNEL__
.endif

.if "${PLATFORM}" != ""
PLATFORM_FLAGS = -DPLATFORM=${PLATFORM}
CC_INCLUDE_DIR_FLAGS += -I${BASEDIR}/platforms/${PLATFORM}/include
LD_LIB_DIR_FLAGS += -L${O_BASE}/platforms/${PLATFORM}
.endif
CC_INCLUDE_DIR_FLAGS += -I${BASEDIR}/architectures/${ARCH}/include -I${BASEDIR}/include -I${BASEDIR}/external/include \
								-I${BASEDIR}/include/compiler/vendors/intel
LD_LIB_DIR_FLAGS += -L${O_BASE}/architectures/${ARCH}

CC_PREPROCESSOR_FLAGS += ${KERNEL_FLAG} ${PLATFORM_FLAGS} ${TOOLCHAIN_CPP_FLAGS} ${CC_INCLUDE_DIR_FLAGS} ${TRACE}	\
								 ${STANDALONE_FLAGS} ${SUBDIR_CC_MACROS}
AS_PREPROCESSOR_FLAGS = ${CC_PREPROCESSOR_FLAGS} -masm=att -D__ASSEMBLY__ ${SUBDIR_CC_MACROS}

KMOD_CC_PREPROCESSOR_FLAGS += -C ${GCC_FLAG} ${KMOD_FLAG} ${PLATFORM_FLAGS} ${TOOLCHAIN_CPP_FLAGS}								\
								 ${CPP_DEBUG_FLAGS} ${CC_INCLUDE_DIR_FLAGS} ${TRACE} ${STANDALONE_FLAGS} ${SUBDIR_CC_MACROS}
KMOD_CC_PREPROCESSOR_FLAGS += ${KMOD_FLAG} -DKMOD="${KMOD}"
KMOD_CC_PREPROCESSOR_FLAGS += -DKMOD_INIT=${O}/$(KMOD_INIT:%.c=%.kmod.o)
KMOD_AS_PREPROCESSOR_FLAGS = ${KMOD_CC_PREPROCESSOR_FLAGS} -masm=att -mabi=sysv -D__ASSEMBLY__ ${SUBDIR_CC_MACROS}
KMOD_AS_PREPROCESSOR_FLAGS += -DKMOD_HDR=${O}/intermediate/${KMOD}.hdr.bin
.ifdef KMOD_optional_DEPENDENCIES_FILE
KMOD_AS_PREPROCESSOR_FLAGS += -D KMOD_optional_DEPENDENCIES_FILE=${KMOD_optional_DEPENDENCIES_FILE}
.endif
.ifdef KMOD_optional_DESCRIPTION_FILE
KMOD_AS_PREPROCESSOR_FLAGS += -DKMOD_DESCRIPTION_FILE=${KMOD_optional_DESCRIPTION_FILE}
.endif
.ifdef KMOD_optional_COPYRIGHT_FILE
KMOD_AS_PREPROCESSOR_FLAGS += -DKMOD_COPYRIGHT_FILE=${KMOD_optional_COPYRIGHT_FILE}
.endif
.ifdef KMOD_optional_LICENSE_FILE
KMOD_AS_PREPROCESSOR_FLAGS += -DKMOD_LICENSE_FILE=${KMOD_optional_LICENSE_FILE}
.endif

HOST_CC_FLAGS = -D__HOST__ -I${CC_STDINC_PATH} -I/usr/include -I${BASEDIR}/include/host-tools
CC_FLAGS = -ansi -pedantic -std=c2x -ffreestanding -static 								\
				-finline-functions -finline -mabi=sysv -masm=att -fstrict-aliasing

.if "${CONFIG_COMPILER_OMIT_STACK_FRAME_POINTER}" == "yes"
CC_FLAGS += -fomit-frame-pointer
elif "${CONFIG_COMPILER_OMIT_STACK_FRAME_POINTER}" == "no"
CC_FLAGS += -fno-omit-frame-pointer
else
CC_FLAGS += -fomit-frame-pointer
.endif
#CC_FLAGS += -fno-unwind-tables -fno-asynchronous-unwind-tables

# TODO: Check why GCC's ProPolice stack protector causes the kernel boot to crash
#ifeq (${CONFIG_COMPILER_STACK_PROTECTION},yes)
#CC_FLAGS +=  -fstack-protector -fstack-protector-all
#else
#CC_FLAGS += -fno-stack-protector
#.endif
CC_FLAGS += -fno-stack-protector

CC_FLAGS = -ansi -std=c11 -ffreestanding -static -finline-functions -finline -masm=att
CC_FLAGS += -falign-loops -falign-functions -foptimize-sibling-calls -unroll -unroll-aggressive
CC_FLAGS += -qopt-jump-tables=large -qopt-prefetch -mstringop-strategy=const_size_loop
#CC_FLAGS += -fcf-protection=full
.if "${RELAX}" != "y"
CC_FLAGS += -Wall -Werror
.endif
CC_FLAGS += ${NOSTDINC} ${NOSTDLIB} ${CFLAGS} ${KERNEL_FLAG}
CC_FLAGS += ${TOOLCHAIN_CC_FLAGS} ${LD_LIB_DIR_FLAGS} ${CC_PREPROCESSOR_FLAGS} ${CC_COMPILER_FLAGS} \
				${CC_DEBUG_FLAGS} ${CC_PROFILING_FLAGS} ${SUBDIR_CC_MACROS}

.if "${UNIT_TEST}" == "y"
CC_FLAGS += -DUNIT_TEST
HOST_LD_FLAGS += -static
.endif

AS_FLAGS = -mmnemonic=att -msyntax=att ${TOOLCHAIN_AS_FLAGS} ${AS_DEBUG_FLAGS}
AS_FLAGS += ${SUBDIR_AS_FLAGS}

LD_FLAGS = ${NOSTDLIB} ${TOOLCHAIN_LD_FLAGS} ${LD_LIB_DIR_FLAGS} -static
LD_FLAGS += -static-intel -static-libgcc
LD_FLAGS += ${SUBDIR_LD_FLAGS}

ifeq (${V},2)
CC_FLAGS += -v
STANDALONE_CC_FLAGS += -v
.endif
HOST_CC_FLAGS = -D__HOST__ -I${CC_STDINC_PATH} -I/usr/include -I${BASEDIR}/include/host-tools -xHost

UNIT_TEST_CC_FLAGS += ${LD_FLAGS}

CFLAGS	= ${CC_FLAGS}
CXXFLAGS	= ${CFLAGS}
ASFLAGS	= ${AS_FLAGS}
LDFLAGS	= ${NOSTDLIB} ${TOOLCHAIN_LD_FLAGS} ${LD_LIB_DIR_FLAGS}
CPPFLAGS	= ${CC_PREPROCESSOR_FLAGS}

# ---------------------------------------------------------------------------------------
# Macros for kernel buildin objects generation
# ---------------------------------------------------------------------------------------

# $1: Source C file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-c-compiler
	${Q}${CC} ${CC_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C++ file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-cxx-compiler
	${Q}${CXX} ${CC_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source assembly file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-assembler
	${Q}${AS} ${AS_FLAGS} $3 -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C/C++ file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-preprocessor
	${Q}${CPP} ${CC_PREPROCESSOR_FLAGS} $3 -E -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source assembly file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-preprocessor-asm
	${Q}${CPP} ${AS_PREPROCESSOR_FLAGS} $3 -E -o $2 $1 ${verbose-redirect}
	${Q}${CPP} ${AS_PREPROCESSOR_FLAGS} $3 -M -MF ${D}/${1:T}.${DEPENDS_SUFFIX} $1 ${verbose-redirect}
	-@sed -i 's/${2:T:R}\.o\:/${O:S,/,\/,g)\/${2:T:R}\.o\:/' ${D}/${1:T}.${DEPENDS_SUFFIX} ${verbose-redirect}
.endmacro

.macro execute-preprocessor-linker-script
.call prepare-linker-script $1
	${Q}${CPP} -D__LINKER_SCRIPT__ -DARCH=${ARCH_ISA} ${CC_PREPROCESSOR_FLAGS} -E ${O}/$1.i | sed 's/^[[:space:]]*#\(.*\)/\/\* \1 \*\//' > $2 ${verbose-stderr-redirect}
.if !exists(${O}/analysis/)
	@{																	\
		mkdir -p ${O}/analysis; 								\
		mv ${O}/$1.i ${O}/analysis > /dev/null 2>&1;		\
	}
	-@mv ${O}/$1.i ${O}/analysis > /dev/null 2>&1
.endif
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Generate map output file? (optional)
# $6: Keep relocatable? (optional, default no)
# $7: Specific source file flags (optional)
.macro execute-linker
	${Q}${LD} ${LD_FLAGS} ${6:?=relocatable;-r:} ${3:?!="";-T ${3}:} ${4:?!="";-e ${4}:} ${5:?!="";-Map ${2:H}/analysis/${2:T}.map --cref:} $7 -o $2 ${8:?!="";--whole-archive:} $1 ${verbose-redirect}
.endmacro

.macro generate-binary
	${Q}${OBJCOPY} -O binary -S $2 $1 ${verbose-redirect}
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-static-librarian
	${Q}${AR} qcs $2 ${AR_FLAGS} $3 $1 && ${RANLIB} $2 ${verbose-redirect}
.endmacro

.macro execute-c-asm-translator
	${Q}${CC} ${CC_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

.macro execute-cxx-asm-translator
	${Q}${CXX} ${CXX_FLAGS} ${AS_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

.macro execute-symbols-info-util
	${Q}${NM} ${NM_FLAGS} $1
.endmacro

# $1: Source C source file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-host-c-asm-translator
	${Q}${HOST_CC} ${HOST_CC_FLAGS} $3 -S -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C++ source file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-host-cxx-asm-translator
	${Q}${HOST_CXX} ${HOST_CXX_FLAGS} $3 -S -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source object and library file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-host-linker
	${Q}${HOST_CC} ${HOST_LD_FLAGS} $3 -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C source file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-host-c-compiler
	${Q}${HOST_CC} ${HOST_CC_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C++ source file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-host-cxx-compiler
	${Q}${HOST_CXX} ${HOST_CXX_FLAGS} $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source C/C++ source file
# $2: Output file
# $3: Specific source file flags (optional)
.macro execute-host-preprocessor
	${Q}${HOST_CPP} ${HOST_CC_FLAGS} $3 -E -o $2 $1 ${verbose-redirect}
.endmacro

# ---------------------------------------------------------------------------------------
# Macros for kernel module generation
# ---------------------------------------------------------------------------------------

.macro execute-c-compiler-for-kmod
	${Q}${CC} ${KMOD_CC_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro execute-cxx-compiler-for-kmod
	${Q}${CXX} ${KMOD_CXX_FLAGS} -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro execute-assembler-for-kmod
	${Q}${AS} ${KMOD_AS_FLAGS} -o $2 $1 ${verbose-redirect}
.endmacro

.macro execute-preprocessor-for-kmod
	${Q}${CPP} ${KMOD_CC_PREPROCESSOR_FLAGS} -E -o $2 $1 ${verbose-redirect}
.endmacro

.macro execute-preprocessor-asm-for-kmod
	${Q}${CPP} ${KMOD_AS_PREPROCESSOR_FLAGS} -E -o $2 $1 ${verbose-redirect}
	${Q}${CPP} ${KMOD_AS_PREPROCESSOR_FLAGS} -M -MF ${D}/${1:T}.${DEPENDS_SUFFIX} $1 ${verbose-redirect}
	-@sed -i 's/${2:T:R}\.o\:/${O:S,/,\/,g)\/${2:T:R}\.o\:/' ${D}/${1:T}.${DEPENDS_SUFFIX} ${verbose-redirect}
.endmacro

.macro execute-preprocessor-linker-script-for-kmod
	${Q}echo '/* Autogenerated linker script (DO NOT MODIFY) */' > ${O}/${1:T}.i
	${Q}echo >> ${O}/${1:T}.i
	${Q}echo '#define OUTPUT_DIR ${O}' >> ${O}/${1:T}.i
	${Q}echo '#define OUTPUT_BASEDIR ${O_BASE}' >> ${O}/${1:T}.i
	${Q}cat $1 >> ${O}/${1:T}.i
	${Q}${CPP} -D__LINKER_SCRIPT__ -DARCH=${ARCH_ISA} ${KMOD_CC_PREPROCESSOR_FLAGS} -E ${O}/${1:T}.i | sed 's/^[[:space:]]*#\(.*\)/\/\* \1 \*\//' > $2 ${verbose-stderr-redirect}
.if !exists(${O}/analysis/)
	@{																	\
		mkdir -p ${O}/analysis; 								\
		mv ${O}/$1.i ${O}/analysis > /dev/null 2>&1;		\
	}
.endif
	-@mv ${O}/$1.i ${O}/analysis > /dev/null 2>&1
.endif
.endmacro

.macro execute-c-asm-translator-for-kmod
	${Q}${CC} ${KMOD_CC_FLAGS} -S -o $2 $1 ${verbose-redirect}
.endmacro

# $1: Source object and library files
# $2: Output file
# $3: Linker input script (optional)
# $4: Start address (optional)
# $5: Generate map output? (optional)
# $6: Generate build-id? (optional)
.macro execute-linker-for-kmod
	${Q}${LD} ${LD_FLAGS} ${6:?=relocatable;-r:} ${3:?!="";-T ${3}:} ${4:?!="";-e ${4}:} ${5:?!="";-Map ${2:H}/analysis/${2:T}.map --cref:} $7 -o $2 ${8:?!="";--whole-archive:} $1 ${verbose-redirect}
.endmacro

.macro check-toolchain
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
