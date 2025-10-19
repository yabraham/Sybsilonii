BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/architecture.mk"

SUBDIRS =			\
	sha1-mb			\
	sha256-mb		\
	sha512-mb

SRCS = \
	camellia_aesni.S			\
	sha1_ni_asm.S				\
	sha256-avx2-asm.S			\
	sha256-avx-asm.S			\
	sha256_ni_asm.S			\
	sha256-ssse3-asm.S		\
	sha512-avx2-asm.S			\
	sha512-avx-asm.S			\
	sha512-ssse3-asm.S

#	camellia.c					\

.if "${ARCH_ISA}" == "x86_64"
SRCS += \
	aes_ctrby8_avx-x86_64.S			\
	aesni-intel_avx-x86_64.S		\
	crct10dif-pcl-asm_64.S			\
	salsa20-x86_64-asm_64.S			\
	sha1_avx2_x86_64_asm.S
.else
SRCS += \
	aes-i586-asm_32.S				\
	salsa20-i586-asm_32.S
.endif

#	crc32c-pcl-intel-asm_64.S		\

.include "${BASEDIR}/makedefs/subdir.mk"
