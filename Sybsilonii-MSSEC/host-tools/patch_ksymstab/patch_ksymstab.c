
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tools/patch_ksymstab/patch_ksymstab.c                                           **
 **  Description: Generate kernel symbols table and embed it into the kernel proper ELF image ba- **
 **               -sed on the linker-generated ELF symbols table.                                 **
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
#include <sys/stat.h>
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
#include <_elftc.h>
#include <libgen.h>
#include <errno.h>
#include <assert.h>
#include <version.h>

/*
 * Internal data structure for sections.
 */
struct section {
	const char	*name;	/* section name */
	Elf_Scn		*scn;		/* section scn */
	uint64_t	 off;			/* section offset */
	uint64_t	 sz;			/* section size */
	uint64_t	 entsize;	/* section entsize */
	uint64_t	 align;		/* section alignment */
	uint64_t	 type;		/* section type */
	uint64_t	 flags;		/* section flags */
	uint64_t	 addr;		/* section virtual addr */
	uint32_t	 link;		/* section link ndx */
	uint32_t	 info;		/* section info ndx */
};

/*
 * Structure encapsulates the global data for patch_ksymstab(1).
 */
struct patch_ksymstab {
	const char	 	*	symtab_in_filename;	/* input processing symbols table file */
	const char	 	*	strtab_in_filename;	/* input processed strings table file */
	const char	 	*	symsdir_in_filename;	/* input processed strings directory file */
	const char	 	*	kernel_out_filename;	/* output processed file */

	int					symtab_in_fd;			/* input processed symbols table file handler */
	int					strtab_in_fd;			/* input processed strings table file handler */
	int					symsdir_in_fd;			/* input processed symbols directory file handler */
	int					kernel_out_fd;			/* output processing file handler */

	uint64_t				symtab_size;			/* size in bytes of the symbol table */
	uint64_t				strtab_size;			/* size in bytes of the string table */
	uint64_t				symsdir_size;			/* size in bytes of the symbols directory */

	const char		*	symtab_section_name;	/* The symbols table section of symbols table to patch */
	const char		*	strtab_section_name;	/* The strings section name of strings table to patch */
	const char		*	symsdir_section_name;	/* The strings section name of symbols directory to patch */
	Elf		 		*	elf;			/* underlying ELF descriptor */
	GElf_Ehdr			ehdr;			/* ELF header */
	int					ec;			/* ELF class */
	size_t				shnum;		/* #sections */
	struct section	*	sl;			/* list of sections */
	uint64_t	(*dw_read)(Elf_Data *, uint64_t *, int);
	uint64_t	(*dw_decode)(uint8_t **, int);
};

static struct option longopts[] = {
	{"help", no_argument, 0, 'H'},
	{"version", no_argument, 0, 'V'},
	{NULL, 0, NULL, 0}
};

static int patch_object(struct patch_ksymstab *re);
static int patch_elf(struct patch_ksymstab *re);
static int patch_symtab(struct patch_ksymstab *re, uint64_t offset, uint64_t size);
static int patch_symdir(struct patch_ksymstab *re, uint64_t offset, uint64_t size);
static int patch_strtab(struct patch_ksymstab *re, uint64_t offset, uint64_t size);
static int patch_symtabs(struct patch_ksymstab *re);
static void load_sections(struct patch_ksymstab *re);
static void patch_ksymstab_usage(int status);
static void patch_ksymstab_version(void);
static void unload_sections(struct patch_ksymstab *re);
static uint64_t _read_lsb(Elf_Data *d, uint64_t *offsetp,
    int bytes_to_read);
static uint64_t _read_msb(Elf_Data *d, uint64_t *offsetp,
    int bytes_to_read);
static uint64_t _decode_lsb(uint8_t **data, int bytes_to_read);
static uint64_t _decode_msb(uint8_t **data, int bytes_to_read);

extern void qsort_r(void *base, size_t nmemb, size_t size,
	int (*compar)(const void *, const void *, void *),
	void *arg);

static int
patch_symtab(struct patch_ksymstab *re, uint64_t offset, uint64_t size)
{
	char* buf = calloc(size, 1);

	if (!buf)
		return ENOMEM;

	if (read(re->symtab_in_fd, buf, size) != size) {
		free(buf);
		return errno;
	}

	lseek(re->kernel_out_fd, offset, SEEK_SET);
	if (write(re->kernel_out_fd, buf, size) != size) {
		free(buf);
		return errno;
	}

	free(buf);

	return 0;
}

static int
patch_symdir(struct patch_ksymstab *re, uint64_t offset, uint64_t size)
{
	char* buf = calloc(size, 1);

	if (!buf)
		return ENOMEM;

	if (read(re->symsdir_in_fd, buf, size) != size) {
		free(buf);
		return errno;
	}

	lseek(re->kernel_out_fd, offset, SEEK_SET);
	if (write(re->kernel_out_fd, buf, size) != size) {
		free(buf);
		return errno;
	}

	free(buf);

	return 0;
}

static int
patch_strtab(struct patch_ksymstab *re, uint64_t offset, uint64_t size)
{
	char* buf = calloc(size, 1);

	if (!buf)
		return ENOMEM;

	if (read(re->strtab_in_fd, buf, size) != size) {
		free(buf);
		return errno;
	}

	lseek(re->kernel_out_fd, offset, SEEK_SET);
	if (write(re->kernel_out_fd, buf, size) != size) {
		free(buf);
		return errno;
	}

	free(buf);

	return 0;
}

static int
patch_symtabs(struct patch_ksymstab *re)
{
	struct section *s;
	size_t i;
	int ret;
	char abort = 0;

	struct section *symtab_section = NULL;
	struct section *strtab_section = NULL;
	struct section *symsdir_section = NULL;

	/* Find and verify the kernel image has big enough sections. */
	for (i = 0; i < re->shnum; i++) {
		s = &re->sl[i];
		if (s->type == SHT_PROGBITS ) {
			if (strcmp(s->name, re->symtab_section_name) == 0 ) {
				if (symtab_section == NULL)
					symtab_section = s;
				else {
					errno = EINVAL;
					err(EXIT_FAILURE, "There are multiple symbols table sections ‘%s’ in the output file %s which is invalid",
						 re->symtab_section_name, re->kernel_out_filename);
				}
			} else if (strcmp(s->name, re->symsdir_section_name) == 0) {
				if (symsdir_section == NULL)
					symsdir_section = s;
				else {
					errno = EINVAL;
					err(EXIT_FAILURE, "There are multiple symbols directory sections ‘%s’ in the output file %s which is invalid",
						 re->symsdir_section_name, re->kernel_out_filename);
				}
			} else if (strcmp(s->name, re->strtab_section_name) == 0) {
				if (strtab_section == NULL)
					strtab_section = s;
				else {
					errno = EINVAL;
					err(EXIT_FAILURE, "There are multiple strings table sections ‘%s’ in the output file %s which is invalid",
						 re->strtab_section_name, re->kernel_out_filename);
				}
			}
		}
	}

	if (!symtab_section) {
		fprintf(stderr, "error: could not find the kernel symbols section (%s) in ‘%s’ file.\n",
				  re->symtab_section_name,  re->kernel_out_filename);
		errno = EEXIST;
		abort = 1;
	}

	if (!symsdir_section) {
		fprintf(stderr, "error: could not find the kernel symbols directory (%s) in ‘%s’ file.\n",
				  re->symsdir_section_name, re->kernel_out_filename);
		errno = EEXIST;
		abort = 1;
	}

	if (!strtab_section) {
		fprintf(stderr, "error: could not find the kernel strings section (%s) in ‘%s’ file.\n",
				  re->strtab_section_name, re->kernel_out_filename);
		errno = EEXIST;
		abort = 1;
	}

	if (abort)
		return errno;

	if (symtab_section->sz < re->symtab_size) {
		errno = E2BIG;
		fprintf(stderr, "error: the section %s is too small (%zu bytes) to be patched by the symbols binary file (%zu bytes)\n",
			 symtab_section->name, symtab_section->sz, re->symtab_size);
		abort = 1;
	}

	if (symsdir_section->sz < re->symsdir_size) {
		fprintf(stderr, "error: the section %s is too small (%zu bytes) to be patched by the symbols directory file (%zu bytes)\n",
			 symsdir_section->name, symsdir_section->sz, re->symsdir_size);
		errno = E2BIG;
		abort = 1;
	}

	if (strtab_section->sz < re->strtab_size) {
		fprintf(stderr, "error: the section %s is too small (%zu bytes) to be patched by the strings binary file (%zu bytes)\n",
			 strtab_section->name, strtab_section->sz, re->strtab_size);
		errno = E2BIG;
		abort = 1;
	}

	if (abort)
		return errno;

	/* Patch the kernel image */

	printf("Found section ‘%s’ at offset %lxh -> patching the symbols table with the file ‘%s’ (%zu bytes).\n",
			 symtab_section->name, symtab_section->off, re->symtab_in_filename, re->symtab_size);
	ret = patch_symtab(re, symtab_section->off, re->symtab_size);
	if (ret)
		return ret;

	printf( "Found section ‘%s’ at offset %lxh -> patching the symbols directory with the file ‘%s’ (%zu bytes).\n",
			 symsdir_section->name, symsdir_section->off, re->symsdir_in_filename, re->symsdir_size);
	ret = patch_symdir(re, symsdir_section->off, re->symsdir_size);
	if (ret)
		return ret;

	printf( "Found section ‘%s’ at offset %lxh -> patching the strings table with the file ‘%s’ (%zu bytes).\n",
			 strtab_section->name, strtab_section->off, re->strtab_in_filename, re->strtab_size);
	ret = patch_strtab(re, strtab_section->off, re->strtab_size);
	if (ret)
		return ret;

	return 0;
}

static void
load_sections(struct patch_ksymstab *re)
{
	struct section	*s;
	const char	*name;
	Elf_Scn		*scn;
	GElf_Shdr	 sh;
	size_t		 shstrndx, ndx;
	int		 elferr;

	/* Allocate storage for internal section list. */
	if (elf_getshdrnum(re->elf, &re->shnum) < 0) {
		warnx("elf_getshdrnum failed: %s", elf_errmsg(-1));
		return;
	}
	if (re->sl != NULL)
		free(re->sl);
	if ((re->sl = calloc(re->shnum, sizeof(*re->sl))) == NULL)
		err(EXIT_FAILURE, "calloc failed");

	/* Get the index of .shstrtab section. */
	if (elf_getshdrstrndx(re->elf, &shstrndx) < 0) {
		warnx("elf_getshdrstrndx failed: %s", elf_errmsg(-1));
		return;
	}

	if ((scn = elf_getscn(re->elf, 0)) == NULL)
		return;

	(void) elf_errno();
	do {
		if (gelf_getshdr(scn, &sh) == NULL) {
			warnx("gelf_getshdr failed: %s", elf_errmsg(-1));
			(void) elf_errno();
			continue;
		}
		if ((name = elf_strptr(re->elf, shstrndx, sh.sh_name)) == NULL) {
			(void) elf_errno();
			name = "ERROR";
		}
		if ((ndx = elf_ndxscn(scn)) == SHN_UNDEF) {
			if ((elferr = elf_errno()) != 0)
				warnx("elf_ndxscn failed: %s",
				    elf_errmsg(elferr));
			continue;
		}
		if (ndx >= re->shnum) {
			warnx("section index of ‘%s’ out of range", name);
			continue;
		}
		if (sh.sh_link >= re->shnum)
			warnx("section link %llu of ‘%s’ out of range",
			    (unsigned long long)sh.sh_link, name);
		s = &re->sl[ndx];
		s->name = name;
		s->scn = scn;
		s->off = sh.sh_offset;
		s->sz = sh.sh_size;
		s->entsize = sh.sh_entsize;
		s->align = sh.sh_addralign;
		s->type = sh.sh_type;
		s->flags = sh.sh_flags;
		s->addr = sh.sh_addr;
		s->link = sh.sh_link;
		s->info = sh.sh_info;
	} while ((scn = elf_nextscn(re->elf, scn)) != NULL);
	elferr = elf_errno();
	if (elferr != 0)
		warnx("elf_nextscn failed: %s", elf_errmsg(elferr));
}

static void
unload_sections(struct patch_ksymstab *re)
{

	if (re->sl != NULL) {
		free(re->sl);
		re->sl = NULL;
	}
	re->shnum = 0;
}

static int
patch_elf(struct patch_ksymstab *re)
{
	int ret;

	/* Fetch ELF header. No need to continue if it fails. */
	if (gelf_getehdr(re->elf, &re->ehdr) == NULL) {
		warnx("gelf_getehdr failed: %s", elf_errmsg(-1));
		return EFAULT;
	}
	if ((re->ec = gelf_getclass(re->elf)) == ELFCLASSNONE) {
		warnx("gelf_getclass failed: %s", elf_errmsg(-1));
		return EFAULT;
	}
	if (re->ehdr.e_ident[EI_DATA] == ELFDATA2MSB) {
		re->dw_read = _read_msb;
		re->dw_decode = _decode_msb;
	} else {
		re->dw_read = _read_lsb;
		re->dw_decode = _decode_lsb;
	}

	load_sections(re);
	ret = patch_symtabs(re);
	unload_sections(re);

	return ret;
}

static int
patch_object(struct patch_ksymstab *re)
{
	int ret = EFAULT;
	struct stat stat;

	if ((re->symtab_in_fd = open(re->symtab_in_filename, O_RDONLY)) == -1) {
		warn("open %s failed", re->symtab_in_filename);
		return errno;
	}

	if ((re->strtab_in_fd = open(re->strtab_in_filename, O_RDONLY)) == -1) {
		warn("open %s failed", re->strtab_in_filename);
		return errno;
	}

	if ((re->symsdir_in_fd = open(re->symsdir_in_filename, O_RDONLY)) == -1) {
		warn("open %s failed", re->symsdir_in_filename);
		return errno;
	}

	if ((re->kernel_out_fd = open(re->kernel_out_filename, O_RDWR)) == -1) {
		warn("open %s failed", re->kernel_out_filename);
		return errno;
	}

	if ((re->elf = elf_begin(re->kernel_out_fd, ELF_C_RDWR, NULL)) == NULL) {
		warnx("elf_begin() failed: %s", elf_errmsg(-1));
		return errno;
	}

	fstat(re->symtab_in_fd, &stat);
	re->symtab_size = stat.st_size;

	fstat(re->strtab_in_fd, &stat);
	re->strtab_size = stat.st_size;

	fstat(re->symsdir_in_fd, &stat);
	re->symsdir_size = stat.st_size;

	switch (elf_kind(re->elf)) {
	case ELF_K_NONE:
		close(re->kernel_out_fd);
		close(re->symsdir_in_fd);
		close(re->strtab_in_fd);
		close(re->symtab_in_fd);
		warnx("Not an ELF file.");
		return EINVAL;
	case ELF_K_ELF:
		ret = patch_elf(re);
		break;
	default:
		warnx("Internal: libelf returned unknown elf kind.");
		return EFAULT;
	}

	elf_end(re->elf);

	close(re->kernel_out_fd);
	close(re->symsdir_in_fd);
	close(re->strtab_in_fd);
	close(re->symtab_in_fd);

	return ret;
}

static uint64_t
_read_lsb(Elf_Data *d, uint64_t *offsetp, int bytes_to_read)
{
	uint64_t ret;
	uint8_t *src;

	src = (uint8_t *) d->d_buf + *offsetp;

	ret = 0;
	switch (bytes_to_read) {
	case 8:
		ret |= ((uint64_t) src[4]) << 32 | ((uint64_t) src[5]) << 40;
		ret |= ((uint64_t) src[6]) << 48 | ((uint64_t) src[7]) << 56;
		/* FALLTHROUGH */
	case 4:
		ret |= ((uint64_t) src[2]) << 16 | ((uint64_t) src[3]) << 24;
		/* FALLTHROUGH */
	case 2:
		ret |= ((uint64_t) src[1]) << 8;
		/* FALLTHROUGH */
	case 1:
		ret |= src[0];
		break;
	default:
		return (0);
	}

	*offsetp += bytes_to_read;

	return (ret);
}

static uint64_t
_read_msb(Elf_Data *d, uint64_t *offsetp, int bytes_to_read)
{
	uint64_t ret;
	uint8_t *src;

	src = (uint8_t *) d->d_buf + *offsetp;

	switch (bytes_to_read) {
	case 1:
		ret = src[0];
		break;
	case 2:
		ret = src[1] | ((uint64_t) src[0]) << 8;
		break;
	case 4:
		ret = src[3] | ((uint64_t) src[2]) << 8;
		ret |= ((uint64_t) src[1]) << 16 | ((uint64_t) src[0]) << 24;
		break;
	case 8:
		ret = src[7] | ((uint64_t) src[6]) << 8;
		ret |= ((uint64_t) src[5]) << 16 | ((uint64_t) src[4]) << 24;
		ret |= ((uint64_t) src[3]) << 32 | ((uint64_t) src[2]) << 40;
		ret |= ((uint64_t) src[1]) << 48 | ((uint64_t) src[0]) << 56;
		break;
	default:
		return (0);
	}

	*offsetp += bytes_to_read;

	return (ret);
}

static uint64_t
_decode_lsb(uint8_t **data, int bytes_to_read)
{
	uint64_t ret;
	uint8_t *src;

	src = *data;

	ret = 0;
	switch (bytes_to_read) {
	case 8:
		ret |= ((uint64_t) src[4]) << 32 | ((uint64_t) src[5]) << 40;
		ret |= ((uint64_t) src[6]) << 48 | ((uint64_t) src[7]) << 56;
		/* FALLTHROUGH */
	case 4:
		ret |= ((uint64_t) src[2]) << 16 | ((uint64_t) src[3]) << 24;
		/* FALLTHROUGH */
	case 2:
		ret |= ((uint64_t) src[1]) << 8;
		/* FALLTHROUGH */
	case 1:
		ret |= src[0];
		break;
	default:
		return (0);
	}

	*data += bytes_to_read;

	return (ret);
}

static uint64_t
_decode_msb(uint8_t **data, int bytes_to_read)
{
	uint64_t ret;
	uint8_t *src;

	src = *data;

	ret = 0;
	switch (bytes_to_read) {
	case 1:
		ret = src[0];
		break;
	case 2:
		ret = src[1] | ((uint64_t) src[0]) << 8;
		break;
	case 4:
		ret = src[3] | ((uint64_t) src[2]) << 8;
		ret |= ((uint64_t) src[1]) << 16 | ((uint64_t) src[0]) << 24;
		break;
	case 8:
		ret = src[7] | ((uint64_t) src[6]) << 8;
		ret |= ((uint64_t) src[5]) << 16 | ((uint64_t) src[4]) << 24;
		ret |= ((uint64_t) src[3]) << 32 | ((uint64_t) src[2]) << 40;
		ret |= ((uint64_t) src[1]) << 48 | ((uint64_t) src[0]) << 56;
		break;
	default:
		return (0);
		break;
	}

	*data += bytes_to_read;

	return (ret);
}

static void
patch_ksymstab_version(void)
{
	printf("patch_ksymstab %s (%s)\n", __SYBSILONII_VERSION__, __SYBSILONII_RELEASE_DATE__);
}

#define	USAGE_MESSAGE	"\
Usage: %s [options] <kernel-elf-to-patch> <ksymtab> <symtab-in-binfile> <kstrtab> <strtab-in-binfile> <ksymsdir> <symsdir-in-binfile>\n\
  Patch the kernel symbols table.\n\n\
  Options:\n\
  -H | --help              Print a help message.\n\
  -V | --version-info      Print symbol versoning information.\n"

static void
patch_ksymstab_usage(int status)
{
	fprintf(stderr, USAGE_MESSAGE, ELFTC_GETPROGNAME());
	exit(status);
}

int
main(int argc, char **argv)
{
	struct patch_ksymstab *re, re_storage;
	int opt, ret;

	re = &re_storage;
	memset(re, 0, sizeof(*re));

	while ((opt = getopt_long(argc, argv, "VH", longopts, NULL)) != -1) {
		switch(opt) {
		case '?':
		case 'H':
			patch_ksymstab_usage(EXIT_SUCCESS);
			return EXIT_SUCCESS;
		case 'V':
			patch_ksymstab_version();
			return EXIT_SUCCESS;
		}
	}

	argv += optind;
	argc -= optind;

	if (argc != 7)
		patch_ksymstab_usage(EXIT_FAILURE);

	if (elf_version(EV_CURRENT) == EV_NONE)
		errx(EXIT_FAILURE, "ELF library initialization failed: %s", elf_errmsg(-1));

	re->kernel_out_filename = argv[0];

	re->symtab_section_name = argv[1];
	re->symtab_in_filename = argv[2];

	re->strtab_section_name = argv[3];
	re->strtab_in_filename = argv[4];

	re->symsdir_section_name = argv[5];
	re->symsdir_in_filename = argv[6];

	printf("Patching the kernel ELF file: %s (sections ‘%s’ and ‘%s’)\n", re->kernel_out_filename,
			 re->symtab_section_name, re->strtab_section_name);
	printf("Processing symbols table input file: %s (into section %s)\n",
			 re->symtab_in_filename, re->symtab_section_name);
	printf("Processing symbols directory input file: %s (into section %s)\n",
			 re->symsdir_in_filename, re->symsdir_section_name);
	printf("Processing symbol strings input file: %s (into section %s)\n",
			 re->strtab_in_filename, re->strtab_section_name);

	ret = patch_object(re);

	return ret == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
