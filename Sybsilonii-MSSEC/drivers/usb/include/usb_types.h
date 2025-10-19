
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    usb_types.h                                                                     **
 **  Description: This is the header file defines some USB_TYPES-specific types.                  **
 **                                                                                               **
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

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_BUS_USB_TYPES_H__ )
#define __SYBSILONII_BUS_USB_TYPES_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>

typedef uint16_t usb_vendor_id_t;
typedef uint16_t usb_device_id_t;

typedef uint8_t usb_class_t;
typedef uint8_t usb_subclass_t;
typedef uint8_t usb_interface_t;
typedef uint8_t usb_revision_t;

typedef uint8_t usb_interrupt_latency_t;
typedef uint8_t usb_interrupt_grant_t;
typedef uint8_t usb_interrupt_pin_t;
typedef uint8_t usb_interrupt_line_t;

typedef uint8_t usb_power_state_t;

/* Based on the USB Express Specifications */
typedef enum usbe_link_width {
	USBe_Link_x1		= 0x01,
	USBe_Link_x2		= 0x02,
	USBe_Link_x4		= 0x04,
	USBe_Link_x8		= 0x08,
	USBe_Link_x12		= 0x0C,
	USBe_Link_x16		= 0x10,
	USBe_Link_x32		= 0x20,
	USBe_Link_Unknown	= 0xFF,
} usbe_link_width_t;

/* Based on the USB Hotplug Specifications */
typedef enum usb_bus_speed {
	USB_Speed_33MHz				= 0x00,
	USB_Speed_66MHz				= 0x01,
	USB_Speed_66MHz_USBX			= 0x02,
	USB_Speed_100MHz_USBX		= 0x03,
	USB_Speed_133MHz_USBX		= 0x04,
	USB_Speed_66MHz_USBX_ECC	= 0x05,
	USB_Speed_100MHz_USBX_ECC	= 0x06,
	USB_Speed_133MHz_USBX_ECC	= 0x07,
	USB_Speed_66MHz_USBX_266	= 0x09,
	USB_Speed_100MHz_USBX_266	= 0x0a,
	USB_Speed_133MHz_USBX_266	= 0x0b,
	AGP_Unknown						= 0x0c,
	AGP_1X							= 0x0d,
	AGP_2X							= 0x0e,
	AGP_4X							= 0x0f,
	AGP_8X							= 0x10,
	USB_Speed_66MHz_USBX_533	= 0x11,
	USB_Speed_100MHz_USBX_533	= 0x12,
	USB_Speed_133MHz_USBX_533	= 0x13,
	USBE_Speed_2_5GT				= 0x14,
	USBE_Speed_5_0GT				= 0x15,
	USBE_Speed_8_0GT				= 0x16,
	USB_Speed_Unknown				= 0xff,
} usb_bus_speed_t;

typedef struct {
	uint32_t				signature;
	usb_vendor_id_t	vendor_id;
	usb_device_id_t	device_id;
	uint16_t				VPD_ptr;
	uint16_t				data_length;
	uint8_t				data_revision;
	usb_interface_t	interface;			/* the class reg is 24-bits */
	usb_subclass_t		USB_subclass;		/* in little endian */
	usb_class_t			USB_class;
	uint16_t				length;				/* code length / 512 byte */
	uint16_t				revision;			/* code revision level */
	uint8_t				code_type;			/* type of code */
	uint8_t				indicator;
	uint16_t				reserved;
	/* Actual data. */
} usb_expansion_ROM_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_BUS_USB_TYPES_H__ */
