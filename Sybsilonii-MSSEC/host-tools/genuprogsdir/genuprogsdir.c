
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tools/genuprogsdir.c                                                            **
 **  Description: Generate directory into the kernel embedded user programs (such as the user     **
 **               startup application) and embed it into the kernel proper ELF image.             **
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
#include "../../include/utilities/function_macros.h"
#include "../../include/userland/program/uprogram_header.h"
#include "../../include/userland/program/uprograms_directory.h"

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
 * Structure encapsulates the global data for genuprogsdir(1).
 */
struct genuprogsdir {

	const char	 	*	uprogsdir_out_filename;	/* output kernel programs (uprog) directory file */
	int					uprogsdir_out_fd;			/* output processed strings table file handle */
	unsigned int		nr_in_uprogobjs;			/* number of kernel programs embedded in the output file */

	__uprog_userland_program_header_t	*	hdrtab;	/* processed programs' headers table */

	unsigned int		symtab_nr_entries;	/* number of processed symbols */
	unsigned int		symtab_max_entries;	/* the capacity of @symtab in terms of # o entries */

	char 		*	strtab;					/* processed strings table */
	size_t		strtab_idx;
	size_t		strtab_max_size;		/* the size in bytes of the memory block @strtab */
	int			ec;			/* ELF class. */
	size_t		shnum;		/* #sections. */
	off_t			curr_offset;

};

struct uprog_comparator_fn_arg {
	const char		*	stab;
	unsigned int		stab_sz;
};

static struct option longopts[] = {
	{"help", no_argument, 0, 'H'},
	{"version", no_argument, 0, 'V'},
	{NULL, 0, NULL, 0}
};

static int process_object(struct genuprogsdir *re);
static int process_elf(struct genuprogsdir *re);
static void genuprogsdir_usage(int status);
static void genuprogsdir_version(void);
static const char * st_bind(unsigned int sbind);
static const char *st_type(unsigned int mach, unsigned int stype);
static const char *st_vis(unsigned int svis);
static const char *st_shndx(unsigned int shndx);
static void unload_sections(struct genuprogsdir *re);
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
 * both the kernel symbols table generation (in tools/genuprogsdir) and by the kernel.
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
uprogdir_entry_comparator (const void* _uprog1, const void* _uprog2, void* _arg)
{
	const kernel_uprograms_directory_entry_t *uprog1 = _uprog1;
	const kernel_uprograms_directory_entry_t *uprog2 = _uprog2;

	return strncmp(uprog1->uprog_name, uprog2->uprog_name, sizeof(uprog1->uprog_name));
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
process_uprog_header (Elf* elf, int in_fd, const char* in_filename, kernel_uprograms_directory_entry_t* out_uprogir_entry,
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

	const __uprog_userland_program_header_t* hdr = (void *) &rawelfobj[scn->s_offset];

	strncpy(out_uprogir_entry->uprog_name, hdr->program_name, sizeof(out_uprogir_entry->uprog_name));
	out_uprogir_entry->uprog_image_offset = placement_offset;
	out_uprogir_entry->uprog_image_size = elfobjimg_stat.st_size;
	strncpy(out_uprogir_entry->uprog_description, hdr->program_description, sizeof(out_uprogir_entry->uprog_description));

	munmap((void*)rawelfobj, elfobjimg_stat.st_size);

	return 0;
}

static int
process_uprog_object (const char* uprogobjfilename, struct genuprogsdir* re)
{
	int in_fd, ret;
	Elf *	elf;			/* underlying ELF descriptor. */

	if ((in_fd = open(uprogobjfilename, O_RDONLY)) == -1) {
		errx(errno, "open %s failed", uprogobjfilename);
		return errno;
	}

	if ((elf = elf_begin(in_fd, ELF_C_READ, NULL)) == NULL) {
		errx(errno, "elf_begin() failed: %s", elf_errmsg(elf_errno()));
		return errno;
	}

	kernel_uprograms_directory_entry_t uprogir_entry = { 0 };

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
		ret = process_uprog_header(elf, in_fd, uprogobjfilename, &uprogir_entry, re->curr_offset);
		break;
	default:
		warnx("Internal: libelf returned unknown elf kind.");
		return EFAULT;
	}

	re->curr_offset += uprogir_entry.uprog_image_size;

	fprintf(stdout, "%s: User program ‘%s’ %s%s%sis placed at offset 0x%lx.\r\n",
			  uprogobjfilename, uprogir_entry.uprog_name,
			  ( uprogir_entry.uprog_description[0] != '\0' ) ? "("												 : "",
			  ( uprogir_entry.uprog_description[0] != '\0' ) ? (char *) uprogir_entry.uprog_description : "",
			  ( uprogir_entry.uprog_description[0] != '\0' ) ? ") "												 : "",
			  uprogir_entry.uprog_image_offset);

	elf_end(elf);
	close(in_fd);

	if (uprogir_entry.uprog_name == NULL || uprogir_entry.uprog_name[0] == '\0' ) {
		errx(EXIT_FAILURE, "User program '%s' has a null name", uprogobjfilename);
		return EXIT_FAILURE;
	}

	write(re->uprogsdir_out_fd, &uprogir_entry, sizeof(uprogir_entry));

	return ret;
}

static int
process_final_uprog_object (struct genuprogsdir* re)
{
	fsync(re->uprogsdir_out_fd);

	if ( re->nr_in_uprogobjs > 0 ) {

		size_t uprogdirsz = re->nr_in_uprogobjs * sizeof(kernel_uprograms_directory_entry_t);
		kernel_uprograms_directory_entry_t *const uprogdir = mmap(NULL, uprogdirsz, PROT_READ | PROT_WRITE, MAP_PRIVATE, re->uprogsdir_out_fd, 0);

		if (uprogdir == MAP_FAILED)
			return errno;

		qsort_r(uprogdir, re->nr_in_uprogobjs, sizeof(kernel_uprograms_directory_entry_t), uprogdir_entry_comparator, NULL);

		fsync(re->uprogsdir_out_fd);

		if (munmap(uprogdir, uprogdirsz) == -1)
			return errno;
	}

	return 0;
}

static int
process_uprogsdir_file (struct genuprogsdir *re)
{
	int ret = EFAULT;

	/* kernel-embedded user program (uprog) directory backend file */
	if ((re->uprogsdir_out_fd = open(re->uprogsdir_out_filename, O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)) == -1) {
		errx(errno, "open %s failed", re->uprogsdir_out_filename);
		return errno;
	}

	return 0;
}

static void
genuprogsdir_version(void)
{
	fprintf(stderr, "genuprogsdir %s (%s)\n", __SYBSILONII_VERSION__, __SYBSILONII_RELEASE_DATE__);
}

#define	USAGE_MESSAGE	"	\
Usage: %s [options] <uprogsdir-out-binfile> [uprog-in-elfobjfile1] [uprog-in-elfobjfile2] ... [uprog-in-elfobjfilen]\n	\
  Generate the kernel embedded user programs directory and embed it into the kernel's ELF image.\n\n\
  Options:\n\
  -H | --help              Print a help message.\n\
  -V | --version-info      Print symbol versoning information.\n"

static void
genuprogsdir_usage(int status)
{
	fprintf(stderr, USAGE_MESSAGE, ELFTC_GETPROGNAME());
	exit(status);
}

int
main(int argc, char **argv)
{
	struct genuprogsdir *re, re_storage;
	int opt, ret;

	re = &re_storage;
	memset(re, 0, sizeof(*re));

	while ((opt = getopt_long(argc, argv, "VH", longopts, NULL)) != -1) {
		switch(opt) {
		case '?':
		case 'H':
			genuprogsdir_usage(EXIT_SUCCESS);
			return EXIT_SUCCESS;
		case 'V':
			genuprogsdir_version();
			return EXIT_SUCCESS;
		}
	}

	argv += optind;
	argc -= optind;

	if (argc < 1)
		genuprogsdir_usage(EXIT_FAILURE);

	if (elf_version(EV_CURRENT) == EV_NONE)
		errx(EXIT_FAILURE, "ELF library initialization failed: %s", elf_errmsg(elf_errno()));

	assert ( argc >= 1 );
	unsigned int nr_uprogobjfiles = argc - 1;

	re->uprogsdir_out_filename = argv[0];
	char** in_filenames = &argv[1];

	fprintf(stdout, "Output uprogs directory file: %s\n", re->uprogsdir_out_filename);

	ret = process_uprogsdir_file(re);

	if ( ret != 0 )
		return EXIT_FAILURE;

	if ( nr_uprogobjfiles > 0 ) {

		re->nr_in_uprogobjs = nr_uprogobjfiles;
		re->curr_offset = 0;

		for ( unsigned int i = 0; i < re->nr_in_uprogobjs; ++i ) {
			fprintf(stdout, "Processing input file ‘%s’... \r\n", in_filenames[i]);
			ret = process_uprog_object(in_filenames[i], re);
			if ( ret != 0 )
				fprintf(stderr, "%s", "Failed!");
		}
	}

	if (ret == 0) {
		if (process_final_uprog_object(re) == 0)
			fprintf(stdout, "Output uprog directory file ‘%s’ includes %lu user program object%s.\n",
				re->uprogsdir_out_filename, (unsigned long)nr_uprogobjfiles, nr_uprogobjfiles == 1 ? "" : "s");
		else
			fprintf(stderr, "Error occured during the uprogram directory file ‘%s’ generation: %s\n", re->uprogsdir_out_filename, strerror(errno));
	} else {
		fprintf(stderr, "Error occured during the uprogram directory file ‘%s’ generation: %s\n", re->uprogsdir_out_filename, strerror(errno));
	}

	fsync(re->uprogsdir_out_fd);
	close(re->uprogsdir_out_fd);

	return ret == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
