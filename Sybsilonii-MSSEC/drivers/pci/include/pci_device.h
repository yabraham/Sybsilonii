
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_device.h                                                                    **
 **  Description: This is the header file for PCI device.                                         **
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
 * ARE DISCLAIMED.  IN NO EVENT SDRIVERL YANIV ABRAHAM OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR
 * SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_DRIVER_BUS_PCI_DEVICE_H__ )
#define __SYBSILONII_DRIVER_BUS_PCI_DEVICE_H__ __FILE__

#if !defined(__KDRV__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <classes/device.h>
#include <classes/device-driver.h>
#include <classes/bus.h>
#include <classes/interrupt.h>
#include <memory-management/address_space.h>
#include <assertion.h>
#include "pci_types.h"
#include "pci_register_space.h"
#include "pci_config_space.h"
#include "pci_capabilities.h"
#include "pci_extended_capabilities.h"
#include "pci_vendor_ids.h"
#include "pci_device_ids.h"
#include "pci_acpi.h"

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                           _               ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Symbols and typedefs definitions (public) ░░░▒▒▓█  |                                //
 //  V                                                             V              ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct pci_device pci_device_t;

/*
 * struct pci_device_t - the fundamental pci_device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the pci_device
 * @lock: A lock to ensure exclusive access to the pci_device.
 * @driver: The driver that controls this pci_device.
 * @bus: The bus this pci_device belongs to.
 * @suspend: A method that puts the pci_device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the pci_device into a normal mode.
 */

typedef struct pci_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* pci_device : pci_device (pci_device is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	device_driver_t	*	driver; 		/* the driver this device belongs to */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned int	config_space_size;	/* the size in bytes of the configuration space */

	uint16_t		devfunc;      				/* encoded device & function index */
	uint16_t		vendor_id;					/* standarized PATA-SIG Vendor ID */
	uint16_t		device_id;					/* standarized PATA-SIG Device ID */
	uint16_t		subsystem_vendor_id;		/* standarized PATA-SIG Device ID */
	uint16_t		subsystem_device_id;		/* standarized PATA-SIG Device ID */
	uint16_t		PATA_class;					/* tuple of (base,sub,prog-if) */

   uint8_t		revision;				/* PATA revision, low byte of class word */
   uint8_t		header_type;			/* PATA header type (`multi' flag masked out) */
   uint8_t		PATAe_capabilities;	/* PATAe capability offset */
   uint8_t		MSI_capabilities;		/* MSI capability offset */
   uint8_t		MSIx_capabilities;	/* MSI-X capability offset */
   uint8_t		PATAe_mpss;			   /* PATAe Max Payload Size Supported */
   uint8_t		ROM_base_register;	/* which config register controls the ROM */
   uint8_t		pin;						/* which interrupt pin this device uses */
   uint8_t		DMA_alias_devfn;		/* device function of DMA alias, if any */
   uint64_t		DMA_mask;				/* Mask of the bits of bus address this */

//   pci_power_state_t		power_state;		/* Current operating state, D0-D3, D0 being fully functional and D3 being off. */
   uint8_t					PM_capability;		/* Power management capability offset */

	/* device state */

	unsigned int	is_transparent			:	1;	/* Subtractive decode PATA bridge */
	unsigned int	is_multifunction		:	1;	/* Part of multi-function device */
	unsigned int	is_added					:	1;
	unsigned int	is_busmaster			:	1;	/* device is busmaster */
	unsigned int	no_MSI					:	1;	/* device may not use msi */
	unsigned int	no_64bit_MSI			:	1;	/* device may only use 32-bit MSIs */
	unsigned int	block_config_access	:	1;	/* config space access is blocked */
	unsigned int	broken_parity_status	:	1;	/* Device generates false positive parity */
	unsigned int	irq_reroute_variant	:	2;	/* device needs IRQ rerouting variant */
	unsigned int	MSI_enabled				:	1;
	unsigned int	MSIx_enabled			:	1;
	unsigned int	ARI_enabled				:	1;	/* ARI forwarding */
	unsigned int	is_managed				:	1;
	unsigned int	needs_fund_reset		:	1; /* Fundamental reset */
	unsigned int	state_saved				:	1;
	unsigned int	is_phys_func			:	1;
	unsigned int	is_virt_func			:	1;
	unsigned int	reset_func				:	1;
	unsigned int	is_hotplug_bridge		:	1;
	unsigned int	AER_firmware_first_valid	:	1;
	unsigned int	AER_firmware_first			:	1;
	unsigned int	broken_intx_masking			:	1;
	unsigned int	irq_managed						:	1;

	/* power state */

   unsigned int	PME_support			:	5;	/* Bitmask of states from which the PME# can be generated */
   unsigned int	PME_interrupt		:	1;
   unsigned int	PME_poll				:	1;	/* Poll device's PME status bit */
   unsigned int	D1_support			:	1;	/* Low power state D1 is supported */
   unsigned int	D2_support			:	1;	/* Low power state D2 is supported */
   unsigned int	no_D1D2				:	1;	/* D1 and D2 are forbidden */
   unsigned int	no_D3cold			:	1;	/* D3cold is forbidden */
   unsigned int	D3cold_allowed		:	1; /* D3cold is allowed by user */
   unsigned int	mmio_always_on		:	1; /* disallow turning off io/mem decoding during bar sizing */
   unsigned int	wakeup_prepared	:	1;
   unsigned int	runtime_d3cold		:	1; /* whether go through runtime D3cold, not set for devices powered on/off by the
															corresponding bridge */
   unsigned int	ignore_hotplug		:	1;	/* Ignore hotplug events */
   unsigned int	d3_delay;					/* D3->D0 transition time in ms */
   unsigned int	d3cold_delay;				/* D3cold->D0 transition time in ms */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

	/* user-defined context descriptor
	 * ------------------------------------------------------------------------------------- */

} pci_device_t;

#define __hal_to_pci_device(_obj)		(upcast(pci_device_t,__class_PCI_Device,(_obj)))
#define __object_is_pci_device(_obj)	(dynamic_cast(pci_device_t,__class_PCI_Device,(_obj)) != NULL)

typedef struct __oca_pci_device_construction_arguments {
	__oca_device_construction_arguments_t  dca;
} __oca_pci_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_t *const __class_PCI_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline pci_device_t* pci_device_allocate
	(const void *const pci_device_class, const_string name, const memory_allocator_t *const A,
	 mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline pci_device_t* pci_device_initialize
	(void *const pci_device, const_string name, const void *const pci_device_class,
	 mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* pci_device_type_of (const void *const pci_device);
static inline const_string pci_device_name (const void *const pci_device);
static inline const reference_counter_t* pci_device_refcounter (const void *const pci_device);
static inline const object* pci_device_parent (const void *const pci_device);
static inline void* pci_device_cookie (const void *const pci_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_allocate
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline pci_device_t*
pci_device_allocate (const void *const pci_device_class, const_string name, const memory_allocator_t *const A,
							mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
							status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("pci_device_class=%p,name=%p,status=%p,A=%p,parent=%p,cookie=%p",
		pci_device_class, name, status, A, parent, cookie);

	function_precondition ( pci_device_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_PCI_Device, pci_device_class) );

	__oca_pci_device_construction_arguments_t pci_device_args = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = dev_mmio_segtab,
			.dev_nr_mmio_segs = dev_nr_mmio_segs,
		},
	};

	return new (pci_device_class, A, status, &pci_device_args);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : pci_device_initialize
 * Description   : Initialize a PCI device object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new PCI device object.
 * Return        : The newly created PCI device object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline pci_device_t*
pci_device_initialize (void *const pci_device, const_string name, const void *const pci_device_class,
							  mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
							  status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("pci_device=%p,pci_device_class=%p,name=%p,status=%p,parent=%p,cookie=%p",
		pci_device, pci_device_class, name, status, parent, cookie);

	function_precondition ( pci_device != NULL );
	function_precondition ( pci_device_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_PCI_Device, pci_device_class) );

	__oca_pci_device_construction_arguments_t pci_device_args = {
		.dca = {
			.oca = {
				.name = name,
				.parent = parent,
				.cookie = cookie,
			},
			.dev_mmio_segtab = dev_mmio_segtab,
			.dev_nr_mmio_segs = dev_nr_mmio_segs,
		},
	};

	return init (pci_device, pci_device_class, status, &pci_device_args);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : pci_device_delete
 * Description   : Destroy a PCI device object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @pci_device - The pci_device object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
pci_device_delete (void *const pci_device)
{
	debug_printf_function_trace("pci_device=%p", pci_device);
	object_delete(pci_device);
}

static inline const object*
pci_device_type_of (const void *const pci_device)
{
	return object_type_of(pci_device);
}

static inline const_string
pci_device_name (const void *const pci_device)
{
	return object_name(pci_device);
}

static inline const reference_counter_t*
pci_device_refcounter (const void *const pci_device)
{
	return object_reference_counter(pci_device);
}

static inline const object*
pci_device_parent (const void *const pci_device)
{
	return object_parent(pci_device);
}

static inline void*
pci_device_cookie (const void *const pci_device)
{
	return object_cookie(pci_device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DRIVER_BUS_PCI_DEVICE_H__ */
