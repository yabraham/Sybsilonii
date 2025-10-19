/*-
 * Copyright © 2010 Joseph Koshy
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE AUTHOR OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 * $Id: elfdefinitions.h 3403 2016-02-13 15:39:27Z jkoshy $
 */

/*
 * These definitions are based on:
 * - The public specification of the ELF format as defined in the
 *   October 2009 draft of System V ABI.
 *   See: http://www.sco.com/developers/gabi/latest/ch4.intro.html
 * - The May 1998 (version 1.5) draft of "The ELF-64 object format".
 * - Processor-specific ELF ABI definitions for sparc, i386, amd64, mips,
 *   ia64, and powerpc processors.
 * - The "Linkers and Libraries Guide", from Sun Microsystems.
 */

#ifndef _ELFDEFINITIONS_H_
#define _ELFDEFINITIONS_H_

/* ---------------------------------------------------------------------------------------------------- */

#include <stdint.h>
#define STANDALONE
#include <architecture/formats/elf/elf_definitions.h>

/* ---------------------------------------------------------------------------------------------------- */

#if !defined(__ARCH_64BIT__) && !defined(__ARCH_32BIT__)
#	error ERROR: Neither __ARCH_32BIT__ nor __ARCH_64BIT__ is defined!
#endif

#if defined(__ARCH_32BIT__)
#	define ELF_SIZE_32BIT	32
#	define ELF_SIZE			ELF_SIZE_32BIT
#else /* __ARCH_64BIT__ */
#	define ELF_SIZE_64BIT	64
#	define ELF_SIZE			ELF_SIZE_64BIT
#endif

#define objfmt_elf_EI_DATA_ELFDATANONE		0	/* Invalid data encoding */
#define objfmt_elf_EI_DATA_ELFDATA2LSB		1
#define objfmt_elf_EI_DATA_ELFDATA2MSB		2

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

/* 32-bit ELF. (alignment is native, i.e. alignof(x)==sizeof(x)) */
typedef uint8_t	Elf32_Byte_t;		/* Single byte */
typedef uint32_t	Elf32_Address_t;	/* Unsigned program address */
typedef uint16_t	Elf32_Half_t;		/* Unsigned medium integer */
typedef int16_t	Elf32_SHalf_t;		/* Signed medium integer */
typedef uint32_t	Elf32_Offset_t;	/* Unsigned file offset */
typedef int32_t	Elf32_Sword_t;		/* Signed large integer */
typedef uint32_t	Elf32_Word_t;		/* Unsigned large integer */
typedef uint64_t	Elf32_Lword_t;		/* Unsigned long integer */
typedef uint64_t	Elf32_Xword_t;		/* Unsigned extended integer */
typedef uint16_t	Elf32_Section_t;	/* Section index */

/* 64-bit ELF. (alignment is native, i.e. alignof(x)==sizeof(x)) */
typedef uint8_t	Elf64_Byte_t;		/* Single byte */
typedef uint64_t	Elf64_Address_t;	/* Unsigned program address */
typedef uint16_t	Elf64_Half_t;		/* Unsigned medium integer */
typedef int16_t	Elf64_SHalf_t;		/* Signed small integer */
typedef uint64_t	Elf64_Offset_t;	/* Unsigned file offset */
typedef int32_t	Elf64_Sword_t;		/* Signed medium integer */
typedef uint32_t	Elf64_Word_t;		/* Unsigned large integer */
typedef uint64_t	Elf64_Lword_t;		/* Unsigned long integer */
typedef uint64_t	Elf64_Xword_t;		/* Unsigned extended integer */
typedef int64_t	Elf64_Sxword_t;	/* Signed extended integer */
typedef uint16_t	Elf64_Section_t;	/* Section index */

#define ELF_MAGIC		"\177ELF"	/* ELF object format magic */
#define EI_NIDENT		16				/* Size of Elf32/64_Ehdr.e_ident[] */

#define EI_MAG0			0	/* File identification */
#define EI_MAG1			1	/* File identification */
#define EI_MAG2			2	/* File identification */
#define EI_MAG3			3	/* File identification */
#define EI_CLASS			4	/* File class */
#define EI_DATA			5	/* Data encoding */
#define EI_VERSION		6	/* File version */
#define EI_OSABI			7	/* Operating System ABI Identification */
#define EI_ABIVERSION	8	/* Operating System ABI Version */
#define EI_PAD				9	/*	Start of padding bytes */

enum {
	__elfobjfmt_status_X_Invalid_ELF_Magic 					= 1,	/* Magic number mismatch ELF_MAGIC */
	__elfobjfmt_status_XInvalidClass_Identification,				/* ELF class unrecognized */
	__elfobjfmt_status_X_Invalid_Machine,								/* ELF target machine unsupported or unrecognized */
};

/* ELF Object Header Structure.
 * ------------------------------------------------------------------------------------------------
 */

/* From the TIS ELF Specification:
 * All data structures that the object file format defines follow the "natural'' size and alignment
 * guidelines for the relevant class. If necessary, data structures contain explicit padding to ensure
 * 4-byte alignment for 4-byte objects, to force structure sizes to a multiple of 4, and so on. Data
 * also have suitable alignment from the beginning of the file. Thus, for example, a structure
 * containing an Elf32_Addr member will be aligned on a 4-byte boundary within the file.
 * For portability reasons, ELF uses no bit fields.
 */

typedef struct elf32_ehdr {
	Elf32_Byte_t		e_ident[EI_NIDENT];	/* The ELF Identification */
	Elf32_Half_t		e_type;			/* Identify the object file type */
	Elf32_Half_t		e_machine;		/* The required architecture for the file */
	Elf32_Word_t		e_version;		/* Identify the object file version */
	Elf32_Address_t	e_entry;  		/* Entry point virtual address */
	Elf32_Offset_t		e_phoff;			/* Program header table file offset */
	Elf32_Offset_t		e_shoff;			/* Section header table file offset */
	Elf32_Word_t		e_flags;			/* Processor-specific flags */
	Elf32_Half_t		e_ehsize;		/* The ELF header size in bytes */
	Elf32_Half_t		e_phentsize;	/* Size in bytes of a program header table's entry */
	Elf32_Half_t		e_phnum;			/* The number of entries in the program header table */
	Elf32_Half_t		e_shentsize;	/* The section header's size in bytes */
	Elf32_Half_t		e_shnum;			/* The number of entries in the section header table */
	Elf32_Half_t		e_shstrndx;		/* Section header table index of the section name string table */
} Elf32_Ehdr_t;

typedef struct elf64_ehdr {
	Elf64_Byte_t		e_ident[EI_NIDENT];	/* The ELF Identification */
	Elf64_Half_t		e_type;			/* Identify the object file type */
	Elf64_Half_t		e_machine;		/* The required architecture for the file */
	Elf64_Word_t		e_version;		/* Identify the object file version */
	Elf64_Address_t	e_entry;			/* Entry point virtual address */
	Elf64_Offset_t		e_phoff;			/* Program header table file offset */
	Elf64_Offset_t		e_shoff;			/* Section header table file offset */
	Elf64_Word_t		e_flags;			/* Processor-specific flags */
	Elf64_Half_t		e_ehsize;		/* The ELF header size in bytes */
	Elf64_Half_t		e_phentsize;	/* Size in bytes of a program header table's entry */
	Elf64_Half_t		e_phnum;			/* The number of entries in the program header table */
	Elf64_Half_t		e_shentsize;	/* The section header's size in bytes */
	Elf64_Half_t		e_shnum;			/* The number of entries in the section header table */
	Elf64_Half_t		e_shstrndx;		/* Section header table index of the section name string table */
} Elf64_Ehdr_t;

/* ELF magic number (Elf32/64_Ehdr.e_ident[EI_MAG0:EI_MAG3])
 * A file's first 4 bytes hold a "magic number," identifying the file as an ELF object file. */
#define ELFMAG0		0x7f		/* Elf32/64_Ehdr.e_ident[EI_MAG0] */
#define ELFMAG1		'E'		/* Elf32/64_Ehdr.e_ident[EI_MAG1] */
#define ELFMAG2		'L'		/* Elf32/64_Ehdr.e_ident[EI_MAG2] */
#define ELFMAG3		'F'		/* Elf32/64_Ehdr.e_ident[EI_MAG3] */

/* File class (Elf32/64_Ehdr.e_ident[EI_CLASS])
 * The next byte, Elf32_64_Ehdr.e_ident[EI_CLASS], identifies the file's class, or capacity. */
#define EI_CLASS_ELFCLASSNONE		0	/* Invalid class */
#define EI_CLASS_ELFCLASS32		1	/* 32-bit object */
#define EI_CLASS_ELFCLASS64		2	/* 64-bit object */

/* Data encoding (Elf32/64_Ehdr.e_ident[EI_DATA])
 * A file's data encoding specifies how to interpret the basic objects in a file. */
#define EI_DATA_ELFDATANONE		0	/* Invalid data encoding */
/* Encoding ELFDATA2LSB specifies 2's complement values, with the least significant byte
 * occupying the lowest address. */
#define EI_DATA_ELFDATA2LSB		1
/* Encoding ELFDATA2MSB specifies 2's complement values, with the most significant byte
 * occupying the lowest address. */
#define EI_DATA_ELFDATA2MSB		2

/* Byte Elf32/64_Ehdr.e_ident[EI_VERSION] specifies the ELF header version number. */
/* Byte Elf32/64_Ehdr.e_ident[EI_PAD]
 * This value marks the beginning of the unused bytes in e_ident. These
 * bytes are reserved and set to zero; programs that read object files should
 * ignore them. The value of EI_PAD will change in the future if currently
 * unused bytes are given meanings. */

/* Elf32/64_Ehdr.e_ident[EI_OSABI] - Operating System ABI Identification */
#define ELFOSABI_SYSV			0		/* UNIX System V ABI */
#define ELFOSABI_HPUX			1		/* HP-UX operating system */
#define ELFOSABI_NETBSD			2		/* NetBSD */
#define ELFOSABI_LINUX			3		/* GNU/Linux */
#define ELFOSABI_GNU				3		/* GNU */
#define ELFOSABI_HURD			4		/* GNU/Hurd */
#define ELFOSABI_86OPEN			5		/* 86Open */
#define ELFOSABI_SOLARIS		6		/* Solaris */
#define ELFOSABI_MONTEREY		7		/* Monterey */
#define ELFOSABI_IRIX			8		/* IRIX */
#define ELFOSABI_FREEBSD		9		/* FreeBSD */
#define ELFOSABI_TRU64			10		/* TRU64 UNIX */
#define ELFOSABI_MODESTO		11		/* Novell Modesto */
#define ELFOSABI_OPENBSD		12		/* OpenBSD */
#define ELFOSABI_OPENVMS		13		/* OpenVMS */
#define ELFOSABI_NSK				14		/* HP Non-Stop Kernel */
#define ELFOSABI_AROS			15		/* Amiga Research OS */
#define ELFOSABI_FENIXOS		16		/* The FenixOS highly scalable multi-core OS */
#define ELFOSABI_ARM_AEABI		64		/* ARM specific symbol versioning extensions */
#define ELFOSABI_ARM				97		/* ARM */
#define ELFOSABI_NONE			ELFOSABI_SYSV
#define ELFOSABI_AIX				ELFOSABI_MONTEREY
#define ELFOSABI_SYBSILONII	118	/* The Sybsilonii CSSEC OS */
#define ELFOSABI_STANDALONE	255

/* The different ELF file types (Elf32/64_Ehdr.e_type) */
#define ET_NONE   0			/* No file type */
#define ET_REL    1			/* Relocatable file */
#define ET_EXEC   2			/* Executable file */
#define ET_DYN    3			/* Shared object file */
#define ET_CORE   4			/* Core file */
#define ET_LOOS 	0xfe00	/* OS-specific (start) */
#define ET_HIOS 	0xfeff	/* OS-specific (end) */
#define ET_LOPROC 0xff00	/* Processor-specific (start) */
#define ET_HIPROC 0xffff	/* Processor-specific (end) */

/* Machines (Elf32/64_Ehdr.e_machine) */
#define EM_NONE			0		/* No machine */
#define EM_M32				1		/* AT&T WE32100 */
#define EM_SPARC			2		/* SPARC */
#define EM_386				3		/* Intel Architecture */
#define EM_68K				4		/* Motorola 68000 */
#define EM_88K				5		/* Motorola 88000 */
#define EM_486				6		/* Intel 80486 */
#define EM_IAMCU			6		/* Intel MCU */
#define EM_860				7		/* Intel 80860 */
#define EM_MIPS			8		/* MIPS RS3000 Big-Endian */
#define EM_S370			9		/* IBM System/370 Processor */
#define EM_MIPS_RS3_LE	10		/* MIPS RS3000 Little-endian */
#define EM_MIPS_RS4_BE	10		/* MIPS RS4000 Big-Endian */
#define EM_RS6000			11		/* IBM RS/6000 XXX reserved */
#define EM_PARISC			15		/* Hewlett-Packard PA-RISC */
#define EM_NCUBE			16		/* NCube XXX reserved */
#define EM_VPP500			17		/* Fujitsu VPP500 */
#define EM_SPARC32PLUS	18		/* Enhanced instruction set SPARC */
#define EM_960				19		/* Intel 80960 */
#define EM_PPC				20		/* PowerPC */
#define EM_PPC64			21		/* 64-bit PowerPC */
#define EM_S390			22		/* System/390 XXX reserved */
#define EM_SPU				23		/* IBM SPU/SPC */
#define EM_V800			36		/* NEC V800 */
#define EM_FR20			37		/* Fujitsu FR20 */
#define EM_RH32			38		/* TRW RH-32 */
#define EM_RCE				39		/* Motorola RCE */
#define EM_ARM				40		/* Advanced RISC Machines ARM */
#define EM_ALPHA			41		/* DIGITAL Alpha */
#define EM_SH				42		/* Hitachi Super-H */
#define EM_SPARCV9		43		/* SPARC Version 9 */
#define EM_TRICORE		44		/* Siemens Tricore */
#define EM_ARC				45		/* Argonaut RISC Core */
#define EM_H8_300			46		/* Hitachi H8/300 */
#define EM_H8_300H		47		/* Hitachi H8/300H */
#define EM_H8S				48		/* Hitachi H8S */
#define EM_H8_500			49		/* Hitachi H8/500 */
#define EM_IA_64			50		/* Intel Merced Processor */
#define EM_MIPS_X			51		/* Stanford MIPS-X */
#define EM_COLDFIRE		52		/* Motorola Coldfire */
#define EM_68HC12			53		/* Motorola MC68HC12 */
#define EM_MMA				54		/* Fujitsu MMA Multimedia Accelerator */
#define EM_PCP				55		/* Siemens PCP */
#define EM_NCPU			56		/* Sony nCPU embedded RISC processor */
#define EM_NDR1			57		/* Denso NDR1 microprocessor */
#define EM_STARCORE		58		/* Motorola Star*Core processor */
#define EM_ME16			59		/* Toyota ME16 processor */
#define EM_ST100			60		/* STMicroelectronics ST100 processor */
#define EM_TINYJ			61		/* Advanced Logic Corp. TinyJ embedded family processor */
#define EM_X86_64			62		/* AMD x86-64 architecture */
#define EM_AMD64			EM_X86_64
#define EM_PDSP			63		/* Sony DSP Processor */
#define EM_PDP10			64		/* Digital Equipment Corp. PDP-10 */
#define EM_PDP11			65		/* Digital Equipment Corp. PDP-11 */
#define EM_FX66			66		/* Siemens FX66 microcontroller */
#define EM_ST9PLUS		67		/* STMicroelectronics ST9+ 8/16 bit microcontroller */
#define EM_ST7				68		/* STMicroelectronics ST7 8-bit microcontroller */
#define EM_68HC16			69		/* Motorola MC68HC16 Microcontroller */
#define EM_68HC11			70		/* Motorola MC68HC11 Microcontroller */
#define EM_68HC08			71		/* Motorola MC68HC08 Microcontroller */
#define EM_68HC05			72		/* Motorola MC68HC05 Microcontroller */
#define EM_SVX				73		/* Silicon Graphics SVx */
#define EM_ST19			74		/* STMicroelectronics ST19 8-bit CPU */
#define EM_VAX				75		/* Digital VAX */
#define EM_CRIS			76		/* Axis Communications 32-bit embedded processor */
#define EM_JAVELIN		77		/* Infineon Technologies 32-bit embedded CPU */
#define EM_FIREPATH		78		/* Element 14 64-bit DSP processor */
#define EM_ZSP				79		/* LSI Logic's 16-bit DSP processor */
#define EM_MMIX			80		/* Donald Knuth's educational 64-bit processor */
#define EM_HUANY			81		/* Harvard's machine-independent format */
#define EM_PRISM			82		/* SiTera Prism */
#define EM_AVR				83		/* Atmel AVR 8-bit microcontroller */
#define EM_FR30			84		/* Fujitsu FR30 */
#define EM_D10V			85		/* Mitsubishi D10V */
#define EM_D30V			86		/* Mitsubishi D30V */
#define EM_V850			87		/* NEC v850 */
#define EM_M32R			88		/* Mitsubishi M32R */
#define EM_MN10300		89		/* Matsushita MN10300 */
#define EM_MN10200		90		/* Matsushita MN10200 */
#define EM_PJ				91		/* picoJava */
#define EM_OR1K			92		/* OpenRISC 32-bit embedded processor */
#define EM_OPENRISC		EM_OR1K
#define EM_ARC_A5			93		/* ARC Cores Tangent-A5 */
#define EM_ARC_COMPACT	93		/* ARC International ARCompact processor */
#define EM_XTENSA			94		/* Tensilica Xtensa Architecture */
#define EM_VIDEOCORE		95		/* Alphamosaic VideoCore processor */
#define EM_TMM_GPP		96		/* Thompson Multimedia General Purpose Processor */
#define EM_NS32K			97		/* National Semiconductor 32000 series */
#define EM_TPC				98		/* Tenor Network TPC processor */
#define EM_SNP1K			99		/* Trebia SNP 1000 processor */
#define EM_ST200			100	/* STMicroelectronics ST200 microcontroller */
#define EM_IP2K			101	/* Ubicom IP2xxx microcontroller family */
#define EM_MAX				102	/* MAX processor */
#define EM_CR				103	/* National Semiconductor CompactRISC micorprocessor */
#define EM_F2MC16			104	/* Fujitsu F2MC16 */
#define EM_MSP430			105	/* Texas Instruments MSP430 */
#define EM_BLACKFIN		106	/* Analog Devices Blackfin DSP */
#define EM_SE_C33			107	/* Seiko Epson S1C33 family */
#define EM_SEP				108	/* Sharp embedded microprocessor */
#define EM_ARCA			109	/* Arca RISC microprocessor */
#define EM_UNICORE		110	/* UNICORE from PKU-Unity Ltd. and MPRC Peking University */
#define EM_EXCESS			111	/* eXcess: 16/32/64-bit configurable embedded CPU */
#define EM_DXP				112	/* Icera Semiconductor Inc. Deep Execution Processor */
#define EM_ALTERA_NIOS2	113	/* Altera Nios II soft-core processor */
#define EM_CRX				114	/* National Semiconductor CompactRISC CRX microprocessor */
#define EM_XGATE			115	/* Motorola XGATE embedded processor */
#define EM_C166			116	/* Infineon C16x/XC16x processor */
#define EM_M16C			117	/* Renesas M16C series microprocessors */
#define EM_DSPIC30F		118	/* Microchip Technology dsPIC30F Digital Signal Controller */
#define EM_CE				119	/* Freescale Communication Engine RISC core */
#define EM_M32C			120	/* Renesas M32C series microprocessors */
#define EM_TSK3000		131	/* Altium TSK3000 core */
#define EM_RS08			132	/* Freescale RS08 embedded processor */
#define EM_SHARC			133	/* Analog Devices SHARC family of 32-bit DSP processors */
#define EM_ECOG2			134	/* Cyan Technology eCOG2 microprocessor */
#define EM_SCORE7			135	/* Sunplus S+core7 RISC processor */
#define EM_DSP24			136	/* New Japan Radio (NJR) 24-bit DSP Processor */
#define EM_VIDEOCORE3	137	/* Broadcom VideoCore III processor */
#define EM_LATTICEMICO32		138		/* RISC processor for Lattice FPGA architecture */
#define EM_SE_C17			139	/* Seiko Epson C17 family */
#define EM_TI_C6000		140	/* The Texas Instruments TMS320C6000 DSP family */
#define EM_TI_C2000		141	/* The Texas Instruments TMS320C2000 DSP family */
#define EM_TI_C5500		142	/* The Texas Instruments TMS320C55x DSP family */
#define EM_MMDSP_PLUS	160	/* STMicroelectronics 64bit VLIW Data Signal Processor */
#define EM_CYPRESS_M8C	161	/* Cypress M8C microprocessor */
#define EM_R32C			162	/* Renesas R32C series microprocessors */
#define EM_TRIMEDIA		163	/* NXP Semiconductors TriMedia architecture family */
#define EM_QDSP6			164	/* QUALCOMM DSP6 Processor */
#define EM_8051			165	/* Intel 8051 and variants */
#define EM_STXP7X			166	/* STMicroelectronics STxP7x family of configurable and extensible RISC processors */
#define EM_NDS32			167	/* Andes Technology compact code size embedded RISC processor family */
#define EM_ECOG1			168	/* Cyan Technology eCOG1X family */
#define EM_ECOG1X			168	/* Cyan Technology eCOG1X family */
#define EM_MAXQ30			169	/* Dallas Semiconductor MAXQ30 Core Micro-controllers */
#define EM_XIMO16			170	/* New Japan Radio (NJR) 16-bit DSP Processor */
#define EM_MANIK			171	/* M2000 Reconfigurable RISC Microprocessor */
#define EM_CRAYNV2		172	/* Cray Inc. NV2 vector architecture */
#define EM_RX				173	/* Renesas RX family */
#define EM_METAG			174	/* Imagination Technologies META processor architecture */
#define EM_MCST_ELBRUS	175	/* MCST Elbrus general purpose hardware architecture */
#define EM_ECOG16			176	/* Cyan Technology eCOG16 family */
#define EM_CR16			177	/* National Semiconductor CompactRISC CR16 16-bit microprocessor */
#define EM_ETPU			178	/* Freescale Extended Time Processing Unit */
#define EM_SLE9X			179	/* Infineon Technologies SLE9X core */
#define EM_AARCH64		183	/* AArch64 64-bit ARM microprocessor */
#define EM_AVR32			185	/* Atmel Corporation 32-bit microprocessor family*/
#define EM_STM8			186	/* STMicroeletronics STM8 8-bit microcontroller */
#define EM_TILE64			187	/* Tilera TILE64 multicore architecture family */
#define EM_TILEPRO		188	/* Tilera TILEPro multicore architecture family */
#define EM_MICROBLAZE	189	/* Xilinx MicroBlaze 32-bit RISC soft processor core */
#define EM_CUDA			190	/* NVIDIA CUDA architecture */
#define EM_CLOUDSHIELD	192	/* CloudShield architecture family */
#define EM_COREA_1ST		193	/* KIPO-KAIST Core-A 1st generation processor family */
#define EM_COREA_2ND		194	/* KIPO-KAIST Core-A 2nd generation processor family */
#define EM_ARC_COMPACT2	195	/* Synopsys ARCompact V2 */
#define EM_OPEN8			196	/* Open8 8-bit RISC soft processor core */
#define EM_RL78			197	/* Renesas RL78 family */
#define EM_VIDEOCORE5	198	/* Broadcom VideoCore V processor */
#define EM_78KOR			199	/* Renesas 78KOR family */
#define EM_56800EX		200	/* Freescale 56800EX Digital Signal Controller */
#define EM_BA1				201	/* Beyond BA1 CPU architecture */
#define EM_BA2				202	/* Beyond BA2 CPU architecture */
#define EM_XCORE			203	/* XMOS xCORE processor family */
#define EM_MCHP_PIC		204	/* Microchip 8-bit PIC(r) family */
#define EM_INTEL205		205	/* Reserved by Intel */
#define EM_INTEL206		206	/* Reserved by Intel */
#define EM_INTEL207		207	/* Reserved by Intel */
#define EM_INTEL208		208	/* Reserved by Intel */
#define EM_INTEL209		209	/* Reserved by Intel */
#define EM_KM32			210	/* KM211 KM32 32-bit processor */
#define EM_KMX32			211	/* KM211 KMX32 32-bit processor */
#define EM_KMX16			212	/* KM211 KMX16 16-bit processor */
#define EM_KMX8			213	/* KM211 KMX8 8-bit processor */
#define EM_KVARC			214	/* KM211 KMX32 KVARC processor */
#define EM_Z80				220	/* Zilog Z80 */
#define EM_RISCV			243	/* RISC-V */

/* Version (Elf32/64_Ehdr.e_version). Identification of the object file version. */
#define EV_NONE		0		/* Invalid version */
#define EV_CURRENT	1		/* Current version */

/* ELF Sections Header Structure.
 * ------------------------------------------------------------------------------------------------
 */

/* An object file's section header table lets one locate all the file's sections.
 * The section header table is an array of Elf32_Shdr or Elf64_Shdr structures.
 * A section header table index is a subscript into this array. The ELF header's `e_shoff' member gives
 * the byte offset from the beginning of the file to the section header table; `e_shnum' tells how many
 * entries the section header table contains; `e_shentsize' gives the size in bytes of each entry.
 */

typedef struct elf32_shdr {
	Elf32_Word_t		sh_name;			/* the name of the section. Its value is an index into the section header string table */
	Elf32_Word_t		sh_type;			/* categorizes the section's contents and semantics */
	Elf32_Word_t		sh_flags;		/* 1-bit flags that describe miscellaneous attributes */
	Elf32_Address_t	sh_addr;			/* the address at which the section's first byte should reside */
	Elf32_Offset_t		sh_offset;		/* the byte offset from the beginning of the file to the first byte in the section */
	Elf32_Word_t		sh_size;			/* the section's size in bytes */
	Elf32_Word_t		sh_link;			/* section header table index link, whose interpretation depends on the section type */
	Elf32_Word_t		sh_info;			/* extra information, whose interpretation depends on the section type */
	Elf32_Word_t		sh_addralign;	/* the section's address alignment constraints */
	Elf32_Word_t		sh_entsize;		/* the size in bytes of each entry for sections holding a table of fixed-size entries */
} Elf32_Shdr_t;

typedef struct elf64_shdr {
	Elf64_Word_t		sh_name;			/* the name of the section. Its value is an index into the section header string table */
	Elf64_Word_t		sh_type;			/* categorizes the section's contents and semantics */
	Elf64_Xword_t		sh_flags;		/* 1-bit flags that describe miscellaneous attributes */
	Elf64_Address_t	sh_addr;			/* the address at which the section's first byte should reside */
	Elf64_Offset_t		sh_offset;		/* the byte offset from the beginning of the file to the first byte in the section */
	Elf64_Xword_t		sh_size;			/* the section's size in bytes */
	Elf64_Word_t		sh_link;			/* section header table index link, whose interpretation depends on the section type */
	Elf64_Word_t		sh_info;			/* extra information, whose interpretation depends on the section type */
	Elf64_Xword_t		sh_addralign;	/* the section's address alignment constraints */
	Elf64_Xword_t		sh_entsize;		/* the size in bytes of each entry for sections holding a table of fixed-size entries */
} Elf64_Shdr_t;

/* Section type (Elf32/64_Shdr.sh_type) */
#define SHT_NULL				0		/* marks the section header as inactive */
#define SHT_PROGBITS			1		/* The section holds information defined by the program */
#define SHT_SYMTAB			2		/* The section holds a symbol table */
#define SHT_STRTAB			3		/* The section holds a string table */
#define SHT_RELA				4		/* The section holds relocation entries with explicit addends */
#define SHT_HASH				5		/* The section holds a symbol hash table */
#define SHT_DYNAMIC			6		/* The section holds information for dynamic linking */
#define SHT_NOTE				7		/* This section holds information that marks the file in some way */
#define SHT_NOBITS			8		/* A section of this type occupies no space in the fie */
#define SHT_REL 				9		/* The section holds relocation entries without explicit addends */
#define SHT_SHLIB				10		/* This section type is reserved but has unspecified semantics */
#define SHT_DYNSYM			11		/* These sections hold a symbol table */
#define SHT_INIT_ARRAY		14		/* pointers to initialization functions */
#define SHT_FINI_ARRAY		15		/* pointers to termination functions */
#define SHT_PREINIT_ARRAY	16		/* pointers to functions called before initialization */
#define SHT_GROUP				17		/* defines a section group */
#define SHT_SYMTAB_SHNDX	18		/* used for extended section numbering */
#define SHT_LOPROC			0x70000000		/* lower bound of reserved range for processor-specific semantics */
#define SHT_HIPROC			0x7fffffff		/* upper bound of reserved range for processor-specific semantics */
#define SHT_LOUSER			0x80000000		/* lower bound of indexes reserved for application programs */
#define SHT_HIUSER			0xffffffff		/* upper bound of indexes reserved for application programs */
#define SHT_LOOS				0x60000000UL	/* start of OS-specific range */
#define SHT_HIOS				0x6FFFFFFFUL	/* end of OS-specific range */
#define SHT_CHECKSUM			0x6FFFFFF8UL	/* checksum for dynamic shared objects */
#define SHT_ORDERED			0x7FFFFFFFUL	/* sort entries in the section */

#define SHT_SUNW_dof					0x6FFFFFF4UL		/* used by dtrace */
#define SHT_SUNW_cap					0x6FFFFFF5UL		/* capability requirements */
#define SHT_GNU_ATTRIBUTES			0x6FFFFFF5UL		/* object attributes */
#define SHT_SUNW_SIGNATURE			0x6FFFFFF6UL		/* module verification signature */
#define SHT_GNU_HASH					0x6FFFFFF6UL		/* GNU Hash sections */
#define SHT_GNU_LIBLIST				0x6FFFFFF7UL		/* List of libraries to be prelinked */
#define SHT_SUNW_ANNOTATE			0x6FFFFFF7UL		/* special section where unresolved references are allowed */
#define SHT_SUNW_DEBUGSTR			0x6FFFFFF8UL		/* debugging information */
#define SHT_SUNW_DEBUG				0x6FFFFFF9UL		/* debugging information */
#define SHT_SUNW_move				0x6FFFFFFAUL		/* information to handle partially initialized symbols */
#define SHT_SUNW_COMDAT				0x6FFFFFFBUL		/* section supporting merging of multiple copies of data */
#define SHT_SUNW_syminfo			0x6FFFFFFCUL		/* additional symbol information */
#define SHT_SUNW_verdef				0x6FFFFFFDUL		/* symbol versioning information */
#define SHT_SUNW_verneed			0x6FFFFFFEUL		/* symbol versioning requirements */
#define SHT_SUNW_versym				0x6FFFFFFFUL		/* symbol versioning table */
#define SHT_ARM_EXIDX				0x70000001UL		/* exception index table */
#define SHT_ARM_PREEMPTMAP			0x70000002UL		/* BPABI DLL dynamic linking preemption map */
#define SHT_ARM_ATTRIBUTES			0x70000003UL		/* object file compatibility attributes */
#define SHT_ARM_DEBUGOVERLAY		0x70000004UL		/* overlay debug information */
#define SHT_ARM_OVERLAYSECTION	0x70000005UL		/* overlay debug information */
#define SHT_MIPS_LIBLIST			0x70000000UL		/* DSO library information used in link */
#define SHT_MIPS_MSYM				0x70000001UL		/* MIPS symbol table extension */
#define SHT_MIPS_CONFLICT			0x70000002UL		/* symbol conflicting with DSO-defined symbols  */
#define SHT_MIPS_GPTAB				0x70000003UL		/* global pointer table */
#define SHT_MIPS_UCODE				0x70000004UL		/* reserved */
#define SHT_MIPS_DEBUG				0x70000005UL		/* obsolete debug information) */
#define SHT_MIPS_REGINFO			0x70000006UL		/* register usage information */
#define SHT_MIPS_PACKAGE			0x70000007UL		/* OSF reserved */
#define SHT_MIPS_PACKSYM			0x70000008UL		/* OSF reserved */
#define SHT_MIPS_RELD				0x70000009UL		/* dynamic relocation */
#define SHT_MIPS_IFACE				0x7000000BUL		/* subprogram interface information */
#define SHT_MIPS_CONTENT			0x7000000CUL		/* section content classification */
#define SHT_MIPS_OPTIONS			0x7000000DUL		/* general options */
#define SHT_MIPS_DELTASYM			0x7000001BUL		/* Delta C++: symbol table */
#define SHT_MIPS_DELTAINST			0x7000001CUL		/* Delta C++: instance table */
#define SHT_MIPS_DELTACLASS		0x7000001DUL		/* Delta C++: class table */
#define SHT_MIPS_DWARF				0x7000001EUL		/* DWARF debug information */
#define SHT_MIPS_DELTADECL			0x7000001FUL		/* Delta C++: declarations */
#define SHT_MIPS_SYMBOL_LIB		0x70000020UL		/* symbol-to-library mapping */
#define SHT_MIPS_EVENTS				0x70000021UL		/* event locations */
#define SHT_MIPS_TRANSLATE			0x70000022UL		/* ??? */
#define SHT_MIPS_PIXIE				0x70000023UL		/* special pixie sections */
#define SHT_MIPS_XLATE				0x70000024UL		/* address translation table */
#define SHT_MIPS_XLATE_DEBUG		0x70000025UL		/* SGI internal address translation table */
#define SHT_MIPS_WHIRL				0x70000026UL		/* intermediate code */
#define SHT_MIPS_EH_REGION			0x70000027UL		/* C++ exception handling region info */
#define SHT_MIPS_XLATE_OLD			0x70000028UL		/* obsolete */
#define SHT_MIPS_PDR_EXCEPTION	0x70000029UL		/* runtime procedure descriptor table exception information */
#define SHT_MIPS_ABIFLAGS			0x7000002AUL		/* ABI flags */
#define SHT_SPARC_GOTDATA			0x70000000UL		/* SPARC-specific data */
#define SHT_AMD64_UNWIND			0x70000001UL		/* unwind tables for the AMD64 */

#define SHT_GNU_verdef		SHT_SUNW_verdef
#define SHT_GNU_verneed		SHT_SUNW_verneed
#define SHT_GNU_versym		SHT_SUNW_versym

/* Section flags (Elf32/64.Shdr.sh_flags) */
#define SHF_WRITE					0x1			/* data that should be writable during process execution */
#define SHF_ALLOC					0x2			/* section occupies memory during process execution */
#define SHF_EXECINSTR 			0x4			/* section contains executable machine instructions */
#define SHF_MERGE					0x10				/* "may be merged to prevent duplication */
#define SHF_STRINGS				0x20				/* "NUL-terminated character strings */
#define SHF_INFO_LINK			0x40				/* "the sh_info field holds a link */
#define SHF_LINK_ORDER			0x80				/* "special ordering requirements during linking */
#define SHF_OS_NONCONFORMING	0x100				/* "requires OS-specific processing during linking */
#define SHF_GROUP					0x200				/* "member of a section group */
#define SHF_TLS					0x400				/* "holds thread-local storage */
#define SHF_COMPRESSED			0x800				/* "holds compressed data */
#define SHF_MASKOS				0x0FF00000UL	/* "bits reserved for OS-specific semantics */
#define SHF_AMD64_LARGE			0x10000000UL	/* "section uses large code model */
#define SHF_ENTRYSECT			0x10000000UL	/* "section contains an entry point (ARM) */
#define SHF_COMDEF				0x80000000UL	/* "section may be multiply defined in input to link step (ARM) */
#define SHF_MIPS_GPREL			0x10000000UL	/* "section must be part of global data area */
#define SHF_MIPS_MERGE			0x20000000UL	/* "section data should be merged to eliminate duplication */
#define SHF_MIPS_ADDR			0x40000000UL	/* "section data is addressed by default */
#define SHF_MIPS_STRING			0x80000000UL	/* "section data is string data by default */
#define SHF_MIPS_NOSTRIP		0x08000000UL	/* "section data may not be stripped */
#define SHF_MIPS_LOCAL			0x04000000UL	/* "section data local to process */
#define SHF_MIPS_NAMES			0x02000000UL	/* "linker must generate implicit hidden weak names */
#define SHF_MIPS_NODUPE			0x01000000UL	/* "linker must retain only one copy */
#define SHF_ORDERED				0x40000000UL	/* "section is ordered with respect to other sections */
#define SHF_EXCLUDE				0x80000000UL	/* "section is excluded from executables and shared objects */
#define SHF_MASKPROC				0xF0000000UL	/* "bits reserved for processor-specific semantics */

/* Special section indexes */
#define SHN_UNDEF			0			/* an undefined, missing, irrelevant, or otherwise meaningless section reference. */
#define SHN_LORESERVE	0xff00	/* the lower bound of the range of reserved indexes. */
#define SHN_LOPROC		0xff00	/* lower bound reserved for processor-specific semantics. */
#define SHN_HIPROC		0xff1f	/* upper bound reserved for processor-specific semantics. */
#define SHN_ABS			0xfff1	/* absolute values for the corresponding reference. */
#define SHN_COMMON		0xfff2	/* Symbols defined relative to this section are common symbols. */
#define SHN_HIRESERVE	0xffff	/* the upper bound of the range of reserved indexes. */
#define SHN_LOOS			0xFF20U	/* start of OS-specific range */
#define SHN_HIOS			0xFF3FU	/* end of OS-specific range */
#define SHN_XINDEX		0xFFFFU	/* extended index */
#define SHN_BEFORE		0xFF00U		/* used for section ordering */
#define SHN_AFTER			0xFF01U		/* used for section ordering */

#define SHN_AMD64_LCOMMON		0xFF02U		/* large common block label */
#define SHN_MIPS_ACOMMON		0xFF00U		/* allocated common symbols in a DSO */
#define SHN_MIPS_TEXT			0xFF01U		/* Reserved (obsolete) */
#define SHN_MIPS_DATA			0xFF02U		/* Reserved (obsolete) */
#define SHN_MIPS_SCOMMON		0xFF03U		/* gp-addressable common symbols */
#define SHN_MIPS_SUNDEFINED	0xFF04U		/* gp-addressable undefined symbols */
#define SHN_MIPS_LCOMMON		0xFF05U		/* local common symbols */
#define SHN_MIPS_LUNDEFINED	0xFF06U		/* local undefined symbols */
#define SHN_SUNW_IGNORE			0xFF3FU		/* used by dtrace */

#define STN_UNDEF	0

/* Special section names */
#define SCN_INIT		".init"			/* Init code section */
#define SCN_FINI		".fini"			/* Deinit code section */
#define SCN_TEXT		".text"			/* Machine code ("text") section */
#define SCN_RODATA	".rodata"		/* Read-only data section */
#define SCN_RODATA1	".rodata1"		/* Read-only data section */
#define SCN_DATA		".data"			/* Read-write data section */
#define SCN_DATA1		".data1"			/* Read-write data section */
#define SCN_SDATA		".sdata"			/* Small read-write data section */
#define SCN_BSS		".bss"			/* Block Start by Symbol (BSS) section */
#define SCN_SBSS		".sbss"			/* Small BSS section */
#define SCN_SYMTAB	".symtab"		/* Symbols Table */
#define SCN_STRTAB	".strtab"		/* Symbols Strings Table */
#define SCN_SHSTRTAB	".shstrtab"		/* Shared Strings Table */
#define SCN_DYNAMIC	".dynamic"
#define SCN_DYNSYM	".dynsym"		/* Dynamic Symbols Table */
#define SCN_DYNSTR	".dynstr"		/* Dynamic Symbols Strings Table */
#define SCN_GOT		".got"			/* Global Offset Table (GOT) */
#define SCN_PLT		".plt"			/* Procedure Linkage Table (PLT) */
#define SCN_INTERP	".interp"		/* Executable Interpreter */
#define SCN_COMMENT	".comment"
#define SCN_DEBUG		".debug"			/* Debugging information */
#define SCN_HASH		".hash"
#define SCN_LINE		".line"			/* Soure line debugging information */
#define SCN_NOTE		".note"
#define SCN_REGINFO	".reginfo"		/* Hardware registers information */
#define SCN_KSYMTAB	".ksymtab"		/* Kernel Symbols Table */
#define SCN_KSTRTAB	".kstrtab"		/* Kernel Symbols Strings Table */

/* ELF Symbol Table Entry Structure.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct elf32_sym {
	Elf32_Word_t		st_name;		/* Symbol name, index in strings table */
	Elf32_Address_t	st_value;	/* Value of the symbol */
	Elf32_Word_t		st_size;		/* Associated symbol size */
	Elf32_Byte_t		st_info;		/* Symbol type and binding attributes */
	Elf32_Byte_t		st_other;	/* No defined meaning, 0 */
	Elf32_Half_t		st_shndx;	/* Symbol's associated section index */
} Elf32_Sym_t;

#define ELF32_ST_BIND(_info)			((_info) >> 4)
#define ELF32_ST_TYPE(_info)			((_info) & 0xf)
#define ELF32_ST_INFO(_bind,_type)	(((_bind) << 4) | ((_type) & 0xf))
#define ELF32_ST_VISIBILITY(_o)		((_o) & 0x3)

typedef struct elf64_sym {
	Elf64_Word_t		st_name;		/* Symbol name, index in strings table */
	Elf64_Byte_t		st_info;		/* Symbol type and binding attributes */
	Elf64_Byte_t		st_other;	/* No defined meaning, 0 */
	Elf64_Half_t		st_shndx;	/* Symbol's associated section index */
	Elf64_Address_t	st_value;	/* Value of the symbol */
	Elf64_Xword_t		st_size;		/* Associated symbol size */
} Elf64_Sym_t;

#define ELF64_ST_BIND(_info)			((_info) >> 4)
#define ELF64_ST_TYPE(_info)			((_info) & 0xf)
#define ELF64_ST_INFO(_bind,_type)	(((_bind) << 4) | ((_type) & 0xf))
#define ELF64_ST_VISIBILITY(_o)		((_o) & 0x3)

/* ELF Symbol Binding - ELF32_ST_BIND(Elf32_Sym.st_info) and ELF64_ST_BIND(Elf64_Sym.st_info) */
#define STB_LOCAL  	0		/* Local symbol: Symbols not visible outside the object file containing their definition. */
#define STB_GLOBAL 	1		/* Global symbols: Symbols visible to all object files being combined. */
#define STB_WEAK   	2		/* Weak symbols: Global symbols with lower precedence. */
#define STB_LOOS   	10		/* lower bound for operating system-specific semantics. */
#define STB_HIOS   	12		/* upper bound for operating system-specific semantics. */
#define STB_LOPROC   13		/* lower bound for processor-specific semantics. */
#define STB_HIPROC   15		/* upper bound for processor-specific semantics. */
#define STB_GNU_UNIQUE	10	/* unique symbol (GNU) */

/* ELF Symbol Type - ELF32_ST_TYPE(Elf32_Sym.st_info) and ELF64_ST_TYPE(Elf64_Sym.st_info) */
#define STT_NOTYPE	0		/* The symbol type is not specified. */
#define STT_OBJECT	1		/* This symbol is associated with a data object, such as a variable and array. */
#define STT_FUNC		2		/* This symbol is associated with a function or other executable code. */
#define STT_SECTION	3		/* This symbol is associated with a section. */
#define STT_FILE		4		/* Conventionally, the symbol's name gives the name of the source file associated with the object file. */
#define STT_COMMON	5		/* This symbol labels an uninitialized common block. */
#define STT_TLS		6		/* Thread local storage (TLS) */
#define STT_LOOS		10		/* Lower bound for operating system-specific semantics. */
#define STT_HIOS		12		/* Upper bound for operating system-specific semantics. */
#define STT_LOPROC	13		/* Lower bound for processor-specific semantics. */
#define STT_HIPROC	15		/* Upper bound for processor-specific semantics. */

#define STT_ARM_TFUNC		13		/* Thumb function (GNU) */
#define STT_ARM_16BIT		15		/* Thumb label (GNU) */
#define STT_SPARC_REGISTER	13		/* SPARC register information */

/* ELF Symbol Visibility Types - ELF32_ST_VISIBILITY(Elf32_Sym.st_info) and ELF64_ST_VISIBILITY(Elf64_Sym.st_info) */
#define STV_DEFAULT		0	/* use binding type */
#define STV_INTERNAL		1	/* not referenced from outside */
#define STV_HIDDEN		2	/* not visible, may be used via ptr */
#define STV_PROTECTED	3	/* visible, not preemptible */
#define STV_EXPORTED		4
#define STV_SINGLETON	5
#define STV_ELIMINATE	6

/*
 * Symbol binding.
 */

#define SYMINFO_BT_SELF		0xFFFFU		/* Bound to self */
#define SYMINFO_BT_PARENT	0xFFFEU		/* bound to parent */
#define SYMINFO_BT_NONE		0xFFFDU		/* No special binding */

/*
 * Symbol flags.
 */

#define SYMINFO_FLG_DIRECT			0x01		/* Directly assocated reference */
#define SYMINFO_FLG_COPY			0x04		/* Definition by copy-relocation */
#define SYMINFO_FLG_LAZYLOAD		0x08		/* Object should be lazily loaded */
#define SYMINFO_FLG_DIRECTBIND	0x10		/* Reference should be directly bound */
#define SYMINFO_FLG_NOEXTDIRECT	0x20		/* External references not allowed to bind to definition */

/*
 * Version dependencies.
 */
#define VER_NDX_LOCAL		0		/* Local scope */
#define VER_NDX_GLOBAL		1		/* Global scope */

/*
 * Version flags.
 */
#define VER_FLG_BASE		0x1		/* File version */
#define VER_FLG_WEAK		0x2		/* Weak version */

/*
 * Version needs
 */
#define VER_NEED_NONE		0		/* Invalid version */
#define VER_NEED_CURRENT	1		/* Current version */

/*
 * Version numbers.
 */
#define VER_DEF_NONE			0		/* Invalid version */
#define VER_DEF_CURRENT		1		/* Current version */

/* ELF Syminfo descriptors, containing additional symbol information.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf64_Syminfo {
	Elf32_Half_t	si_boundto;		/* Entry index with additional flags */
	Elf32_Half_t	si_flags;		/* Flags */
} Elf32_Syminfo_t;

typedef struct Elf4_Syminfo {
	Elf64_Half_t	si_boundto;		/* Entry index with additional flags */
	Elf64_Half_t	si_flags;		/* Flags */
} Elf64_Syminfo_t;

/* ELF Relocation Entry Structure.
 * ------------------------------------------------------------------------------------------------
 */

/* Relocation is the process of connecting symbolic references with symbolic definitions. For
 * example, when a program calls a function, the associated call instruction must transfer control
 * to the proper destination address at execution. In other words, relocatable files must have
 * information that describes how to modify their section contents, thus allowing executable and
 * shared object files to hold the right information for a process's program image. Relocation
 * entries are these data.
 */

typedef struct elf32_rel {
	Elf32_Address_t	r_offset;	/* Location at which to apply the relocation action */
	Elf32_Word_t		r_info;		/* Symbol table index and type of relocation */
} Elf32_Rel_t;

typedef struct elf32_rela {
	Elf32_Address_t	r_offset;	/* Location at which to apply the relocation action */
	Elf32_Word_t		r_info;		/* Symbol table index and type of relocation */
	Elf32_Sword_t		r_addend;	/* Constant addend used to compute value to be stored into the relocatable field */
} Elf32_Rela_t;

#define ELF32_R_SYM(_sym)			((_sym) >> 8)
#define ELF32_R_TYPE(_type)		((_type) & 0xff)
#define ELF32_R_INFO(_sym,_type)	((((unsigned long)(_sym)) << 8) | ((_type) & 0xff))

typedef struct elf64_rel {
	Elf64_Address_t	r_offset;	/* Location at which to apply the relocation action */
	Elf64_Xword_t		r_info;		/* Symbol table index and type of relocation */
} Elf64_Rel_t;

typedef struct elf64_rela {
	Elf64_Address_t	r_offset;	/* Location at which to apply the relocation action */
	Elf64_Xword_t		r_info;		/* Symbol table index and type of relocation */
	Elf64_Sxword_t		r_addend;	/* Constant addend used to compute value to be stored into the relocatable field */
} Elf64_Rela_t;

#define ELF64_R_SYM(_sym)			((_sym) >> 32)
#define ELF64_R_TYPE(_type)		((_type) & 0xffffffff)
#define ELF64_R_INFO(_sym,_type)	((((unsigned long)(_sym)) << 32) | ((_type) & 0xffffffff))

/* ELF Program Header Structure.
 * ------------------------------------------------------------------------------------------------
 */

/* An executable or shared object file's program header table is an array of structures, each
 * describing a segment or other information the system needs to prepare the program for
 * execution. An object file segment contains one or more sections. Program headers are
 * meaningful only for executable and shared object files. A file specifies its own program header
 * size with the ELF header's `e_phentsize' and `e_phnum' members.
 */

typedef struct elf32_phdr {
	Elf32_Word_t		p_type;		/* description of kind of segment */
	Elf32_Offset_t		p_offset;	/* the offset from the beginning of the file at which the first byte of the segment resides */
	Elf32_Address_t	p_vaddr;		/* the virtual address at which the first byte of the segment resides in memory */
	Elf32_Address_t	p_paddr;		/* the segment's physical address */
	Elf32_Word_t		p_filesz;	/* the number of bytes in the file image of the segment */
	Elf32_Word_t		p_memsz;		/* the number of bytes in the memory image of the segment */
	Elf32_Word_t		p_flags;		/* flags relevant to the segment */
	Elf32_Word_t		p_align;		/* the value to which the segments are aligned in memory and in the file */
} Elf32_Phdr_t;

typedef struct elf64_phdr {
	Elf64_Word_t		p_type;		/* description of kind of segment */
	Elf64_Word_t		p_flags;		/* flags relevant to the segment */
	Elf64_Offset_t		p_offset;	/* the offset from the beginning of the file at which the first byte of the segment resides */
	Elf64_Address_t	p_vaddr;		/* the virtual address at which the first byte of the segment resides in memory */
	Elf64_Address_t	p_paddr;		/* the segment's physical address */
	Elf64_Xword_t		p_filesz;	/* the number of bytes in the file image of the segment */
	Elf64_Xword_t		p_memsz;		/* the number of bytes in the memory image of the segment */
	Elf64_Xword_t		p_align;		/* the value to which the segments are aligned in memory and in the file */
} Elf64_Phdr_t;

/* Segment type (Elf32/64_Phdr.p_type) - These constants are for the segment types stored in the image headers */
#define PT_NULL		0		/* the array element is unused; other members' values are undefined */
#define PT_LOAD		1		/* a loadable segment, described by `p_filesz' and `p_memsz' */
#define PT_DYNAMIC	2		/* dynamic linking information */
#define PT_INTERP		3		/* the location and size of a null-terminated path name to invoke as an interpreter */
#define PT_NOTE		4		/* The location and size of auxiliary information */
#define PT_SHLIB		5		/* segment type is reserved but has unspecified semantics */
#define PT_PHDR		6		/* the location and size of the program header table itself (both in file and memory) */
#define PT_TLS			7		/* TLS initialisation image */
#define PT_LOPROC		0x70000000	/* lower bound for processor-specific semantics */
#define PT_HIPROC		0x7fffffff	/* upper bound for processor-specific semantics */
#define PT_LOOS		0x60000000UL	/* start of OS-specific range */
#define PT_HIOS		0x6FFFFFFFUL	/* end of OS-specific range */

#define PT_SUNW_UNWIND		0x6464E550UL	/* Solaris/amd64 stack unwind tables */
#define PT_GNU_EH_FRAME		0x6474E550UL	/* GCC generated .eh_frame_hdr segment */
#define PT_GNU_STACK			0x6474E551UL	/* Stack flags */
#define PT_GNU_RELRO			0x6474E552UL	/* Segment becomes read-only after relocation */
#define PT_SUNWBSS			0x6FFFFFFAUL	/* A Solaris .SUNW_bss section */
#define PT_SUNWSTACK			0x6FFFFFFBUL	/* A Solaris process stack */
#define PT_SUNWDTRACE		0x6FFFFFFCUL	/* Used by dtrace(1) */
#define PT_SUNWCAP			0x6FFFFFFDUL	/* Special hardware capability requirements */
#define PT_ARM_ARCHEXT		0x70000000UL	/* platform architecture compatibility information */
#define PT_ARM_EXIDX			0x70000001UL	/* exception unwind tables */
#define PT_MIPS_REGINFO		0x70000000UL	/* register usage information */
#define PT_MIPS_RTPROC		0x70000001UL	/* runtime procedure table */
#define PT_MIPS_OPTIONS		0x70000002UL	/* options segment */

#define PT_ARM_UNWIND	PT_ARM_EXIDX
#define PT_HISUNW			PT_HIOS
#define PT_LOSUNW			PT_SUNWBSS

/* Program header's section permissions. */
#define PF_X	0x1	/* Execute */
#define PF_W	0x2	/* Write */
#define PF_R	0x4	/* Read */
#define PF_MASKOS		0x0ff00000 /* OS-specific flags */
#define PF_MASKPROC	0xf0000000 /* Processor-specific flags */
#define PF_ARM_SB		0x10000000
#define PF_ARM_PI		0x20000000
#define PF_ARM_ABS	0x40000000

/* Dynamic Array Tags (The information needed to parse the dynamic section of an object file) */
#define DT_NULL			0	/* Marks end of dynamic array */
#define DT_NEEDED			1	/* Name of needed library (DT_STRTAB offset) */
#define DT_PLTRELSZ		2	/* Size, in bytes, of relocations in PLT */
#define DT_PLTGOT			3	/* Address of PLT and/or GOT */
#define DT_HASH			4	/* Address of symbol hash table */
#define DT_STRTAB			5	/* Address of string table */
#define DT_SYMTAB			6	/* Address of symbol table */
#define DT_RELA			7	/* Address of Rela relocation table */
#define DT_RELASZ			8	/* Size, in bytes, of DT_RELA table */
#define DT_RELAENT		9	/* Size, in bytes, of one DT_RELA entry */
#define DT_STRSZ			10	/* Size, in bytes, of DT_STRTAB table */
#define DT_SYMENT			11	/* Size, in bytes, of one DT_SYMTAB entry */
#define DT_INIT			12	/* Address of initialization function */
#define DT_FINI			13	/* Address of termination function */
#define DT_SONAME			14	/* Shared object name (DT_STRTAB offset) */
#define DT_RPATH			15	/* Library search path (DT_STRTAB offset) */
#define DT_SYMBOLIC		16	/* Start symbol search within local object */
#define DT_REL				17	/* Address of Rel relocation table */
#define DT_RELSZ			18	/* Size, in bytes, of DT_REL table */
#define DT_RELENT			19	/* Size, in bytes, of one DT_REL entry */
#define DT_PLTREL			20	/* Type of PLT relocation entries */
#define DT_DEBUG			21	/* Used for debugging; unspecified */
#define DT_TEXTREL		22	/* Relocations might modify non-writable seg */
#define DT_JMPREL			23	/* Address of relocations associated with PLT */
#define DT_BIND_NOW		24	/* Process all relocations at load-time */
#define DT_INIT_ARRAY	25	/* Address of initialization function array */
#define DT_FINI_ARRAY	26	/* Size, in bytes, of DT_INIT_ARRAY array */
#define DT_INIT_ARRAYSZ 27	/* Address of termination function array */
#define DT_FINI_ARRAYSZ 28	/* Size, in bytes, of DT_FINI_ARRAY array*/
#define DT_RUNPATH		29	/* overrides DT_RPATH */
#define DT_FLAGS			30	/* Encodes ORIGIN, SYMBOLIC, TEXTREL, BIND_NOW, STATIC_TLS */

/* Flags used with dynamic linking entries */
#define DF_ORIGIN			0x1
#define DF_SYMBOLIC		0x2
#define DF_TEXTREL		0x4
#define DF_BIND_NOW		0x8
#define DF_STATIC_TLS	0x10

/* Dynamic linking entry types */
#define DT_NULL									0
#define DT_NEEDED									1
#define DT_PLTRELSZ								2
#define DT_PLTGOT									3
#define DT_HASH									4
#define DT_STRTAB									5
#define DT_SYMTAB									6
#define DT_RELA									7
#define DT_RELASZ									8
#define DT_RELAENT								9
#define DT_STRSZ									10
#define DT_SYMENT									11
#define DT_INIT									12
#define DT_FINI									13
#define DT_SONAME									14
#define DT_RPATH									15
#define DT_SYMBOLIC								16
#define DT_REL										17
#define DT_RELSZ									18
#define DT_RELENT									19
#define DT_PLTREL									20
#define DT_DEBUG									21
#define DT_TEXTREL								22
#define DT_JMPREL									23
#define DT_BIND_NOW								24
#define DT_INIT_ARRAY							25
#define DT_FINI_ARRAY							26
#define DT_INIT_ARRAYSZ							27
#define DT_FINI_ARRAYSZ							28
#define DT_RUNPATH								29
#define DT_FLAGS									30
#define DT_ENCODING								32
#define DT_PREINIT_ARRAY						32
#define DT_PREINIT_ARRAYSZ						33
#define DT_MAXPOSTAGS							34
#define DT_LOOS									0x6000000DUL
#define DT_SUNW_AUXILIARY						0x6000000DUL
#define DT_SUNW_RTLDINF							0x6000000EUL
#define DT_SUNW_FILTER							0x6000000FUL
#define DT_SUNW_CAP								0x60000010UL
#define DT_HIOS									0x6FFFF000UL
#define DT_VALRNGLO								0x6FFFFD00UL
#define DT_GNU_PRELINKED						0x6FFFFDF5UL
#define DT_GNU_CONFLICTSZ						0x6FFFFDF6UL
#define DT_GNU_LIBLISTSZ						0x6FFFFDF7UL
#define DT_CHECKSUM								0x6FFFFDF8UL
#define DT_PLTPADSZ								0x6FFFFDF9UL
#define DT_MOVEENT								0x6FFFFDFAUL
#define DT_MOVESZ									0x6FFFFDFBUL
#define DT_FEATURE								0x6FFFFDFCUL
#define DT_POSFLAG_1								0x6FFFFDFDUL
#define DT_SYMINSZ								0x6FFFFDFEUL
#define DT_SYMINENT								0x6FFFFDFFUL
#define DT_VALRNGHI								0x6FFFFDFFUL
#define DT_ADDRRNGLO								0x6FFFFE00UL
#define DT_GNU_HASH								0x6FFFFEF5UL
#define DT_GNU_CONFLICT							0x6FFFFEF8UL
#define DT_GNU_LIBLIST							0x6FFFFEF9UL
#define DT_CONFIG									0x6FFFFEFAUL
#define DT_DEPAUDIT								0x6FFFFEFBUL
#define DT_AUDIT									0x6FFFFEFCUL
#define DT_PLTPAD									0x6FFFFEFDUL
#define DT_MOVETAB								0x6FFFFEFEUL
#define DT_SYMINFO								0x6FFFFEFFUL
#define DT_ADDRRNGHI								0x6FFFFEFFUL
#define DT_VERSYM									0x6FFFFFF0UL
#define DT_RELACOUNT								0x6FFFFFF9UL
#define DT_RELCOUNT								0x6FFFFFFAUL
#define DT_FLAGS_1								0x6FFFFFFBUL
#define DT_VERDEF									0x6FFFFFFCUL
#define DT_VERDEFNUM								0x6FFFFFFDUL
#define DT_VERNEED								0x6FFFFFFEUL
#define DT_VERNEEDNUM							0x6FFFFFFFUL
#define DT_LOPROC									0x70000000UL
#define DT_ARM_SYMTABSZ							0x70000001UL
#define DT_SPARC_REGISTER						0x70000001UL
#define DT_ARM_PREEMPTMAP						0x70000002UL
#define DT_MIPS_RLD_VERSION					0x70000001UL
#define DT_MIPS_TIME_STAMP						0x70000002UL
#define DT_MIPS_ICHECKSUM						0x70000003UL
#define DT_MIPS_IVERSION						0x70000004UL
#define DT_MIPS_FLAGS							0x70000005UL
#define DT_MIPS_BASE_ADDRESS					0x70000006UL
#define DT_MIPS_CONFLICT						0x70000008UL
#define DT_MIPS_LIBLIST							0x70000009UL
#define DT_MIPS_LOCAL_GOTNO					0x7000000AUL
#define DT_MIPS_CONFLICTNO						0x7000000BUL
#define DT_MIPS_LIBLISTNO						0x70000010UL
#define DT_MIPS_SYMTABNO						0x70000011UL
#define DT_MIPS_UNREFEXTNO						0x70000012UL
#define DT_MIPS_GOTSYM							0x70000013UL
#define DT_MIPS_HIPAGENO						0x70000014UL
#define DT_MIPS_RLD_MAP							0x70000016UL
#define DT_MIPS_DELTA_CLASS					0x70000017UL
#define DT_MIPS_DELTA_CLASS_NO				0x70000018UL
#define DT_MIPS_DELTA_INSTANCE				0x70000019UL
#define DT_MIPS_DELTA_INSTANCE_NO			0x7000001AUL
#define DT_MIPS_DELTA_RELOC					0x7000001BUL
#define DT_MIPS_DELTA_RELOC_NO				0x7000001CUL
#define DT_MIPS_DELTA_SYM						0x7000001DUL
#define DT_MIPS_DELTA_SYM_NO					0x7000001EUL
#define DT_MIPS_DELTA_CLASSSYM				0x70000020UL
#define DT_MIPS_DELTA_CLASSSYM_NO			0x70000021UL
#define DT_MIPS_CXX_FLAGS						0x70000022UL
#define DT_MIPS_PIXIE_INIT						0x70000023UL
#define DT_MIPS_SYMBOL_LIB						0x70000024UL
#define DT_MIPS_LOCALPAGE_GOTIDX				0x70000025UL
#define DT_MIPS_LOCAL_GOTIDX					0x70000026UL
#define DT_MIPS_HIDDEN_GOTIDX					0x70000027UL
#define DT_MIPS_PROTECTED_GOTIDX				0x70000028UL
#define DT_MIPS_OPTIONS							0x70000029UL
#define DT_MIPS_INTERFACE						0x7000002AUL
#define DT_MIPS_DYNSTR_ALIGN					0x7000002BUL
#define DT_MIPS_INTERFACE_SIZE				0x7000002CUL
#define DT_MIPS_RLD_TEXT_RESOLVE_ADDR		0x7000002DUL
#define DT_MIPS_PERF_SUFFIX					0x7000002EUL
#define DT_MIPS_COMPACT_SIZE					0x7000002FUL
#define DT_MIPS_GP_VALUE						0x70000030UL
#define DT_MIPS_AUX_DYNAMIC					0x70000031UL
#define DT_MIPS_PLTGOT							0x70000032UL
#define DT_MIPS_RLD_OBJ_UPDATE				0x70000033UL
#define DT_MIPS_RWPLT							0x70000034UL
#define DT_PPC_GOT								0x70000000UL
#define DT_PPC_TLSOPT							0x70000001UL
#define DT_PPC64_GLINK							0x70000000UL
#define DT_PPC64_OPD								0x70000001UL
#define DT_PPC64_OPDSZ							0x70000002UL
#define DT_PPC64_TLSOPT							0x70000003UL
#define DT_AUXILIARY								0x7FFFFFFDUL
#define DT_USED									0x7FFFFFFEUL
#define DT_FILTER									0x7FFFFFFFUL
#define DT_HIPROC									0x7FFFFFFFUL
#define DT_DEPRECATED_SPARC_REGISTER		DT_SPARC_REGISTER

/* Flags used in the executable header (elf32/64_hdr.e_flags) */
#define EF_ARM_RELEXEC				0x00000001UL
#define EF_ARM_HASENTRY				0x00000002UL
#define EF_ARM_SYMSARESORTED		0x00000004UL
#define EF_ARM_DYNSYMSUSESEGIDX	0x00000008UL
#define EF_ARM_MAPSYMSFIRST		0x00000010UL
#define EF_ARM_BE8					0x00800000UL
#define EF_ARM_LE8					0x00400000UL
#define EF_ARM_EABIMASK				0xFF000000UL
#define EF_ARM_EABI_UNKNOWN		0x00000000UL
#define EF_ARM_EABI_VER1			0x01000000UL
#define EF_ARM_EABI_VER2			0x02000000UL
#define EF_ARM_EABI_VER3			0x03000000UL
#define EF_ARM_EABI_VER4			0x04000000UL
#define EF_ARM_EABI_VER5			0x05000000UL
#define EF_ARM_INTERWORK			0x00000004UL
#define EF_ARM_APCS_26				0x00000008UL
#define EF_ARM_APCS_FLOAT			0x00000010UL
#define EF_ARM_PIC					0x00000020UL
#define EF_ARM_ALIGN8				0x00000040UL
#define EF_ARM_NEW_ABI				0x00000080UL
#define EF_ARM_OLD_ABI				0x00000100UL
#define EF_ARM_SOFT_FLOAT			0x00000200UL
#define EF_ARM_VFP_FLOAT			0x00000400UL
#define EF_ARM_MAVERICK_FLOAT		0x00000800UL
#define EF_MIPS_NOREORDER			0x00000001UL
#define EF_MIPS_PIC					0x00000002UL
#define EF_MIPS_CPIC					0x00000004UL
#define EF_MIPS_UCODE				0x00000010UL
#define EF_MIPS_ABI2					0x00000020UL
#define EF_MIPS_OPTIONS_FIRST		0x00000080UL
#define EF_MIPS_ABI					0x00007000UL
#define EF_MIPS_ARCH_ASE			0x0F000000UL
#define EF_MIPS_ARCH_ASE_MDMX		0x08000000UL
#define EF_MIPS_ARCH_ASE_M16		0x04000000UL
#define EF_MIPS_ARCH					0xF0000000UL
#define EF_PPC_EMB					0x80000000UL
#define EF_PPC_RELOCATABLE			0x00010000UL
#define EF_PPC_RELOCATABLE_LIB	0x00008000UL
#define EF_SPARC_EXT_MASK			0x00ffff00UL
#define EF_SPARC_32PLUS				0x00000100UL
#define EF_SPARC_SUN_US1			0x00000200UL
#define EF_SPARC_HAL_R1				0x00000400UL
#define EF_SPARC_SUN_US3			0x00000800UL
#define EF_SPARCV9_MM				0x00000003UL
#define EF_SPARCV9_TSO				0x00000000UL
#define EF_SPARCV9_PSO				0x00000001UL
#define EF_SPARCV9_RMO				0x00000002UL

/* Flags for section groups */
#define GRP_COMDAT 		0x1			/* COMDAT semantics */
#define GRP_MASKOS 		0x0ff00000	/* OS-specific flags */
#define GRP_MASKPROC 	0xf0000000	/* processor-specific flags */

/* Flags / mask for .gnu.versym sections. */
#define VERSYM_VERSION	0x7fff
#define VERSYM_HIDDEN	0x8000

/* Move entries.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf32_Move {
	Elf32_Xword_t	m_value;		/* Symbol value */
	Elf32_Word_t	m_info;		/* Size + index */
	Elf32_Word_t	m_poffset;	/* Symbol offset */
	Elf32_Half_t	m_repeat;	/* Repeat count */
	Elf32_Half_t	m_stride;	/* Stride information */
} Elf32_Move_t;

#define ELF32_M_SYM(_info)			((_info) >> 8)
#define ELF32_M_SIZE(_info)		((_info) & 0xff)
#define ELF32_M_INFO(_sym,_size)	(((_sym) << 8) + ((unsigned char)(_size)))

typedef struct Elf64_Move {
	Elf64_Xword_t	m_value;		/* Symbol value */
	Elf64_Xword_t	m_info;		/* Size + index */
	Elf64_Xword_t	m_poffset;	/* Symbol offset */
	Elf64_Word_t	m_repeat;	/* Repeat count */
	Elf64_Word_t	m_stride;	/* Stride information */
} Elf64_Move_t;

#define ELF64_M_SYM(_info)			((_info) >> 8)
#define ELF64_M_SIZE(_info)		((_info) & 0xff)
#define ELF64_M_INFO(_sym,_size)	(((_sym) << 8) + ((unsigned char)(_size)))

/* Hardware/software capabilities.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf32_Cap {
	Elf32_Word_t			c_tag;	/* entry tag value */
	union {
		Elf32_Address_t	c_ptr;	/* address (pointer) */
		Elf32_Word_t		c_val;	/* value */
	} c_un;
} Elf32_Cap_t;

typedef struct Elf64_Cap {
	Elf64_Xword_t			c_tag;	/* entry tag value */
	union {
		Elf64_Address_t	c_ptr;	/* address (pointer) */
		Elf64_Xword_t		c_val;	/* value */
	} c_un;
} Elf64_Cap_t;

/* Shared object information.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf32_Lib {
	Elf32_Word_t l_name;			/* The name of a shared object. */
	Elf32_Word_t l_time_stamp;	/* 32-bit timestamp. */
	Elf32_Word_t l_checksum;		/* Checksum of visible symbols, sizes. */
	Elf32_Word_t l_version;		/* Interface version string index. */
	Elf32_Word_t l_flags;			/* Flags (LL_*). */
} Elf32_Lib_t;

typedef struct Elf64_Lib {
	Elf64_Word_t l_name;			/* The name of a shared object. */
	Elf64_Word_t l_time_stamp;	/* 32-bit timestamp. */
	Elf64_Word_t l_checksum;		/* Checksum of visible symbols, sizes. */
	Elf64_Word_t l_version;		/* Interface version string index. */
	Elf64_Word_t l_flags;			/* Flags (LL_*). */
} Elf64_Lib_t;

#define LL_NONE				0		/* no flags */
#define LL_EXACT_MATCH		0x1	/* require an exact match */
#define LL_IGNORE_INT_VER	0x2	/* ignore version incompatibilities */
#define LL_REQUIRE_MINOR	0x4
#define LL_EXPORTS			0x8
#define LL_DELAY_LOAD		0x10
#define LL_DELTA				0x20

/* Note tags */
#define NT_ABI_TAG				1	/* Tag indicating the ABI */
#define NT_GNU_HWCAP				2	/* Hardware capabilities */
#define NT_GNU_BUILD_ID			3	/* Build id, set by ld(1) */
#define NT_GNU_GOLD_VERSION	4
#define NT_PRSTATUS				1	/* Process status */
#define NT_FPREGSET				2	/* Floating point information */
#define NT_PRPSINFO				3	/* Process information */
#define NT_AUXV					6	/* Auxiliary vector */
#define NT_PRXFPREG				0x46E62B7FUL
#define NT_PSTATUS				10	/* Linux process status */
#define NT_FPREGS					12	/* Linux floating point regset */
#define NT_PSINFO					13	/* Linux process information */
#define NT_LWPSTATUS				16	/* Linux lwpstatus_t type */
#define NT_LWPSINFO				17	/* Linux lwpinfo_t type */

/* Aliases for the ABI tag. */
#define NT_FREEBSD_ABI_TAG	NT_ABI_TAG
#define NT_GNU_ABI_TAG		NT_ABI_TAG
#define NT_NETBSD_IDENT		NT_ABI_TAG
#define NT_OPENBSD_IDENT	NT_ABI_TAG

/* Dynamic linking ELF Sections.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf32_dynamic {
	Elf32_Sword_t			d_tag;		/* entry tag value */
	union{
		Elf32_Sword_t		d_val;		/* value */
		Elf32_Address_t	d_ptr;		/* address (pointer) */
	} d_un;
} Elf32_Dyn_t;

typedef struct Elf64_dynamic {
	Elf64_Sxword_t			d_tag;		/* entry tag value */
	union {
		Elf64_Xword_t		d_val;		/* value */
		Elf64_Address_t	d_ptr;		/* address (pointer) */
	} d_un;
} Elf64_Dyn_t;

/* Note ELF Sections.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct elf32_note {
	Elf32_Word_t	n_namesz;	/* Name size */
	Elf32_Word_t	n_descsz;	/* Content size */
	Elf32_Word_t	n_type;		/* Content type */
} Elf32_Nhdr_t;

typedef struct elf64_note {
	Elf64_Word_t	n_namesz;	/* Name size */
	Elf64_Word_t	n_descsz;	/* Content size */
	Elf64_Word_t	n_type;		/* Content type */
} Elf64_Nhdr_t;

/* Symbol versioning structures.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf32_Verdaux {
	Elf32_Word_t	vda_name;	/* Index to name */
	Elf32_Word_t	vda_next;	/* Offset to next entry */
} Elf32_Verdaux_t;

typedef struct Elf32_Vernaux {
	Elf32_Word_t	vna_hash;	/* Hash value of dependency name */
	Elf32_Half_t	vna_flags;	/* Flags */
	Elf32_Half_t	vna_other;	/* Unused */
	Elf32_Word_t	vna_name;	/* Offset to dependency name */
	Elf32_Word_t	vna_next;	/* Offset to next vernaux entry */
} Elf32_Vernaux_t;

typedef struct Elf32_Verdef {
	Elf32_Half_t	vd_version;	/* Version information */
	Elf32_Half_t	vd_flags;	/* Flags */
	Elf32_Half_t	vd_ndx;		/* Index into the versym section */
	Elf32_Half_t	vd_cnt;		/* Number of aux entries */
	Elf32_Word_t	vd_hash;		/* Hash value of name */
	Elf32_Word_t	vd_aux;		/* Offset to aux entries */
	Elf32_Word_t	vd_next;		/* Offset to next version definition */
} Elf32_Verdef_t;

typedef struct Elf32_Verneed {
	Elf32_Half_t	vn_version;		/* Version number */
	Elf32_Half_t	vn_cnt;			/* Number of aux entries */
	Elf32_Word_t	vn_file;			/* Offset of associated file name */
	Elf32_Word_t	vn_aux;			/* Offset of vernaux array */
	Elf32_Word_t	vn_next;			/* Offset of next verneed entry */
} Elf32_Verneed_t;

typedef Elf32_Half_t	Elf32_Versym_t;

typedef struct Elf64_Verdaux {
	Elf64_Word_t	vda_name;	/* Index to name. */
	Elf64_Word_t	vda_next;	/* Offset to next entry. */
} Elf64_Verdaux_t;

typedef struct Elf64_Vernaux {
	Elf64_Word_t	vna_hash;	/* Hash value of dependency name */
	Elf64_Half_t	vna_flags;	/* Flags */
	Elf64_Half_t	vna_other;	/* Unused */
	Elf64_Word_t	vna_name;	/* Offset to dependency name */
	Elf64_Word_t	vna_next;	/* Offset to next vernaux entry */
} Elf64_Vernaux_t;

typedef struct Elf64_Verdef {
	Elf64_Half_t	vd_version;		/* Version information */
	Elf64_Half_t	vd_flags;		/* Flags */
	Elf64_Half_t	vd_ndx;			/* Index into the versym section */
	Elf64_Half_t	vd_cnt;			/* Number of aux entries */
	Elf64_Word_t	vd_hash;			/* Hash value of name */
	Elf64_Word_t	vd_aux;			/* Offset to aux entries */
	Elf64_Word_t	vd_next;			/* Offset to next version definition */
} Elf64_Verdef_t;

typedef struct Elf64_Verneed {
	Elf64_Half_t	vn_version;		/* Version number */
	Elf64_Half_t	vn_cnt;			/* Number of aux entries */
	Elf64_Word_t	vn_file;			/* Offset of associated file name */
	Elf64_Word_t	vn_aux;			/* Offset of vernaux array */
	Elf64_Word_t	vn_next;			/* Offset of next verneed entry */
} Elf64_Verneed_t;

typedef Elf64_Half_t	Elf64_Versym_t;

/* ELF register info descriptor.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf32_RegInfo {
	Elf32_Word_t		ri_gprmask;		/* Mask of general register used */
	Elf32_Word_t		ri_cprmask[4];	/* Mask of coprocessor register used */
	Elf32_Address_t	ri_gp_value;	/* GP register value */
} Elf32_RegInfo_t;

typedef struct Elf64_RegInfo {
	Elf64_Word_t		ri_gprmask;		/* Mask of general register used */
	Elf64_Word_t		ri_pad;			/* Padding */
	Elf64_Word_t		ri_cprmask[4];	/* Mask of coprocessor register used */
	Elf64_Address_t	ri_gp_value;	/* GP register value */
} Elf64_RegInfo_t;

/* Special ELF Sections.
 * ------------------------------------------------------------------------------------------------
 */

typedef struct Elf32_Conflict {
	Elf32_Address_t	c_index;
} Elf32_Conflict_t;

typedef struct Elf64_Conflict {
	Elf64_Address_t	c_index;
} Elf64_Conflict_t;

typedef struct Elf_Options {
	Elf64_Byte_t	kind;		/* Type of options */
	Elf64_Byte_t	size;		/* Size of option descriptor */
	Elf64_Half_t	section;	/* Index of section affected */
	Elf64_Word_t	info;		/* Kind-specific information */
} Elf_Options_t;

/*
 * The header for GNU-style hash sections.
 */

typedef struct Elf_GNU_Hash_Header {
	uint32_t	gh_nbuckets;	/* Number of hash buckets */
	uint32_t	gh_symndx;		/* First visible symbol in .dynsym */
	uint32_t	gh_maskwords;	/* #maskwords used in bloom filter */
	uint32_t	gh_shift2;		/* Bloom filter shift count */
} Elf_GNU_Hash_Header_t;

#if ELF_SIZE == ELF_SIZE_32BIT
typedef Elf32_Ehdr_t 	Elf_Ehdr_t;
typedef Elf32_Phdr_t 	Elf_Phdr_t;
typedef Elf32_Shdr_t		Elf_Shdr_t;
typedef Elf32_Dyn_t		Elf_Dyn_t;
typedef Elf32_Rel_t		Elf_Rel_t;
typedef Elf32_Rela_t 	Elf_Rela_t;
typedef Elf32_Sym_t		Elf_Sym_t;
typedef Elf32_Nhdr_t		Elf_Nhdr_t;
typedef Elf32_Nhdr_t_	Elf_Note_t;
typedef Elf32_Move_t		Elf_Move_t;
typedef Elf32_Versym_t	Elf_Versym;
typedef Elf32_Cap_t		Elf_Cap_t;
typedef Elf32_Verdaux_t	Elf_Verdaux_t;
typedef Elf32_Vernaux_t	Elf_Vernaux_t;
typedef Elf32_Verdef_t	Elf_Verdef_t;
typedef Elf32_Verneed_t	Elf_Verneed_t;
#define ELF_CLASS						EI_CLASS_ELFCLASS32
#define ELF_ST_BIND(_info)			ELF32_ST_BIND(_info)
#define ELF_ST_TYPE(_info)			ELF32_ST_TYPE(_info)
#define ELF_ST_INFO(_bind,_type)	ELF32_ST_INFO(_bind,_type)
#define ELF_ST_VISIBILITY(_o)		ELF32_ST_VISIBILITY(_o)
#define ELF_R_SYM(_sym)				ELF32_R_SYM(_sym)
#define ELF_R_TYPE(_type)			ELF32_R_TYPE(_type)
#define ELF_M_SYM(_info)			ELF32_M_SYM(_info)
#define ELF_M_SIZE(_info)			ELF32_M_SIZE(_info)
#define ELF_M_INFO(_sym,_size)	ELF32_M_INFO(_sym,_size)
#else /* ELF_SIZE == ELF_SIZE_64BIT */
typedef Elf64_Ehdr_t 	Elf_Ehdr_t;
typedef Elf64_Phdr_t 	Elf_Phdr_t;
typedef Elf64_Shdr_t		Elf_Shdr_t;
typedef Elf64_Dyn_t		Elf_Dyn_t;
typedef Elf64_Rel_t		Elf_Rel_t;
typedef Elf64_Rela_t 	Elf_Rela_t;
typedef Elf64_Sym_t		Elf_Sym_t;
typedef Elf64_Nhdr_t		Elf_Nhdr_t;
typedef Elf64_Nhdr_t		Elf_Note_t;
typedef Elf64_Move_t		Elf_Move_t;
typedef Elf64_Versym_t	Elf_Versym;
typedef Elf64_Cap_t		Elf_Cap_t;
typedef Elf64_Verdaux_t	Elf_Verdaux_t;
typedef Elf64_Vernaux_t	Elf_Vernaux_t;
typedef Elf64_Verdef_t	Elf_Verdef_t;
typedef Elf64_Verneed_t	Elf_Verneed_t;
#define ELF_CLASS						EI_CLASS_ELFCLASS64
#define ELF_ST_BIND(_info)			ELF64_ST_BIND(_info)
#define ELF_ST_TYPE(_info)			ELF64_ST_TYPE(_info)
#define ELF_ST_INFO(_bind,_type)	ELF64_ST_INFO(_bind,_type)
#define ELF_ST_VISIBILITY(_o)		ELF64_ST_VISIBILITY(_o)
#define ELF_R_SYM(_sym)				ELF64_R_SYM(_sym)
#define ELF_R_TYPE(_type)			ELF64_R_TYPE(_type)
#define ELF_M_SYM(_info)			ELF64_M_SYM(_info)
#define ELF_M_SIZE(_info)			ELF64_M_SIZE(_info)
#define ELF_M_INFO(_sym,_size)	ELF64_M_INFO(_sym,_size)
#endif /* __ARCH32_BIT__ / __ARCH_64BIT__ */

#define ELFCLASSNONE	EI_CLASS_ELFCLASSNONE
#define ELFCLASS32	EI_CLASS_ELFCLASS32
#define ELFCLASS64	EI_CLASS_ELFCLASS64

#define ELFDATANONE	EI_DATA_ELFDATANONE
#define ELFDATA2LSB	EI_DATA_ELFDATA2LSB
#define ELFDATA2MSB	EI_DATA_ELFDATA2MSB

/* 32bit variants */

typedef Elf32_Address_t		Elf32_Addr;		/* Program address */
typedef Elf32_Byte_t			Elf32_Byte;		/* Unsigned tiny integer */
typedef Elf32_Half_t			Elf32_Half;		/* Unsigned medium integer */
typedef Elf32_Offset_t		Elf32_Off;		/* File offset */
typedef Elf32_Section_t		Elf32_Section;	/* Section index */
typedef Elf32_Section_t		Elf32_Section;	/* Section index */
typedef Elf32_Sword_t		Elf32_Sword;	/* Signed integer */
typedef Elf32_Word_t			Elf32_Word;		/* Unsigned integer */
typedef Elf32_Lword_t		Elf32_Lword;	/* Unsigned long integer */

typedef Elf32_Ehdr_t			Elf32_Ehdr;
typedef Elf32_Phdr_t			Elf32_Phdr;
typedef Elf32_Shdr_t			Elf32_Shdr;
typedef Elf32_Nhdr_t			Elf32_Nhdr;
typedef Elf32_Sym_t			Elf32_Sym;
typedef Elf32_Syminfo_t		Elf32_Syminfo;
typedef Elf32_Rel_t			Elf32_Rel;
typedef Elf32_Rela_t			Elf32_Rela;
typedef Elf32_Dyn_t			Elf32_Dyn;
typedef Elf32_Lib_t			Elf32_Lib;
typedef Elf32_Cap_t			Elf32_Cap;
typedef Elf32_Move_t			Elf32_Move;
typedef Elf32_Verdef_t		Elf32_Verdef;
typedef Elf32_Verneed_t		Elf32_Verneed;
typedef Elf32_Verdaux_t		Elf32_Verdaux;
typedef Elf32_Vernaux_t		Elf32_Vernaux;

/* 64bit variants */

typedef Elf64_Address_t		Elf64_Addr;			/* Program address */
typedef Elf64_Byte_t			Elf64_Byte;			/* Unsigned tiny integer */
typedef Elf64_Half_t			Elf64_Half;			/* Unsigned medium integer */
typedef Elf64_Offset_t		Elf64_Off;			/* File offset */
typedef Elf64_Section_t		Elf64_Section_t;	/* Section index */
typedef Elf64_Sword_t		Elf64_Sword;		/* Signed integer */
typedef Elf64_Word_t			Elf64_Word;			/* Unsigned integer */
typedef Elf64_Lword_t		Elf64_Lword;		/* Unsigned long integer */
typedef Elf64_Xword_t		Elf64_Xword;		/* Unsigned long integer */
typedef Elf64_Sxword_t		Elf64_Sxword;		/* Signed long integer */

typedef Elf64_Ehdr_t			Elf64_Ehdr;
typedef Elf64_Phdr_t			Elf64_Phdr;
typedef Elf64_Shdr_t			Elf64_Shdr;
typedef Elf64_Nhdr_t			Elf64_Nhdr;
typedef Elf64_Sym_t			Elf64_Sym;
typedef Elf64_Syminfo_t		Elf64_Syminfo;
typedef Elf64_Rel_t			Elf64_Rel;
typedef Elf64_Rela_t			Elf64_Rela;
typedef Elf64_Dyn_t			Elf64_Dyn;
typedef Elf64_Lib_t			Elf64_Lib;
typedef Elf64_Cap_t			Elf64_Cap;
typedef Elf64_Move_t			Elf64_Move;
typedef Elf64_Verdef_t		Elf64_Verdef;
typedef Elf64_Verneed_t		Elf64_Verneed;
typedef Elf64_Verdaux_t		Elf64_Verdaux;
typedef Elf64_Vernaux_t		Elf64_Vernaux;

typedef Elf_Note_t				Elf_Note;
typedef Elf_GNU_Hash_Header_t	Elf_GNU_Hash_Header;

/**
 ** Relocation types.
 **/

#define R_386_NONE			0
#define R_386_32				1
#define R_386_PC32			2
#define R_386_GOT32			3
#define R_386_PLT32			4
#define R_386_COPY			5
#define R_386_GLOB_DAT		6
#define R_386_JUMP_SLOT		7
#define R_386_RELATIVE		8
#define R_386_GOTOFF			9
#define R_386_GOTPC			10
#define R_386_32PLT			11
#define R_386_16				20
#define R_386_PC16			21
#define R_386_8				22
#define R_386_PC8				23

#define R_AARCH64_ABS64		257
#define R_AARCH64_ABS32		258

/*
 * These are the symbols used in the Sun ``Linkers and Loaders
 * Guide'', Document No: 817-1984-17.  See the X86_64 relocations list
 * below for the spellings used in the ELF specification.
 */
#define R_AMD64_NONE		0
#define R_AMD64_64		1
#define R_AMD64_PC32		2
#define R_AMD64_GOT32		3
#define R_AMD64_PLT32		4
#define R_AMD64_COPY		5
#define R_AMD64_GLOB_DAT		6
#define R_AMD64_JUMP_SLOT		7
#define R_AMD64_RELATIVE		8
#define R_AMD64_GOTPCREL		9
#define R_AMD64_32		10
#define R_AMD64_32S		11
#define R_AMD64_16		12
#define R_AMD64_PC16		13
#define R_AMD64_8		14
#define R_AMD64_PC8		15
#define R_AMD64_PC64		24
#define R_AMD64_GOTOFF64		25
#define R_AMD64_GOTPC32		26

/*
 * Relocation definitions from the ARM ELF ABI, version "ARM IHI
 * 0044E" released on 30th November 2012.
 */
#define R_ARM_NONE		0
#define R_ARM_PC24		1
#define R_ARM_ABS32		2
#define R_ARM_REL32		3
#define R_ARM_LDR_PC_G0		4
#define R_ARM_ABS16		5
#define R_ARM_ABS12		6
#define R_ARM_THM_ABS5		7
#define R_ARM_ABS8		8
#define R_ARM_SBREL32		9
#define R_ARM_THM_CALL		10
#define R_ARM_THM_PC8		11
#define R_ARM_BREL_ADJ		12
#define R_ARM_SWI24		13
#define R_ARM_TLS_DESC		13
#define R_ARM_THM_SWI8		14
#define R_ARM_XPC25		15
#define R_ARM_THM_XPC22		16
#define R_ARM_TLS_DTPMOD32		17
#define R_ARM_TLS_DTPOFF32		18
#define R_ARM_TLS_TPOFF32		19
#define R_ARM_COPY		20
#define R_ARM_GLOB_DAT		21
#define R_ARM_JUMP_SLOT		22
#define R_ARM_RELATIVE		23
#define R_ARM_GOTOFF32		24
#define R_ARM_BASE_PREL		25
#define R_ARM_GOT_BREL		26
#define R_ARM_PLT32		27
#define R_ARM_CALL		28
#define R_ARM_JUMP24		29
#define R_ARM_THM_JUMP24		30
#define R_ARM_BASE_ABS		31
#define R_ARM_ALU_PCREL_7_0		32
#define R_ARM_ALU_PCREL_15_8		33
#define R_ARM_ALU_PCREL_23_15		34
#define R_ARM_LDR_SBREL_11_0_NC		35
#define R_ARM_ALU_SBREL_19_12_NC		36
#define R_ARM_ALU_SBREL_27_20_CK		37
#define R_ARM_TARGET1		38
#define R_ARM_SBREL31		39
#define R_ARM_V4BX		40
#define R_ARM_TARGET2		41
#define R_ARM_PREL31		42
#define R_ARM_MOVW_ABS_NC		43
#define R_ARM_MOVT_ABS		44
#define R_ARM_MOVW_PREL_NC		45
#define R_ARM_MOVT_PREL		46
#define R_ARM_THM_MOVW_ABS_NC		47
#define R_ARM_THM_MOVT_ABS		48
#define R_ARM_THM_MOVW_PREL_NC		49
#define R_ARM_THM_MOVT_PREL		50
#define R_ARM_THM_JUMP19		51
#define R_ARM_THM_JUMP6		52
#define R_ARM_THM_ALU_PREL_11_0		53
#define R_ARM_THM_PC12		54
#define R_ARM_ABS32_NOI		55
#define R_ARM_REL32_NOI		56
#define R_ARM_ALU_PC_G0_NC		57
#define R_ARM_ALU_PC_G0		58
#define R_ARM_ALU_PC_G1_NC		59
#define R_ARM_ALU_PC_G1		60
#define R_ARM_ALU_PC_G2		61
#define R_ARM_LDR_PC_G1		62
#define R_ARM_LDR_PC_G2		63
#define R_ARM_LDRS_PC_G0		64
#define R_ARM_LDRS_PC_G1		65
#define R_ARM_LDRS_PC_G2		66
#define R_ARM_LDC_PC_G0		67
#define R_ARM_LDC_PC_G1		68
#define R_ARM_LDC_PC_G2		69
#define R_ARM_ALU_SB_G0_NC		70
#define R_ARM_ALU_SB_G0		71
#define R_ARM_ALU_SB_G1_NC		72
#define R_ARM_ALU_SB_G1		73
#define R_ARM_ALU_SB_G2		74
#define R_ARM_LDR_SB_G0		75
#define R_ARM_LDR_SB_G1		76
#define R_ARM_LDR_SB_G2		77
#define R_ARM_LDRS_SB_G0		78
#define R_ARM_LDRS_SB_G1		79
#define R_ARM_LDRS_SB_G2		80
#define R_ARM_LDC_SB_G0		81
#define R_ARM_LDC_SB_G1		82
#define R_ARM_LDC_SB_G2		83
#define R_ARM_MOVW_BREL_NC		84
#define R_ARM_MOVT_BREL		85
#define R_ARM_MOVW_BREL		86
#define R_ARM_THM_MOVW_BREL_NC		87
#define R_ARM_THM_MOVT_BREL		88
#define R_ARM_THM_MOVW_BREL		89
#define R_ARM_TLS_GOTDESC		90
#define R_ARM_TLS_CALL		91
#define R_ARM_TLS_DESCSEQ		92
#define R_ARM_THM_TLS_CALL		93
#define R_ARM_PLT32_ABS		94
#define R_ARM_GOT_ABS		95
#define R_ARM_GOT_PREL		96
#define R_ARM_GOT_BREL12		97
#define R_ARM_GOTOFF12		98
#define R_ARM_GOTRELAX		99
#define R_ARM_GNU_VTENTRY		100
#define R_ARM_GNU_VTINHERIT		101
#define R_ARM_THM_JUMP11		102
#define R_ARM_THM_JUMP8		103
#define R_ARM_TLS_GD32		104
#define R_ARM_TLS_LDM32		105
#define R_ARM_TLS_LDO32		106
#define R_ARM_TLS_IE32		107
#define R_ARM_TLS_LE32		108
#define R_ARM_TLS_LDO12		109
#define R_ARM_TLS_LE12		110
#define R_ARM_TLS_IE12GP		111
#define R_ARM_PRIVATE_0		112
#define R_ARM_PRIVATE_1		113
#define R_ARM_PRIVATE_2		114
#define R_ARM_PRIVATE_3		115
#define R_ARM_PRIVATE_4		116
#define R_ARM_PRIVATE_5		117
#define R_ARM_PRIVATE_6		118
#define R_ARM_PRIVATE_7		119
#define R_ARM_PRIVATE_8		120
#define R_ARM_PRIVATE_9		121
#define R_ARM_PRIVATE_10		122
#define R_ARM_PRIVATE_11		123
#define R_ARM_PRIVATE_12		124
#define R_ARM_PRIVATE_13		125
#define R_ARM_PRIVATE_14		126
#define R_ARM_PRIVATE_15		127
#define R_ARM_ME_TOO		128
#define R_ARM_THM_TLS_DESCSEQ16		129
#define R_ARM_THM_TLS_DESCSEQ32		130
#define R_ARM_THM_GOT_BREL12		131
#define R_ARM_IRELATIVE		140

#define R_IA_64_NONE		0
#define R_IA_64_IMM14		0x21
#define R_IA_64_IMM22		0x22
#define R_IA_64_IMM64		0x23
#define R_IA_64_DIR32MSB		0x24
#define R_IA_64_DIR32LSB		0x25
#define R_IA_64_DIR64MSB		0x26
#define R_IA_64_DIR64LSB		0x27
#define R_IA_64_GPREL22		0x2a
#define R_IA_64_GPREL64I		0x2b
#define R_IA_64_GPREL32MSB		0x2c
#define R_IA_64_GPREL32LSB		0x2d
#define R_IA_64_GPREL64MSB		0x2e
#define R_IA_64_GPREL64LSB		0x2f
#define R_IA_64_LTOFF22		0x32
#define R_IA_64_LTOFF64I		0x33
#define R_IA_64_PLTOFF22		0x3a
#define R_IA_64_PLTOFF64I		0x3b
#define R_IA_64_PLTOFF64MSB		0x3e
#define R_IA_64_PLTOFF64LSB		0x3f
#define R_IA_64_FPTR64I		0x43
#define R_IA_64_FPTR32MSB		0x44
#define R_IA_64_FPTR32LSB		0x45
#define R_IA_64_FPTR64MSB		0x46
#define R_IA_64_FPTR64LSB		0x47
#define R_IA_64_PCREL60B		0x48
#define R_IA_64_PCREL21B		0x49
#define R_IA_64_PCREL21M		0x4a
#define R_IA_64_PCREL21F		0x4b
#define R_IA_64_PCREL32MSB		0x4c
#define R_IA_64_PCREL32LSB		0x4d
#define R_IA_64_PCREL64MSB		0x4e
#define R_IA_64_PCREL64LSB		0x4f
#define R_IA_64_LTOFF_FPTR22		0x52
#define R_IA_64_LTOFF_FPTR64I		0x53
#define R_IA_64_LTOFF_FPTR32MSB		0x54
#define R_IA_64_LTOFF_FPTR32LSB		0x55
#define R_IA_64_LTOFF_FPTR64MSB		0x56
#define R_IA_64_LTOFF_FPTR64LSB		0x57
#define R_IA_64_SEGREL32MSB		0x5c
#define R_IA_64_SEGREL32LSB		0x5d
#define R_IA_64_SEGREL64MSB		0x5e
#define R_IA_64_SEGREL64LSB		0x5f
#define R_IA_64_SECREL32MSB		0x64
#define R_IA_64_SECREL32LSB		0x65
#define R_IA_64_SECREL64MSB		0x66
#define R_IA_64_SECREL64LSB		0x67
#define R_IA_64_REL32MSB		0x6c
#define R_IA_64_REL32LSB		0x6d
#define R_IA_64_REL64MSB		0x6e
#define R_IA_64_REL64LSB		0x6f
#define R_IA_64_LTV32MSB		0x74
#define R_IA_64_LTV32LSB		0x75
#define R_IA_64_LTV64MSB		0x76
#define R_IA_64_LTV64LSB		0x77
#define R_IA_64_PCREL21BI		0x79
#define R_IA_64_PCREL22		0x7A
#define R_IA_64_PCREL64I		0x7B
#define R_IA_64_IPLTMSB		0x80
#define R_IA_64_IPLTLSB		0x81
#define R_IA_64_SUB		0x85
#define R_IA_64_LTOFF22X		0x86
#define R_IA_64_LDXMOV		0x87
#define R_IA_64_TPREL14		0x91
#define R_IA_64_TPREL22		0x92
#define R_IA_64_TPREL64I		0x93
#define R_IA_64_TPREL64MSB		0x96
#define R_IA_64_TPREL64LSB		0x97
#define R_IA_64_LTOFF_TPREL22		0x9A
#define R_IA_64_DTPMOD64MSB		0xA6
#define R_IA_64_DTPMOD64LSB		0xA7
#define R_IA_64_LTOFF_DTPMOD22		0xAA
#define R_IA_64_DTPREL14		0xB1
#define R_IA_64_DTPREL22		0xB2
#define R_IA_64_DTPREL64I		0xB3
#define R_IA_64_DTPREL32MSB		0xB4
#define R_IA_64_DTPREL32LSB		0xB5
#define R_IA_64_DTPREL64MSB		0xB6
#define R_IA_64_DTPREL64LSB		0xB7
#define R_IA_64_LTOFF_DTPREL22		0xBA

#define R_MIPS_NONE		0
#define R_MIPS_16		1
#define R_MIPS_32		2
#define R_MIPS_REL32		3
#define R_MIPS_26		4
#define R_MIPS_HI16		5
#define R_MIPS_LO16		6
#define R_MIPS_GPREL16		7
#define R_MIPS_LITERAL		8
#define R_MIPS_GOT16		9
#define R_MIPS_PC16		10
#define R_MIPS_CALL16		11
#define R_MIPS_GPREL32		12
#define R_MIPS_64		18
#define R_MIPS_GOTHI16		21
#define R_MIPS_GOTLO16		22
#define R_MIPS_CALLHI16		30
#define R_MIPS_CALLLO16		31
#define R_MIPS_TLS_DTPMOD32		38
#define R_MIPS_TLS_DTPREL32		39
#define R_MIPS_TLS_DTPMOD64		40
#define R_MIPS_TLS_DTPREL64		41
#define R_MIPS_TLS_GD		42
#define R_MIPS_TLS_LDM		43
#define R_MIPS_TLS_DTPREL_HI16		44
#define R_MIPS_TLS_DTPREL_LO16		45
#define R_MIPS_TLS_GOTTPREL		46
#define R_MIPS_TLS_TPREL32		47
#define R_MIPS_TLS_TPREL64		48
#define R_MIPS_TLS_TPREL_HI16		49
#define R_MIPS_TLS_TPREL_LO16		50

#define R_PPC_NONE		0
#define R_PPC_ADDR32		1
#define R_PPC_ADDR24		2
#define R_PPC_ADDR16		3
#define R_PPC_ADDR16_LO		4
#define R_PPC_ADDR16_HI		5
#define R_PPC_ADDR16_HA		6
#define R_PPC_ADDR14		7
#define R_PPC_ADDR14_BRTAKEN		8
#define R_PPC_ADDR14_BRNTAKEN		9
#define R_PPC_REL24		10
#define R_PPC_REL14		11
#define R_PPC_REL14_BRTAKEN		12
#define R_PPC_REL14_BRNTAKEN		13
#define R_PPC_GOT16		14
#define R_PPC_GOT16_LO		15
#define R_PPC_GOT16_HI		16
#define R_PPC_GOT16_HA		17
#define R_PPC_PLTREL24		18
#define R_PPC_COPY		19
#define R_PPC_GLOB_DAT		20
#define R_PPC_JMP_SLOT		21
#define R_PPC_RELATIVE		22
#define R_PPC_LOCAL24PC		23
#define R_PPC_UADDR32		24
#define R_PPC_UADDR16		25
#define R_PPC_REL32		26
#define R_PPC_PLT32		27
#define R_PPC_PLTREL32		28
#define R_PPC_PLT16_LO		29
#define R_PPC_PLT16_HI		30
#define R_PPC_PLT16_HA		31
#define R_PPC_SDAREL16		32
#define R_PPC_SECTOFF		33
#define R_PPC_SECTOFF_LO		34
#define R_PPC_SECTOFF_HI		35
#define R_PPC_SECTOFF_HA		36
#define R_PPC_ADDR30		37
#define R_PPC_TLS		67
#define R_PPC_DTPMOD32		68
#define R_PPC_TPREL16		69
#define R_PPC_TPREL16_LO		70
#define R_PPC_TPREL16_HI		71
#define R_PPC_TPREL16_HA		72
#define R_PPC_TPREL32		73
#define R_PPC_DTPREL16		74
#define R_PPC_DTPREL16_LO		75
#define R_PPC_DTPREL16_HI		76
#define R_PPC_DTPREL16_HA		77
#define R_PPC_DTPREL32		78
#define R_PPC_GOT_TLSGD16		79
#define R_PPC_GOT_TLSGD16_LO		80
#define R_PPC_GOT_TLSGD16_HI		81
#define R_PPC_GOT_TLSGD16_HA		82
#define R_PPC_GOT_TLSLD16		83
#define R_PPC_GOT_TLSLD16_LO		84
#define R_PPC_GOT_TLSLD16_HI		85
#define R_PPC_GOT_TLSLD16_HA		86
#define R_PPC_GOT_TPREL16		87
#define R_PPC_GOT_TPREL16_LO		88
#define R_PPC_GOT_TPREL16_HI		89
#define R_PPC_GOT_TPREL16_HA		90
#define R_PPC_GOT_DTPREL16		91
#define R_PPC_GOT_DTPREL16_LO		92
#define R_PPC_GOT_DTPREL16_HI		93
#define R_PPC_GOT_DTPREL16_HA		94
#define R_PPC_TLSGD		95
#define R_PPC_TLSLD		96
#define R_PPC_EMB_NADDR32		101
#define R_PPC_EMB_NADDR16		102
#define R_PPC_EMB_NADDR16_LO		103
#define R_PPC_EMB_NADDR16_HI		104
#define R_PPC_EMB_NADDR16_HA		105
#define R_PPC_EMB_SDAI16		106
#define R_PPC_EMB_SDA2I16		107
#define R_PPC_EMB_SDA2REL		108
#define R_PPC_EMB_SDA21		109
#define R_PPC_EMB_MRKREF		110
#define R_PPC_EMB_RELSEC16		111
#define R_PPC_EMB_RELST_LO		112
#define R_PPC_EMB_RELST_HI		113
#define R_PPC_EMB_RELST_HA		114
#define R_PPC_EMB_BIT_FLD		115
#define R_PPC_EMB_RELSDA		116

#define R_PPC64_NONE		0
#define R_PPC64_ADDR32		1
#define R_PPC64_ADDR24		2
#define R_PPC64_ADDR16		3
#define R_PPC64_ADDR16_LO		4
#define R_PPC64_ADDR16_HI		5
#define R_PPC64_ADDR16_HA		6
#define R_PPC64_ADDR14		7
#define R_PPC64_ADDR14_BRTAKEN		8
#define R_PPC64_ADDR14_BRNTAKEN		9
#define R_PPC64_REL24		10
#define R_PPC64_REL14		11
#define R_PPC64_REL14_BRTAKEN		12
#define R_PPC64_REL14_BRNTAKEN		13
#define R_PPC64_GOT16		14
#define R_PPC64_GOT16_LO		15
#define R_PPC64_GOT16_HI		16
#define R_PPC64_GOT16_HA		17
#define R_PPC64_COPY		19
#define R_PPC64_GLOB_DAT		20
#define R_PPC64_JMP_SLOT		21
#define R_PPC64_RELATIVE		22
#define R_PPC64_UADDR32		24
#define R_PPC64_UADDR16		25
#define R_PPC64_REL32		26
#define R_PPC64_PLT32		27
#define R_PPC64_PLTREL32		28
#define R_PPC64_PLT16_LO		29
#define R_PPC64_PLT16_HI		30
#define R_PPC64_PLT16_HA		31
#define R_PPC64_SECTOFF		33
#define R_PPC64_SECTOFF_LO		34
#define R_PPC64_SECTOFF_HI		35
#define R_PPC64_SECTOFF_HA		36
#define R_PPC64_ADDR30		37
#define R_PPC64_ADDR64		38
#define R_PPC64_ADDR16_HIGHER		39
#define R_PPC64_ADDR16_HIGHERA		40
#define R_PPC64_ADDR16_HIGHEST		41
#define R_PPC64_ADDR16_HIGHESTA		42
#define R_PPC64_UADDR64		43
#define R_PPC64_REL64		44
#define R_PPC64_PLT64		45
#define R_PPC64_PLTREL64		46
#define R_PPC64_TOC16		47
#define R_PPC64_TOC16_LO		48
#define R_PPC64_TOC16_HI		49
#define R_PPC64_TOC16_HA		50
#define R_PPC64_TOC		51
#define R_PPC64_PLTGOT16		52
#define R_PPC64_PLTGOT16_LO		53
#define R_PPC64_PLTGOT16_HI		54
#define R_PPC64_PLTGOT16_HA		55
#define R_PPC64_ADDR16_DS		56
#define R_PPC64_ADDR16_LO_DS		57
#define R_PPC64_GOT16_DS		58
#define R_PPC64_GOT16_LO_DS		59
#define R_PPC64_PLT16_LO_DS		60
#define R_PPC64_SECTOFF_DS		61
#define R_PPC64_SECTOFF_LO_DS		62
#define R_PPC64_TOC16_DS		63
#define R_PPC64_TOC16_LO_DS		64
#define R_PPC64_PLTGOT16_DS		65
#define R_PPC64_PLTGOT16_LO_DS		66
#define R_PPC64_TLS		67
#define R_PPC64_DTPMOD64		68
#define R_PPC64_TPREL16		69
#define R_PPC64_TPREL16_LO		60
#define R_PPC64_TPREL16_HI		71
#define R_PPC64_TPREL16_HA		72
#define R_PPC64_TPREL64		73
#define R_PPC64_DTPREL16		74
#define R_PPC64_DTPREL16_LO		75
#define R_PPC64_DTPREL16_HI		76
#define R_PPC64_DTPREL16_HA		77
#define R_PPC64_DTPREL64		78
#define R_PPC64_GOT_TLSGD16		79
#define R_PPC64_GOT_TLSGD16_LO		80
#define R_PPC64_GOT_TLSGD16_HI		81
#define R_PPC64_GOT_TLSGD16_HA		82
#define R_PPC64_GOT_TLSLD16		83
#define R_PPC64_GOT_TLSLD16_LO		84
#define R_PPC64_GOT_TLSLD16_HI		85
#define R_PPC64_GOT_TLSLD16_HA		86
#define R_PPC64_GOT_TPREL16_DS		87
#define R_PPC64_GOT_TPREL16_LO_DS		88
#define R_PPC64_GOT_TPREL16_HI		89
#define R_PPC64_GOT_TPREL16_HA		90
#define R_PPC64_GOT_DTPREL16_DS		91
#define R_PPC64_GOT_DTPREL16_LO_DS		92
#define R_PPC64_GOT_DTPREL16_HI		93
#define R_PPC64_GOT_DTPREL16_HA		94
#define R_PPC64_TPREL16_DS		95
#define R_PPC64_TPREL16_LO_DS		96
#define R_PPC64_TPREL16_HIGHER		97
#define R_PPC64_TPREL16_HIGHERA		98
#define R_PPC64_TPREL16_HIGHEST		99
#define R_PPC64_TPREL16_HIGHESTA		100
#define R_PPC64_DTPREL16_DS		101
#define R_PPC64_DTPREL16_LO_DS		102
#define R_PPC64_DTPREL16_HIGHER		103
#define R_PPC64_DTPREL16_HIGHERA		104
#define R_PPC64_DTPREL16_HIGHEST		105
#define R_PPC64_DTPREL16_HIGHESTA		106
#define R_PPC64_TLSGD		107
#define R_PPC64_TLSLD		108

#define R_RISCV_NONE		0
#define R_RISCV_32		1
#define R_RISCV_64		2
#define R_RISCV_RELATIVE		3
#define R_RISCV_COPY		4
#define R_RISCV_JUMP_SLOT		5
#define R_RISCV_TLS_DTPMOD32		6
#define R_RISCV_TLS_DTPMOD64		7
#define R_RISCV_TLS_DTPREL32		8
#define R_RISCV_TLS_DTPREL64		9
#define R_RISCV_TLS_TPREL32		10
#define R_RISCV_TLS_TPREL64		11
#define R_RISCV_BRANCH		16
#define R_RISCV_JAL		17
#define R_RISCV_CALL		18
#define R_RISCV_CALL_PLT		19
#define R_RISCV_GOT_HI20		20
#define R_RISCV_TLS_GOT_HI20		21
#define R_RISCV_TLS_GD_HI20		22
#define R_RISCV_PCREL_HI20		23
#define R_RISCV_PCREL_LO12_I		24
#define R_RISCV_PCREL_LO12_S		25
#define R_RISCV_HI20		26
#define R_RISCV_LO12_I		27
#define R_RISCV_LO12_S		28
#define R_RISCV_TPREL_HI20		29
#define R_RISCV_TPREL_LO12_I		30
#define R_RISCV_TPREL_LO12_S		31
#define R_RISCV_TPREL_ADD		32
#define R_RISCV_ADD8		33
#define R_RISCV_ADD16		34
#define R_RISCV_ADD32		35
#define R_RISCV_ADD64		36
#define R_RISCV_SUB8		37
#define R_RISCV_SUB16		38
#define R_RISCV_SUB32		39
#define R_RISCV_SUB64		40
#define R_RISCV_GNU_VTINHERIT		41
#define R_RISCV_GNU_VTENTRY		42
#define R_RISCV_ALIGN		43
#define R_RISCV_RVC_BRANCH		44
#define R_RISCV_RVC_JUMP		45

#define R_SPARC_NONE		0
#define R_SPARC_8		1
#define R_SPARC_16		2
#define R_SPARC_32		3
#define R_SPARC_DISP8		4
#define R_SPARC_DISP16		5
#define R_SPARC_DISP32		6
#define R_SPARC_WDISP30		7
#define R_SPARC_WDISP22		8
#define R_SPARC_HI22		9
#define R_SPARC_22		10
#define R_SPARC_13		11
#define R_SPARC_LO10		12
#define R_SPARC_GOT10		13
#define R_SPARC_GOT13		14
#define R_SPARC_GOT22		15
#define R_SPARC_PC10		16
#define R_SPARC_PC22		17
#define R_SPARC_WPLT30		18
#define R_SPARC_COPY		19
#define R_SPARC_GLOB_DAT		20
#define R_SPARC_JMP_SLOT		21
#define R_SPARC_RELATIVE		22
#define R_SPARC_UA32		23
#define R_SPARC_PLT32		24
#define R_SPARC_HIPLT22		25
#define R_SPARC_LOPLT10		26
#define R_SPARC_PCPLT32		27
#define R_SPARC_PCPLT22		28
#define R_SPARC_PCPLT10		29
#define R_SPARC_10		30
#define R_SPARC_11		31
#define R_SPARC_64		32
#define R_SPARC_OLO10		33
#define R_SPARC_HH22		34
#define R_SPARC_HM10		35
#define R_SPARC_LM22		36
#define R_SPARC_PC_HH22		37
#define R_SPARC_PC_HM10		38
#define R_SPARC_PC_LM22		39
#define R_SPARC_WDISP16		40
#define R_SPARC_WDISP19		41
#define R_SPARC_7		43
#define R_SPARC_5		44
#define R_SPARC_6		45
#define R_SPARC_DISP64		46
#define R_SPARC_PLT64		47
#define R_SPARC_HIX22		48
#define R_SPARC_LOX10		49
#define R_SPARC_H44		50
#define R_SPARC_M44		51
#define R_SPARC_L44		52
#define R_SPARC_REGISTER		53
#define R_SPARC_UA64		54
#define R_SPARC_UA16		55
#define R_SPARC_GOTDATA_HIX22		80
#define R_SPARC_GOTDATA_LOX10		81
#define R_SPARC_GOTDATA_OP_HIX22		82
#define R_SPARC_GOTDATA_OP_LOX10		83
#define R_SPARC_GOTDATA_OP		84
#define R_SPARC_H34		85

#define R_X86_64_NONE		0
#define R_X86_64_64		1
#define R_X86_64_PC32		2
#define R_X86_64_GOT32		3
#define R_X86_64_PLT32		4
#define R_X86_64_COPY		5
#define R_X86_64_GLOB_DAT		6
#define R_X86_64_JUMP_SLOT		7
#define R_X86_64_RELATIVE		8
#define R_X86_64_GOTPCREL		9
#define R_X86_64_32		10
#define R_X86_64_32S		11
#define R_X86_64_16		12
#define R_X86_64_PC16		13
#define R_X86_64_8		14
#define R_X86_64_PC8		15
#define R_X86_64_DTPMOD64		16
#define R_X86_64_DTPOFF64		17
#define R_X86_64_TPOFF64		18
#define R_X86_64_TLSGD		19
#define R_X86_64_TLSLD		20
#define R_X86_64_DTPOFF32		21
#define R_X86_64_GOTTPOFF		22
#define R_X86_64_TPOFF32		23
#define R_X86_64_PC64		24
#define R_X86_64_GOTOFF64		25
#define R_X86_64_GOTPC32		26
#define R_X86_64_GOT64		27
#define R_X86_64_GOTPCREL64		28
#define R_X86_64_GOTPC64		29
#define R_X86_64_GOTPLT64		30
#define R_X86_64_PLTOFF64		31
#define R_X86_64_SIZE32		32
#define R_X86_64_SIZE64		33
#define R_X86_64_GOTPC32_TLSDESC		34
#define R_X86_64_TLSDESC_CALL		35
#define R_X86_64_TLSDESC		36
#define R_X86_64_IRELATIVE		37

#define	PN_XNUM			0xFFFFU /* Use extended section numbering. */

/*
 * Option kinds.
 */

#define ODK_NULL			0		/* undefined */
#define ODK_REGINFO		1		/* register usage info */
#define ODK_EXCEPTIONS	2		/* exception processing info */
#define ODK_PAD			3		/* section padding */
#define ODK_HWPATCH		4		/* hardware patch applied */
#define ODK_FILL			5		/* fill value used by linker */
#define ODK_TAGS			6		/* reserved space for tools */
#define ODK_HWAND			7		/* hardware AND patch applied */
#define ODK_HWOR			8		/* hardware OR patch applied */
#define ODK_GP_GROUP		9		/* GP group to use for text/data sections */
#define ODK_IDENT			10		/* ID information */
#define ODK_PAGESIZE		11		/* page size infomation */

/*
 * ODK_EXCEPTIONS info field masks.
 */

#define OEX_FPU_MIN		0x0000001FUL	/* minimum FPU exception which must be enabled */
#define OEX_FPU_MAX		0x00001F00UL	/* maximum FPU exception which can be enabled */
#define OEX_PAGE0			0x00010000UL	/* page zero must be mapped */
#define OEX_SMM			0x00020000UL	/* run in sequential memory mode */
#define OEX_PRECISEFP	0x00040000UL	/* run in precise FP exception mode */
#define OEX_DISMISS		0x00080000UL	/* dismiss invalid address traps */

/*
 * ODK_PAD info field masks.
 */

#define OPAD_PREFIX		0x0001
#define OPAD_POSTFIX		0x0002
#define OPAD_SYMBOL		0x0004

/*
 * ODK_HWPATCH info field masks.
 */

#define OHW_R4KEOP		0x00000001UL	/* patch for R4000 branch at end-of-page bug */
#define OHW_R8KPFETCH	0x00000002UL	/* R8000 prefetch bug may occur */
#define OHW_R5KEOP		0x00000004UL	/* patch for R5000 branch at end-of-page bug */
#define OHW_R5KCVTL		0x00000008UL	/* R5000 cvt.[ds].l bug: clean == 1 */
#define OHW_R10KLDL		0x00000010UL	/* needd patch for R10000 misaligned load */

/*
 * ODK_HWAND/ODK_HWOR info field and hwp_flags[12] masks.
 */

#define OHWA0_R4KEOP_CHECKED	0x00000001UL	/* object checked for R4000 end-of-page bug */
#define OHWA0_R4KEOP_CLEAN		0x00000002UL	/* object verified clean for R4000 end-of-page bug */
#define OHWO0_FIXADE				0x00000001UL	/* object requires call to fixade */

/*
 * ODK_IDENT/ODK_GP_GROUP info field masks.
 */

#define OGP_GROUP	0x0000FFFFUL /* GP group number */
#define OGP_SELF	0x00010000UL

#endif	/* _ELFDEFINITIONS_H_ */
