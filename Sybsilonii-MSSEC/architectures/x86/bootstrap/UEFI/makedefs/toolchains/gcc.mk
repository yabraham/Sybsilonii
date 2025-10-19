# --------------------------------------------------------------------------------------
# gcc.mk - Toolchain and cross-compiler paramters for building UEFI boot image using
#          the GNU Compilers Collection (GCC).
# ---------------------------------------------------------------------------------------

.macro build-UEFI-boot-application
#${LD} crt0-efi-x86_64.o -nostdlib -znocombreloc -T /path/to/elf_x86_64_efi.lds -shared \
#	-Bsymbolic -L /path/to/libs -l:libgnuefi.a -l:libefi.a -o ${1}
#${ELFCOPY} -j .text -j .sdata -j .data -j .dynamic -j .dynsym -j .rel -j .rela -j .reloc \
#	--target=efi-app-x86_64 ${1} ${2}
.endmacro

.macro build-UEFI-boot-application
.call print-prefix-line-file [IMG],Generating x86 UEFI boot application - ${UNDERLINE}${LGREEN}${1:T}${MK_RST} from,$2
	@touch $1
.endmacro

.macro generate-UEFI-boot-image_GPT_FAT16
.call print-prefix-line-file [IMG],Generating x86 UEFI bootstrap image - ${UNDERLINE}${LGREEN}${1:T}${MK_RST} from,$2
	${Q}dd if=/dev/zero of=$1 bs=1k count=1440 ${verbose-redirect} 2>&1
	${Q}mformat -i $1 -f 1440 ::
	${Q}mmd -i $1 ::/EFI
	${Q}mmd -i $1 ::/EFI/BOOT
	${Q}mcopy -i $1 $2 ::/EFI/BOOT
	${Q}${PARTED} $1 -s -a minimal mklabel gpt
	${Q}${PARTED} $1 -s -a minimal mkpart EFI FAT16 2048s 2846s
	${Q}${PARTED} $1 -s -a minimal toggle 1 boot
.endmacro

GPT_PARTITION_FILE=${O}/partition.img

.macro generate-UEFI-boot-image_GPT_FAT32
.call print-prefix-line-file [IMG],Generating x86 UEFI bootstrap image - ${UNDERLINE}${LGREEN}${1:T}${MK_RST} from,$2
	${Q}dd if=/dev/zero of=$1 bs=512 count=93750 ${verbose-redirect} 2>&1
	${Q}dd if=/dev/zero of=${GPT_PARTITION_FILE} bs=512 count=91669 ${verbose-redirect} 2>&1
	${Q}${PARTED} $1 -s -a minimal mklabel gpt
	${Q}${PARTED} $1 -s -a minimal mkpart EFI FAT16 2048s 2846s
	${Q}${PARTED} $1 -s -a minimal toggle 1 boot
	${Q}mformat -i ${GPT_PARTITION_FILE} -F -T 91648 -h 32 -n 64 -c 1
	${Q}mmd -i ${GPT_PARTITION_FILE} ::/EFI
	${Q}mmd -i ${GPT_PARTITION_FILE} ::/EFI/BOOT
	${Q}mcopy -i ${GPT_PARTITION_FILE} $2 ::/EFI/BOOT
	${Q}dd if=${GPT_PARTITION_FILE} of=$1 bs=512 count=91669 seek=2048 conv=notrunc ${verbose-redirect} 2>&1
	${Q}rm ${GPT_PARTITION_FILE}
.endmacro

CC_FLAGS = -ansi -pedantic -std=c2x -nostdinc -fpic -fno-stack-protector -fshort-wchar -mno-red-zone 							\
	-masm=att -ffreestanding -MMD -MF ${D}/\${1:T}.${DEPENDS_SUFFIX} -Wall -Wextra 													\
	-Wno-unused-parameter -Werror -fcommon -D__UEFI__ -DEFI_FUNCTION_WRAPPER ${KERNEL_FLAG} 										\
	${CC_INCLUDE_DIR_FLAGS} ${CC_DEBUG_FLAGS} -mno-mmx -mno-sse -mno-sse2 -mno-sse3 -mno-sse4 -mno-sse2avx -mno-ssse3
