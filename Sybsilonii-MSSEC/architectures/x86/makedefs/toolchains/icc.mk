# ---------------------------------------------------------------------------------------
# gcc.mk - Toolchain and cross-compiler paramters for the GNU Compilers Collection (GCC)
# ---------------------------------------------------------------------------------------

.if defined(ARCH_ISA) && "${ARCH_ISA}" == "x86_64"
TOOLCHAIN_CPP_FLAGS += -D__x86_64__ $(PROCESSOR_SPECIFIC_TOOLCHAIN_CPP_FLAGS)
TOOLCHAIN_CC_FLAGS += -m64 -D__x86_64__ $(PROCESSOR_SPECIFIC_TOOLCHAIN_CC_FLAGS)
TOOLCHAIN_LD_FLAGS += $(PROCESSOR_SPECIFIC_TOOLCHAIN_LD_FLAGS)
TOOLCHAIN_AS_FLAGS += --64 $(PROCESSOR_SPECIFIC_TOOLCHAIN_AS_FLAGS)
.else
.if defined(ARCH_ISA) && "${ARCH_ISA}" == "x86_32"
TOOLCHAIN_CPP_FLAGS += -D__x86_32__ -D__i386__ -U__x86_64__ $(PROCESSOR_SPECIFIC_TOOLCHAIN_CPP_FLAGS)
TOOLCHAIN_CC_FLAGS += -m32 -D__x86_32__ -D__i386__ -U__x86_64__ $(PROCESSOR_SPECIFIC_TOOLCHAIN_CC_FLAGS)
TOOLCHAIN_LD_FLAGS += $(PROCESSOR_SPECIFIC_TOOLCHAIN_LD_FLAGS)
TOOLCHAIN_AS_FLAGS += --32 $(PROCESSOR_SPECIFIC_TOOLCHAIN_AS_FLAGS)
.else
.error $(MK_ERR) The architecture variable ${ARCH_ISA} is invalid $(MK_RST)
.endif
.endif

.if defined(ARCH_ISA) && "${ARCH_ISA}" == "x86_32"
export GCC_BUILTINS_LIB_NAMES := divdi3.o udivdi3.o moddi3.o umoddi3.o
export GCC_BUILTINS_LIBS := $(addprefix ${O_BASE}/architectures/${ARCH}/library/compiler/builtins/icc/i386/,$(GCC_BUILTINS_LIB_NAMES))
.endif

.macro TOOLCHAIN_generate-boot-file
.call print-prefix-line-file ${.OODATE},${.TARGET}[IMG],Generating x86 bootstrap binary - $(UNDERLINE)$(FNCOLOR)$(notdir $1)$(GREEN) from${RST},$2
	${Q}${ELFCOPY} -O binary -S -R .comment -R .note -R .header $2 $1 ${verbose-redirect}
.call print-prefix-line-file ${.OODATE},${.TARGET}[IMG],Generating x86 bootstrap FLASH image - $(UNDERLINE)$(FNCOLOR)$(notdir $1).ihex$(GREEN) from${RST},$2
	${Q}${ELFCOPY} -O ihex -R .comment -R .note -R .header $2 $1.ihex ${verbose-redirect}
.call print-prefix-line-file ${.OODATE},${.TARGET}[IMG],Generating x86 bootstrap FLASH image - $(UNDERLINE)$(FNCOLOR)$(notdir $1).srec$(RST) from${RST},$2
	${Q}${ELFCOPY} -O srec -R .comment -R .note -R .header $2 $1.srec ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_generate-mpboot-parameters-bin-file
.call print-prefix-line-file [MPBOOT],Generating x86 MP boot parameters binary - ${UNDERLINE}${FNCOLOR}${1:T}${GREEN} from${RST},$2
	${Q}${ELFCOPY} -O binary -S -R .comment -R .note -R .header $2 $1 ${verbose-redirect}
.endmacro

.macro common-cc-flags
	-ansi -pedantic -std=c2x -nostdinc -fno-pic -masm=att -ffreestanding 										\
	-MMD -MF $(D)/$(notdir $1).$(DEPENDS_SUFFIX) -Wall -Wextra -Wno-unused-parameter -Werror -fcommon	\
	$(KERNEL_FLAG) $(CC_INCLUDE_DIR_FLAGS) $(CC_DEBUG_FLAGS) $(STANDALONE_FLAG)								\
	-mno-sse -mno-sse2 -mno-sse3 -mno-sse4 -mno-sse2avx -mno-ssse3
.endmacro

.macro common-as-flags
	-mmnemonic=att -msyntax=att $(CC_INCLUDE_DIR_FLAGS) $(AS_DEBUG_FLAGS)
.endmacro

# icc does not support compiling for 16bit realmode
#	${Q}${CC} -m16 -march=i386 -mregparm=3 $(call common-cc-flags,$1,$2) -D__x86_32__ -D__i386__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.macro TOOLCHAIN_execute-compiler-16bit_realmode
	${Q}gcc -m16 -march=i386 -mregparm=3 $(call common-cc-flags,$1,$2) -D__x86_32__ -D__i386__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-compiler-32bit_protected_mode
	${Q}${CC} -m32 -march=i386 -mregparm=3 $(call common-cc-flags,$1,$2) -D__x86_32__ -D__i386__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-compiler-32bit_x86_64_protected_mode
	${Q}${CC} -m32 -march=i386 -mregparm=3 $(call common-cc-flags,$1,$2) -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-compiler-64bit_long_mode
	${Q}${CC} -m64 $(call common-cc-flags,$1,$2) -D__x86_64__ -D__KERNEL__ -c -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-assembler-32bit_realmode
	${Q}$(AS) --32 -march=i386 $(call common-as-flags,$1,$2) -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-assembler-32bit_protected_mode
	${Q}$(AS) --32 -march=i386 $(call common-as-flags,$1,$2) -o $2 $1 ${verbose-redirect}
.endmacro

.macro TOOLCHAIN_execute-assembler-64bit_long_mode
	${Q}$(AS) --64 -march=generic64 $(call common-as-flags,$1,$2) -o $2 $1 ${verbose-redirect}
.endmacro
