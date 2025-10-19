
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tools/genkmodsdir.c                                                             **
 **  Description: Generate directory into the kernel embedded modules (such as device drivers)    **
 **               and embed it into the kernel proper ELF image.                                  **
 ** _____________________________________________________________________________________________ **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 2015-2026 Yaniv Abraham-Rabinovitch <yaniv.abraham@yahoo>
 * Copyright © 2009-2015 Kai Wang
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

#include <sys/param.h>
#include <sys/queue.h>
#include <sys/types.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <err.h>
#include <fcntl.h>
#include <getopt.h>
#include <gelf.h>
#include <libelf.h>
#include <libelftc.h>
#include <libgen.h>
#include <errno.h>
#include <assert.h>
#include <version.h>
#include <sysconfig.h>
#include <dwarf.h>
#include <libdwarf.h>
#include <_libdwarf.h>
#include <_elftc.h>
#include <_libelf.h>
#include <sys/mman.h>
#include <stdkeywords.h>
#define STANDALONE
typedef void* status_t;
#include "../../include/types/uuid.h"
#include "../../include/utilities/function_macros.h"
#include "../../include/module/kmod_types.h"
#include "../../include/module/kmod_header.h"
#include "../../include/module/kmodules_directory.h"

/*
 * Internal data structure for sections.
 */
struct section {
	const char	*	name;			/* section name */
	Elf_Scn		*	scn;			/* section scn */
	uint64_t			off;			/* section offset */
	uint64_t			sz;			/* section size */
	uint64_t			entsize;		/* section entsize */
	uint64_t			align;		/* section alignment */
	uint64_t			type;			/* section type */
	uint64_t			flags;		/* section flags */
	uint64_t			addr;			/* section virtual addr */
	uint32_t			link;			/* section link ndx */
	uint32_t			info;			/* section info ndx */
};

/*
 * Structure encapsulates the global data for genkmodsdir(1).
 */
struct genkmodsdir {

	const char	 	*	kmodsdir_out_filename;	/* output kernel modules (kmod) directory file */
	int					kmodsdir_out_fd;			/* output processed strings table file handle */
	unsigned int		nr_in_kmodobjs;			/* number of kernel objects embedded in the output file */

	__kmod_kernel_module_header_t	*	hdrtab;	/* processed modules' headers table */

	unsigned int		symtab_nr_entries;	/* number of processed symbols */
	unsigned int		symtab_max_entries;	/* the capacity of @symtab in terms of # o entries */

	char 		*	strtab;					/* processed strings table */
	size_t		strtab_idx;
	size_t		strtab_max_size;		/* the size in bytes of the memory block @strtab */
	int			ec;			/* ELF class. */
	size_t		shnum;		/* #sections. */
	off_t			curr_offset;

};

struct kmod_comparator_fn_arg {
	const char		*	stab;
	unsigned int		stab_sz;
};

static struct option longopts[] = {
	{"help", no_argument, 0, 'H'},
	{"version", no_argument, 0, 'V'},
	{NULL, 0, NULL, 0}
};

static int process_object(struct genkmodsdir *re);
static int process_elf(struct genkmodsdir *re);
static void genkmodsdir_usage(int status);
static void genkmodsdir_version(void);
static const char * st_bind(unsigned int sbind);
static const char *st_type(unsigned int mach, unsigned int stype);
static const char *st_vis(unsigned int svis);
static const char *st_shndx(unsigned int shndx);
static void unload_sections(struct genkmodsdir *re);
static uint64_t _read_lsb(Elf_Data *d, uint64_t *offsetp, int bytes_to_read);
static uint64_t _read_msb(Elf_Data *d, uint64_t *offsetp, int bytes_to_read);
static uint64_t _decode_lsb(uint8_t **data, int bytes_to_read);
static uint64_t _decode_msb(uint8_t **data, int bytes_to_read);

extern void qsort_r(void *base, size_t nmemb, size_t size,
	int (*compar)(const void *, const void *, void *), void *arg);

/*
 * _strcmp - Compare two strings. It returns an integer less than, equal to, or greater than zero
 * if s1 is found, respectively, to be less than, to match, or be greater than s2.
 * NOTE: The reason of not using the library's strcmp() is so the exact algorithm is used by
 * both the kernel symbols table generation (in tools/genkmodsdir) and by the kernel.
 */

static inline int
_strcmp (const char* s1, const char* s2)
{
	int c1, c2;

	while ( *s1 != '\0' && (c1 = *s1) - (c2 = *s2) == 0 ) {
		s1++;
		s2++;
	}

	return (c1 = *s1) - (c2 = *s2);
}

static int
kmoddir_entry_comparator (const void* _kent1, const void* _kent2, void* _arg)
{
	const kernel_modules_directory_entry_t *kent1 = _kent1;
	const kernel_modules_directory_entry_t *kent2 = _kent2;

	return strncmp(kent1->kmod_name, kent2->kmod_name, sizeof(kent1->kmod_name));
}

static Elf_Scn*
load_header_section (Elf* elf)
{
	struct section	*s;
	const char	*name;
	Elf_Scn		*scn;
	GElf_Shdr	 sh;
	size_t		 shstrndx, ndx;
	int		 elferr;
	size_t shnum = 0;

	/* Allocate storage for internal section list. */
	if ((elferr = elf_getshdrnum(elf, &shnum)) < 0) {
		warnx("elf_getshdrnum failed: %s", elf_errmsg(elferr));
		return NULL;
	}

	/* Get the index of .shstrtab section. */
	if ((elferr = elf_getshdrstrndx(elf, &shstrndx)) < 0) {
		warnx("elf_getshdrstrndx failed: %s", elf_errmsg(elferr));
		return NULL;
	}

	if ((scn = elf_getscn(elf, 0)) == NULL) {
		warnx("elf_getscn failed: %s", elf_errmsg(elf_errno()));
		return NULL;
	}

	(void) elf_errno();

	do {
		if (gelf_getshdr(scn, &sh) == NULL) {
			warnx("gelf_getshdr failed: %s", elf_errmsg(elf_errno()));
			(void) elf_errno();
			continue;
		}
		if ((name = elf_strptr(elf, shstrndx, sh.sh_name)) != NULL)
			if ( strncmp(name, ".header", sizeof(".header") - 1) == 0 ) {
				return scn;
			}
	} while ((scn = elf_nextscn(elf, scn)) != NULL);

	elferr = elf_errno();

	if (elferr != 0)
		warnx("elf_nextscn failed: %s", elf_errmsg(elferr));

	return NULL;
}

static int
process_kmod_header (Elf* elf, int in_fd, const char* in_filename, kernel_modules_directory_entry_t* out_kmodir_entry,
							unsigned long placement_offset)
{
	GElf_Ehdr ehdr;			/* ELF header. */

	/* Fetch ELF header. No need to continue if it fails. */
	if (gelf_getehdr(elf, &ehdr) == NULL) {
		warnx("gelf_getehdr failed: %s", elf_errmsg(elf_errno()));
		return EFAULT;
	}
	if ( gelf_getclass(elf) == ELFCLASSNONE) {
		warnx("gelf_getclass failed: %s", elf_errmsg(elf_errno()));
		return EFAULT;
	}

	Elf_Scn* scn = load_header_section(elf);
	if ( scn == NULL) {
		warnx("load_header_section failed: %s", elf_errmsg(elf_errno()));
		return EFAULT;
	}

	if (scn->s_offset == 0 || scn->s_size == 0) {
		warnx("section is invalid: %s", elf_errmsg(elf_errno()));
		return EFAULT;
	}

	fprintf(stdout, "%s: The .header section is located at offset %lu and is %zu bytes in size.\r\n",
			 in_filename, scn->s_offset, scn->s_size);

	struct stat elfobjimg_stat;
	fstat(in_fd, &elfobjimg_stat);

	const uint8_t* rawelfobj = mmap(NULL, elfobjimg_stat.st_size, PROT_READ, MAP_PRIVATE, in_fd, 0);

	if (rawelfobj == MAP_FAILED)
		return errno;

	const __kmod_kernel_module_header_t* hdr = (void *) &rawelfobj[scn->s_offset];

	strncpy(out_kmodir_entry->kmod_name, hdr->module_name, sizeof(out_kmodir_entry->kmod_name));
	out_kmodir_entry->kmod_image_offset = placement_offset;
	out_kmodir_entry->kmod_image_size = elfobjimg_stat.st_size;
	strncpy(out_kmodir_entry->kmod_description, hdr->module_description, sizeof(out_kmodir_entry->kmod_description));

	munmap((void*)rawelfobj, elfobjimg_stat.st_size);

	return 0;
}

static int
process_kmod_object (const char* kmodobjfilename, struct genkmodsdir* re)
{
	int in_fd, ret;
	Elf *	elf;			/* underlying ELF descriptor. */

	if ((in_fd = open(kmodobjfilename, O_RDONLY)) == -1) {
		errx(errno, "open %s failed", kmodobjfilename);
		return errno;
	}

	if ((elf = elf_begin(in_fd, ELF_C_READ, NULL)) == NULL) {
		errx(errno, "elf_begin() failed: %s", elf_errmsg(elf_errno()));
		return errno;
	}

	kernel_modules_directory_entry_t kmodir_entry = { 0 };

	Dwarf_Debug	dbg;		/* DWARF handle. */
	Dwarf_Error de;

	if (dwarf_elf_init(elf, DW_DLC_READ, NULL, NULL, &dbg, &de)) {
		ret = dwarf_errno(de);
		warnx("dwarf_elf_init failed: %s", dwarf_errmsg(de));
	}

	switch (elf_kind(elf)) {
	case ELF_K_NONE:
		close(in_fd);
		warnx("Not an ELF file.");
		return EINVAL;
	case ELF_K_ELF:
		ret = process_kmod_header(elf, in_fd, kmodobjfilename, &kmodir_entry, re->curr_offset);
		break;
	default:
		warnx("Internal: libelf returned unknown elf kind.");
		return EFAULT;
	}

	re->curr_offset += kmodir_entry.kmod_image_size;

	fprintf(stdout, "%s: Module ‘%s’ %s%s%sis placed at offset 0x%lx.\r\n",
			  kmodobjfilename, kmodir_entry.kmod_name,
			  ( kmodir_entry.kmod_description[0] != '\0' ) ? "("												 : "",
			  ( kmodir_entry.kmod_description[0] != '\0' ) ? (char *) kmodir_entry.kmod_description : "",
			  ( kmodir_entry.kmod_description[0] != '\0' ) ? ") "												 : "",
			  kmodir_entry.kmod_image_offset);

	elf_end(elf);
	close(in_fd);

	if (kmodir_entry.kmod_name == NULL || kmodir_entry.kmod_name[0] == '\0' ) {
		errx(EXIT_FAILURE, "Module '%s' has a null name", kmodobjfilename);
		return EXIT_FAILURE;
	}

	write(re->kmodsdir_out_fd, &kmodir_entry, sizeof(kmodir_entry));

	return ret;
}

static int
process_final_kmod_object (struct genkmodsdir* re)
{
	fsync(re->kmodsdir_out_fd);

	if ( re->nr_in_kmodobjs > 0 ) {

		size_t kmoddirsz = re->nr_in_kmodobjs * sizeof(kernel_modules_directory_entry_t);
		kernel_modules_directory_entry_t *const kmoddir = mmap(NULL, kmoddirsz, PROT_READ | PROT_WRITE, MAP_PRIVATE, re->kmodsdir_out_fd, 0);

		if (kmoddir == MAP_FAILED)
			return errno;

		qsort_r(kmoddir, re->nr_in_kmodobjs, sizeof(kernel_modules_directory_entry_t), kmoddir_entry_comparator, NULL);

		fsync(re->kmodsdir_out_fd);

		if (munmap(kmoddir, kmoddirsz) == -1)
			return errno;
	}

	return 0;
}

static int
process_kmodsdir_file (struct genkmodsdir *re)
{
	int ret = EFAULT;

	/* kernel modules (kmod) directory backend file */
	if ((re->kmodsdir_out_fd = open(re->kmodsdir_out_filename, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)) == -1) {
		errx(errno, "open %s failed", re->kmodsdir_out_filename);
		return errno;
	}

	return 0;
}

static void
genkmodsdir_version(void)
{
	fprintf(stderr, "genkmodsdir %s (%s)\n", __SYBSILONII_VERSION__, __SYBSILONII_RELEASE_DATE__);
}

#define	USAGE_MESSAGE	"	\
Usage: %s [options] <kmodsdir-out-binfile> [kmod-in-elfobjfile1] [kmod-in-elfobjfile2] ... [kmod-in-elfobjfilen]\n	\
  Generate the kernel embedded modules directory and embed it into the kernel's ELF image.\n\n\
  Options:\n\
  -H | --help              Print a help message.\n\
  -V | --version-info      Print symbol versoning information.\n"

static void
genkmodsdir_usage(int status)
{
	fprintf(stderr, USAGE_MESSAGE, ELFTC_GETPROGNAME());
	exit(status);
}

int
main(int argc, char **argv)
{
	struct genkmodsdir *re, re_storage;
	int opt, ret;

	re = &re_storage;
	memset(re, 0, sizeof(*re));

	while ((opt = getopt_long(argc, argv, "VH", longopts, NULL)) != -1) {
		switch(opt) {
		case '?':
		case 'H':
			genkmodsdir_usage(EXIT_SUCCESS);
			return EXIT_SUCCESS;
		case 'V':
			genkmodsdir_version();
			return EXIT_SUCCESS;
		}
	}

	argv += optind;
	argc -= optind;

	if (argc < 1)
		genkmodsdir_usage(EXIT_FAILURE);

	if (elf_version(EV_CURRENT) == EV_NONE)
		errx(EXIT_FAILURE, "ELF library initialization failed: %s", elf_errmsg(elf_errno()));

	assert ( argc >= 1 );
	unsigned int nr_kmodobjfiles = argc - 1;

	re->kmodsdir_out_filename = argv[0];
	char** in_filenames = &argv[1];

	fprintf(stdout, "Output kmods directory file: %s\n", re->kmodsdir_out_filename);

	ret = process_kmodsdir_file(re);

	if ( ret != 0 )
		return EXIT_FAILURE;

	if ( nr_kmodobjfiles > 0 ) {

		re->nr_in_kmodobjs = nr_kmodobjfiles;
		re->curr_offset = 0;

		for ( unsigned int i = 0; i < re->nr_in_kmodobjs; ++i ) {
			fprintf(stdout, "Processing input file ‘%s’... \r\n", in_filenames[i]);
			ret = process_kmod_object(in_filenames[i], re);
			if ( ret != 0 )
				fprintf(stderr, "%s", "Failed!");
		}
	}

	if (ret == 0) {
		if (process_final_kmod_object(re) == 0)
			fprintf(stdout, "Output kmod directory file ‘%s’ includes %lu module object%s.\n",
				re->kmodsdir_out_filename, (unsigned long)nr_kmodobjfiles, nr_kmodobjfiles == 1 ? "" : "s");
		else
			fprintf(stderr, "Error occured during the kmod directory file ‘%s’ generation: %s\n", re->kmodsdir_out_filename, strerror(errno));
	} else {
		fprintf(stderr, "Error occured during the kmod directory file ‘%s’ generation: %s\n", re->kmodsdir_out_filename, strerror(errno));
	}

	fsync(re->kmodsdir_out_fd);
	close(re->kmodsdir_out_fd);

	return ret == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
