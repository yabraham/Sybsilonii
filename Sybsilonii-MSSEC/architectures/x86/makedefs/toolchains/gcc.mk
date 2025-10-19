# ---------------------------------------------------------------------------------------
# gcc.mk - Toolchain and cross-compiler paramters for the GNU Compilers Collection (GCC)
# ---------------------------------------------------------------------------------------

.if !defined(ARCH) || "${ARCH}" == ""
.error ${MK_ERR} ERROR: Please define $$ARCH to refer to the target architecture. ${MK_RST}
.endif # !ARCH

.if !defined(ARCH_ISA) || "${ARCH_ISA}" == ""
.error ${MK_ERR} ERROR: The internal variable $$ARCH_ISA should have been set. ${MK_RST}
.endif # !ARCH_ISA

.if "${ARCH_ISA}" == "x86_64"
TOOLCHAIN_CPP_FLAGS += -D__x86_64__ -I${BASEDIR}/architectures/${ARCH}/configurations ${PROCESSOR_SPECIFIC_TOOLCHAIN_CPP_FLAGS}
TOOLCHAIN_CC_FLAGS += -m64 -D__x86_64__ -mfsgsbase -I${BASEDIR}/architectures/${ARCH}/configurations ${PROCESSOR_SPECIFIC_TOOLCHAIN_CC_FLAGS}
TOOLCHAIN_LD_FLAGS += ${PROCESSOR_SPECIFIC_TOOLCHAIN_LD_FLAGS}
TOOLCHAIN_AS_FLAGS += --64 ${PROCESSOR_SPECIFIC_TOOLCHAIN_AS_FLAGS}
.elif "${ARCH_ISA}" == "x86_32"
TOOLCHAIN_CPP_FLAGS += -D__x86_32__ -D__i386__ -U__x86_64__ \
	-I${BASEDIR}/architectures/${ARCH}/configurations ${PROCESSOR_SPECIFIC_TOOLCHAIN_CPP_FLAGS}
TOOLCHAIN_CC_FLAGS += -m32 -D__x86_32__ -D__i386__ -U__x86_64__ -mfsgsbase \
	-I${BASEDIR}/architectures/${ARCH}/configurations ${PROCESSOR_SPECIFIC_TOOLCHAIN_CC_FLAGS}
TOOLCHAIN_LD_FLAGS += ${PROCESSOR_SPECIFIC_TOOLCHAIN_LD_FLAGS}
TOOLCHAIN_AS_FLAGS += --32 ${PROCESSOR_SPECIFIC_TOOLCHAIN_AS_FLAGS}
.else
.error ${MK_ERR} The value of the architecture variable $$ARCH_ISA is not recognized (${ARCH_ISA}) ${MK_RST}
.endif

.if "${ARCH_ISA}" == "x86_32"
.export GCC_BUILTINS_LIB_NAMES = divdi3.o udivdi3.o moddi3.o umoddi3.o
.export GCC_BUILTINS_LIBS = ${GCC_BUILTINS_LIB_NAMES:@v@${O_BASE}/architectures/${ARCH}/library/compiler/builtins/gcc/i386/${v}@}
.endif

CC_INCLUDE_DIR_FLAGS += -I${BASEDIR}/architectures/${ARCH}/include/architecture/compiler/vendors/gnu

.macro TOOLCHAIN_generate-mpboot-file
.call print-prefix-line-file [MPBOOT],Generating x86 MP bootstrap binary - ${UNDERLINE}${FNCOLOR}${1:T}${GREEN} from${RST},$2
	${Q}${ELFCOPY} -O binary -S -R .comment -R .note $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_generate-mpboot-parameters-bin-file
.call print-prefix-line-file [MPBOOT],Generating x86 MP boot parameters binary - ${UNDERLINE}${FNCOLOR}${1:T}${GREEN} from${RST},$2
	${Q}${ELFCOPY} -O binary -S -R .comment -R .note -R .header $2 $1 ${verbose-redirect}
.endmacro

common-cc-flags = \
	-ansi -pedantic -std=c2x -nostdinc -fno-pic -masm=att -mabi=sysv -ffreestanding 						\
	-MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -Wall -Wextra -Wno-unused-parameter -Werror -fcommon		\
	${KERNEL_FLAG} ${CC_INCLUDE_DIR_FLAGS} ${CC_DEBUG_FLAGS} ${STANDALONE_FLAG}							\
	-mno-mmx -mno-sse -mno-sse2 -mno-sse3 -mno-sse4 -mno-sse2avx -mno-ssse3 -mfsgsbase

common-as-flags = \
	-mmnemonic=att -msyntax=att ${CC_INCLUDE_DIR_FLAGS} ${AS_DEBUG_FLAGS}

.macro TOOLCHAIN_execute-compiler-16bit_realmode
	${Q}${CC} -m16 -march=i386 -mregparm=3 ${common-cc-flags} -D__x86_32__ -D__i386__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-compiler-32bit_protected_mode
	${Q}${CC} -m32 -march=i386 -mregparm=3 ${common-cc-flags} -D__x86_32__ -D__i386__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-compiler-32bit_x86_64_protected_mode
	${Q}${CC} -m32 -march=i386 -mregparm=3 ${common-cc-flags} -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-compiler-64bit_long_mode
	${Q}${CC} -m64 ${common-cc-flags} -D__x86_64__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-assembler-32bit_realmode
	${Q}${AS} --32 -march=i386 ${common-as-flags} -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-assembler-32bit_protected_mode
	${Q}${AS} --32 -march=i386 ${common-as-flags} -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-assembler-64bit_long_mode
	${Q}${AS} --64 -march=generic64 ${common-as-flags} -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-preprocessor-32bit_protected_mode
	${Q}${CPP} ${CC_INCLUDE_DIR_FLAGS} -D__ASSEMBLY__ -D__KERNEL__ -U__x86_64__ -D__x86_32__ -D__i386__ $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -E -o $2 $1 ${verbose-redirect}
	${Q}sed -i "s/^.*:/${O:S/\//\\\//g}\/${2:T:R:S/./\\\\./g}\.o\:/" ${D}/${1:T}.${DEPENDS_SUFFIX}
.endmacro

.macro TOOLCHAIN_execute-compiler-32bit_realmode_for_MP
	${Q}${CC} -m32 -march=i386 -mregparm=3 ${common-cc-flags} -D__x86_32__ -D__i386__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-assembler-32bit_realmode_for_MP
	${Q}${AS} --32 ${common-as-flags} -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-preprocessor-asm-32bit_realmode_for_MP
	${Q}${CPP} ${CC_INCLUDE_DIR_FLAGS} -D__ASSEMBLY__ -D__KERNEL__ -U__x86_64__ -D__x86_32__ -D__i386__ $3 -MMD -MF ${D}/${1:T}.${DEPENDS_SUFFIX} -E -o $2 $1 ${verbose-redirect}
	${Q}sed -i "s/^.*:/${O:S/\//\\\//g}\/${2:T:R:S/./\\\\./g}\.o\:/" ${D}/${1:T}.${DEPENDS_SUFFIX}
.endmacro
