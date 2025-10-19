
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Memory Management Makefile                                                                   ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SRCS = \
	address_space.c							\
	address_mapping.c							\
	bootstrap_memory_allocator.c			\
	physical_page_descriptor.c				\
	physical_memory_allocator.c			\
	physical_memory_zone.c					\
	physical_page_allocator.c				\
	percpu_memory_allocator.c				\
	static_percpu_memory.c					\
	virtual_page_descriptor.c				\
	virtual_page_allocator.c				\
	virtual_memory_allocator.c				\
	memory_pool_allocator.c					\
	objects_cache_allocator.c				\
	mm_memory_segment.c						\
	mm_mmio.c									\
	mm_out_of_memory.c						\
	mm_memory_failure.c						\
	mm_init.c

SUBDIRS = \
	controllers:MEMORY_MANAGEMENT_MEMORY_CONTROLLERS			\
	schedulers:MEMORY_MANAGEMENT_MEMORY_SCHEDULERS				\
	address_spaces															\
	segments

BASEDIR = ${.CURDIR}/..
.include "${BASEDIR}/makedefs/config.mk"

.if "${CONFIG_MM_PAGE_TABLES_WALKER}" == "yes"
SRCS += mm_page_tables_walker.c
.endif # CONFIG_MM_PAGE_TABLES_WALKER

.if "${CONFIG_MM_HOTSWAP_MEMORY}" == "yes"
SRCS += mm_hotswap_memory.c
.endif # CONFIG_MM_HOTSWAP_MEMORY

.if "${CONFIG_MM_BACKING_STORE}" == "yes"
SRCS += mm_backing_store.c
.endif # CONFIG_MM_BACKING_STORE

.if "${CONFIG_MM_MEMORY_FIREWALL}" == "yes"
SRCS += mm_memory_firewall.c
.endif # CONFIG_MM_BACKING_STORE

.if "${CONFIG_MM_MEMORY_TEST}" == "yes"
SRCS += mm_memory_test.c
.endif # CONFIG_MM_MEMORY_TEST

.include "${BASEDIR}/makedefs/subdir.mk"
