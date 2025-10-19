
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    system/devices_tree.c                                                           **
 **  Description: This is the system descriptor definition which is a table with several system   **
 **               kernel information and details, along with user's executable callbacks that is  **
 **               mapped into the address space of every thread in userland.                      **
 **               The system descriptor holds information and parameters that a user thread can   **
 **               query without the need to trap into the kernel via the system call mechanism.   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo.com>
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

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <machine.h>
#include <device-tree/libfdt.h>
#include <memory-management/bootstrap_memory_allocator.h>
#include <system.h>
#include <boot/boot_print.h>

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */

#define __SYS_MAX_DEVICE_TREE_SIZE	(16 KiB)

__sys_system_devices_tree_t __sys_system_devices_tree;

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static status_t add_device (device_t* device, int parent_node, int* out_node);
static status_t remove_device (device_t* device);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern status_t
__sys_init_system_devices_tree (const system_configuration_t *const sysconfig)
{
	debug_printf_function_trace("sysconfig=%p", sysconfig);

	function_precondition ( sysconfig != NULL );

	boot_printf_normal(BOOT_PRF_PREFIX(sys) "Initializing the system devices tree... ");

	__sys_system_devices_tree.capacity = __SYS_MAX_DEVICE_TREE_SIZE;
	__sys_system_devices_tree.device_tree = bootmemory_allocate(&__sys_mm_bootmemory_allocator,	 /* alignment */
																					__sys_system_devices_tree.capacity, PAGE_SIZE, /*map*/ true);

	if ( unlikely ( __sys_system_devices_tree.device_tree == NULL ) ) {
		debug_printf_trace("ERROR: Could not allocate %'zu bytes of memory for the kernel system devices tree.",
								 __sys_system_devices_tree.capacity);
		return __sys_Status_ERROR_Out_Of_Memory;
	}

	status_t status = __fdt_create_empty_tree(__sys_system_devices_tree.device_tree, __SYS_MAX_DEVICE_TREE_SIZE);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not initialize the system devices tree -- error code %d.", _error_description(status));
		return status;
	}

	status = __sys_Status_ERROR_General_Fault;
	_fnerr_HANDLING_INIT(error_stage);

	do {

		const int addrcellsz = sizeof(void*) / sizeof(fdt32_t);
		const int sizecellsz = sizeof(long) / sizeof(fdt32_t);

		_fnerr_QUIT_ON_ERROR ( __fdt_set_address_cells(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, addrcellsz),
									  break, status, error_stage );
		_fnerr_QUIT_ON_ERROR ( __fdt_set_size_cells(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, sizecellsz),
									  break, status, error_stage );

		int fdt_sys_node;
		_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "system", &fdt_sys_node),
									  break, status, error_stage );

		assert ( fdt_sys_node >= 0 );

		int fdt_machine_node;
		_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "machine", &fdt_machine_node),
									  break, status, error_stage );

		assert ( fdt_machine_node >= 0 );

		int fdt_mem_node;
		_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "memory", &fdt_mem_node),
									  break, status, error_stage );

		assert ( fdt_mem_node >= 0 );

		_fnerr_QUIT_ON_ERROR ( __fdt_setprop_string(__sys_system_devices_tree.device_tree, fdt_mem_node, "device_type", "memory"),
									  break, status, error_stage );

		int fdt_devs_node;
		_fnerr_QUIT_ON_ERROR ( __fdt_add_subnode(__sys_system_devices_tree.device_tree, FDT_ROOT_NODE, "devices", &fdt_devs_node),
									  break, status, error_stage );

		assert ( fdt_devs_node >= 0 );

		status = SUCCESS;

	} while (0);

	if ( unlikely ( status != SUCCESS ) ) {
		debug_printf_trace("ERROR: Could not initialize the system devices tree -- error code %d.", _error_description(status));
		return status;
	}

	mm_memory_segment_t* memseg =
		mm_memory_segment_initialize(&__sys_system_devices_tree.memory_segment, NULL, NULL, ".sys.segment.devices_tree",
											  __sys_system_devices_tree.capacity, PAGE_SIZE /*alignment*/,
											  __mm_to_memory_segment_permissions(mm_segment_access_Readable | mm_segment_access_Driver),
											  __mm_to_memory_segment_attributes(mm_segment_attribute_Cacheable));

	if ( _isError(memseg) ) {
		bootmemory_free(&__sys_mm_bootmemory_allocator, __sys_system_devices_tree.device_tree,
							 __sys_system_devices_tree.capacity, /*unmap*/ true);
		return _GetStatus(memseg);
	}

	memseg->seg_address.virtual.base.pointer	= __sys_system_devices_tree.device_tree;
	memseg->seg_address.virtual.end.pointer	= (char*) memseg->seg_address.virtual.base.pointer + __sys_system_devices_tree.capacity;
	memseg->seg_address.physical.base.address	= mm_virt_to_phys_addr(__sys_system_devices_tree.device_tree);
	memseg->seg_address.physical.end.address	= memseg->seg_address.physical.base.address + __sys_system_devices_tree.capacity;

	boot_printf_normal("OK (" __CONSOLE_ANSI_SEQ_UNDERLINE "size %'zu bytes"
#ifdef DEBUG
		" at %'p"
#endif /* DEBUG */
		__CONSOLE_ANSI_SEQ_RESET ")." __CONSOLE_ENDL, __SYS_MAX_DEVICE_TREE_SIZE
#ifdef DEBUG
		, memseg->seg_address.virtual.base.pointer
#endif /* DEBUG */
	);

	function_postcondition ( __sys_system_devices_tree.capacity >= PAGE_SIZE );
	function_postcondition ( is_aligned_to(__sys_system_devices_tree.device_tree, PAGE_SIZE) );

	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/system") >= 0 );
	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/machine") >= 0 );
	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory") >= 0 );
	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/devices") >= 0 );
	function_postcondition ( fdt_path_offset(__sys_system_devices_tree.device_tree, "/non-existent") < 0 );

	function_postcondition ( fdt_getprop(__sys_system_devices_tree.device_tree,
													fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory"), "device_type", NULL) != NULL );
	function_postcondition ( strncmp(fdt_getprop(__sys_system_devices_tree.device_tree,
																fdt_path_offset(__sys_system_devices_tree.device_tree, "/memory"),
																"device_type", NULL),
												"memory", sizeof("memory") - 1) == 0 );

	debug_printf_trace("Successfully allocated and initialized the system device tree at %p with capacity of %zu bytes.",
		__sys_system_devices_tree.device_tree, __sys_system_devices_tree.capacity);

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_add_device_to_system
 * Description   : Add a device into the system's devices database (i.e. tree)
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @device - The device (descriptor) to add to the system database.
 * Return        : Result of the device addition (SUCCESS if the device was successfully added,
 *                 or __sys_Status_ERROR_xxx in case of any error.
 *******************************************************************************************************/

extern status_t
__sys_add_device_to_system (void* device)
{
	debug_printf_function_trace("device=%p", device);

	function_precondition ( __sys_system_devices_tree.device_tree != NULL );

	if ( !__object_is_device(device) ) {
		debug_printf_trace("ERROR: Bad argument -- the object %p is not a device object.", device);
		return __sys_Status_ERROR_Invalid_Argument;
	}

	debug_printf_trace("Adding the device ‘%s’... ", device_name(device));

#define _errmsg_fmt "ERROR: Could not add the device ‘%s’ to the system device tree -- error code %d."

	const int fdt_devs_node = fdt_path_offset(__sys_system_devices_tree.device_tree, "/devices");
	[[maybe_unused]] char node_path[255];

	if ( fdt_devs_node < 0 ) {
		debug_printf_trace(_errmsg_fmt, device_name(device), fdt_devs_node);
		return __sys_Status_ERROR_General_Fault;
	}

	unsigned int level = 0;

	{	/* __________________________________________________________________________________
		 * Computes how deep is this device's in the namespace hierarchy
		 * so proper amount of space can be allocated for the stack below. */
		const device_t* parent_device = device_parent(device);
		while ( parent_device != NULL && parent_device != (void *) __sys_machine ) { /* __sys_machine is the system root */
			parent_device = device_parent(parent_device);
			level++;
		}
	}

	stack_t devices_stack;

	if ( unlikely ( stack_initialize(&devices_stack, "devices_stack", __sys_kmem, 1 + level,
												Stack_Resize_Chained, NULL) == NULL ) )
		return __sys_Status_ERROR_Out_Of_Memory;

	debug_printf_trace("Looking for the parent device of ‘%s’... ", device_name(device));

	do {	/* ______________________________________________________________________________
			 * Add the device in its correct position within devices hierarchy
			 * in the devices DT node (/devices) so that the device tree reflects
			 * the device's hierarchy that is within the kernel devices space.
			 * For that recurse into all of its parents while doing bookkeepings. */

		assert ( __object_is_device(device) || __ooc_is_object(stack_top(&devices_stack)) );

		ON_DEBUG (if ( device_parent(device) != NULL )
					 	debug_printf_trace("%*s The parent device of ‘%s’ is ‘%s’.",
												 level++, "\\_", device_name(device),
												 device_name(device_parent(device))));

		stack_push(&devices_stack, device);
		device = device_parent(device);

	} while ( device != NULL && device != (void *) __sys_machine ); /* __sys_machine is the system root */

	status_t status = SUCCESS;
	int parent_node = fdt_devs_node;

	assert ( 	__object_is_device(stack_top(&devices_stack))
				|| __ooc_is_object(stack_top(&devices_stack)) );	/* at least the device itself must exist in the stack */

	/* ____________________________________________________________________________________
	 * Add the whole chain of parents leading to the device.
	 * Starting from the root parent all the way to the device itself.
	 */

	while ( (device = stack_pop(&devices_stack)) != NULL ) {

		assert ( parent_node >= 0 );

		int curr_node = fdt_subnode_offset(__sys_system_devices_tree.device_tree,
													  parent_node, device_name(device));
		if ( curr_node < 0 ) {

			debug_printf_trace("Adding the device ‘%s’ to the system devices tree... ", device_name(device));

			/* Add the device to the device tree. */
			if ( (status = add_device(device, parent_node, &curr_node)) != SUCCESS )
				break;

#ifdef DEBUG
			fdt_get_path(__sys_system_devices_tree.device_tree, curr_node, node_path, sizeof(node_path));
			debug_printf_trace("The device ‘%s’ was added successfully to the system devices tree at %s.",
									 device_name(device), node_path);
#endif /* DEBUG */

		} /* curr_node < 0 */

		parent_node = curr_node;

	} /* while */

	if ( status != SUCCESS ) {
		debug_printf_trace(_errmsg_fmt, device_name(device), parent_node);
		return status;
	}

#undef _errmsg_fmt

	return SUCCESS;
}

/* ____________________________________________________________________________________________ ░░░▒▒▓█ */
/*******************************************************************************************************
 * Function Name : __sys_remove_device_from_system
 * Description   : Remove a device from the system's devices database (i.e. tree)
 * --------------------------------------------------------------------------------------------- ░░░▒▒▓█
 * Parameters    : @device - The device (descriptor) to remove from the system database.
 * Return        : Result of the device removal (SUCCESS if the device was successfully removed,
 *                 or __sys_Status_ERROR_xxx in case of any error.
 *******************************************************************************************************/

extern status_t __sys_remove_device_from_system (void* device)
{
	debug_printf_function_trace("device=%p", device);

	function_precondition ( __sys_system_devices_tree.device_tree != NULL );

	if ( !__object_is_device(device) ) {
		debug_printf_trace("ERROR: Bad argument -- the object %p is not a device object.", device);
		return __sys_Status_ERROR_Invalid_Argument;
	}

	debug_printf_trace("Removing the device ‘%s’... ", device_name(device));

	return remove_device(device);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Helper functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************************
 * Function Name : add_device
 * Description   : Add @device and its relevant information and attributes to the FDT as a DT subnode
 *                 and properties respectively,
 ******************************************************************************************************/

static status_t
add_device (device_t* device, int parent_node, int* out_node)
{
	debug_printf_function_trace("device=%p,parent_node=%d,out_node=%p", device, parent_node, out_node);

	function_precondition ( __sys_system_devices_tree.device_tree != NULL );
	function_precondition ( __object_is_device(device) );
	function_precondition ( parent_node >= 0 );
	function_precondition ( out_node != NULL );

	/* Add the device object as a DT subnode to the kernel's devices tree.
	 */

//		parent_node = fdt_path_offset(__sys_system_devices_tree.device_tree, "/devices");

	int devnode = fdt_add_subnode(__sys_system_devices_tree.device_tree,
											parent_node, device_name(device));

	if ( devnode < 0 )
		return __sys_Status_ERROR_General_Fault;	/* TODO: Add proper DT<->kerel mapped status object */

	*out_node = devnode;

	/* Add all relevant information and attributes of @device (such as base address registers,
	 * memory sizes, interrupt lines, cache attributes) as DT properties.
	 */

	return SUCCESS;
}

static status_t
remove_device (device_t* device)
{
	debug_printf_function_trace("device=%p", device);

	function_precondition ( __sys_system_devices_tree.device_tree != NULL );
	function_precondition ( __object_is_device(device) );

//	fdt_del_node (__sys_system_devices_tree.device_tree, int nodeoffset);
	return SUCCESS;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
