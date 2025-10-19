
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    processor-topology.h                                                            **
 **  Description: This is the header file of the processor topology subsystem which describes the **
 **               relationships between CPUs in the system and their inter-connectivity           **
 **               connections and cache hierarchies.                                              **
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

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#if !defined ( __SYBSILONII_TOPOLOGY_PROCESSOR_H__ )
#define __SYBSILONII_TOPOLOGY_PROCESSOR_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <system/configuration.h>
#include <system/system_features.h>
#include <runtime-type-system.h>
#include <library/containers/Bplus-tree.h>
#include <library/containers/dynamic_table.h>
#include <library/containers/list.h>
#include <compiler/features.h>
#include <architecture/topology/processor-topology.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (private) ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef enum processor_topology_level {

	Processor_Topology_Level_Core			= 1,		/* CPU execution units sharing the same core (SMT) */
	Processor_Topology_Level_Package		= 2,		/* CPUs on the same silicon packaging */
	Processor_Topology_Level_Socket		= 3,		/* CPUs on different sockets */
	Processor_Topology_Level_Cache		= 4,		/* CPUs sharing L1/L2 cache units */
	Processor_Topology_Level_NUMA			= 5,		/* NUMA aggregation of CPUs */
	Processor_Topology_Level_System		= 6,		/* aggregration over the whole system */
	Processor_Topology_Level_Unknown,

} processor_topology_level_t;

typedef struct processor_topology {

	/* derivation (must be the first member in the struct, i.e. at offset 0)
	 * ------------------------------------------------------------------------------------- */

	const object _baseclass_;		/* procesor_topology : object (procesor_topology is an object) */

	/* member variables
	 * ------------------------------------------------------------------------------------- */

	dynamic_table_t	*	hier_tbl;

} processor_topology_t;

typedef struct processor_topology_node {
	processor_topology_t			*	topology;
	processor_topology_level_t		level;
} processor_topology_node_t;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

extern const processor_topology_t *const Processor_Topology_Type;

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                             _                             ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Private function prototypes ░░░▒▒▓█  |                                              //
 //  V                                               V                            ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline processor_topology_t* processor_topology_allocate (const_string name, memory_allocator A);
static inline void processor_topology_delete (processor_topology_t* topo);

static inline processor_topology_node_t*
	processor_topology_node_allocate (processor_topology_t* topo, processor_topology_level_t level);
static inline void processor_topology_node_delete (processor_topology_node_t* node);

extern status_t processor_topology_add_node (processor_topology_t* topo, const processor_topology_node_t* node);
extern status_t processor_topology_remove_node (processor_topology_t* topo, const processor_topology_node_t* node);

extern status_t enumerate_processors_topology (void);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public functions implementation ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : processor_topology_allocate / _delete
 * ----------------------------------------------------------------------------------------
 * Description   : Create a new / delete processor topology hierarchy object.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if not there is not enough memory for allocation.
 ******************************************************************************************/

static inline processor_topology_t*
processor_topology_allocate (const_string name, memory_allocator A)
{
	debug_printf_function_trace("name=%p,A=%p", name, (void*)A);

	function_precondition ( A != NULL );
	function_precondition ( A->allocate != NULL );
	function_precondition ( A->free != NULL );
	function_precondition ( name != NULL && name[0] != '\0' );

	return new (Processor_Topology_Type, A, name, NULL, NULL, A);
}

static inline void
processor_topology_delete (processor_topology_t* proc_topo)
{
	debug_printf_function_trace("proc_topo=%p", (void*)proc_topo);
	object_delete(proc_topo);
}

/* ________________________________________________________________________________ ░░░▒▒▓█ */
/******************************************************************************************
 * Function Name : processor_topology_node_allocate / _delete
 * ----------------------------------------------------------------------------------------
 * Description   : Create a new / delete a processor topology node.
 * ----------------------------------------------------------------------------------------
 * Notes         : Return NULL if not there is not enough memory for allocation.
 ******************************************************************************************/

static inline processor_topology_node_t*
processor_topology_node_allocate (processor_topology_t* topo, processor_topology_level_t level)
{
	debug_printf_function_trace("topo=%p,level=%u", (void*)topo, level);

	function_precondition ( topo != NULL );
	function_precondition ( level >= Processor_Topology_Level_Core );
	function_precondition ( level <= Processor_Topology_Level_System );

	memory_allocator A = memory_allocator_of(topo);

	processor_topology_node_t *const topo_node = A->allocate(A->context, sizeof(*topo_node));

	if ( unlikely ( topo_node == NULL ) )
		return NULL;

	topo_node->topology = topo;
	topo_node->level = level;

	return topo_node;
}

static inline void
processor_topology_node_delete (processor_topology_node_t* node)
{
	debug_printf_function_trace("node=%p", (void*)node);

	if ( unlikely ( node == NULL ) )
		return;

	function_precondition ( node->topology != NULL );

	const memory_allocator A = memory_allocator_of(node->topology);
	A->free(A->context, node);
}

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                  _                        ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Utility functions implementation ░░░▒▒▓█  |                                         //
 //  V                                                    V                       ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

static inline const object*
processor_topology_type_of (const void *const processor_topology)
{
	return object_type_of(processor_topology);
}

static inline const_string
processor_topology_name (const void *const processor_topology)
{
	return object_name(processor_topology);
}

static inline const reference_counter_t*
processor_topology_refcounter (const void *const processor_topology)
{
	return object_reference_counter(processor_topology);
}

static inline const object*
processor_topology_parent (const void *const processor_topology)
{
	return object_parent(processor_topology);
}

static inline void*
processor_topology_context_pointer (const void *const processor_topology)
{
	return object_context_pointer(processor_topology);
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TOPOLOGY_PROCESSOR_H__ */
