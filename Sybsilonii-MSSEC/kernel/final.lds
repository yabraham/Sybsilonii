
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    kernel/final.lds                                                                **
 **  Description: Linker script for linking the final (relocated) kernel image.                   **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This file was typeset in ASCII (ANSI3.4-1968) character set with tabstop set to 3.           **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

#include <system/configuration.h>
#include <architecture/boot/bootaddrs.h>
#include <architecture/kernel.ldsi>

#ifndef OUTPUT_DIR
#	error ERROR: Output directiory (OUTPUT_DIR) is not defined.
#endif

#ifndef OUTPUT_BASEDIR
#	error ERROR: Base output directiory (OUTPUT_BASEDIR) is not defined.
#endif

#ifndef SUBDIR_OBJS_LIB
#	error ERROR: Subdirectory objects library name macro (SUBDIR_OBJS_LIB) is not defined.
#endif

#ifndef SUBDIR_OBJS_RELOCATABLE
#	error ERROR: Subdirectory objects relocatable library name macro (SUBDIR_OBJS_RELOCATABLE) is not defined.
#endif

#ifndef MERGED_SUBDIRS_LIBNAME
#	error ERROR: Subdirectory objects relocatable library name macro (MERGED_SUBDIRS_LIBNAME) is not defined.
#endif

#ifndef MERGED_SUBDIRS_RELOCATABLE
#	error ERROR: Subdirectory objects relocatable library name macro (MERGED_SUBDIRS_RELOCATABLE) is not defined.
#endif

#ifndef CONFIG_MACHINE_PAGE_SIZE
#	error ERROR: The kernel start address (CONFIG_MACHINE_PAGE_SIZE) is not defined in the configuration file.
#endif

#define PAGE_SIZE CONFIG_MACHINE_PAGE_SIZE

PHDRS
{
	startup PT_LOAD;
	parameters PT_LOAD;
	core.text PT_LOAD;
	core.data PT_LOAD;
	text PT_LOAD;
	data PT_LOAD;
	lib.text PT_LOAD;
	lib.data PT_LOAD;
	init PT_LOAD;
}

SECTIONS
{
	. = START_ADDR;

	__system_image_start__ = .;

	.startup ALIGN(PAGE_SIZE) : {
		__startup_text_start__ = .;
		*(.startup)
		*(.startup.*)
		__startup_text_end__ = .;
	} : startup

	.parameters ALIGN(PAGE_SIZE) : {
		__kernel_parameters_start__ = .;
		*(.parameters)
		*(.parameters.*)
		__kernel_parameters_end__ = .;
	} : parameters

	. = ALIGN(PAGE_SIZE);
	__kernel_image_start__ = .;

	.exceptions.text ALIGN(PAGE_SIZE) : {
		__kernel_exceptions_text_start__ = .;
		*(.exceptions.text)
		*(.exceptions.rodata)
		__kernel_exceptions_text_end__ = .;
	} : core.text

	.interrupts.text ALIGN(PAGE_SIZE) : {
		__kernel_interrupts_text_start__ = .;
		*(.interrupts.text)
		*(.interrupts.rodata)
		__kernel_interrupts_text_end__ = .;
	} : core.text

	.syscalls.text ALIGN(PAGE_SIZE) : {
		__kernel_syscalls_text_start__ = .;
		*(.syscalls.text)
		*(.syscalls.rodata)
		*(.drivercalls.text)
		*(.drivercalls.rodata)
		__kernel_syscalls_text_end__ = .;
	} : core.text

	.core.text ALIGN(PAGE_SIZE) : {
		__kernel_core_text_start__ = .;
		*(.core.text)
		*(.core.text.*)
		__kernel_core_text_end__ = .;
	} : core.text

	.lib.text ALIGN(PAGE_SIZE) : {
		__kernel_library_text_start__ = .;
		*(.library.text)
		*(.library.*.text)
		*(.library.rodata)
		*(.library.*.rodata)
		__kernel_library_text_end__ = .;
	} : lib.text

	.exceptions.data ALIGN(PAGE_SIZE) : {
		__kernel_exceptions_data_start__ = .;
		*(.exceptions.data)
		__kernel_exceptions_data_end__ = .;
	} : core.data

	.interrupts.data ALIGN(PAGE_SIZE) : {
		__kernel_interrupts_data_start__ = .;
		*(.interrupts.data)
		__kernel_interrupts_data_end__ = .;
	} : core.data

	.syscalls.data ALIGN(PAGE_SIZE) : {
		__kernel_syscalls_data_start__ = .;
		*(.syscalls.data)
		__kernel_syscalls_data_end__ = .;
	} : core.data

	.core.data ALIGN(PAGE_SIZE) : {
		__kernel_core_data_start__ = .;
		*(.core.data .core.data.*)
		__kernel_core_bss_start__ = .;
		*(.bss.core .bss.core.*)
		__kernel_core_bss_end__ = .;
		__kernel_core_data_end__ = .;
	} : core.data

	.lib.data ALIGN(PAGE_SIZE) : {
		__kernel_library_data_start__ = .;
		*(.library.data)
		*(.library.*.data)
		__kernel_library_bss_start__ = .;
		*(.library.bss)
		*(.library.*.bss)
		__kernel_library_bss_end__ = .;
		__kernel_library_data_end__ = .;
	} : lib.data

#ifdef CONFIG_KERNEL_DEBUGGING
	. = ALIGN(PAGE_SIZE);
	__kernel_stackunwind_info_start__ = .;

	.eh_frame : {
		__kernel_eh_frame_hdr_start__ = .;
		*(.eh_frame_hdr .eh_frame_hdr.* *.eh_frame_hdr *.eh_frame_hdr.*)
		__kernel_eh_frame_hdr_end__ = .;
		__kernel_eh_frame_start__ = .;
		*(.eh_frame .eh_frame.* *.eh_frame *.eh_frame.*)
		__kernel_eh_frame_end__ = .;
	} : text

	.callframe : {
		/* DWARF .debug_frame */
		__kernel_dwarf_frame_start__ = .;
		*(.kdebug_frame)
		__kernel_dwarf_frame_end__ = .;
	} : text

	__kernel_stackunwind_info_end__ = .;
#endif /* CONFIG_KERNEL_DEBUGGING */

#ifdef CONFIG_KERNEL_SYMBOLS
	. = ALIGN(PAGE_SIZE);
	__kernel_symbols_table_start__ = .;

	.ksymsdir ALIGN(32) : {
		/* The kernel symbols directory is ordered */
		__kernel_symbols_directory__ = .;
		*(.ksymsdir)
		*(.ksymsdir.*)
	} : text

	.ksymstab ALIGN(32) : {
		__kernel_symbols_table__ = .;
		*(.ksymstab)
		*(.ksymstab.*)
	} : text

	.kstrstab ALIGN(32) : {
		__kernel_strings_table__ = .;
		*(.kstrstab)
		*(.kstrstab.*)
	} : text

	__kernel_symbols_table_end__ = .;

	.kdbginfo : {

		. = ALIGN(PAGE_SIZE);
		__kernel_debugging_information_start__ = .;

		/* DWARF .debug_info */
		__kernel_dwarf_info_start__ = .;
		*(.kdebug_info)
		__kernel_dwarf_info_end__ = .;

		/* DWARF .debug_line */
		__kernel_dwarf_line_start__ = .;
		*(.kdebug_line)
		__kernel_dwarf_line_end__ = .;

		/* DWARF .debug_loc */
		__kernel_dwarf_loc_start__ = .;
		*(.kdebug_loc)
		__kernel_dwarf_loc_end__ = .;

		/* DWARF .debug_ranges */
		__kernel_dwarf_ranges_start__ = .;
		*(.kdebug_ranges)
		__kernel_dwarf_ranges_end__ = .;

		/* DWARF .debug_abbrev */
		__kernel_dwarf_abbrev_start__ = .;
		*(.kdebug_abbrev)
		__kernel_dwarf_abbrev_end__ = .;

		/* DWARF .debug_aranges */
		__kernel_dwarf_aranges_start__ = .;
		*(.kdebug_aranges)
		__kernel_dwarf_aranges_end__ = .;

		/* DWARF .debug_str */
		__kernel_dwarf_str_start__ = .;
		*(.kdebug_str)
		__kernel_dwarf_str_end__ = .;

		__kernel_debugging_information_end__ = .;

	} : text
#endif /* CONFIG_KERNEL_SYMBOLS */

	/* ______________________________________________________________________________
	 * General text (code+rodata) sections. */

	. = ALIGN(PAGE_SIZE);
	__kernel_text_start__ = .;

	.text ALIGN(PAGE_SIZE) : {
		*(.text .text.*)
		*(.rodata .rodata.* .data.*.ro .data.*.ro.*)
	} : text

	.frameworks.text : {

		__kernel_frameworks_text_start__ = .;

		__kernel_frameworks_hal_text_start__ = .;
		/* Framework: HAL */
		*(.frameworks.hal.text)
		*(.frameworks.hal.*.text)
		*(.frameworks.hal.rodata)
		*(.frameworks.hal.*.rodata)
		__kernel_frameworks_hal_text_end__ = .;

		/* Framework: KDDF */
		__kernel_framework_kddf_text_start__ = .;
		*(.frameworks.kddf.text)
		__kernel_framework_kddf_text_end__ = .;

		/* Framework: MOSEE */
		__kernel_framework_mosee_text_start__ = .;
		*(.frameworks.mosee.text)
		__kernel_framework_mosee_text_end__ = .;

		/* Framework: OSAL */
		__kernel_framework_osal_text_start__ = .;
		*(.frameworks.osal.text)
		__kernel_framework_osal_text_end__ = .;

		*(.frameworks.text)

		__kernel_frameworks_text_end__ = .;

	} : text

	.subsystems.text ALIGN(PAGE_SIZE) : {
		__kernel_subsystems_text_start__ = .;
		*(.subsystems.text)
		*(.subsystems.rodata)
		__kernel_subsystems_text_end__ = .;
	} : text

	.system.text ALIGN(PAGE_SIZE) : {
		__kernel_system_text_start__ = .;
		*(.system.text)
		*(.system.rodata)
		__kernel_system_text_end__ = .;
	} : text

	.drivers.text ALIGN(PAGE_SIZE) : {
		__kernel_drivers_text_start__ = .;
		*(.drivers.text)
		*(.drivers.rodata)
		__kernel_drivers_text_end__ = .;
	} : text

	.modules.directory : {
		/* The kernel modules directory is ordered */
		__kernel_modules_directory_start__ = .;
		*(.modules.directory)
		__kernel_modules_directory_end__ = .;
	} : text

	.drivers.directory : {
		/* The kernel drivers directory is ordered */
		__kernel_drivers_directory_start__ = .;
		*(.drivers.directory)
		__kernel_drivers_directory_end__ = .;
	} : text

	.userland.directory : {
		/* The kernel userland programs directory is ordered */
		__kernel_userland_programs_directory_start__ = .;
		*(.userland.directory)
		__kernel_userland_programs_directory_end__ = .;
	} : text

	__kernel_text_end__ = .;

	.userland.objects ALIGN(PAGE_SIZE) : {
		__kernel_userland_programs_objects_start__ = .;
		*(.userland.objects)
		__kernel_userland_programs_objects_end__ = .;
	} : text

	/* ______________________________________________________________________________
	 * General data sections. */

	. = ALIGN(PAGE_SIZE);
	__kernel_data_start__ = .;

	.data : {
		*(.data)
		*(.data.*)
		__kernel_bss_start__ = .;
		*(.bss)
		*(.bss.*)
		. = ALIGN(32);
		__kernel_bss_end__ = .;
	} : data

	.frameworks.data : {

		__kernel_frameworks_data_start__ = .;

		__kernel_frameworks_hal_data_start__ = .;
		/* Framework: HAL */
		*(.frameworks.hal.data)
		*(.frameworks.hal.*.data)
		__kernel_frameworks_hal_data_end__ = .;

		/* Framework: KDDF */
		__kernel_framework_kddf_data_start__ = .;
		*(.frameworks.kddf.data)
		__kernel_framework_kddf_data_end__ = .;

		/* Framework: MOSEE */
		__kernel_framework_mosee_data_start__ = .;
		*(.frameworks.mosee.data)
		__kernel_framework_mosee_data_end__ = .;

		/* Framework: OSAL */
		__kernel_framework_osal_data_start__ = .;
		*(.frameworks.osal.data)
		__kernel_framework_osal_data_end__ = .;

		*(.frameworks.data)

		__kernel_frameworks_bss_start__ = .;

		/* Framework: KDDF */
		*(.frameworks.kddf.bss)

		/* Framework: MOSEE */
		*(.frameworks.mosee.bss)

		/* Framework: OSAL */
		*(.frameworks.osal.bss)

		*(.frameworks.bss)

		__kernel_frameworks_bss_end__ = .;
		__kernel_frameworks_data_end__ = .;

	} : data

	.subsystems.data : {
		__kernel_subsystems_data_start__ = .;
		*(.subsystems.data)
		__kernel_subsystems_bss_start__ = .;
		*(.subsystems.bss)
		__kernel_subsystems_bss_end__ = .;
		__kernel_subsystems_data_end__ = .;
	} : data

	.system.data ALIGN(PAGE_SIZE) : {
		__kernel_system_data_start__ = .;
		*(.system.data .system.data.*)
		__kernel_system_data_end__ = .;
	} : data

	.drivers.data ALIGN(PAGE_SIZE) : {
		__kernel_drivers_data_start__ = .;
		*(.drivers.data)
		__kernel_drivers_bss_start__ = .;
		*(.drivers.bss)
		__kernel_drivers_bss_end__ = .;
		__kernel_drivers_data_end__ = .;
	} : data

	.status ALIGN(PAGE_SIZE) : {
		__kernel_exported_status_descriptors_start__ = .;
		*(.status)
		__kernel_exported_status_descriptors_end__ = .;
	} : data

	__kernel_data_end__ = .;

	/* ______________________________________________________________________________
	 * Discardable initialization code and data sections. */

	. = ALIGN(PAGE_SIZE);
	__init_start__ = .;

	.init.text : {

		__kernel_init_text_start__ = .;

			*(.init.text)

			/* CPU family-specific initialization code (text) */
			__cpu_family_specific_init_code_start__ = .;
			*(.cpu_init.family_specific.text)
			*(.cpu_init.family_specific.text.*)
			__cpu_family_specific_init_code_end__ = .;

			/* CPU model-specific initialization code (text) */
			__cpu_model_specific_init_code_start__ = .;
			*(.cpu_init.model_specific.text)
			*(.cpu_init.model_specific.text.*)
			__cpu_model_specific_init_code_end__ = .;

			/* Platform-specific initialization code (text) */
			__platform_specific_init_text_start__ = .;
			*(.platform_init.text)
			*(.platform_init.text.*)
			__platform_specific_init_text_end__ = .;

			/* Subsystems discardable initialization code (text) */
			__subsystems_init_code_start__ = .;
			*(.subsystems.init.code)
			*(.subsystems.init.code.*)
			__subsystems_init_code_end__ = .;

			/* Frameworks discardable initialization code (text) */
			__frameworks_init_code_start__ = .;
			*(.frameworks.init.code)
			*(.frameworks.init.code.*)
			__frameworks_init_code_end__ = .;

		__kernel_init_text_end__ = .;

	} : init

	. = ALIGN(PAGE_SIZE);

	.init.data : {

		__kernel_init_data_start__ = .;

			/* CPU family-specific initialization dispatch table */
			__cpu_family_specific_init_table_start__ = .;
			*(.cpu_init.family_specific.table)
			*(.cpu_init.family_specific.table.*)
			__cpu_family_specific_init_table_end__ = .;

			/* CPU model-specific initialization dispatch table */
			__cpu_model_specific_init_table_start__ = .;
			*(.cpu_init.model_specific.table)
			*(.cpu_init.model_specific.table.*)
			__cpu_model_specific_init_table_end__ = .;

			*(.init.data)
			*(.init.bss)

			/* CPU family-specific initialization data */
			__cpu_family_specific_init_data_start__ = .;
			*(.cpu_init.family_specific.data)
			__cpu_family_specific_init_bss_start__ = .;
			*(.cpu_init.family_specific.bss)
			__cpu_family_specific_init_bss_end__ = .;
			__cpu_family_specific_init_data_end__ = .;

			/* CPU model-specific initialization data */
			__cpu_model_specific_init_data_start__ = .;
			*(.cpu_init.model_specific.data)
			__cpu_model_specific_init_bss_start__ = .;
			*(.cpu_init.model_specific.bss)
			__cpu_model_specific_init_bss_end__ = .;
			__cpu_model_specific_init_data_end__ = .;

			/* Platform-specific initialization data */
			__platform_specific_init_data_start__ = .;
			*(.platform_init.data)
			__platform_specific_init_bss_start__ = .;
			*(.platform_init.bss)
			__platform_specific_init_bss_end__ = .;
			__platform_specific_init_end__ = .;

			/* Subsystems discardable initialization data */
			__subsystems_init_data_start__ = .;
			*(.subsystems.init.data)
			__subsystems_init_bss_start__ = .;
			*(.subsystems.init.bss)
			__subsystems_init_bss_end__ = .;
			__subsystems_init_data_end__ = .;

			/* Frameworks discardable initialization data */
			__frameworks_init_data_start__ = .;
			*(.frameworks.init.data)
			__frameworks_init_bss_start__ = .;
			*(.frameworks.init.bss)
			__frameworks_init_bss_end__ = .;
			__frameworks_init_data_end__ = .;

		__kernel_init_data_end__ = .;

	} : init

	.modules.objects : {
		__kernel_modules_objects_start__ = .;
		*(.modules.objects)
		__kernel_modules_objects_end__ = .;
	} : text

	.drivers.objects : {
		__kernel_drivers_objects_start__ = .;
		*(.drivers.objects)
		__kernel_drivers_objects_end__ = .;
	} : text

	__init_end__ = .;

	__kernel_image_end__ = .;
	__system_image_end__ = .;

	. = ALIGN(PAGE_SIZE);
	__kernel_vmap_addrspace__ = .;

	.rel : {
		*(.rel .rel.*)
		*(.rel.dyn .rel.dyn.*)
	}

	.rela : {
		*(.rela .rela.*)
		*(.rela.dyn .rela.dyn.*)
	}

	ASSERT(SIZEOF(.startup) > 0, "Invalid startup code (the .startup section size is 0)")

	ASSERT(SIZEOF(.text) > 0, "The .text section seems to be invalid! (its size is zero bytes...)")
	ASSERT(SIZEOF(.data) > 0, "The .data section seems to be invalid! (its size is zero bytes...)")

	ASSERT(SIZEOF(.core.text) > 0, "The .core.text section seems to be invalid! (its size is zero bytes...)")
	ASSERT(SIZEOF(.core.data) > 0, "The .core.data section seems to be invalid! (its size is zero bytes...)")

	ASSERT(SIZEOF(.lib.text) > 0, "The .lib.text section seems to be invalid! (its size is zero bytes...)")
	ASSERT(SIZEOF(.lib.data) > 0, "The .lib.data section seems to be invalid! (its size is zero bytes...)")

	ASSERT(SIZEOF(.rel) == 0, "The final kernel object should not have any runtime relocations; however, the .rel section is not zero!")
	ASSERT(SIZEOF(.rela) == 0, "The final kernel object should not have any runtime relocations; however, the .rela section is not zero!")

	ASSERT(SIZEOF(.eh_frame) > 0, "Invalid .eh_frame section (its size is 0)")
}

/* ### Sof (EOF) ################################################################################# */
