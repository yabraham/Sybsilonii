
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    usb_register_space.h                                                            **
 **  Description: This file defines the standard registers space and configuration of USB, USB-X  **
 **               and USBe devices.                                                               **
 **                                                                                               **
 **  Originally taken from the NetBSD project (www.netbsd.org).                                   **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham <yaniv.abraham@yahoo.com>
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
 * Copyright © 1995, 1996, 1999, 2000
 *     Christopher G. Demetriou.  All rights reserved.
 * Copyright © 1994, 1996 Charles M. Hannum.  All rights reserved.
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
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR “AS IS” AND ANY EXPRESS OR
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
#if !defined ( __SYBSILONII_USB_REGSITER_SPACE_H__ )
#define __SYBSILONII_USB_REGSITER_SPACE_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

/* Size of each configuration space */
#define USB_CONFIG_SPACE_SIZE					0x100
#define USB_EXTENDED_CONFIG_SPACE_SIZE		0x1000

/* Device identification register; contains a vendor ID and a device ID. */
#define USB_REGISTER_ID		0x00

#define USB_VENDOR_SHIFT_BITS			0
#define USB_VENDOR_BITMASK				0xffff
#define USB_VENDOR(id)					(((id) >> USB_VENDOR_SHIFT_BITS) & USB_VENDOR_BITMASK)

#define USB_DEVICE_SHIFT_BITS			16
#define USB_DEVICE_BITMASK				0xffff
#define USB_DEVICE(id)					(((id) >> USB_DEVICE_SHIFT_BITS) & USB_DEVICE_BITMASK)

#define USB_ID_CODE(vid,pid)	\
	((((vid) & USB_VENDOR_BITMASK) << USB_VENDOR_SHIFT_BITS) |		\
	 (((pid) & USB_DEVICE_BITMASK) << USB_DEVICE_SHIFT_BITS))

/*
 * Command and status registers.
 * -------------------------------------------------------------------------------------- */

#define USB_COMMAND_N_STATUS_REGISTER		0x04
#define USB_COMMAND_SHIFT_BITS				0
#define USB_COMMAND_BITMASK					0xffff
#define USB_STATUS_SHIFT_BITS					16
#define USB_STATUS_BITMASK						0xffff

#define USB_COMMAND_STATUS_CODE(command,status)	\
	((((command) & USB_COMMAND_MASK) << USB_COMMAND_SHIFT) |	\
	 (((status) & USB_STATUS_MASK) << USB_STATUS_SHIFT))

#define USB_COMMAND_IO_ENABLE					0x0001
#define USB_COMMAND_MEM_ENABLE				0x0002
#define USB_COMMAND_MASTER_ENABLE			0x0004
#define USB_COMMAND_SPECIAL_ENABLE			0x0008
#define USB_COMMAND_INVALIDATE_ENABLE		0x0010
#define USB_COMMAND_PALETTE_ENABLE			0x0020
#define USB_COMMAND_PARITY_ENABLE			0x0040
#define USB_COMMAND_STEPPING_ENABLE			0x0080
#define USB_COMMAND_SERR_ENABLE				0x0100
#define USB_COMMAND_BACKTOBACK_ENABLE		0x0200
#define USB_COMMAND_INTERRUPT_DISABLE		0x0400

#define USB_STATUS_INTERRUPT_STATUS			0x00080000
#define USB_STATUS_CAPLIST_SUPPORT			0x00100000
#define USB_STATUS_66MHZ_SUPPORT				0x00200000
#define USB_STATUS_UDF_SUPPORT				0x00400000
#define USB_STATUS_BACKTOBACK_SUPPORT		0x00800000
#define USB_STATUS_PARITY_ERROR				0x01000000
#define USB_STATUS_DEVSEL_FAST				0x00000000
#define USB_STATUS_DEVSEL_MEDIUM				0x02000000
#define USB_STATUS_DEVSEL_SLOW				0x04000000
#define USB_STATUS_DEVSEL_MASK				0x06000000
#define USB_STATUS_TARGET_TARGET_ABORT		0x08000000
#define USB_STATUS_MASTER_TARGET_ABORT		0x10000000
#define USB_STATUS_MASTER_ABORT				0x20000000
#define USB_STATUS_SPECIAL_ERROR				0x40000000
#define USB_STATUS_PARITY_DETECT				0x80000000

/*
 * USB Class and Revision Register; defines type and revision of device.
 * -------------------------------------------------------------------------------------- */

#define USB_CLASS_REGISTER		0x08

#define USB_CLASS_SHIFT_BITS			24
#define USB_CLASS_BITMASK				0xff
#define USB_CLASS(cls)					(((cls) >> USB_CLASS_SHIFT_BITS) & USB_CLASS_BITMASK)

#define USB_SUBCLASS_SHIFT_BITS		16
#define USB_SUBCLASS_BITMASK			0xff
#define USB_SUBCLASS(cls)				(((cls) >> USB_SUBCLASS_SHIFT_BITS) & USB_SUBCLASS_BITMASK)

#define USB_INTERFACE_SHIFT_BITS		8
#define USB_INTERFACE_BITMASK			0xff
#define USB_INTERFACE(cls)				(((cls) >> USB_INTERFACE_SHIFT_BITS) & USB_INTERFACE_BITMASK)

#define USB_REVISION_SHIFT_BITS		0
#define USB_REVISION_BITMASK			0xff
#define USB_REVISION(cls)				(((cls) >> USB_REVISION_SHIFT_BITS) & USB_REVISION_BITMASK)

#define USB_CLASS_CODE(cls,subclass,interface)	\
    ((((cls) & USB_CLASS_BITMASK) << USB_CLASS_SHIFT_BITS)					|		\
     (((subclass) & USB_SUBCLASS_BITMASK) << USB_SUBCLASS_SHIFT_BITS)	|		\
     (((interface) & USB_INTERFACE_BITMASK) << USB_INTERFACE_SHIFT_BITS))

/* base classes */
#define USB_CLASS_MASS_STORAGE		0x01
#define USB_CLASS_NETWORK				0x02
#define USB_CLASS_DISPLAY				0x03
#define USB_CLASS_MULTIMEDIA			0x04
#define USB_CLASS_MEMORY				0x05
#define USB_CLASS_BRIDGE				0x06
#define USB_CLASS_COMMUNICATIONS		0x07
#define USB_CLASS_SYSTEM				0x08
#define USB_CLASS_INPUT					0x09
#define USB_CLASS_DOCK					0x0a
#define USB_CLASS_PROCESSOR			0x0b
#define USB_CLASS_SERIALBUS			0x0c
#define USB_CLASS_WIRELESS				0x0d
#define USB_CLASS_I2O					0x0e
#define USB_CLASS_SATCOM				0x0f
#define USB_CLASS_CRYPTO				0x10
#define USB_CLASS_DASP					0x11
#define USB_CLASS_UNDEFINED			0xff

/* mass storage subclass 0x01 */
#define USB_SUBCLASS_MASS_STORAGE_SCSI		0x00
#define USB_SUBCLASS_MASS_STORAGE_IDE		0x01
#define USB_SUBCLASS_MASS_STORAGE_FLOPPY	0x02
#define USB_SUBCLASS_MASS_STORAGE_IPI		0x03
#define USB_SUBCLASS_MASS_STORAGE_RAID		0x04
#define USB_SUBCLASS_MASS_STORAGE_ATA		0x05
#define USB_INTERFACE_ATA_SINGLEDMA			0x20
#define USB_INTERFACE_ATA_CHAINEDDMA		0x30
#define USB_SUBCLASS_MASS_STORAGE_SATA		0x06
#define USB_INTERFACE_SATA_VND				0x00
#define USB_INTERFACE_SATA_AHCI10			0x01
#define USB_INTERFACE_SATA_SSBI				0x02
#define USB_SUBCLASS_MASS_STORAGE_SAS		0x07
#define USB_SUBCLASS_MASS_STORAGE_NVM		0x08
#define USB_INTERFACE_NVM_VND					0x00
#define USB_INTERFACE_NVM_NVMHCI10			0x01
#define USB_SUBCLASS_MASS_STORAGE_MISC		0x80

/* network subclass 0x02 */
#define USB_SUBCLASS_NETWORK_ETHERNET			0x00
#define USB_SUBCLASS_NETWORK_TOKENRING			0x01
#define USB_SUBCLASS_NETWORK_FDDI				0x02
#define USB_SUBCLASS_NETWORK_ATM					0x03
#define USB_SUBCLASS_NETWORK_ISDN				0x04
#define USB_SUBCLASS_NETWORK_WORLDFIP			0x05
#define USB_SUBCLASS_NETWORK_USBMGMULTICOMP	0x06
#define USB_SUBCLASS_NETWORK_INFINIBAND		0x07
#define USB_SUBCLASS_NETWORK_MISC				0x80

/* display subclass 0x03 */
#define USB_SUBCLASS_DISPLAY_VGA		0x00
#define USB_INTERFACE_VGA_VGA			0x00
#define USB_INTERFACE_VGA_8514		0x01
#define USB_SUBCLASS_DISPLAY_XGA		0x01
#define USB_SUBCLASS_DISPLAY_3D		0x02
#define USB_SUBCLASS_DISPLAY_MISC	0x80

/* multimedia subclass 0x04 */
#define USB_SUBCLASS_MULTIMEDIA_VIDEO			0x00
#define USB_SUBCLASS_MULTIMEDIA_AUDIO			0x01
#define USB_SUBCLASS_MULTIMEDIA_TELEPHONY		0x02
#define USB_SUBCLASS_MULTIMEDIA_HDAUDIO		0x03
#define USB_SUBCLASS_MULTIMEDIA_MISC			0x80

/* memory subclass 0x05 */
#define USB_SUBCLASS_MEMORY_RAM		0x00
#define USB_SUBCLASS_MEMORY_FLASH	0x01
#define USB_SUBCLASS_MEMORY_MISC		0x80

/* bridge subclass 0x06 */
#define USB_SUBCLASS_BRIDGE_HOST				0x00
#define USB_SUBCLASS_BRIDGE_ISA				0x01
#define USB_SUBCLASS_BRIDGE_EISA				0x02
#define USB_SUBCLASS_BRIDGE_MC				0x03
#define USB_SUBCLASS_BRIDGE_USB				0x04
#define USB_INTERFACE_BRIDGE_USB_USB		0x00
#define USB_INTERFACE_BRIDGE_USB_SUBDEC	0x01
#define USB_SUBCLASS_BRIDGE_PCMCIA			0x05
#define USB_SUBCLASS_BRIDGE_NUBUS			0x06
#define USB_SUBCLASS_BRIDGE_CARDBUS			0x07
#define USB_SUBCLASS_BRIDGE_RACEWAY			0x08
#define USB_SUBCLASS_BRIDGE_STUSB			0x09
#define USB_INTERFACE_STUSB_PRIMARY			0x40
#define USB_INTERFACE_STUSB_SECONDARY		0x80
#define USB_SUBCLASS_BRIDGE_INFINIBAND		0x0a
#define USB_SUBCLASS_BRIDGE_ADVSW			0x0b
#define USB_INTERFACE_ADVSW_CUSTOM			0x00
#define USB_INTERFACE_ADVSW_ASISIG			0x01
#define USB_SUBCLASS_BRIDGE_MISC				0x80

/* communications subclass 0x07 */
#define USB_SUBCLASS_COMMUNICATIONS_SERIAL		0x00
#define USB_INTERFACE_SERIAL_XT						0x00
#define USB_INTERFACE_SERIAL_16450					0x01
#define USB_INTERFACE_SERIAL_16550					0x02
#define USB_INTERFACE_SERIAL_16650					0x03
#define USB_INTERFACE_SERIAL_16750					0x04
#define USB_INTERFACE_SERIAL_16850					0x05
#define USB_INTERFACE_SERIAL_16950					0x06
#define USB_SUBCLASS_COMMUNICATIONS_PARALLEL		0x01
#define USB_INTERFACE_PARALLEL						0x00
#define USB_INTERFACE_PARALLEL_BIDIRECTIONAL		0x01
#define USB_INTERFACE_PARALLEL_ECP1X				0x02
#define USB_INTERFACE_PARALLEL_IEEE1284_CNTRL	0x03
#define USB_INTERFACE_PARALLEL_IEEE1284_TGT		0xfe
#define USB_SUBCLASS_COMMUNICATIONS_MPSERIAL		0x02
#define USB_SUBCLASS_COMMUNICATIONS_MODEM			0x03
#define USB_INTERFACE_MODEM							0x00
#define USB_INTERFACE_MODEM_HAYES16450				0x01
#define USB_INTERFACE_MODEM_HAYES16550				0x02
#define USB_INTERFACE_MODEM_HAYES16650				0x03
#define USB_INTERFACE_MODEM_HAYES16750				0x04
#define USB_SUBCLASS_COMMUNICATIONS_GPIB			0x04
#define USB_SUBCLASS_COMMUNICATIONS_SMARTCARD	0x05
#define USB_SUBCLASS_COMMUNICATIONS_MISC			0x80

/* system subclass 0x08 */
#define USB_SUBCLASS_SYSTEM_PIC				0x00
#define USB_INTERFACE_PIC_8259				0x00
#define USB_INTERFACE_PIC_ISA					0x01
#define USB_INTERFACE_PIC_EISA				0x02
#define USB_INTERFACE_PIC_IOAPIC				0x10
#define USB_INTERFACE_PIC_IOXAPIC			0x20
#define USB_SUBCLASS_SYSTEM_DMA				0x01
#define USB_INTERFACE_DMA_8237				0x00
#define USB_INTERFACE_DMA_ISA					0x01
#define USB_INTERFACE_DMA_EISA				0x02
#define USB_SUBCLASS_SYSTEM_TIMER			0x02
#define USB_INTERFACE_TIMER_8254				0x00
#define USB_INTERFACE_TIMER_ISA				0x01
#define USB_INTERFACE_TIMER_EISA				0x02
#define USB_INTERFACE_TIMER_HPET				0x03
#define USB_SUBCLASS_SYSTEM_RTC				0x03
#define USB_INTERFACE_RTC_GENERIC			0x00
#define USB_INTERFACE_RTC_ISA					0x01
#define USB_SUBCLASS_SYSTEM_USBHOTPLUG		0x04
#define USB_SUBCLASS_SYSTEM_SDHC				0x05
#define USB_SUBCLASS_SYSTEM_IOMMU			0x06
#define USB_SUBCLASS_SYSTEM_RCEC				0x07
#define USB_SUBCLASS_SYSTEM_MISC				0x80

/* input subclass 0x09 */
#define USB_SUBCLASS_INPUT_KEYBOARD			0x00
#define USB_SUBCLASS_INPUT_DIGITIZER		0x01
#define USB_SUBCLASS_INPUT_MOUSE				0x02
#define USB_SUBCLASS_INPUT_SCANNER			0x03
#define USB_SUBCLASS_INPUT_GAMEPORT			0x04
#define USB_INTERFACE_GAMEPORT_GENERIC		0x00
#define USB_INTERFACE_GAMEPORT_LEGACY		0x10
#define USB_SUBCLASS_INPUT_MISC				0x80

/* dock subclass 0x0A */
#define USB_SUBCLASS_DOCK_GENERIC			0x00
#define USB_SUBCLASS_DOCK_MISC				0x80

/* processor subclass 0x0B */
#define	USB_SUBCLASS_PROCESSOR_386			0x00
#define	USB_SUBCLASS_PROCESSOR_486			0x01
#define	USB_SUBCLASS_PROCESSOR_PENTIUM	0x02
#define	USB_SUBCLASS_PROCESSOR_ALPHA		0x10
#define	USB_SUBCLASS_PROCESSOR_POWERPC	0x20
#define	USB_SUBCLASS_PROCESSOR_MIPS		0x30
#define	USB_SUBCLASS_PROCESSOR_COPROC		0x40
#define	USB_SUBCLASS_PROCESSOR_MISC		0x80

/* serial bus subclass 0x0C */
#define USB_SUBCLASS_SERIALBUS_FIREWIRE			0x00
#define USB_INTERFACE_IEEE1394_FIREWIRE			0x00
#define USB_INTERFACE_IEEE1394_OPENHCI				0x10
#define USB_SUBCLASS_SERIALBUS_ACCESS				0x01
#define USB_SUBCLASS_SERIALBUS_SSA					0x02
#define USB_SUBCLASS_SERIALBUS_USB					0x03
#define USB_INTERFACE_USB_UHCI						0x00
#define USB_INTERFACE_USB_OHCI						0x10
#define USB_INTERFACE_USB_EHCI						0x20
#define USB_INTERFACE_USB_XHCI						0x30
#define USB_INTERFACE_USB_OTHERHC					0x80
#define USB_INTERFACE_USB_DEVICE						0xfe
#define USB_SUBCLASS_SERIALBUS_FIBRECHANNEL		0x04
#define USB_SUBCLASS_SERIALBUS_SMBUS				0x05
#define USB_SUBCLASS_SERIALBUS_INFINIBAND			0x06	/* deprecated */
#define USB_SUBCLASS_SERIALBUS_IPMI					0x07
#define USB_INTERFACE_IPMI_SMIC						0x00
#define USB_INTERFACE_IPMI_KBD						0x01
#define USB_INTERFACE_IPMI_BLOCKXFER				0x02
#define USB_SUBCLASS_SERIALBUS_SERCOS				0x08
#define USB_SUBCLASS_SERIALBUS_CANBUS				0x09
#define USB_SUBCLASS_SERIALBUS_MISC					0x80

/* wireless subclass 0x0D */
#define USB_SUBCLASS_WIRELESS_IRDA				0x00
#define USB_SUBCLASS_WIRELESS_CONSUMERIR		0x01
#define USB_INTERFACE_CONSUMERIR					0x00
#define USB_INTERFACE_UWB							0x10
#define USB_SUBCLASS_WIRELESS_RF					0x10
#define USB_SUBCLASS_WIRELESS_BLUETOOTH		0x11
#define USB_SUBCLASS_WIRELESS_BROADBAND		0x12
#define USB_SUBCLASS_WIRELESS_802_11A			0x20
#define USB_SUBCLASS_WIRELESS_802_11B			0x21
#define USB_SUBCLASS_WIRELESS_MISC				0x80

/* I2O (Intelligent I/O) subclass 0x0E */
#define USB_SUBCLASS_I2O_STANDARD		0x00
#define USB_INTERFACE_I2O_FIFOAT40		0x00
#define USB_SUBCLASS_I2O_MISC				0x80

/* satellite communication subclass 0x0F */
#define USB_SUBCLASS_SATCOM_TV			0x01
#define USB_SUBCLASS_SATCOM_AUDIO		0x02
#define USB_SUBCLASS_SATCOM_VOICE		0x03
#define USB_SUBCLASS_SATCOM_DATA			0x04
#define USB_SUBCLASS_SATCOM_MISC			0x80

/* encryption/decryption subclass 0x10 */
#define USB_SUBCLASS_CRYPTO_NETCOMP				0x00
#define USB_SUBCLASS_CRYPTO_ENTERTAINMENT		0x10
#define USB_SUBCLASS_CRYPTO_MISC					0x80

/* data acquisition and signal processing subclass 0x11 */
#define USB_SUBCLASS_DASP_DPIO			0x00
#define USB_SUBCLASS_DASP_TIMEFREQ		0x01
#define USB_SUBCLASS_DASP_SYNC			0x10
#define USB_SUBCLASS_DASP_MGMT			0x20
#define USB_SUBCLASS_DASP_MISC			0x80

/*
 * USB BIST/Header Type/Latency Timer/Cache Line Size Register.
 * -------------------------------------------------------------------------------------- */

#define USB_BHLC_REG		0x0c

#define USB_BIST_SHIFT_BITS		24
#define USB_BIST_BITMASK			0xff
#define USB_BIST(bhlcr)				(((bhlcr) >> USB_BIST_SHIFT_BITS) & USB_BIST_BITMASK)

#define USB_HDRTYPE_SHIFT_BITS	16
#define USB_HDRTYPE_BITMASK		0xff
#define USB_HDRTYPE(bhlcr)			(((bhlcr) >> USB_HDRTYPE_SHIFT_BITS) & USB_HDRTYPE_BITMASK)

#define USB_HDRTYPE_TYPE(bhlcr)				(USB_HDRTYPE(bhlcr) & 0x7f)
#define USB_HDRTYPE_IS_MULTIFUNC(bhlcr)	((USB_HDRTYPE(bhlcr) & 0x80) != 0)

#define USB_LATTIMER_SHIFT_BITS		8
#define USB_LATTIMER_BITMASK			0xff
#define USB_LATTIMER(bhlcr)			(((bhlcr) >> USB_LATTIMER_SHIFT_BITS) & USB_LATTIMER_BITMASK)

#define USB_CACHELINE_SHIFT_BITS		0
#define USB_CACHELINE_BITMASK			0xff
#define USB_CACHELINE(bhlcr)			(((bhlcr) >> USB_CACHELINE_SHIFT_BITS) & USB_CACHELINE_BITMASK)

#define USB_BHLC_CODE(bist,type,multi,latency,cacheline)	\
	((((bist) & USB_BIST_BITMASK) << USB_BIST_SHIFT_BITS) 				|		\
	(((type) & USB_HDRTYPE_BITMASK) << USB_HDRTYPE_SHIFT_BITS) 			|		\
	(((multi) ? 0x80:0) << USB_HDRTYPE_SHIFT_BITS) 							|		\
	(((latency) & USB_LATTIMER_BITMASK) << USB_LATTIMER_SHIFT_BITS)	|		\
	(((cacheline) & USB_CACHELINE_BITMASK) << USB_CACHELINE_SHIFT_BITS))

/*
 * USB header type.
 * -------------------------------------------------------------------------------------- */
#define USB_HDRTYPE_DEVICE		0	/* USB/USBX/Cardbus */
#define USB_HDRTYPE_PPB			1	/* USB/USBX/Cardbus */
#define USB_HDRTYPE_PCB			2	/* USB/USBX/Cardbus */
#define USB_HDRTYPE_EP			0	/* USB Express End-Point */
#define USB_HDRTYPE_RC			1	/* USB Express Root-Complex */

/*
 * Mapping registers.
 * -------------------------------------------------------------------------------------- */
#define USB_MAPREG_START		0x10
#define USB_MAPREG_END			0x28
#define USB_MAPREG_ROM			0x30
#define USB_MAPREG_PPB_END		0x18
#define USB_MAPREG_PCB_END		0x14

/*
 * Base Adddress Registers (BARs).
 * -------------------------------------------------------------------------------------- */
#define USB_BAR_0		0x10
#define USB_BAR_1		0x14
#define USB_BAR_2		0x18
#define USB_BAR_3		0x1C
#define USB_BAR_4		0x20
#define USB_BAR_5		0x24

#define USB_BAR(n)		(USB_MAPREG_START + 4 * (n))

#define USB_MMIO_ADDR_TYPE_BITMASK		0x00000001
#define USB_MMIO_ADDR_TYPE(bar)			((bar) & USB_MMIO_ADDR_TYPE_BITMASK)

#define USB_BAR_TYPE_MMIO		0x0
#define USB_BAR_TYPE_IO			0x1

#define USB_MMIO_ADDR_TYPE_MEM_BITMASK			0x00000006
#define USB_MMIO_ADDR_TYPE_MEM_TYPE(bar)		((bar) & USB_MMIO_ADDR_TYPE_MEM_BITMASK)

#define USB_MMIO_ADDR_TYPE_32BIT			0x0
#define USB_MMIO_ADDR_TYPE_32BIT_1M		0x2
#define USB_MMIO_ADDR_TYPE_64BIT			0x4

#define USB_MAPREG_MEM_PREFETCHABLE(mr)				\
	    (((mr) & USB_MAPREG_MEM_PREFETCHABLE_BITMASK) != 0)
#define USB_MAPREG_MEM_PREFETCHABLE_BITMASK	0x00000008

#define USB_MAPREG_MEM_ADDR(mr)						\
	    ((mr) & USB_MAPREG_MEM_ADDR_BITMASK)
#define USB_MAPREG_MEM_SIZE(mr)						\
	    (USB_MAPREG_MEM_ADDR(mr) & -USB_MAPREG_MEM_ADDR(mr))
#define USB_MAPREG_MEM_ADDR_BITMASK		0xfffffff0

#define USB_MAPREG_MEM64_ADDR(mr)					\
	    ((mr) & USB_MAPREG_MEM64_ADDR_BITMASK)
#define USB_MAPREG_MEM64_SIZE(mr)					\
	    (USB_MAPREG_MEM64_ADDR(mr) & -USB_MAPREG_MEM64_ADDR(mr))
#define USB_MAPREG_MEM64_ADDR_BITMASK		0xfffffffffffffff0ULL

#define USB_MAPREG_IO_ADDR(mr)						\
	    ((mr) & USB_MAPREG_IO_ADDR_BITMASK)
#define USB_MAPREG_IO_SIZE(mr)						\
	    (USB_MAPREG_IO_ADDR(mr) & -USB_MAPREG_IO_ADDR(mr))
#define USB_MAPREG_IO_ADDR_BITMASK			0xfffffffc

#define USB_MAPREG_SIZE_TO_BITMASK(size)					\
	    (-(size))

#define USB_MAPREG_NUM(offset)						\
	    (((unsigned)(offset)-USB_MAPREG_START)/4)

/*
 * Cardbus CIS pointer (USB rev. 2.1)
 * -------------------------------------------------------------------------------------- */
#define USB_CARDBUS_CIS_REG	0x28

/*
 * Subsystem identification register; contains a vendor ID and a device ID.
 * Types/macros for USB_ID_REG apply.
 * (USB rev. 2.1)
 */
#define USB_SUBSYS_ID_REG 0x2c

#define USB_SUBSYS_VENDOR_BITMASK	__BITS(15, 0)
#define USB_SUBSYS_ID_BITMASK		__BITS(31, 16)

#define USB_SUBSYS_VENDOR(__subsys_id)	\
    __SHIFT_BITSOUT(__subsys_id, USB_SUBSYS_VENDOR_BITMASK)

#define USB_SUBSYS_ID(__subsys_id)	\
    __SHIFT_BITSOUT(__subsys_id, USB_SUBSYS_ID_BITMASK)

/*
 * Capabilities link list (USB rev. 2.2)
 * -------------------------------------------------------------------------------------- */

#define USB_CAPLISTPTR_REG					0x34	/* header type 0 */
#define USB_CARDBUS_CAPLISTPTR_REG		0x14	/* header type 2 */
#define USB_CAPLIST_PTR(cpr)				((cpr) & 0xff)
#define USB_CAPLIST_NEXT(cr)				(((cr) >> 8) & 0xff)
#define USB_CAPLIST_CAP(cr)				((cr) & 0xff)

#define USB_CAP_RESERVED0			0x00
#define USB_CAP_PWRMGMT				0x01
#define USB_CAP_AGP					0x02
#define USB_CAP_AGP_MAJOR(cr)		(((cr) >> 20) & 0xf)
#define USB_CAP_AGP_MINOR(cr)		(((cr) >> 16) & 0xf)
#define USB_CAP_VPD					0x03
#define USB_CAP_SLOTID				0x04
#define USB_CAP_MSI					0x05
#define USB_CAP_CUSB_HOTSWAP		0x06
#define USB_CAP_USBX					0x07
#define USB_CAP_LDT					0x08	/* HyperTransport */
#define USB_CAP_VENDSPEC			0x09
#define USB_CAP_DEBUGPORT			0x0a
#define USB_CAP_CUSB_RSRCCTL		0x0b
#define USB_CAP_HOTPLUG				0x0c
#define USB_CAP_SUBVENDOR			0x0d
#define USB_CAP_AGP8					0x0e
#define USB_CAP_SECURE				0x0f
#define USB_CAP_USBEXPRESS     	0x10
#define USB_CAP_MSIX					0x11
#define USB_CAP_SATA					0x12
#define USB_CAP_USBAF				0x13

/*
 * Capability ID: 0x01
 * Power Management Capability; access via capability pointer.
 * -------------------------------------------------------------------------------------- */

/* Power Management Capability Register */
#define USB_PMCR_SHIFT_BITS			16
#define USB_PMCR							0x02
#define USB_PMCR_VERSION_BITMASK		0x0007
#define USB_PMCR_VERSION_10			0x0001
#define USB_PMCR_VERSION_11			0x0002
#define USB_PMCR_VERSION_12			0x0003
#define USB_PMCR_PME_CLOCK				0x0008
#define USB_PMCR_DSI						0x0020
#define USB_PMCR_AUXCUR_BITMASK		0x01c0
#define USB_PMCR_AUXCUR_0				0x0000
#define USB_PMCR_AUXCUR_55				0x0040
#define USB_PMCR_AUXCUR_100			0x0080
#define USB_PMCR_AUXCUR_160			0x00c0
#define USB_PMCR_AUXCUR_220			0x0100
#define USB_PMCR_AUXCUR_270			0x0140
#define USB_PMCR_AUXCUR_320			0x0180
#define USB_PMCR_AUXCUR_375			0x01c0
#define USB_PMCR_D1SUPP					0x0200
#define USB_PMCR_D2SUPP					0x0400
#define USB_PMCR_PME_D0					0x0800
#define USB_PMCR_PME_D1					0x1000
#define USB_PMCR_PME_D2					0x2000
#define USB_PMCR_PME_D3HOT				0x4000
#define USB_PMCR_PME_D3COLD			0x8000
/*
 * Power Management Control Status Register, Bridge Support Extensions Register
 * and Data Register.
 * -------------------------------------------------------------------------------------- */

#define USB_PMCSR							0x04
#define USB_PMCSR_STATE_BITMASK		0x00000003
#define USB_PMCSR_STATE_D0				0x00000000
#define USB_PMCSR_STATE_D1				0x00000001
#define USB_PMCSR_STATE_D2				0x00000002
#define USB_PMCSR_STATE_D3				0x00000003
#define USB_PMCSR_NO_SOFTRST			0x00000008
#define USB_PMCSR_PME_EN				0x00000100
#define USB_PMCSR_DATASEL_BITMASK	0x00001e00
#define USB_PMCSR_DATASCL_BITMASK	0x00006000
#define USB_PMCSR_PME_STS				0x00008000
#define USB_PMCSR_B2B3_SUPPORT		0x00400000
#define USB_PMCSR_BPCC_EN				0x00800000

/*
 * Capability ID: 0x02
 * AGP
 */

/*
 * Capability ID: 0x03
 * Vital Product Data; access via capability pointer (USB rev 2.2).
 * -------------------------------------------------------------------------------------- */
#define USB_VPD_ADDRESS_BITMASK		0x7fff
#define USB_VPD_ADDRESS_SHIFT_BITS	16
#define USB_VPD_ADDRESS(ofs)			(((ofs) & USB_VPD_ADDRESS_BITMASK) << USB_VPD_ADDRESS_SHIFT_BITS)
#define USB_VPD_DATAREG(ofs)			((ofs) + 4)
#define USB_VPD_OPFLAG					0x80000000

/*
 * Capability ID: 0x04
 * Slot ID
 */

/*
 * Capability ID: 0x05
 * MSI
 */

#define USB_MSI_CTL		0x0	/* Message Control Register offset */
#define USB_MSI_MADDR		0x4	/* Message Address Register (least
					 * significant bits) offset
					 */
#define USB_MSI_MADDR64_LO	0x4	/* 64-bit Message Address Register
					 * (least significant bits) offset
					 */
#define USB_MSI_MADDR64_HI	0x8	/* 64-bit Message Address Register
					 * (most significant bits) offset
					 */
#define USB_MSI_MDATA		0x8	/* Message Data Register offset */
#define USB_MSI_MDATA64		0xC	/* 64-bit Message Data Register
					 * offset
					 */
#define USB_MSI_BITMASK		0x10	/* Vector Mask register */
#define USB_MSI_PENDING		0x14	/* Vector Pending register */

#define USB_MSI_CTL_BITMASK	__BITS(31, 16)
#define USB_MSI_CTL_PERVEC_BITMASK	__SHIFT_BITSIN(__BIT(8), USB_MSI_CTL_BITMASK)
#define USB_MSI_CTL_64BIT_ADDR	__SHIFT_BITSIN(__BIT(7), USB_MSI_CTL_BITMASK)
#define USB_MSI_CTL_MME_BITMASK	__SHIFT_BITSIN(__BITS(6, 4), USB_MSI_CTL_BITMASK)
#define USB_MSI_CTL_MMC_BITMASK	__SHIFT_BITSIN(__BITS(3, 1), USB_MSI_CTL_BITMASK)
#define USB_MSI_CTL_MSI_ENABLE	__SHIFT_BITSIN(__BIT(0), USB_MSI_CTL_BITMASK)

/*
 * MSI Message Address is at offset 4.
 * MSI Message Upper Address (if 64bit) is at offset 8.
 * MSI Message data is at offset 8 or 12 and is 16 bits.
 * [16 bit reserved field]
 * MSI Mask Bits (32 bit field)
 * MSI Pending Bits (32 bit field)
 * -------------------------------------------------------------------------------------- */

/*
 * USB-X Capability ID: 0x07
 * USB-X capability register has two different layouts. One is for bridge
 * function. Another is for non-bridge functions.
 * -------------------------------------------------------------------------------------- */

/* For non-bridge functions */

/*
 * Command. 16 bits at offset 2 (e.g. upper 16 bits of the first 32-bit
 * word at the capability; the lower 16 bits are the capability ID and
 * next capability pointer).
 *
 * Since we always read USB config space in 32-bit words, we define these
 * as 32-bit values, offset and shifted appropriately.  Make sure you perform
 * the appropriate R/M/W cycles!
 */
#define USBX_CMD								0x00
#define USBX_CMD_PERR_RECOVER				0x00010000
#define USBX_CMD_RELAXED_ORDER			0x00020000
#define USBX_CMD_BYTECNT_BITMASK			0x000c0000
#define USBX_CMD_BYTECNT_SHIFT_BITS		18
#define USBX_CMD_BYTECNT(reg)				(512 << (((reg) & USBX_CMD_BYTECNT_BITMASK) >> USBX_CMD_BYTECNT_SHIFT_BITS))
#define USBX_CMD_BCNT_512					0x00000000
#define USBX_CMD_BCNT_1024					0x00040000
#define USBX_CMD_BCNT_2048					0x00080000
#define USBX_CMD_BCNT_4096					0x000c0000
#define USBX_CMD_SPLTRANS_BITMASK		0x00700000
#define USBX_CMD_SPLTRANS_SHIFT_BITS	20
#define USBX_CMD_SPLTRANS_1				0x00000000
#define USBX_CMD_SPLTRANS_2				0x00100000
#define USBX_CMD_SPLTRANS_3				0x00200000
#define USBX_CMD_SPLTRANS_4				0x00300000
#define USBX_CMD_SPLTRANS_8				0x00400000
#define USBX_CMD_SPLTRANS_12				0x00500000
#define USBX_CMD_SPLTRANS_16				0x00600000
#define USBX_CMD_SPLTRANS_32				0x00700000

/*
 * Status. 32 bits at offset 4.
 */
#define USBX_STATUS		0x04
#define USBX_STATUS_FN_BITMASK	0x00000007
#define USBX_STATUS_DEV_BITMASK	0x000000f8
#define USBX_STATUS_DEV_SHIFT_BITS	3
#define USBX_STATUS_BUS_BITMASK	0x0000ff00
#define USBX_STATUS_BUS_SHIFT_BITS	8
#define USBX_STATUS_FN(val)	((val) & USBX_STATUS_FN_BITMASK)
#define USBX_STATUS_DEV(val)	\
	(((val) & USBX_STATUS_DEV_BITMASK) >> USBX_STATUS_DEV_SHIFT_BITS)
#define USBX_STATUS_BUS(val)	\
	(((val) & USBX_STATUS_BUS_BITMASK) >> USBX_STATUS_BUS_SHIFT_BITS)
#define USBX_STATUS_64BIT	0x00010000	/* 64bit device */
#define USBX_STATUS_133		0x00020000	/* 133MHz capable */
#define USBX_STATUS_SPLDISC	0x00040000	/* Split completion discarded*/
#define USBX_STATUS_SPLUNEX	0x00080000	/* Unexpected split complet. */
#define USBX_STATUS_DEVCPLX	0x00100000	/* Device Complexity */
#define USBX_STATUS_MAXB_BITMASK	0x00600000	/* MAX memory read Byte count*/
#define USBX_STATUS_MAXB_SHIFT_BITS	21
#define USBX_STATUS_MAXB_512	0x00000000
#define USBX_STATUS_MAXB_1024	0x00200000
#define USBX_STATUS_MAXB_2048	0x00400000
#define USBX_STATUS_MAXB_4096	0x00600000
#define USBX_STATUS_MAXST_BITMASK	0x03800000	/* MAX outstand. Split Trans.*/
#define USBX_STATUS_MAXST_SHIFT_BITS	23
#define USBX_STATUS_MAXST_1	0x00000000
#define USBX_STATUS_MAXST_2	0x00800000
#define USBX_STATUS_MAXST_3	0x01000000
#define USBX_STATUS_MAXST_4	0x01800000
#define USBX_STATUS_MAXST_8	0x02000000
#define USBX_STATUS_MAXST_12	0x02800000
#define USBX_STATUS_MAXST_16	0x03000000
#define USBX_STATUS_MAXST_32	0x03800000
#define USBX_STATUS_MAXRS_BITMASK	0x1c000000	/* MAX cumulative Read Size */
#define USBX_STATUS_MAXRS_SHIFT_BITS	26
#define USBX_STATUS_MAXRS_1K	0x00000000
#define USBX_STATUS_MAXRS_2K	0x04000000
#define USBX_STATUS_MAXRS_4K	0x08000000
#define USBX_STATUS_MAXRS_8K	0x0c000000
#define USBX_STATUS_MAXRS_16K	0x10000000
#define USBX_STATUS_MAXRS_32K	0x14000000
#define USBX_STATUS_MAXRS_64K	0x18000000
#define USBX_STATUS_MAXRS_128K	0x1c000000
#define USBX_STATUS_SCERR	0x20000000	/* rcv. Split Completion ERR.*/
#define USBX_STATUS_266		0x40000000	/* 266MHz capable */
#define USBX_STATUS_533		0x80000000	/* 533MHz capable */

/* For bridge function */

#define USBX_BRIDGE_2ND_STATUS	0x00
#define USBX_BRIDGE_ST_64BIT	0x00010000	/* Same as USBX_STATUS (nonb)*/
#define USBX_BRIDGE_ST_133	0x00020000	/* Same as USBX_STATUS (nonb)*/
#define USBX_BRIDGE_ST_SPLDISC	0x00040000	/* Same as USBX_STATUS (nonb)*/
#define USBX_BRIDGE_ST_SPLUNEX	0x00080000	/* Same as USBX_STATUS (nonb)*/
#define USBX_BRIDGE_ST_SPLOVRN	0x00100000	/* Split completion overrun */
#define USBX_BRIDGE_ST_SPLRQDL	0x00200000	/* Split request delayed */
#define USBX_BRIDGE_2NDST_CLKF	0x03c00000	/* Secondary clock frequency */
#define USBX_BRIDGE_2NDST_CLKF_SHIFT_BITS 22
#define USBX_BRIDGE_2NDST_VER_BITMASK 0x30000000	/* Version */
#define USBX_BRIDGE_2NDST_VER_SHIFT_BITS 28
#define USBX_BRIDGE_ST_266	0x40000000	/* Same as USBX_STATUS (nonb)*/
#define USBX_BRIDGE_ST_533	0x80000000	/* Same as USBX_STATUS (nonb)*/

#define USBX_BRIDGE_PRI_STATUS	0x04
/* Bit 0 to 15 are the same as USBX_STATUS */
/* Bit 16 to 21 are the same as USBX_BRIDGE_2ND_STATUS */
/* Bit 30 and 31 are the same as USBX_BRIDGE_2ND_STATUS */

#define USBX_BRIDGE_UP_STCR	0x08 /* Upstream Split Transaction Control */
#define USBX_BRIDGE_DOWN_STCR	0x0c /* Downstream Split Transaction Control */
/* The layouts of above two registers are the same */
#define USBX_BRIDGE_STCAP	0x0000ffff	/* Sp. Tr. Capacity */
#define USBX_BRIDGE_STCLIM	0xffff0000	/* Sp. Tr. Commitment Limit */
#define USBX_BRIDGE_STCLIM_SHIFT_BITS 16

/*
 * Capability ID: 0x08
 * HyperTransport
 */

#define USB_HT_CMD	0x00	/* Capability List & Command Register */
#define USB_HT_CMD_BITMASK		__BITS(31, 16)
#define USB_HT_MSI_ENABLED	__BIT(16)
#define USB_HT_MSI_FIXED	__BIT(17)
#define USB_HT_CAP(cr) ((((cr) >> 27) < 0x08) ?				      \
    (((cr) >> 27) & 0x1c) : (((cr) >> 27) & 0x1f))
#define USB_HT_CAPMASK		__BITS(31, 27)
#define USB_HT_CAP_SLAVE	__SHIFT_BITSIN(0b00000, USB_HT_CAPMASK) /* 000xx */
#define USB_HT_CAP_HOST		__SHIFT_BITSIN(0b00100, USB_HT_CAPMASK) /* 001xx */
#define USB_HT_CAP_SWITCH	__SHIFT_BITSIN(0b01000, USB_HT_CAPMASK)
#define USB_HT_CAP_INTERRUPT	__SHIFT_BITSIN(0b10000, USB_HT_CAPMASK)
#define USB_HT_CAP_REVID	__SHIFT_BITSIN(0b10001, USB_HT_CAPMASK)
#define USB_HT_CAP_UNITID_CLUMP	__SHIFT_BITSIN(0b10010, USB_HT_CAPMASK)
#define USB_HT_CAP_EXTCNFSPACE	__SHIFT_BITSIN(0b10011, USB_HT_CAPMASK)
#define USB_HT_CAP_ADDRMAP	__SHIFT_BITSIN(0b10100, USB_HT_CAPMASK)
#define USB_HT_CAP_MSIMAP	__SHIFT_BITSIN(0b10101, USB_HT_CAPMASK)
#define USB_HT_CAP_DIRECTROUTE	__SHIFT_BITSIN(0b10110, USB_HT_CAPMASK)
#define USB_HT_CAP_VCSET	__SHIFT_BITSIN(0b10111, USB_HT_CAPMASK)
#define USB_HT_CAP_RETRYMODE	__SHIFT_BITSIN(0b11000, USB_HT_CAPMASK)
#define USB_HT_CAP_X86ENCODE	__SHIFT_BITSIN(0b11001, USB_HT_CAPMASK)
#define USB_HT_CAP_GEN3		__SHIFT_BITSIN(0b11010, USB_HT_CAPMASK)
#define USB_HT_CAP_FLE		__SHIFT_BITSIN(0b11011, USB_HT_CAPMASK)
#define USB_HT_CAP_PM		__SHIFT_BITSIN(0b11100, USB_HT_CAPMASK)
#define USB_HT_CAP_HIGHNODECNT	__SHIFT_BITSIN(0b11101, USB_HT_CAPMASK)

#define USB_HT_MSI_ADDR_LO	0x04
#define USB_HT_MSI_ADDR_HI	0x08
#define USB_HT_MSI_FIXED_ADDR	0xfee00000UL

/*
 * Capability ID: 0x09
 * Vendor Specific
 */
#define USB_VENDORSPECIFIC_SHIFT_BITS	16
#define USB_VENDORSPECIFIC		0x02

/*
 * Capability ID: 0x0a
 * Debug Port
 */
#define USB_DEBUG_BASER		0x00	/* Debug Base Register */
#define USB_DEBUG_BASER_SHIFT_BITS	16
#define USB_DEBUG_PORTOFF_SHIFT_BITS	16
#define USB_DEBUG_PORTOFF_BITMASK	0x1fff0000	/* Debug port offset */
#define USB_DEBUG_BARNUM_SHIFT_BITS	29
#define USB_DEBUG_BARNUM_BITMASK	0xe0000000	/* BAR number */

/*
 * Capability ID: 0x0b
 * Compact USB
 */

/*
 * Capability ID: 0x0c
 * Hotplug
 */

/*
 * Capability ID: 0x0d
 * Subsystem
 */
#define USB_CAP_SUBSYS_ID 0x04
/* bit field layout is the same as USB_SUBSYS_ID_REG's one */

/*
 * Capability ID: 0x0e
 * AGP8
 */

/*
 * Capability ID: 0x0f
 * Secure
 */

/*
 * Capability ID: 0x10
 * USB Express; access via capability pointer.
 */
#define USBE_XCAP					0x00	/* Capability List & Capabilities Register */
#define USBE_XCAP_BITMASK		__BITS(31, 16)
/* Capability Version */
#define USBE_XCAP_VER_BITMASK			__SHIFT_BITSIN(__BITS(3, 0), USBE_XCAP_BITMASK)
#define USBE_XCAP_VER_1					__SHIFT_BITSIN(1, USBE_XCAP_VER_BITMASK)
#define USBE_XCAP_VER_2					__SHIFT_BITSIN(2, USBE_XCAP_VER_BITMASK)
#define USBE_XCAP_TYPE_BITMASK		__SHIFT_BITSIN(__BITS(7, 4), USBE_XCAP_BITMASK)
#define USBE_XCAP_TYPE_USBE_DEV		__SHIFT_BITSIN(0x0, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_USB_DEV		__SHIFT_BITSIN(0x1, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_ROOT			__SHIFT_BITSIN(0x4, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_UP				__SHIFT_BITSIN(0x5, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_DOWN			__SHIFT_BITSIN(0x6, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_USBE2USB		__SHIFT_BITSIN(0x7, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_USB2USBE		__SHIFT_BITSIN(0x8, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_ROOT_INTEP	__SHIFT_BITSIN(0x9, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_TYPE_ROOT_EVNTC	__SHIFT_BITSIN(0xa, USBE_XCAP_TYPE_BITMASK)
#define USBE_XCAP_SI						__SHIFT_BITSIN(__BIT(8), USBE_XCAP_BITMASK) /* Slot Implemented */
#define USBE_XCAP_IRQ					__SHIFT_BITSIN(__BITS(13, 9), USBE_XCAP_BITMASK)
#define USBE_DCAP	0x04	/* Device Capabilities Register */
#define USBE_DCAP_MAX_PAYLOAD				__BITS(2, 0)   /* Max Payload Size Supported */
#define USBE_DCAP_PHANTOM_FUNCS			__BITS(4, 3)   /* Phantom Functions Supported*/
#define USBE_DCAP_EXT_TAG_FIELD			__BIT(5)       /* Extended Tag Field Support */
#define USBE_DCAP_L0S_LATENCY				__BITS(8, 6)   /* Endpoint L0 Accptbl Latency*/
#define USBE_DCAP_L1_LATENCY				__BITS(11, 9)  /* Endpoint L1 Accptbl Latency*/
#define USBE_DCAP_ATTN_BUTTON				__BIT(12)      /* Attention Indicator Button */
#define USBE_DCAP_ATTN_IND					__BIT(13)      /* Attention Indicator Present*/
#define USBE_DCAP_PWR_IND					__BIT(14)      /* Power Indicator Present */
#define USBE_DCAP_ROLE_ERR_RPT			__BIT(15)      /* Role-Based Error Reporting */
#define USBE_DCAP_SLOT_PWR_LIM_VAL 		__BITS(25, 18) /* Cap. Slot PWR Limit Val */
#define USBE_DCAP_SLOT_PWR_LIM_SCALE	__BITS(27, 26) /* Cap. SlotPWRLimit Scl */
#define USBE_DCAP_FLR						__BIT(28)      /* Function-Level Reset Cap. */
#define USBE_DCSR							0x08	/* Device Control & Status Register */
#define USBE_DCSR_ENA_COR_ERR			__BIT(0)       /* Correctable Error Report En*/
#define USBE_DCSR_ENA_NFER				__BIT(1)       /* Non-Fatal Error Report En. */
#define USBE_DCSR_ENA_FER				__BIT(2)       /* Fatal Error Reporting Enabl*/
#define USBE_DCSR_ENA_URR				__BIT(3)       /* Unsupported Request Rpt En */
#define USBE_DCSR_ENA_RELAX_ORD		__BIT(4)       /* Enable Relaxed Ordering */
#define USBE_DCSR_MAX_PAYLOAD			__BITS(7, 5)   /* Max Payload Size */
#define USBE_DCSR_EXT_TAG_FIELD		__BIT(8)       /* Extended Tag Field Enable */
#define USBE_DCSR_PHANTOM_FUNCS		__BIT(9)       /* Phantom Functions Enable */
#define USBE_DCSR_AUX_POWER_PM		__BIT(10)      /* Aux Power PM Enable */
#define USBE_DCSR_ENA_NO_SNOOP		__BIT(11)      /* Enable No Snoop */
#define USBE_DCSR_MAX_READ_REQ		__BITS(14, 12) /* Max Read Request Size */
#define USBE_DCSR_BRDG_CFG_RETRY 	__BIT(15)     /* Bridge Config Retry Enable */
#define USBE_DCSR_INITIATE_FLR		__BIT(15)      /* Initiate Function-Level Rst*/
#define USBE_DCSR_CED					__BIT(0 + 16)  /* Correctable Error Detected */
#define USBE_DCSR_NFED					__BIT(1 + 16)  /* Non-Fatal Error Detected */
#define USBE_DCSR_FED					__BIT(2 + 16)  /* Fatal Error Detected */
#define USBE_DCSR_URD					__BIT(3 + 16)  /* Unsupported Req. Detected */
#define USBE_DCSR_AUX_PWR				__BIT(4 + 16)  /* Aux Power Detected */
#define USBE_DCSR_TRANSACTION_PND	__BIT(5 + 16) /* Transaction Pending */
#define USBE_LCAP							0x0c	/* Link Capabilities Register */
#define USBE_LCAP_MAX_SPEED			__BITS(3, 0)   /* Max Link Speed */
#define USBE_LCAP_MAX_WIDTH			__BITS(9, 4)   /* Maximum Link Width */
#define USBE_LCAP_ASPM					__BITS(11, 10) /* Active State Link PM Supp. */
#define USBE_LCAP_L0S_EXIT				__BITS(14, 12) /* L0s Exit Latency */
#define USBE_LCAP_L1_EXIT				__BITS(17, 15) /* L1 Exit Latency */
#define USBE_LCAP_CLOCK_PM				__BIT(18)      /* Clock Power Management */
#define USBE_LCAP_SURPRISE_DOWN		__BIT(19)      /* Surprise Down Err Rpt Cap. */
#define USBE_LCAP_DL_ACTIVE			__BIT(20)      /* Data Link Layer Link Active*/
#define USBE_LCAP_LINK_BW_NOTIFY		__BIT(21)     /* Link BW Notification Capabl*/
#define USBE_LCAP_ASPM_COMPLIANCE	__BIT(22)    /* ASPM Optionally Compliance */
#define USBE_LCAP_PORT					__BITS(31, 24) /* Port Number */
#define USBE_LCSR						0x10	/* Link Control & Status Register */
#define USBE_LCSR_ASPM_L0S			__BIT(0)       /* Active State PM Control L0s*/
#define USBE_LCSR_ASPM_L1			__BIT(1)       /* Active State PM Control L1 */
#define USBE_LCSR_RCB				__BIT(3)       /* Read Completion Boundry Ctl*/
#define USBE_LCSR_LINK_DIS			__BIT(4)       /* Link Disable */
#define USBE_LCSR_RETRAIN			__BIT(5)       /* Retrain Link */
#define USBE_LCSR_COMCLKCFG		__BIT(6)       /* Common Clock Configuration */
#define USBE_LCSR_EXTNDSYNC		__BIT(7)       /* Extended Synch */
#define USBE_LCSR_ENCLKPM			__BIT(8)       /* Enable Clock Power Managmt */
#define USBE_LCSR_HAWD				__BIT(9)       /* HW Autonomous Width Disable*/
#define USBE_LCSR_LBMIE				__BIT(10)      /* Link BW Management Intr En */
#define USBE_LCSR_LABIE				__BIT(11)      /* Link Autonomous BW Intr En */
#define USBE_LCSR_LINKSPEED		__BITS(19, 16) /* Link Speed */
#define USBE_LCSR_NLW				__BITS(25, 20) /* Negotiated Link Width */
#define USBE_LCSR_LINKTRAIN_ERR	__BIT(10 + 16) /* Link Training Error */
#define USBE_LCSR_LINKTRAIN		__BIT(11 + 16) /* Link Training */
#define USBE_LCSR_SLOTCLKCFG 		__BIT(12 + 16) /* Slot Clock Configuration */
#define USBE_LCSR_DLACTIVE			__BIT(13 + 16) /* Data Link Layer Link Active*/
#define USBE_LCSR_LINK_BW_MGMT	__BIT(14 + 16) /* Link BW Management Status */
#define USBE_LCSR_LINK_AUTO_BW	__BIT(15 + 16) /* Link Autonomous BW Status */
#define USBE_SLCAP			0x14	/* Slot Capabilities Register */
#define USBE_SLCAP_ABP		__BIT(0)       /* Attention Button Present */
#define USBE_SLCAP_PCP		__BIT(1)       /* Power Controller Present */
#define USBE_SLCAP_MSP		__BIT(2)       /* MRL Sensor Present */
#define USBE_SLCAP_AIP		__BIT(3)       /* Attention Indicator Present*/
#define USBE_SLCAP_PIP		__BIT(4)       /* Power Indicator Present */
#define USBE_SLCAP_HPS		__BIT(5)       /* Hot-Plug Surprise */
#define USBE_SLCAP_HPC		__BIT(6)       /* Hot-Plug Capable */
#define USBE_SLCAP_SPLV		__BITS(14, 7)  /* Slot Power Limit Value */
#define USBE_SLCAP_SPLS		__BITS(16, 15) /* Slot Power Limit Scale */
#define USBE_SLCAP_EIP		__BIT(17)      /* Electromechanical Interlock*/
#define USBE_SLCAP_NCCS		__BIT(18)      /* No Command Completed Supp. */
#define USBE_SLCAP_PSN		__BITS(31, 19) /* Physical Slot Number */
#define USBE_SLCSR			0x18	/* Slot Control & Status Register */
#define USBE_SLCSR_ABE		__BIT(0)       /* Attention Button Pressed En*/
#define USBE_SLCSR_PFE		__BIT(1)       /* Power Button Pressed Enable*/
#define USBE_SLCSR_MSE		__BIT(2)       /* MRL Sensor Changed Enable */
#define USBE_SLCSR_PDE		__BIT(3)       /* Presence Detect Changed Ena*/
#define USBE_SLCSR_CCE		__BIT(4)       /* Command Completed Intr. En */
#define USBE_SLCSR_HPE		__BIT(5)       /* Hot Plug Interrupt Enable */
#define USBE_SLCSR_AIC		__BITS(7, 6)   /* Attention Indicator Control*/
#define USBE_SLCSR_PIC		__BITS(9, 8)   /* Power Indicator Control */
#define USBE_SLCSR_PCC		__BIT(10)      /* Power Controller Control */
#define USBE_SLCSR_EIC		__BIT(11)      /* Electromechanical Interlock*/
#define USBE_SLCSR_DLLSCE	__BIT(12)      /* DataLinkLayer State Changed*/
#define USBE_SLCSR_ABP		__BIT(0 + 16)  /* Attention Button Pressed */
#define USBE_SLCSR_PFD		__BIT(1 + 16)  /* Power Fault Detected */
#define USBE_SLCSR_MSC		__BIT(2 + 16)  /* MRL Sensor Changed */
#define USBE_SLCSR_PDC		__BIT(3 + 16)  /* Presence Detect Changed */
#define USBE_SLCSR_CC		__BIT(4 + 16)  /* Command Completed */
#define USBE_SLCSR_MS		__BIT(5 + 16)  /* MRL Sensor State */
#define USBE_SLCSR_PDS		__BIT(6 + 16)  /* Presence Detect State */
#define USBE_SLCSR_EIS		__BIT(7 + 16)  /* Electromechanical Interlock*/
#define USBE_SLCSR_LACS		__BIT(8 + 16)  /* Data Link Layer State Chg. */
#define USBE_RCR					0x1c	/* Root Control & Capabilities Reg. */
#define USBE_RCR_SERR_CER		__BIT(0)       /* SERR on Correctable Err. En*/
#define USBE_RCR_SERR_NFER		__BIT(1)       /* SERR on Non-Fatal Error En */
#define USBE_RCR_SERR_FER		__BIT(2)       /* SERR on Fatal Error Enable */
#define USBE_RCR_PME_IE			__BIT(3)       /* PME Interrupt Enable */
#define USBE_RCR_CRS_SVE		__BIT(4)       /* CRS Software Visibility En */
#define USBE_RCR_CRS_SV			__BIT(16)      /* CRS Software Visibility */
#define USBE_RSR						0x20	/* Root Status Register */
#define USBE_RSR_PME_REQESTER		__BITS(15, 0)  /* PME Requester ID */
#define USBE_RSR_PME_STAT			__BIT(16)      /* PME Status */
#define USBE_RSR_PME_PEND			__BIT(17)      /* PME Pending */
#define USBE_DCAP2					0x24	/* Device Capabilities 2 Register */
#define USBE_DCAP2_COMPT_RANGE	__BITS(3,0)    /* Compl. Timeout Ranges Supp */
#define USBE_DCAP2_COMPT_DIS		__BIT(4)       /* Compl. Timeout Disable Supp*/
#define USBE_DCAP2_ARI_FWD			__BIT(5)       /* ARI Forward Supported */
#define USBE_DCAP2_ATOM_ROUT		__BIT(6)       /* AtomicOp Routing Supported */
#define USBE_DCAP2_32ATOM			__BIT(7)       /* 32bit AtomicOp Compl. Supp */
#define USBE_DCAP2_64ATOM			__BIT(8)       /* 64bit AtomicOp Compl. Supp */
#define USBE_DCAP2_128CAS			__BIT(9)       /* 128bit Cas Completer Supp. */
#define USBE_DCAP2_NO_ROPR_PASS	__BIT(10)      /* No RO-enabled PR-PR Passng */
#define USBE_DCAP2_LTR_MEC			__BIT(11)      /* LTR Mechanism Supported */
#define USBE_DCAP2_TPH_COMP		__BITS(13, 12) /* TPH Completer Supported */
#define USBE_DCAP2_OBFF				__BITS(19, 18) /* OBPF */
#define USBE_DCAP2_EXTFMT_FLD		__BIT(20)      /* Extended Fmt Field Support */
#define USBE_DCAP2_EETLP_PREF		__BIT(21)      /* End-End TLP Prefix Support */
#define USBE_DCAP2_MAX_EETLP		__BITS(23, 22) /* Max End-End TLP Prefix Sup */
#define USBE_DCSR2					0x28	/* Device Control & Status 2 Register */
#define USBE_DCSR2_COMPT_VAL		__BITS(3, 0)   /* Completion Timeout Value */
#define USBE_DCSR2_COMPT_DIS		__BIT(4)       /* Completion Timeout Disable */
#define USBE_DCSR2_ARI_FWD			__BIT(5)       /* ARI Forwarding Enable */
#define USBE_DCSR2_ATOM_REQ		__BIT(6)       /* AtomicOp Requester Enable */
#define USBE_DCSR2_ATOM_EBLK		__BIT(7)       /* AtomicOp Egress Blocking */
#define USBE_DCSR2_IDO_REQ			__BIT(8)       /* IDO Request Enable */
#define USBE_DCSR2_IDO_COMP		__BIT(9)       /* IDO Completion Enable */
#define USBE_DCSR2_LTR_MEC			__BIT(10)      /* LTR Mechanism Enable */
#define USBE_DCSR2_OBFF_EN			__BITS(14, 13) /* OBPF Enable */
#define USBE_DCSR2_EETLP			__BIT(15)      /* End-End TLP Prefix Blcking */
#define USBE_LCAP2					0x2c	/* Link Capabilities 2 Register */
#define USBE_LCAP2_SUP_LNKSV		__BITS(7, 1)   /* Supported Link Speeds Vect */
#define USBE_LCAP2_CROSSLNK		__BIT(8)       /* Crosslink Supported */
#define USBE_LCSR2					0x30	/* Link Control & Status 2 Register */
#define USBE_LCSR2_TGT_LSPEED		__BITS(3, 0)   /* Target Link Speed */
#define USBE_LCSR2_ENT_COMPL		__BIT(4)       /* Enter Compliance */
#define USBE_LCSR2_HW_AS_DIS		__BIT(5)       /* HW Autonomous Speed Disabl */
#define USBE_LCSR2_SEL_DEEMP		__BIT(6)       /* Selectable De-emphasis */
#define USBE_LCSR2_TX_MARGIN		__BITS(9, 7)   /* Transmit Margin */
#define USBE_LCSR2_EN_MCOMP		__BIT(10)      /* Enter Modified Compliance */
#define USBE_LCSR2_COMP_SOS		__BIT(11)      /* Compliance SOS */
#define USBE_LCSR2_COMP_DEEMP		__BITS(15, 12) /* Compliance Present/De-emph */
#define USBE_LCSR2_DEEMP_LVL		__BIT(0 + 16)  /* Current De-emphasis Level */
#define USBE_LCSR2_EQ_COMPL		__BIT(1 + 16)  /* Equalization Complete */
#define USBE_LCSR2_EQP1_SUC		__BIT(2 + 16)  /* Equaliz Phase 1 Successful */
#define USBE_LCSR2_EQP2_SUC		__BIT(3 + 16)  /* Equaliz Phase 2 Successful */
#define USBE_LCSR2_EQP3_SUC		__BIT(4 + 16)  /* Equaliz Phase 3 Successful */
#define USBE_LCSR2_LNKEQ_REQ		__BIT(5 + 16)  /* Link Equalization Request */

#define USBE_SLCAP2	0x34	/* Slot Capabilities 2 Register */
#define USBE_SLCSR2	0x38	/* Slot Control & Status 2 Register */

/*
 * Capability ID: 0x11
 * MSIX
 */

#define USB_MSIX_CTL								0x00
#define USB_MSIX_CTL_ENABLE					0x80000000
#define USB_MSIX_CTL_FUNCMASK					0x40000000
#define USB_MSIX_CTL_TBLSIZE_BITMASK		0x07ff0000
#define USB_MSIX_CTL_TBLSIZE_SHIFT_BITS 	16
#define USB_MSIX_CTL_TBLSIZE(ofs)			((((ofs) & USB_MSIX_CTL_TBLSIZE_BITMASK) >> USB_MSIX_CTL_TBLSIZE_SHIFT_BITS) + 1)
/*
 * 2nd DWORD is the Table Offset
 */
#define USB_MSIX_TBLOFFSET					0x04
#define USB_MSIX_TBLOFFSET_BITMASK		0xfffffff8
#define USB_MSIX_TBLBIR_BITMASK			0x00000007
/*
 * 3rd DWORD is the Pending Bitmap Array Offset
 */
#define USB_MSIX_PBAOFFSET					0x08
#define USB_MSIX_PBAOFFSET_BITMASK		0xfffffff8
#define USB_MSIX_PBABIR_BITMASK			0x00000007

struct usb_msix_table_entry {
	uint32_t usb_msix_addr_lo;
	uint32_t usb_msix_addr_hi;
	uint32_t usb_msix_value;
	uint32_t usb_msix_vendor_control;
};
#define USB_MSIX_VENDCTL_BITMASK	0x00000001


/*
 * Capability ID: 0x12
 * SATA
 */

/*
 * Capability ID: 0x13
 * Advanced Feature
 */
#define USB_AFCAPR		0x00	/* Capabilities */
#define USB_AFCAPR_BITMASK		__BITS(31, 24)
#define USB_AF_TP_CAP		__BIT(24)	/* Transaction Pending */
#define USB_AF_FLR_CAP		__BIT(25)	/* Function Level Reset */
#define USB_AFCSR		0x04	/* Control & Status register */
#define USB_AFCR_INITIATE_FLR	__BIT(0)	/* Initiate Function LVL RST */
#define USB_AFSR_TP		__BIT(8)	/* Transaction Pending */


/*
 * Interrupt Configuration Register; contains interrupt pin and line.
 */
#define USB_INTERRUPT_REG		0x3c

#define USB_MAX_LAT_SHIFT_BITS			24
#define USB_MAX_LAT_BITMASK			0xff
#define USB_MAX_LAT(icr) \
	    (((icr) >> USB_MAX_LAT_SHIFT_BITS) & USB_MAX_LAT_BITMASK)

#define USB_MIN_GNT_SHIFT_BITS			16
#define USB_MIN_GNT_BITMASK			0xff
#define USB_MIN_GNT(icr) \
	    (((icr) >> USB_MIN_GNT_SHIFT_BITS) & USB_MIN_GNT_BITMASK)

#define USB_INTERRUPT_GRANT_SHIFT_BITS		24
#define USB_INTERRUPT_GRANT_BITMASK		0xff
#define USB_INTERRUPT_GRANT(icr) \
	    (((icr) >> USB_INTERRUPT_GRANT_SHIFT_BITS) & USB_INTERRUPT_GRANT_BITMASK)

#define USB_INTERRUPT_LATENCY_SHIFT_BITS		16
#define USB_INTERRUPT_LATENCY_BITMASK		0xff
#define USB_INTERRUPT_LATENCY(icr) \
	    (((icr) >> USB_INTERRUPT_LATENCY_SHIFT_BITS) & USB_INTERRUPT_LATENCY_BITMASK)

#define USB_INTERRUPT_PIN_SHIFT_BITS			8
#define USB_INTERRUPT_PIN_BITMASK			0xff
#define USB_INTERRUPT_PIN(icr) \
	    (((icr) >> USB_INTERRUPT_PIN_SHIFT_BITS) & USB_INTERRUPT_PIN_BITMASK)

#define USB_INTERRUPT_LINE_SHIFT_BITS		0
#define USB_INTERRUPT_LINE_BITMASK			0xff
#define USB_INTERRUPT_LINE(icr) \
	    (((icr) >> USB_INTERRUPT_LINE_SHIFT_BITS) & USB_INTERRUPT_LINE_BITMASK)

#define USB_INTERRUPT_CODE(lat,gnt,pin,line)		\
	  ((((lat)&USB_INTERRUPT_LATENCY_BITMASK)<<USB_INTERRUPT_LATENCY_SHIFT_BITS)| \
	   (((gnt)&USB_INTERRUPT_GRANT_BITMASK)  <<USB_INTERRUPT_GRANT_SHIFT_BITS)  | \
	   (((pin)&USB_INTERRUPT_PIN_BITMASK)    <<USB_INTERRUPT_PIN_SHIFT_BITS)    | \
	   (((line)&USB_INTERRUPT_LINE_BITMASK)  <<USB_INTERRUPT_LINE_SHIFT_BITS))

#define USB_INTERRUPT_PIN_NONE			0x00
#define USB_INTERRUPT_PIN_A			0x01
#define USB_INTERRUPT_PIN_B			0x02
#define USB_INTERRUPT_PIN_C			0x03
#define USB_INTERRUPT_PIN_D			0x04
#define USB_INTERRUPT_PIN_MAX			0x04

/* Header Type 1 (Bridge) configuration registers */
#define USB_BRIDGE_BUS_REG		0x18
#define USB_BRIDGE_BUS_EACH_BITMASK		0xff
#define USB_BRIDGE_BUS_PRIMARY_SHIFT_BITS		0
#define USB_BRIDGE_BUS_SECONDARY_SHIFT_BITS	8
#define USB_BRIDGE_BUS_SUBORDINATE_SHIFT_BITS	16
#define USB_BRIDGE_BUS_SEC_LATTIMER_SHIFT_BITS	24
#define USB_BRIDGE_BUS_PRIMARY(reg) \
	(((reg) >> USB_BRIDGE_BUS_PRIMARY_SHIFT_BITS) & USB_BRIDGE_BUS_EACH_BITMASK)
#define USB_BRIDGE_BUS_SECONDARY(reg) \
	(((reg) >> USB_BRIDGE_BUS_SECONDARY_SHIFT_BITS) & USB_BRIDGE_BUS_EACH_BITMASK)
#define USB_BRIDGE_BUS_SUBORDINATE(reg) \
	(((reg) >> USB_BRIDGE_BUS_SUBORDINATE_SHIFT_BITS) &USB_BRIDGE_BUS_EACH_BITMASK)
#define USB_BRIDGE_BUS_SEC_LATTIMER(reg) \
	(((reg) >> USB_BRIDGE_BUS_SEC_LATTIMER_SHIFT_BITS)&USB_BRIDGE_BUS_EACH_BITMASK)

#define USB_BRIDGE_STATIO_REG		0x1C
#define USB_BRIDGE_STATIO_IOBASE_SHIFT_BITS	0
#define USB_BRIDGE_STATIO_IOLIMIT_SHIFT_BITS	8
#define USB_BRIDGE_STATIO_STATUS_SHIFT_BITS	16
#define USB_BRIDGE_STATIO_IOBASE_BITMASK		0xf0
#define USB_BRIDGE_STATIO_IOLIMIT_BITMASK	0xf0
#define USB_BRIDGE_STATIO_STATUS_BITMASK		0xffff
#define USB_BRIDGE_IO_32BITS(reg)		(((reg) & 0xf) == 1)

#define USB_BRIDGE_MEMORY_REG		0x20
#define USB_BRIDGE_MEMORY_BASE_SHIFT_BITS		4
#define USB_BRIDGE_MEMORY_LIMIT_SHIFT_BITS		20
#define USB_BRIDGE_MEMORY_BASE_BITMASK		0x0fff
#define USB_BRIDGE_MEMORY_LIMIT_BITMASK		0x0fff

#define USB_BRIDGE_PREFETCHMEM_REG	0x24
#define USB_BRIDGE_PREFETCHMEM_BASE_SHIFT_BITS	4
#define USB_BRIDGE_PREFETCHMEM_LIMIT_SHIFT_BITS	20
#define USB_BRIDGE_PREFETCHMEM_BASE_BITMASK	0x0fff
#define USB_BRIDGE_PREFETCHMEM_LIMIT_BITMASK	0x0fff
#define USB_BRIDGE_PREFETCHMEM_64BITS(reg)	((reg) & 0xf)

#define USB_BRIDGE_PREFETCHBASE32_REG	0x28
#define USB_BRIDGE_PREFETCHLIMIT32_REG	0x2C

#define USB_BRIDGE_IOHIGH_REG		0x30
#define USB_BRIDGE_IOHIGH_BASE_SHIFT_BITS		0
#define USB_BRIDGE_IOHIGH_LIMIT_SHIFT_BITS		16
#define USB_BRIDGE_IOHIGH_BASE_BITMASK		0xffff
#define USB_BRIDGE_IOHIGH_LIMIT_BITMASK		0xffff

#define USB_BRIDGE_CONTROL_REG		0x3C
#define USB_BRIDGE_CONTROL_SHIFT_BITS		16
#define USB_BRIDGE_CONTROL_BITMASK		0xffff
#define USB_BRIDGE_CONTROL_PERE		(1 <<  0)
#define USB_BRIDGE_CONTROL_SERR		(1 <<  1)
#define USB_BRIDGE_CONTROL_ISA		(1 <<  2)
#define USB_BRIDGE_CONTROL_VGA		(1 <<  3)
/* Reserved					(1 <<  4) */
#define USB_BRIDGE_CONTROL_MABRT		(1 <<  5)
#define USB_BRIDGE_CONTROL_SECBR		(1 <<  6)
#define USB_BRIDGE_CONTROL_SECFASTB2B		(1 <<  7)
#define USB_BRIDGE_CONTROL_PRI_DISC_TIMER	(1 <<  8)
#define USB_BRIDGE_CONTROL_SEC_DISC_TIMER	(1 <<  9)
#define USB_BRIDGE_CONTROL_DISC_TIMER_STAT	(1 << 10)
#define USB_BRIDGE_CONTROL_DISC_TIMER_SERR	(1 << 11)
/* Reserved					(1 << 12) - (1 << 15) */

/*
 * Vital Product Data (VPD).
 * ______________________________________________________________________________ ░░░▒▒▓█ */

#define USB_VPDRES_ISLARGE(x)			((x) & 0x80)

#define USB_VPDRES_SMALL_LENGTH(x)		((x) & 0x7)
#define USB_VPDRES_SMALL_NAME(x)		(((x) >> 3) & 0xf)

#define USB_VPDRES_LARGE_NAME(x)		((x) & 0x7f)

#define USB_VPDRES_TYPE_COMPATIBLE_DEVICE_ID	0x3	/* small */
#define USB_VPDRES_TYPE_VENDOR_DEFINED		0xe	/* small */
#define USB_VPDRES_TYPE_END_TAG			0xf	/* small */

#define USB_VPDRES_TYPE_IDENTIFIER_STRING	0x02	/* large */
#define USB_VPDRES_TYPE_VPD			0x10	/* large */

/*
 * Recommended VPD fields:
 *
 *	PN		Part number of assembly
 *	FN		FRU part number
 *	EC		EC level of assembly
 *	MN		Manufacture ID
 *	SN		Serial Number
 *
 * Conditionally recommended VPD fields:
 *
 *	LI		Load ID
 *	RL		ROM Level
 *	RM		Alterable ROM Level
 *	NA		Network Address
 *	DD		Device Driver Level
 *	DG		Diagnostic Level
 *	LL		Loadable Microcode Level
 *	VI		Vendor ID/Device ID
 *	FU		Function Number
 *	SI		Subsystem Vendor ID/Subsystem ID
 *
 * Additional VPD fields:
 *
 *	Z0-ZZ		User/Product Specific
 */

/*
 * USB Expansion ROM.
 * ______________________________________________________________________________ ░░░▒▒▓█ */

#define USB_ROM_HEADER_MAGIC	0xAA55		/* little endian */

#define USB_ROM_SIGNATURE	0x52494350	/* "USBR", endian reversed */
#define USB_ROM_CODE_TYPE_X86	0		/* Intel x86 BIOS */
#define USB_ROM_CODE_TYPE_OFW	1		/* Open Firmware */
#define USB_ROM_CODE_TYPE_HPPA	2		/* HP PA/RISC */
#define USB_ROM_CODE_TYPE_EFI	3		/* EFI Image */

#define USB_ROM_INDICATOR_LAST	0x80

/*
 * Threshold below which 32bit USB DMA needs bouncing.
 */
#define USB32_DMA_BOUNCE_THRESHOLD	0x100000000ULL

/*
 * USB-X 2.0 Extended Capability List
 */

#define USB_EXTCAPLIST_BASE		0x100

#define USB_EXTCAPLIST_CAP(ecr)		((ecr) & 0xffff)
#define USB_EXTCAPLIST_VERSION(ecr)	(((ecr) >> 16) & 0xf)
#define USB_EXTCAPLIST_NEXT(ecr)	(((ecr) >> 20) & 0xfff)

/*
 * USB Power State.
 * ______________________________________________________________________________ ░░░▒▒▓█ */

#define USB_D0					0
#define USB_D1					1
#define USB_D2					2
#define USB_D3hot				3
#define USB_D3cold			4
#define USB_UNKNOWN			5
#define USB_POWER_ERROR		(-1)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_USB_REGSITER_SPACE_H__ */
