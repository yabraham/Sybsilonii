.if !defined(ARCH) || "${ARCH}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif
.if !defined(ARCH_ISA) || "${ARCH_ISA}" == ""
.error ${MK_ERR} ERROR: This makefile should not be loaded directly. ${MK_RST}
.endif

.if "${ARCH_ISA}" == "x86_64"
ARCH_SUFFIX = _64bit
ARCH_BITS = __ARCH_64BIT__
.export ARCH_SUFFIX
.export ARCH_BITS
PRETTY_ARCH=Intel/AMD x86-64bit
LDS_OUTPUT_FORMAT = "elf64-x86-64", "elf64-x86-64", "elf64-x86-64" /* endianness: default, big, little */
LDS_OUTPUT_ARCH = i386:x86-64
LDS_STARTUP_OBJECT = OUTPUT_DIR/kernel_lm64bit_entry.o
LDS_ENTRY = __Start_kernel_64bit_long_mode
.else
ARCH_SUFFIX = _32bit
ARCH_BITS = __ARCH_32BIT__
.export ARCH_SUFFIX
.export ARCH_BITS
PRETTY_ARCH=Intel/AMD x86 (i386)
LDS_OUTPUT_FORMAT = "elf32-i386", "elf32-i386", "elf32-i386") /* endianness: default, big, little */
LDS_OUTPUT_ARCH = i386
LDS_STARTUP_OBJECT = OUTPUT_DIR/kernel_pm32bit_entry.o
LDS_ENTRY = __Start_kernel_32bit_protected_mode
.endif
