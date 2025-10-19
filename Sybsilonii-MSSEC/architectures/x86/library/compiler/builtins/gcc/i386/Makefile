local_SRCS = \
	divdi3.S				\
	moddi3.S				\
	udivdi3.S			\
	umoddi3.S

NO_SUBDIR_OBJS_RELOCATABLE=yes

AS_PREPROCESSOR_FLAGS += -D__i386__

BASEDIR = ${.CURDIR}/../../../../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

print_ARCH = i386

.macro TOOLCHAIN_execute-assembler
.call TOOLCHAIN_execute-assembler-32bit_protected_mode $1,$2
.endmacro

.macro TOOLCHAIN_execute-c-compiler
.call TOOLCHAIN_execute-compiler-32bit_protected_mode $1,$2
.endmacro

.macro TOOLCHAIN_execute-preprocessor-asm
.call TOOLCHAIN_execute-preprocessor-32bit_protected_mode $1,$2
.endmacro

####################################################################################################
## DEPENDENCY SPECIFICATIONS for C source code files
####################################################################################################
.call define_target_for_source_file local_SRCS,c,o,${O},compile-c-source-file,check-c-source-file

####################################################################################################
## DEPENDENCY SPECIFICATIONS for assembly source files
####################################################################################################
.call define_target_for_source_file local_SRCS,S,o,${O},assemble-source-file,check-assembly-source-file
.call define_target_for_source_file local_SRCS,asm,o,${O},assemble-source-file,check-assembly-source-file
