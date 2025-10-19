
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_class.c                                                                     **
 **  Description: PCI device classes.                                                             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **    PCI Express (PCIe) is a high-speed, serial computer bus invented originally by Intel®. The **
 ** standard itself is now designed by the PCI-SIG organization to replace legacy parallel PCI    **
 ** architecture. It operates on a point-to-point topology, where each device connects directly   **
 ** to the host through dedicated lanes.                                                          **
 ** The electrical specifications, including voltage levels, impedance, and timing margins, are   **
 ** defined by PCI-SIG to guarantee interoperability across platforms. Each lane consists of a    **
 ** pair of differential signaling paths, allowing simultaneous two-way communication at extreme- **
 ** -ly high speeds.                                                                              **
 **    PCI Express is engineered as a layered, high-speed serial interface that tightly integrat- **
 ** -es both hardware and software elements to enable efficient communication between a host sys- **
 *  -tem and peripheral devices. From a software perspective, PCIe maintains compatibility with   **
 ** legacy PCI programming models while introducing advanced features through its configuration   **
 ** and protocol layers. The transaction layer handles packet generation for memory, I/O, and co- **
 ** -nfiguration accesses, while the data link layer ensures reliable delivery using CRC checks   **
 ** and acknowledgment protocols. Software interacts with PCIe devices via memory-mapped I/O and  **
 ** standardized configuration space registers, enabling enumeration, resource allocation, and    **
 ** interrupt management. Extended capabilities such as MSI/MSI-X, Advanced Error Reporting (AER) **
 ** and Scalable I/O Virtualization (SIOV) enhance software control and flexibility of PCIe.      **
 **   Modern implementations scale from x1 to x16 lanes, with PCIe 6.0 offering up to 64 GT/s and **
 ** PCIe 7.0 pushing boundaries to 128 GT/s. Data is transmitted in packets through a layered pr- **
 ** -otocol stack, with distinct transaction, data link, and physical layers that handle routing, **
 ** reliability, and electrical signaling, respectively.                                          **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This code follows the PCI SIG specifications.                                                **
 **  The specifications and other documents are accessible to members at https://pcisig.com/      **
 **                                                                                               **
 **  The PCI Express (PCIe) specifications developed by the PCI Special Interest Group (PCI-SIG)  **
 **  define the architecture, protocols, electrical characteristics, and programming interfaces   **
 **  required for designing interoperable PCIe devices and systems.                               **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
 * Copyright (c) 1997 Zubin D. Dittia.  All rights reserved.
 * Copyright (c) 1995, 1996, 1998, 2000 Christopher G. Demetriou.  All rights reserved.
 * Copyright (c) 1994 Charles M. Hannum.  All rights reserved.
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 *  1. Redistributions of source code must retain the above copyright
 *     notice, this list of conditions and the following disclaimer.
 *  2. Redistributions in binary form must reproduce the above copyright
 *     notice, this list of conditions and the following disclaimer in the
 *     documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY YANIV ABRAHAM AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by Charles M. Hannum.
 * 4. The name of the author may not be used to endorse or promote products
 *    derived from this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR ``AS IS'' AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#include "include/pci.h"
#include <utilities/function_macros.h>
#include <debug/debug_trace_print.h>
#include <assertion.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct __bus_pci_class_descriptor __bus_pci_class_descriptor_t;

/*
 * Descriptions of known PCI classes and subclasses.
 *
 * Subclasses are described in the same way as classes, but have a
 * NULL subclass pointer.
 */
typedef struct __bus_pci_class_descriptor {
	const char	*	name;
	unsigned int	val;		/* as wide as pci_{,sub}class_t */
	const __bus_pci_class_descriptor_t	*	subclasses;
} __bus_pci_class_descriptor_t;

/*
 * Class 01h -- Mass storage controller.
 */

/* SCSI programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_scsi[] = {
	{ "vendor-specific",					PCI_INTERFACE_SCSI_VND,						NULL,	},
	{ "PQI storage",						PCI_INTERFACE_SCSI_PQI_STORAGE,			NULL,	},
	{ "PQI controller",					PCI_INTERFACE_SCSI_PQI_CNTRL,				NULL,	},
	{ "PQI storage and controller",	PCI_INTERFACE_SCSI_PQI_STORAGE_CNTRL,	NULL,	},
	{ "NVME",								PCI_INTERFACE_SCSI_NVME,					NULL,	},
	{ NULL,									0,													NULL,	},
};

/* ATA programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_ata[] = {
	{ "with single DMA",		PCI_INTERFACE_ATA_SINGLEDMA,	NULL,	},
	{ "with chained DMA",	PCI_INTERFACE_ATA_CHAINEDDMA,	NULL,	},
	{ NULL,						0,										NULL,	},
};

/* SATA programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_sata[] = {
	{ "vendor-specific",						PCI_INTERFACE_SATA_VND,		NULL,	},
	{ "AHCI 1.0",								PCI_INTERFACE_SATA_AHCI10,	NULL,	},
	{ "Serial Storage Bus Interface",	PCI_INTERFACE_SATA_SSBI,	NULL, },
	{ NULL,										0,									NULL,	},
};

/* Flash programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_nvm[] = {
	{ "vendor-specific",	PCI_INTERFACE_NVM_VND,			NULL,	},
	{ "NVMHCI 1.0",		PCI_INTERFACE_NVM_NVMHCI10,	NULL,	},
	{ "NVMe I/O",			PCI_INTERFACE_NVM_NVME_IO,		NULL,	},
	{ "NVMe admin",		PCI_INTERFACE_NVM_NVME_ADMIN,	NULL,	},
	{ NULL,					0,										NULL,	},
};

/* UFS programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_ufs[] = {
	{ "vendor-specific",	PCI_INTERFACE_UFS_VND,		NULL,	},
	{ "UFSHCI",				PCI_INTERFACE_UFS_UFSHCI,	NULL,	},
	{ NULL,					0,									NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_mass_storage[] = {
	{ "SCSI",				PCI_SUBCLASS_MASS_STORAGE_SCSI, 		__bus_pci_interface_scsi },
	{ "IDE",					PCI_SUBCLASS_MASS_STORAGE_IDE,		NULL,	},
	{ "floppy",				PCI_SUBCLASS_MASS_STORAGE_FLOPPY,	NULL, },
	{ "IPI",					PCI_SUBCLASS_MASS_STORAGE_IPI,		NULL,	},
	{ "RAID",				PCI_SUBCLASS_MASS_STORAGE_RAID,		NULL,	},
	{ "ATA",					PCI_SUBCLASS_MASS_STORAGE_ATA, 		__bus_pci_interface_ata },
	{ "SATA",				PCI_SUBCLASS_MASS_STORAGE_SATA, 		__bus_pci_interface_sata },
	{ "SAS",					PCI_SUBCLASS_MASS_STORAGE_SAS,		NULL,	},
	{ "Flash",				PCI_SUBCLASS_MASS_STORAGE_NVM, 		__bus_pci_interface_nvm,	},
	{ "UFS",					PCI_SUBCLASS_MASS_STORAGE_UFS, 		__bus_pci_interface_ufs,	},
	{ "miscellaneous",	PCI_SUBCLASS_MASS_STORAGE_MISC,		NULL,	},
	{ NULL,					0,												NULL,	},
};

/*
 * Class 02h -- Network controller.
 */

static const __bus_pci_class_descriptor_t __bus_pci_subclass_network[] = {
	{ "Ethernet",					PCI_SUBCLASS_NETWORK_ETHERNET,			NULL,	},
	{ "Token Ring",				PCI_SUBCLASS_NETWORK_TOKENRING,			NULL,	},
	{ "FDDI",						PCI_SUBCLASS_NETWORK_FDDI,					NULL,	},
	{ "ATM",							PCI_SUBCLASS_NETWORK_ATM,					NULL,	},
	{ "ISDN",						PCI_SUBCLASS_NETWORK_ISDN,					NULL,	},
	{ "WorldFip",					PCI_SUBCLASS_NETWORK_WORLDFIP,			NULL,	},
	{ "PCMIG Multi Computing", PCI_SUBCLASS_NETWORK_PCIMGMULTICOMP,	NULL, },
	{ "InfiniBand",				PCI_SUBCLASS_NETWORK_INFINIBAND, 		NULL, },
	{ "Host Fabric",				PCI_SUBCLASS_NETWORK_HFC,					NULL, },
	{ "miscellaneous",			PCI_SUBCLASS_NETWORK_MISC,					NULL,	},
	{ NULL,							0,													NULL,	},
};

/*
 * Class 03h -- Display controller.
 */

/* VGA programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_vga[] = {
	{ "VGA adaptor",	PCI_INTERFACE_VGA_VGA,	NULL,	},
	{ "8514-compat",	PCI_INTERFACE_VGA_8514,	NULL,	},
	{ NULL,				0,								NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_display[] = {
	{ "VGA",					PCI_SUBCLASS_DISPLAY_VGA,  __bus_pci_interface_vga,},
	{ "XGA",					PCI_SUBCLASS_DISPLAY_XGA,	NULL,	},
	{ "3D",					PCI_SUBCLASS_DISPLAY_3D,	NULL,	},
	{ "miscellaneous",	PCI_SUBCLASS_DISPLAY_MISC,	NULL,	},
	{ NULL,					0,									NULL,	},
};

/*
 * Class 04h -- Multimedia device.
 */

/* HD Audio programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_hda[] = {
	{ "HD Audio 1.0",									PCI_INTERFACE_HDAUDIO,		NULL,	},
	{ "HD Audio 1.0 with vendor extension",	PCI_INTERFACE_HDAUDIO_VND, NULL, },
	{ NULL,												0,									NULL,	},
};

static const __bus_pci_class_descriptor_t __bus_pci_subclass_multimedia[] = {
	{ "video",				PCI_SUBCLASS_MULTIMEDIA_VIDEO,		NULL,	},
	{ "audio",				PCI_SUBCLASS_MULTIMEDIA_AUDIO,		NULL,	},
	{ "telephony",			PCI_SUBCLASS_MULTIMEDIA_TELEPHONY,	NULL,},
	{ "mixed mode",		PCI_SUBCLASS_MULTIMEDIA_HDAUDIO, 	__bus_pci_interface_hda, },
	{ "miscellaneous",	PCI_SUBCLASS_MULTIMEDIA_MISC,			NULL,	},
	{ NULL,					0,												NULL,	},
};

/*
 * Class 05h -- Memory controller.
 */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_memory[] = {
	{ "RAM",					PCI_SUBCLASS_MEMORY_RAM,	NULL,	},
	{ "Flash",				PCI_SUBCLASS_MEMORY_FLASH,	NULL,	},
	{ "miscellaneous",	PCI_SUBCLASS_MEMORY_MISC,	NULL,	},
	{ NULL,					0,									NULL,	},
};

/*
 * Class 06h -- Bridge device.
 */

/* PCI bridge programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_pcibridge[] = {
	{ "",							PCI_INTERFACE_BRIDGE_PCI_PCI,		NULL,	},
	{ "subtractive decode",	PCI_INTERFACE_BRIDGE_PCI_SUBDEC, NULL,	},
	{ NULL,						0,											NULL,	},
};

/* Semi-transparent PCI-to-PCI bridge programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_stpci[] = {
	{ "primary side facing host",		PCI_INTERFACE_STPCI_PRIMARY,		NULL, },
	{ "secondary side facing host",	PCI_INTERFACE_STPCI_SECONDARY,	NULL, },
	{ NULL,									0,											NULL,	},
};

/* Advanced Switching programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_advsw[] = {
	{ "custom interface",	PCI_INTERFACE_ADVSW_CUSTOM,	NULL, },
	{ "ASI-SIG",				PCI_INTERFACE_ADVSW_ASISIG,	NULL, },
	{ NULL,						0,										NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_bridge[] = {
	{ "host",						PCI_SUBCLASS_BRIDGE_HOST,			NULL,	},
	{ "ISA",							PCI_SUBCLASS_BRIDGE_ISA,			NULL,	},
	{ "EISA",						PCI_SUBCLASS_BRIDGE_EISA,			NULL,	},
	{ "MicroChannel",				PCI_SUBCLASS_BRIDGE_MC,				NULL,	},
	{ "PCI",							PCI_SUBCLASS_BRIDGE_PCI, 			__bus_pci_interface_pcibridge },
	{ "PCMCIA",						PCI_SUBCLASS_BRIDGE_PCMCIA,		NULL,	},
	{ "NuBus",						PCI_SUBCLASS_BRIDGE_NUBUS,			NULL,	},
	{ "CardBus",					PCI_SUBCLASS_BRIDGE_CARDBUS,		NULL,	},
	{ "RACEway",					PCI_SUBCLASS_BRIDGE_RACEWAY,		NULL,	},
	{ "Semi-transparent PCI",	PCI_SUBCLASS_BRIDGE_STPCI, 		__bus_pci_interface_stpci, },
	{ "InfiniBand",				PCI_SUBCLASS_BRIDGE_INFINIBAND,	NULL,	},
	{ "advanced switching",		PCI_SUBCLASS_BRIDGE_ADVSW, 		__bus_pci_interface_advsw,	},
	{ "miscellaneous",			PCI_SUBCLASS_BRIDGE_MISC,			NULL,	},
	{ NULL,							0,											NULL,	},
};

/*
 * Class 07h -- Simple communications controller.
 */

/* Serial controller programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_serial[] = {
	{ "Generic XT-compatible",	PCI_INTERFACE_SERIAL_XT,		NULL,	},
	{ "16450-compat",				PCI_INTERFACE_SERIAL_16450,	NULL,	},
	{ "16550-compat",				PCI_INTERFACE_SERIAL_16550,	NULL,	},
	{ "16650-compat",				PCI_INTERFACE_SERIAL_16650,	NULL,	},
	{ "16750-compat",				PCI_INTERFACE_SERIAL_16750,	NULL,	},
	{ "16850-compat",				PCI_INTERFACE_SERIAL_16850,	NULL,	},
	{ "16950-compat",				PCI_INTERFACE_SERIAL_16950,	NULL,	},
	{ NULL,							0,										NULL,	},
};

/* Parallel controller programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_parallel[] = {
	{ "Parallel controller",	PCI_INTERFACE_PARALLEL,						NULL,	},
	{ "bi-directional",			PCI_INTERFACE_PARALLEL_BIDIRECTIONAL,	NULL,	},
	{ "ECP 1.X-compat",			PCI_INTERFACE_PARALLEL_ECP1X,				NULL,	},
	{ "IEEE1284 controller",	PCI_INTERFACE_PARALLEL_IEEE1284_CNTRL,	NULL,	},
	{ "IEEE1284 target",			PCI_INTERFACE_PARALLEL_IEEE1284_TGT,	NULL,	},
	{ NULL,							0,													NULL,	},
};

/* Modem programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_modem[] = {
	{ "Modem Interface",		PCI_INTERFACE_MODEM,					NULL,	},
	{ "Hayes&16450-compat",	PCI_INTERFACE_MODEM_HAYES16450,	NULL,	},
	{ "Hayes&16550-compat",	PCI_INTERFACE_MODEM_HAYES16550,	NULL,	},
	{ "Hayes&16650-compat",	PCI_INTERFACE_MODEM_HAYES16650,	NULL,	},
	{ "Hayes&16750-compat",	PCI_INTERFACE_MODEM_HAYES16750,	NULL,	},
	{ NULL,						0,											NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_communications[] = {
	{ "serial",					PCI_SUBCLASS_COMMUNICATIONS_SERIAL, 	__bus_pci_interface_serial, },
	{ "parallel",				PCI_SUBCLASS_COMMUNICATIONS_PARALLEL, 	__bus_pci_interface_parallel, },
	{ "multi-port serial",	PCI_SUBCLASS_COMMUNICATIONS_MPSERIAL,	NULL,	},
	{ "modem",					PCI_SUBCLASS_COMMUNICATIONS_MODEM, 		__bus_pci_interface_modem, },
	{ "GPIB",					PCI_SUBCLASS_COMMUNICATIONS_GPIB,		NULL,	},
	{ "smartcard",				PCI_SUBCLASS_COMMUNICATIONS_SMARTCARD,	NULL,	},
	{ "miscellaneous",		PCI_SUBCLASS_COMMUNICATIONS_MISC,		NULL,	},
	{ NULL,						0,													NULL,	},
};

/*
 * Class 08h -- Base system peripheral.
 */

/* PIC programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_pic[] = {
	{ "generic 8259",	PCI_INTERFACE_PIC_8259,		NULL,	},
	{ "ISA PIC",		PCI_INTERFACE_PIC_ISA,		NULL,	},
	{ "EISA PIC",		PCI_INTERFACE_PIC_EISA,		NULL,	},
	{ "IO APIC",		PCI_INTERFACE_PIC_IOAPIC,	NULL,	},
	{ "IO(x) APIC",	PCI_INTERFACE_PIC_IOXAPIC,	NULL,	},
	{ NULL,				0,									NULL,	},
};

/* DMA programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_dma[] = {
	{ "Generic 8237",	PCI_INTERFACE_DMA_8237,		NULL,	},
	{ "ISA",				PCI_INTERFACE_DMA_ISA,		NULL,	},
	{ "EISA",			PCI_INTERFACE_DMA_EISA,		NULL,	},
	{ NULL,				0,									NULL,	},
};

/* Timer programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_tmr[] = {
	{ "Generic 8254",	PCI_INTERFACE_TIMER_8254,	NULL,	},
	{ "ISA",				PCI_INTERFACE_TIMER_ISA,	NULL,	},
	{ "EISA",			PCI_INTERFACE_TIMER_EISA,	NULL,	},
	{ "HPET",			PCI_INTERFACE_TIMER_HPET,	NULL,	},
	{ NULL,				0,									NULL,	},
};

/* RTC programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_rtc[] = {
	{ "generic",	PCI_INTERFACE_RTC_GENERIC,	NULL,	},
	{ "ISA",			PCI_INTERFACE_RTC_ISA,		NULL,	},
	{ NULL,			0,									NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_system[] = {
	{ "interrupt",								PCI_SUBCLASS_SYSTEM_PIC,   		__bus_pci_interface_pic, },
	{ "DMA",										PCI_SUBCLASS_SYSTEM_DMA,   		__bus_pci_interface_dma, },
	{ "timer",									PCI_SUBCLASS_SYSTEM_TIMER, 		__bus_pci_interface_tmr, },
	{ "RTC",										PCI_SUBCLASS_SYSTEM_RTC,   		__bus_pci_interface_rtc, },
	{ "PCI Hot-Plug",							PCI_SUBCLASS_SYSTEM_PCIHOTPLUG,	NULL, },
	{ "SD Host Controller",					PCI_SUBCLASS_SYSTEM_SDHC,			NULL, },
	{ "IOMMU",									PCI_SUBCLASS_SYSTEM_IOMMU,			NULL, },
	{ "Root Complex Event Collector",	PCI_SUBCLASS_SYSTEM_RCEC,			NULL, },
	{ "miscellaneous",						PCI_SUBCLASS_SYSTEM_MISC,			NULL, },
	{ NULL,										0,											NULL, },
};

/*
 * Class 09h -- Input device.
 */

/* Gameport programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_game[] = {
	{ "generic",	PCI_INTERFACE_GAMEPORT_GENERIC,	NULL,	},
	{ "legacy",		PCI_INTERFACE_GAMEPORT_LEGACY,	NULL,	},
	{ NULL,			0,											NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_input[] = {
	{ "keyboard",			PCI_SUBCLASS_INPUT_KEYBOARD,		NULL,	},
	{ "digitizer",			PCI_SUBCLASS_INPUT_DIGITIZER,		NULL,	},
	{ "mouse",				PCI_SUBCLASS_INPUT_MOUSE,			NULL,	},
	{ "scanner",			PCI_SUBCLASS_INPUT_SCANNER,		NULL,	},
	{ "game port",			PCI_SUBCLASS_INPUT_GAMEPORT,		__bus_pci_interface_game, },
	{ "miscellaneous",	PCI_SUBCLASS_INPUT_MISC,			NULL,	},
	{ NULL,					0,											NULL,	},
};

/*
 * Class 0Ah -- Docking station.
 */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_dock[] = {
	{ "generic",			PCI_SUBCLASS_DOCK_GENERIC,	NULL,	},
	{ "miscellaneous",	PCI_SUBCLASS_DOCK_MISC,		NULL,	},
	{ NULL,					0,									NULL,	},
};

/*
 * Class 0Bh -- Processor.
 */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_processor[] = {
	{ "386",					PCI_SUBCLASS_PROCESSOR_386,		NULL,	},
	{ "486",					PCI_SUBCLASS_PROCESSOR_486,		NULL,	},
	{ "Pentium",			PCI_SUBCLASS_PROCESSOR_PENTIUM,	NULL,	},
	{ "Alpha",				PCI_SUBCLASS_PROCESSOR_ALPHA,		NULL,	},
	{ "PowerPC",			PCI_SUBCLASS_PROCESSOR_POWERPC,	NULL,	},
	{ "MIPS",				PCI_SUBCLASS_PROCESSOR_MIPS,		NULL,	},
	{ "Co-processor",		PCI_SUBCLASS_PROCESSOR_COPROC,	NULL,	},
	{ "miscellaneous",	PCI_SUBCLASS_PROCESSOR_MISC,		NULL,	},
	{ NULL,					0,											NULL,	},
};

/*
 * Class 0Ch -- Serial bus controller.
 */

/* IEEE1394 programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_ieee1394[] = {
	{ "Firewire",	PCI_INTERFACE_IEEE1394_FIREWIRE,	NULL,},
	{ "OpenHCI",	PCI_INTERFACE_IEEE1394_OPENHCI,	NULL,},
	{ NULL,			0,											NULL,},
};

/* USB programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_usb[] = {
	{ "UHCI",		PCI_INTERFACE_USB_UHCI,		NULL,	},
	{ "OHCI",		PCI_INTERFACE_USB_OHCI,		NULL,	},
	{ "EHCI",		PCI_INTERFACE_USB_EHCI,		NULL,	},
	{ "xHCI",		PCI_INTERFACE_USB_XHCI,		NULL,	},
	{ "USB4 HCI",	PCI_INTERFACE_USB_USB4HCI,	NULL,	},
	{ "other HC",	PCI_INTERFACE_USB_OTHERHC,	NULL,	},
	{ "device",		PCI_INTERFACE_USB_DEVICE,	NULL,	},
	{ NULL,			0,									NULL,	},
};

/* IPMI programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_ipmi[] = {
	{ "SMIC",				PCI_INTERFACE_IPMI_SMIC,		NULL,	},
	{ "keyboard",			PCI_INTERFACE_IPMI_KBD,			NULL,	},
	{ "block transfer",	PCI_INTERFACE_IPMI_BLOCKXFER,	NULL,	},
	{ NULL,					0,										NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_serialbus[] = {
	{ "IEEE1394",			PCI_SUBCLASS_SERIALBUS_FIREWIRE,			__bus_pci_interface_ieee1394, },
	{ "ACCESS.bus",		PCI_SUBCLASS_SERIALBUS_ACCESS,			NULL,	},
	{ "SSA",					PCI_SUBCLASS_SERIALBUS_SSA,				NULL,	},
	{ "USB",					PCI_SUBCLASS_SERIALBUS_USB,				 __bus_pci_interface_usb, },
	{ "Fiber Channel",	PCI_SUBCLASS_SERIALBUS_FIBRECHANNEL,	NULL,	},
	{ "SMBus",				PCI_SUBCLASS_SERIALBUS_SMBUS,				NULL,	},
	{ "InfiniBand",		PCI_SUBCLASS_SERIALBUS_INFINIBAND,		NULL,},
	{ "IPMI",				PCI_SUBCLASS_SERIALBUS_IPMI, 				__bus_pci_interface_ipmi, },
	{ "SERCOS",				PCI_SUBCLASS_SERIALBUS_SERCOS,			NULL,	},
	{ "CANbus",				PCI_SUBCLASS_SERIALBUS_CANBUS,			NULL,	},
	{ "MIPI I3C",			PCI_SUBCLASS_SERIALBUS_MIPI_I3C, 		NULL,	},
	{ "miscellaneous",	PCI_SUBCLASS_SERIALBUS_MISC,				NULL,	},
	{ NULL,					0,													NULL,	},
};

/*
 * Class 0Dh -- Wireless Controller.
 */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_wireless[] = {
	{ "IrDA",						PCI_SUBCLASS_WIRELESS_IRDA,			NULL,	},
	{ "Consumer IR",				PCI_SUBCLASS_WIRELESS_CONSUMERIR,	NULL,	},
	{ "RF",							PCI_SUBCLASS_WIRELESS_RF,				NULL,	},
	{ "bluetooth",					PCI_SUBCLASS_WIRELESS_BLUETOOTH, 	NULL,	},
	{ "broadband",					PCI_SUBCLASS_WIRELESS_BROADBAND, 	NULL,	},
	{ "802.11a (5 GHz)",			PCI_SUBCLASS_WIRELESS_802_11A,		NULL,	},
	{ "802.11b (2.4 GHz)",		PCI_SUBCLASS_WIRELESS_802_11B,		NULL,	},
	{ "Cellular",					PCI_SUBCLASS_WIRELESS_CELL,			NULL,	},
	{ "Cellular + Ethernet",	PCI_SUBCLASS_WIRELESS_CELL_E,			NULL,	},
	{ "miscellaneous",			PCI_SUBCLASS_WIRELESS_MISC,			NULL,	},
	{ NULL,							0,												NULL,	},
};

/*
 * Class 0Eh -- Intelligent IO controller.
 */

/* Intelligent IO programming interface */
static const __bus_pci_class_descriptor_t __bus_pci_interface_i2o[] = {
	{ "FIFO at offset 0x40",	PCI_INTERFACE_I2O_FIFOAT40,	NULL,	},
	{ NULL,							0,										NULL,	},
};

/* Subclasses */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_i2o[] = {
	{ "standard",			PCI_SUBCLASS_I2O_STANDARD, __bus_pci_interface_i2o,},
	{ "miscellaneous",	PCI_SUBCLASS_I2O_MISC,		NULL,	},
	{ NULL,					0,									NULL,	},
};

/*
 * Class 0Fh -- Satellite communication controller.
 */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_satcom[] = {
	{ "TV",					PCI_SUBCLASS_SATCOM_TV,		NULL,	},
	{ "audio",				PCI_SUBCLASS_SATCOM_AUDIO,	NULL,	},
	{ "voice",				PCI_SUBCLASS_SATCOM_VOICE,	NULL,	},
	{ "data",				PCI_SUBCLASS_SATCOM_DATA,	NULL,	},
	{ "miscellaneous",	PCI_SUBCLASS_SATCOM_MISC,	NULL,	},
	{ NULL,					0,									NULL,	},
};

/*
 * Class 10h -- Encryption/Decryption controller.
 */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_crypto[] = {
	{ "network/computing",	PCI_SUBCLASS_CRYPTO_NETCOMP,			NULL,	},
	{ "entertainment",		PCI_SUBCLASS_CRYPTO_ENTERTAINMENT,	NULL,},
	{ "miscellaneous",		PCI_SUBCLASS_CRYPTO_MISC,				NULL,	},
	{ NULL,						0,												NULL,	},
};

/*
 * Class 11h -- Data aquuisition and signal processing controller.
 */
static const __bus_pci_class_descriptor_t __bus_pci_subclass_dasp[] = {
	{ "DPIO",						PCI_SUBCLASS_DASP_DPIO,			NULL,	},
	{ "performance counters",	PCI_SUBCLASS_DASP_TIMEFREQ,	NULL,	},
	{ "synchronization",			PCI_SUBCLASS_DASP_SYNC,			NULL,	},
	{ "management",				PCI_SUBCLASS_DASP_MGMT,			NULL,	},
	{ "miscellaneous",			PCI_SUBCLASS_DASP_MISC,			NULL,	},
	{ NULL,							0,										NULL,	},
};

/* List of classes */
const __bus_pci_class_descriptor_t pci_class_descriptors[] = {
	{ "mass storage",							PCI_CLASS_MASS_STORAGE,		__bus_pci_subclass_mass_storage,		},
	{ "network",								PCI_CLASS_NETWORK, 			__bus_pci_subclass_network,			},
	{ "display",								PCI_CLASS_DISPLAY, 			__bus_pci_subclass_display,			},
	{ "multimedia",							PCI_CLASS_MULTIMEDIA, 		__bus_pci_subclass_multimedia,		},
	{ "memory",									PCI_CLASS_MEMORY, 			__bus_pci_subclass_memory,				},
	{ "bridge",									PCI_CLASS_BRIDGE, 			__bus_pci_subclass_bridge,				},
	{ "communications",						PCI_CLASS_COMMUNICATIONS,	__bus_pci_subclass_communications,	},
	{ "system",									PCI_CLASS_SYSTEM, 			__bus_pci_subclass_system,				},
	{ "input",									PCI_CLASS_INPUT, 				__bus_pci_subclass_input,				},
	{ "dock",									PCI_CLASS_DOCK, 				__bus_pci_subclass_dock,				},
	{ "processor",								PCI_CLASS_PROCESSOR, 		__bus_pci_subclass_processor,			},
	{ "serial bus",							PCI_CLASS_SERIALBUS, 		__bus_pci_subclass_serialbus,			},
	{ "wireless",								PCI_CLASS_WIRELESS, 			__bus_pci_subclass_wireless,			},
	{ "I2O",										PCI_CLASS_I2O, 				__bus_pci_subclass_i2o,					},
	{ "satellite communications",			PCI_CLASS_SATCOM, 			__bus_pci_subclass_satcom,				},
	{ "crypto",									PCI_CLASS_CRYPTO, 			__bus_pci_subclass_crypto,				},
	{ "DASP",									PCI_CLASS_DASP, 				__bus_pci_subclass_dasp,				},
	{ "processing accelerators",			PCI_CLASS_ACCELERATOR,		NULL,									},
	{ "non-essential instrumentation",	PCI_CLASS_INSTRUMENT,		NULL,									},
	{ "undefined",								PCI_CLASS_UNDEFINED,			NULL,									},
	{ NULL,										0, 								NULL,									},
};

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
