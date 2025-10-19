
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    ieee1284.h                                                                      **
 **  Description: This is the HAL base class of the IEEE-1284 (the PC Parallel) bus.              **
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
#if !defined ( __SYBSILONII_HAL_BUS_IEEE1284_H__ )
#define __SYBSILONII_HAL_BUS_IEEE1284_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

/* ------------------------------------------------------------------------------------------------- */

#include <types.h>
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

typedef struct ieee1284_bus ieee1284_bus_t;
typedef struct ieee1284_device ieee1284_device_t;

typedef struct ieee1284_bus {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const bus_t _baseclass_;		/* ieee1284 : bus (ieee1284 is a bus) */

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
	ieee1284_bus_t*			(*const probe_devices)	(ieee1284_bus_t *const ieee1284_bus);
	ieee1284_bus_t*			(*const add_device)		(ieee1284_bus_t *const ieee1284_bus, const device_t *const device);
	ieee1284_bus_t*			(*const remove_device)	(ieee1284_bus_t *const ieee1284_bus, const device_t *const device);

	/* control and manipluation callbacks
	 * ------------------------------------------------------------------------------------- */
	status_t		(*const activate)		(ieee1284_bus_t *const ieee1284_bus);
	status_t		(*const shutdown)		(ieee1284_bus_t *const ieee1284_bus);
	status_t		(*const suspend)		(ieee1284_bus_t *const ieee1284_bus);
	status_t		(*const resume)		(ieee1284_bus_t *const ieee1284_bus);

} ieee1284_bus_t;

#define __hal_to_ieee1284_bus(_obj)		(upcast(ieee1284_bus_t,__class_IEEE1284_Bus,(_obj)))
#define __object_is_ieee1284_bus(_obj)	(dynamic_cast(ieee1284_bus_t,__class_IEEE1284_Bus,(_obj)) != NULL)

typedef struct __oca_ieee1284_bus_construction_arguments {
	__oca_bus_construction_arguments_t  bca;
} __oca_ieee1284_bus_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const bus_t *const __class_IEEE1284_Bus;
/* ------------------------------------------------------------------------------------------------- */

/*
 * struct ieee1284_device_t - the fundamental ieee1284_device type structure
 * -------------------------------------------------------------------------------------------------
 * @mmio_address: The set of all memory-mapped I/O address spaces allocated to the ieee1284_device
 * @lock: A lock to ensure exclusive access to the ieee1284_device.
 * @driver: The driver that controls this ieee1284_device.
 * @bus: The bus this ieee1284_device belongs to.
 * @suspend: A method that puts the ieee1284_device into a suspended (low-power) mode.
 * @resume: A method that restore the operability of the ieee1284_device into a normal mode.
 */

typedef struct ieee1284_device {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */
	const device_t _baseclass_;		/* ieee1284_device : ieee1284_device (ieee1284_device is a device) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	device_driver_t	*	driver; 		/* the driver this device belongs to */

	/* information and status
	 * ------------------------------------------------------------------------------------- */

	unsigned int	config_space_size;	/* the size in bytes of the configuration space */

	uint16_t		devfunc;      				/* encoded device & function index */
	uint16_t		vendor_id;					/* standarized IEEE1284-SIG Vendor ID */
	uint16_t		device_id;					/* standarized IEEE1284-SIG Device ID */
	uint16_t		subsystem_vendor_id;		/* standarized IEEE1284-SIG Device ID */
	uint16_t		subsystem_device_id;		/* standarized IEEE1284-SIG Device ID */
	uint16_t		IEEE1284_class;					/* tuple of (base,sub,prog-if) */

   uint8_t		revision;				/* IEEE1284 revision, low byte of class word */
   uint8_t		header_type;			/* IEEE1284 header type (`multi' flag masked out) */
   uint8_t		IEEE1284e_capabilities;	/* IEEE1284e capability offset */
   uint8_t		MSI_capabilities;		/* MSI capability offset */
   uint8_t		MSIx_capabilities;	/* MSI-X capability offset */
   uint8_t		IEEE1284e_mpss;			   /* IEEE1284e Max Payload Size Supported */
   uint8_t		ROM_base_register;	/* which config register controls the ROM */
   uint8_t		pin;						/* which interrupt pin this device uses */
   uint8_t		DMA_alias_devfn;		/* device function of DMA alias, if any */
   uint64_t		DMA_mask;				/* Mask of the bits of bus address this */

   ieee1284_power_state_t		power_state;		/* Current operating state, D0-D3, D0 being fully functional and D3 being off. */
   uint8_t					PM_capability;		/* Power management capability offset */

	/* device state */

	unsigned int	is_transparent			:	1;	/* Subtractive decode IEEE1284 bridge */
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

} ieee1284_device_t;

#define __hal_to_ieee1284_device(_obj)		(upcast(ieee1284_device_t,__class_IEEE1284_Device,(_obj)))
#define __object_is_ieee1284_device(_obj)	(dynamic_cast(ieee1284_device_t,__class_IEEE1284_Device,(_obj)) != NULL)

typedef struct __oca_ieee1284_device_construction_arguments {
	__oca_device_construction_arguments_t  dca;
} __oca_ieee1284_device_construction_arguments_t;

/* ------------------------------------------------------------------------------------------------- */
extern const device_t *const __class_IEEE1284_Device;
/* ------------------------------------------------------------------------------------------------- */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline ieee1284_bus_t* ieee1284_bus_allocate
	(const_string name, const void *const ieee1284_bus_class, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline ieee1284_bus_t* ieee1284_bus_initialize
	(void *const ieee1284_bus, const_string name, const void *const ieee1284_bus_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* ieee1284_bus_type_of  (const void *const ieee1284_bus);
static inline const_string ieee1284_bus_name (const void *const ieee1284_bus);
static inline const reference_counter_t* ieee1284_bus_refcounter (const void *const ieee1284_bus);
static inline const object* ieee1284_bus_parent (const void *const ieee1284_bus);
static inline void* ieee1284_bus_context_pointer (const void *const ieee1284_bus);

static inline ieee1284_device_t* ieee1284_device_allocate
	(const_string name, const void *const ieee1284_device_class, const memory_allocator_t *const A,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline ieee1284_device_t* ieee1284_device_initialize
	(void *const ieee1284_device, const_string name, const void *const ieee1284_device_class,
	 status_t* status OPTIONAL, const void *const parent OPTIONAL, void *const cookie OPTIONAL);

static inline const object* ieee1284_device_type_of (const void *const ieee1284_device);
static inline const_string ieee1284_device_name (const void *const ieee1284_device);
static inline const reference_counter_t* ieee1284_device_refcounter (const void *const ieee1284_device);
static inline const object* ieee1284_device_parent (const void *const ieee1284_device);
static inline void* ieee1284_device_context_pointer (const void *const ieee1284_device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_allocate
 * -----------------------------------------------------------------------------------------------------
 * Description   : Create a new CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline cpu_t*
cpu_allocate (const void *const cpu_class, const_string name, status_t *const status OPTIONAL, const memory_allocator_t *const A,
				  const unsigned long index, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("cpu_class=%p,name=%p,status=%p,A=%p,index=%lu,parent=%p,cookie=%p",
		cpu_class, name, status, A, index, parent, cookie);

	function_precondition ( cpu_class != NULL );
	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_CPU, cpu_class) );

	return new (cpu_class, A, status, name, parent, cookie, index);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_initialize
 * -----------------------------------------------------------------------------------------------------
 * Description   : Initialize a CPU object and allocate required resources.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @name - The name of the new CPU object.
 * Return        : The newly created CPU object or NULL in case of insufficient allocator's space.
 *******************************************************************************************************/

static inline cpu_t*
cpu_initialize (cpu_t *const cpu, const void *const cpu_class, const_string name, status_t *const status OPTIONAL,
					 const memory_allocator_t *const A, const unsigned long index, const void *const parent OPTIONAL, void *const cookie OPTIONAL)
{
	debug_printf_function_trace("cpu=%p,cpu_class=%p,name=%p,status=%p,A=%p,index=%lu,parent=%p,cookie=%p",
		cpu, cpu_class, name, status, A, index, parent, cookie);

	function_precondition ( cpu != NULL );
	function_precondition ( cpu_class != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );
	function_precondition ( __ooc_check_upcast(__class_CPU, cpu_class) );

	return init (cpu, cpu_class, status, name, parent, cookie, index);
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : cpu_delete
 * -----------------------------------------------------------------------------------------------------
 * Description   : Destroy a CPU object and release all associated resources back to the system.
 * -----------------------------------------------------------------------------------------------------
 * Parameters    : @cpu - The cpu object to delete.
 * Return        : None.
 *******************************************************************************************************/

static inline void
cpu_delete (void *const cpu)
{
	debug_printf_function_trace("cpu=%p", cpu);
	object_delete(cpu);
}


static inline const object*
ieee1284_bus_type_of (const void *const ieee1284_bus)
{
	return object_type_of(ieee1284_bus);
}

static inline const_string
ieee1284_bus_name (const void *const ieee1284_bus)
{
	return object_name(ieee1284_bus);
}

static inline const reference_counter_t*
ieee1284_bus_refcounter (const void *const ieee1284_bus)
{
	return object_reference_counter(ieee1284_bus);
}

static inline const object*
ieee1284_bus_parent (const void *const ieee1284_bus)
{
	return object_parent(ieee1284_bus);
}

static inline void*
ieee1284_bus_context_pointer (const void *const ieee1284_bus)
{
	return object_context_pointer(ieee1284_bus);
}

static inline const object*
ieee1284_device_type_of (const void *const ieee1284_device)
{
	return object_type_of(ieee1284_device);
}

static inline const_string
ieee1284_device_name (const void *const ieee1284_device)
{
	return object_name(ieee1284_device);
}

static inline const reference_counter_t*
ieee1284_device_refcounter (const void *const ieee1284_device)
{
	return object_reference_counter(ieee1284_device);
}

static inline const object*
ieee1284_device_parent (const void *const ieee1284_device)
{
	return object_parent(ieee1284_device);
}

static inline void*
ieee1284_device_context_pointer (const void *const ieee1284_device)
{
	return object_context_pointer(ieee1284_device);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_HAL_BUS_IEEE1284_H__ */
