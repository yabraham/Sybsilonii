
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    hypertransport.h                                                                **
 **  Description: This is the HAL base class of the AMD(R) HyperTransport(TM) bus.                **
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
#if !defined ( __SYBSILONII_HAL_BUS_HYPERTRANSPORT_H__ )
#define __SYBSILONII_HAL_BUS_HYPERTRANSPORT_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
#include <bus/hypertransport/hypertransport_types.h>
#include <classes/bus.h>
#include <classes/device.h>
#include <memory-management/address_space.h>
#include <assertion.h>

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct hypertransport_bus hypertransport_bus_t;
typedef struct hypertransport_device hypertransport_device_t;

typedef struct hypertransport_bus {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const bus_t _baseclass_;		/* hypertransport : bus (hypertransport is a bus) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */
	address_space_t		mmio_address_space[6];
	device_driver_t	*	driver;

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned char	number;     	/* bus number */
	unsigned char	primary;			/* number of primary bridge */
	unsigned char	subordinate;	/* number of subordinate bridge */

	/* class methods
	 * ------------------------------------------------------------------------------------- */
	hypertransport_bus_t*			(*const probe_devices)	(hypertransport_bus_t *const hypertransport_bus);
	hypertransport_bus_t*			(*const add_device)		(hypertransport_bus_t *const hypertransport_bus, const device_t *const device);
	hypertransport_bus_t*			(*const remove_device)	(hypertransport_bus_t *const hypertransport_bus, const device_t *const device);

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t		(*const activate)		(hypertransport_bus_t *const hypertransport_bus);
	status_t		(*const shutdown)		(hypertransport_bus_t *const hypertransport_bus);
	status_t		(*const suspend)		(hypertransport_bus_t *const hypertransport_bus);
	status_t		(*const resume)		(hypertransport_bus_t *const hypertransport_bus);

} hypertransport_bus_t;

#define __hal_to_hypertransport_bus(_obj)		(upcast(hypertransport_bus_t,__class_HyperTransport_Bus,(_obj)))
#define __object_is_hypertransport_bus(_obj)	(dynamic_cast(hypertransport_bus_t,__class_HyperTransport_Bus,(_obj)) != NULL)

typedef struct __oca_hypertransport_bus_construction_arguments {
	__oca_bus_construction_arguments_t  bca;
} __oca_hypertransport_bus_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const bus_t __class_HyperTransport_Bus;
/* ------------------------------------------------------------------------------------------------- */

/*
 * struct hypertransport_device_t - the fundamental hypertransport_device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the hypertransport_device
 * @lock: A lock to ensure exclusive access to the hypertransport_device.
 * @driver: The driver that controls this hypertransport_device.
 * @bus: The bus this hypertransport_device belongs to.
 * @suspend: A method that puts the hypertransport_device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the hypertransport_device into a normal mode.
 */

typedef struct hypertransport_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* hypertransport_device : hypertransport_device (hypertransport_device is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	device_driver_t	*	driver; 		/* the driver this device belongs to */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned int	config_space_size;	/* the size in bytes of the configuration space */

	uint16_t		devfunc;      				/* encoded device & function index */
	uint16_t		vendor_id;					/* standarized HYPERTRANSPORT-SIG Vendor ID */
	uint16_t		device_id;					/* standarized HYPERTRANSPORT-SIG Device ID */
	uint16_t		subsystem_vendor_id;		/* standarized HYPERTRANSPORT-SIG Device ID */
	uint16_t		subsystem_device_id;		/* standarized HYPERTRANSPORT-SIG Device ID */
	uint16_t		HYPERTRANSPORT_class;					/* tuple of (base,sub,prog-if) */

   uint8_t		revision;				/* HYPERTRANSPORT revision, low byte of class word */
   uint8_t		header_type;			/* HYPERTRANSPORT header type (`multi' flag masked out) */
   uint8_t		HYPERTRANSPORTe_capabilities;	/* HYPERTRANSPORTe capability offset */
   uint8_t		MSI_capabilities;		/* MSI capability offset */
   uint8_t		MSIx_capabilities;	/* MSI-X capability offset */
   uint8_t		HYPERTRANSPORTe_mpss;			   /* HYPERTRANSPORTe Max Payload Size Supported */
   uint8_t		ROM_base_register;	/* which config register controls the ROM */
   uint8_t		pin;						/* which interrupt pin this device uses */
   uint8_t		DMA_alias_devfn;		/* device function of DMA alias, if any */
   uint64_t		DMA_mask;				/* Mask of the bits of bus address this */

   hypertransport_power_state_t		power_state;		/* Current operating state, D0-D3, D0 being fully functional and D3 being off. */
   uint8_t					PM_capability;		/* Power management capability offset */

	/* device state */

	unsigned int	is_transparent			:	1;	/* Subtractive decode HYPERTRANSPORT bridge */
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
} hypertransport_device_t;

#define __hal_to_hypertransport_device(_obj)		(upcast(hypertransport_device_t,__class_HyperTransport_Device,(_obj)))
#define __object_is_hypertransport_device(_obj)	(dynamic_cast(hypertransport_device_t,__class_HyperTransport_Device,(_obj)) != NULL)

typedef struct __oca_hypertransport_device_construction_arguments {
	__oca_device_construction_arguments_t  dca;
} __oca_hypertransport_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_t *const __class_HyperTransport_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline hypertransport_bus_t* hypertransport_bus_allocate
	(const void *const hypertransport_bus_class, const_string name, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline hypertransport_bus_t* hypertransport_bus_initialize
	(void *const hypertransport_bus, const_string name, const void *const hypertransport_bus_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* hypertransport_bus_type_of  (const void *const hypertransport_bus);
static inline const_string hypertransport_bus_name (const void *const hypertransport_bus);
static inline const reference_counter_t* hypertransport_bus_refcounter (const void *const hypertransport_bus);
static inline const object* hypertransport_bus_parent (const void *const hypertransport_bus);
static inline void* hypertransport_bus_context_pointer (const void *const hypertransport_bus);

static inline hypertransport_device_t* hypertransport_device_allocate
	(const_string name, const void *const hypertransport_device_class, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline hypertransport_device_t* hypertransport_device_initialize
	(void *const hypertransport_device, const_string name, const void *const hypertransport_device_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* hypertransport_device_type_of (const void *const hypertransport_device);
static inline const_string hypertransport_device_name (const void *const hypertransport_device);
static inline const reference_counter_t* hypertransport_device_refcounter (const void *const hypertransport_device);
static inline const object* hypertransport_device_parent (const void *const hypertransport_device);
static inline void* hypertransport_device_context_pointer (const void *const hypertransport_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hypertransport_bus_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new HyperTransport bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new HyperTransport bus object.
 * Return        : The newly created HyperTransport bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline hypertransport_bus_t*
hypertransport_bus_allocate (const void *const hypertransport_bus_class, const_string name, status_t *const status OPTIONAL,
									  const memory_allocator_t *const A, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("hypertransport_bus_class=%p,name=%p,status=%p,A=%p,index=%lu,parent=%p,cookie=%p",
		hypertransport_bus_class, name, status, A, index, parent, cookie);

	function_precondition ( hypertransport_bus_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(HyperTransport bus_Class, hypertransport_bus_class) );

	return new (hypertransport_bus_class, A, status, name, parent, cookie, index);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hypertransport_bus_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a HyperTransport bus object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new HyperTransport bus object.
 * Return        : The newly created HyperTransport bus object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline hypertransport_bus_t*
hypertransport_bus_initialize (hypertransport_bus_t *const hypertransport_bus, const void *const hypertransport_bus_class,
										 const_string name, status_t *const status OPTIONAL, const memory_allocator_t *const A,
										 const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("hypertransport_bus=%p,hypertransport_bus_class=%p,name=%p,status=%p,A=%p,index=%lu,parent=%p,cookie=%p",
		hypertransport_bus, hypertransport_bus_class, name, status, A, index, parent, cookie);

	function_precondition ( hypertransport_bus != NULL );
	function_precondition ( hypertransport_bus_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_HyperTransportBus, hypertransport_bus_class) );

	return init (hypertransport_bus, hypertransport_bus_class, status, name, parent, cookie);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : hypertransport_bus_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a HyperTransport bus object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @hypertransport_bus - The hypertransport_bus object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
hypertransport_bus_delete (void *const hypertransport_bus)
{
	debug_printf_function_trace("hypertransport_bus=%p", hypertransport_bus);
	object_delete(hypertransport_bus);
}

static inline const object*
hypertransport_bus_type_of (const void *const hypertransport_bus)
{
	return object_type_of(hypertransport_bus);
}

static inline const_string
hypertransport_bus_name (const void *const hypertransport_bus)
{
	return object_name(hypertransport_bus);
}

static inline const reference_counter_t*
hypertransport_bus_refcounter (const void *const hypertransport_bus)
{
	return object_reference_counter(hypertransport_bus);
}

static inline const object*
hypertransport_bus_parent (const void *const hypertransport_bus)
{
	return object_parent(hypertransport_bus);
}

static inline void*
hypertransport_bus_context_pointer (const void *const hypertransport_bus)
{
	return object_context_pointer(hypertransport_bus);
}

static inline const object*
hypertransport_device_type_of (const void *const hypertransport_device)
{
	return object_type_of(hypertransport_device);
}

static inline const_string
hypertransport_device_name (const void *const hypertransport_device)
{
	return object_name(hypertransport_device);
}

static inline const reference_counter_t*
hypertransport_device_refcounter (const void *const hypertransport_device)
{
	return object_reference_counter(hypertransport_device);
}

static inline const object*
hypertransport_device_parent (const void *const hypertransport_device)
{
	return object_parent(hypertransport_device);
}

static inline void*
hypertransport_device_context_pointer (const void *const hypertransport_device)
{
	return object_context_pointer(hypertransport_device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_BUS_HYPERTRANSPORT_H__ */
