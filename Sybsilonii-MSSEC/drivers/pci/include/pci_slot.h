
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    pci_slot.h                                                                      **
 **  Description: This is the header file for PCI slot.                                           **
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
#if !defined ( __SYBSILONII_DRIVER_BUS_PCI_SLOT_H__ )
#define __SYBSILONII_DRIVER_BUS_PCI_SLOT_H__ __FILE__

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

typedef struct pci_slot pci_slot_t;

/*
 * struct pci_slot_t - the fundamental pci_slot type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the pci_slot
 * @lock: A lock to ensure exclusive access to the pci_slot.
 * @driver: The driver that controls this pci_slot.
 * @bus: The bus this pci_slot belongs to.
 * @suspend: A method that puts the pci_slot into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the pci_slot into a normal mode.
 */

typedef struct pci_slot {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* pci_slot : device (pci_slot is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	device_driver_t	*	driver; 		/* the driver this slot belongs to */

	/* class methods
	 * ------------------------------------------------------------------------------------- */

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */

	/* user-defined context descriptor
	 * ------------------------------------------------------------------------------------- */

} pci_slot_t;

#define __hal_to_pci_slot(_obj)		(upcast(pci_slot_t,__class_PCI_Slot,(_obj)))
#define __object_is_pci_slot(_obj)	(dynamic_cast(pci_slot_t,__class_PCI_Slot,(_obj)) != NULL)

typedef struct __oca_pci_slot_construction_arguments {
	__oca_device_construction_arguments_t  dca;
} __oca_pci_slot_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_t *const __class_PCI_Slot;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline pci_slot_t* pci_slot_allocate
	(const_string name, const memory_allocator_t *const A, mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline pci_slot_t* pci_slot_initialize
	(void *const pci_slot, const_string name, mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
	 status_t* status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* pci_slot_type_of (const void *const pci_slot);
static inline const_string pci_slot_name (const void *const pci_slot);
static inline const reference_counter_t* pci_slot_refcounter (const void *const pci_slot);
static inline const object* pci_slot_parent (const void *const pci_slot);
static inline void* pci_slot_cookie (const void *const pci_slot);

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

static inline pci_slot_t*
pci_slot_allocate (const_string name, const memory_allocator_t *const A,
						 mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
						 status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("name=%p,status=%p,A=%p,parent=%p,cookie=%p", name, status, A, parent, cookie);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_pci_slot_construction_arguments_t pci_slot_args = {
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

	return new (__class_PCI_Slot, A, status, &pci_slot_args);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : pci_slot_initialize
 * Description   : Initialize a PCI slot object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new PCI slot object.
 * Return        : The newly created PCI slot object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline pci_slot_t*
pci_slot_initialize (void *const pci_slot, const_string name, mm_device_memory_segment_t dev_mmio_segtab[], unsigned int dev_nr_mmio_segs,
							status_t *const status OPTIONAL, void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("pci_slot=%p,name=%p,status=%p,parent=%p,cookie=%p", pci_slot, name, status, parent, cookie);

	function_precondition ( pci_slot != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	__oca_pci_slot_construction_arguments_t pci_slot_args = {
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

	return init (pci_slot, __class_PCI_Slot, status, &pci_slot_args);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : pci_slot_delete
 * Description   : Destroy a PCI slot object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @pci_slot - The pci_slot object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
pci_slot_delete (void *const pci_slot)
{
	debug_printf_function_trace("pci_slot=%p", pci_slot);
	object_delete(pci_slot);
}

static inline const object*
pci_slot_type_of (const void *const pci_slot)
{
	return object_type_of(pci_slot);
}

static inline const_string
pci_slot_name (const void *const pci_slot)
{
	return object_name(pci_slot);
}

static inline const reference_counter_t*
pci_slot_refcounter (const void *const pci_slot)
{
	return object_reference_counter(pci_slot);
}

static inline const object*
pci_slot_parent (const void *const pci_slot)
{
	return object_parent(pci_slot);
}

static inline void*
pci_slot_cookie (const void *const pci_slot)
{
	return object_cookie(pci_slot);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_DRIVER_BUS_PCI_SLOT_H__ */
