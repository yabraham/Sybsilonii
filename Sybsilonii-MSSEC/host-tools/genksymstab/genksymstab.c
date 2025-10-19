
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tools/genksymstab.c                                                             **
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
#define STANDALONE
#include "../../include/symbols/ksymbol.h"
#include "../../include/symbols/ksymstab_header.h"
#include "../../include/symbols/ksymstab_entry.h"

/*
 * Internal data structure for sections.
 */
struct section {
	const char	*	name;		/* section name */
	Elf_Scn		*	scn;		/* section scn */
	uint64_t			off;		/* section offset */
	uint64_t			sz;		/* section size */
	uint64_t			entsize;	/* section entsize */
	uint64_t			align;	/* section alignment */
	uint64_t			type;		/* section type */
	uint64_t			flags;	/* section flags */
	uint64_t			addr;		/* section virtual addr */
	uint32_t			link;		/* section link ndx */
	uint32_t			info;		/* section info ndx */
};

typedef ksyms_symbol_address_directory_entry_t	symdirent_t;

/*
 * Structure encapsulates the global data for genksymstab(1).
 */
struct genksymstab {

	const char 	*	in_filename;	/* input processing file */
	const char 	*	symtab_out_filename;	/* output processed symbols table file */
	const char 	*	strtab_out_filename;	/* output processed strings table file */
	const char 	*	symdir_out_filename;	/* output symbols directory file */

	int	in_fd;					/* input processing file handle */
	int	symtab_out_fd;			/* output processed symbols table file handle */
	int	strtab_out_fd;			/* output processed strings table file handle */
	int	symdir_out_fd;			/* output symbols directory file handle */

	symdirent_t		*	symdir;					/* Symbols directory */
	GElf_Sym			*	symbols;					/* Symbols table */
	const char		*	strings;					/* Strings table */
	unsigned int		symtab_nr_entries;	/* number of processed symbols */
	unsigned int		symtab_max_entries;	/* the capacity of @symtab in terms of # o entries */

	Elf		 		*	elf;			/* underlying ELF descriptor. */
	GElf_Ehdr			ehdr;			/* ELF header. */
	int					ec;			/* ELF class. */
	size_t				shnum;		/* #sections. */
	struct section	*	sl;			/* list of sections. */

	uint64_t	(*dw_read)(Elf_Data *, uint64_t *, int);
	uint64_t	(*dw_decode)(uint8_t **, int);

	Dwarf_Debug	  dbg;		/* DWARF handle. */
};

struct sym_comparator_fn_arg {
	const char		*	strtab;
	unsigned int		strtab_sz;
};

static struct option longopts[] = {
	{"help", no_argument, 0, 'H'},
	{"version", no_argument, 0, 'V'},
	{NULL, 0, NULL, 0}
};

static int process_object(struct genksymstab *re);
static int process_elf(struct genksymstab *re);
static int process_symtab(struct genksymstab *re, int i);
static int process_symtabs(struct genksymstab *re);
static int get_ent_count(struct section *s, unsigned long *ent_count);
static void load_sections(struct genksymstab *re);
static void genksymstab_usage(int status);
static void genksymstab_version(void);
static const char * st_bind(unsigned int sbind);
static const char *st_type(unsigned int mach, unsigned int stype);
static const char *st_vis(unsigned int svis);
static const char *st_shndx(unsigned int shndx);
static void unload_sections(struct genksymstab *re);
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
 * both the kernel symbols table generation (in tools/genksymstab) and by the kernel.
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
sym32_name_comparator (const void* _sym1, const void* _sym2, void* _arg)
{
	const Elf32_Sym *sym1 = _sym1;
	const Elf32_Sym *sym2 = _sym2;

	const struct sym_comparator_fn_arg *arg = _arg;

	const char *sym1name = &arg->strtab[sym1->st_name];
	const char *sym2name = &arg->strtab[sym2->st_name];

	return _strcmp(sym1name, sym2name);
}

static int
sym64_name_comparator (const void* _sym1, const void* _sym2, void* _arg)
{
	const Elf64_Sym *sym1 = _sym1;
	const Elf64_Sym *sym2 = _sym2;

	const struct sym_comparator_fn_arg *arg = _arg;

	const char *sym1name = &arg->strtab[sym1->st_name];
	const char *sym2name = &arg->strtab[sym2->st_name];

	return _strcmp(sym1name, sym2name);
}

static int
symdirent_address_comparator (const void* _sym1, const void* _sym2, void* _arg)
{
	const symdirent_t *sym1 = _sym1;
	const symdirent_t *sym2 = _sym2;

	const uint64_t sym1addr = sym1->stde_sym_address;
	const uint64_t sym2addr = sym2->stde_sym_address;

	return (sym1addr < sym2addr) ? -1 : ((sym1addr > sym2addr) ? 1 : 0);
}

static const char *
st_bind (unsigned int sbind)
{
	static char s_sbind[32];

	switch (sbind) {
	case STB_LOCAL: return "LOCAL";
	case STB_GLOBAL: return "GLOBAL";
	case STB_WEAK: return "WEAK";
	case STB_GNU_UNIQUE: return "UNIQUE";
	default:
		if (sbind >= STB_LOOS && sbind <= STB_HIOS)
			return "OS";
		else if (sbind >= STB_LOPROC && sbind <= STB_HIPROC)
			return "PROC";
		else
			snprintf(s_sbind, sizeof(s_sbind), "<unknown: %#x>", sbind);
		return s_sbind;
	}
}

static const char *
st_type (unsigned int mach, unsigned int stype)
{
	static char s_stype[32];

	switch (stype) {
	case STT_NOTYPE: return "NOTYPE";
	case STT_OBJECT: return "OBJECT";
	case STT_FUNC: return "FUNC";
	case STT_SECTION: return "SECTION";
	case STT_FILE: return "FILE";
	case STT_COMMON: return "COMMON";
	case STT_TLS: return "TLS";
	default:
		if (stype >= STT_LOOS && stype <= STT_HIOS)
			snprintf(s_stype, sizeof(s_stype), "OS+%#x", stype - STT_LOOS);
		else if (stype >= STT_LOPROC && stype <= STT_HIPROC) {
			if (mach == EM_SPARCV9 && stype == STT_SPARC_REGISTER)
				return "REGISTER";
			snprintf(s_stype, sizeof(s_stype), "PROC+%#x", stype - STT_LOPROC);
		} else
			snprintf(s_stype, sizeof(s_stype), "<unknown: %#x>", stype);
		return s_stype;
	}
}

static const char *
st_vis (unsigned int svis)
{
	static char s_svis[32];

	switch(svis) {
	case STV_DEFAULT: return "DEFAULT";
	case STV_INTERNAL: return "INTERNAL";
	case STV_HIDDEN: return "HIDDEN";
	case STV_PROTECTED: return "PROTECTED";
	default:
		snprintf(s_svis, sizeof(s_svis), "<unknown: %#x>", svis);
		return s_svis;
	}
}

static const char *
st_shndx (unsigned int shndx)
{
	static char s_shndx[32];

	switch (shndx) {
	case SHN_UNDEF: return "UND";
	case SHN_ABS: return "ABS";
	case SHN_COMMON: return "COM";
	default:
		if (shndx >= SHN_LOPROC && shndx <= SHN_HIPROC)
			return "PRC";
		else if (shndx >= SHN_LOOS && shndx <= SHN_HIOS)
			return "OS";
		else
			snprintf(s_shndx, sizeof(s_shndx), "%u", shndx);
		return s_shndx;
	}
}

/*
 * Return number of entries in the given section. We'd prefer ent_count be a
 * size_t *, but libelf APIs already use int for section indices.
 */
static int
get_ent_count (struct section *s, unsigned long *ent_count)
{
	if (s->entsize == 0) {
		warnx("section %s has entry size 0", s->name);
		return 0;
	} else if (s->sz / s->entsize > INT_MAX) {
		warnx("section %s has invalid section count", s->name);
		return 0;
	}
	*ent_count = s->sz / s->entsize;
	return 1;
}

/*
 * Handle DWARF 4 'offset from' DW_AT_high_pc.  Although we don't
 * fully support DWARF 4, some compilers (like FreeBSD Clang 3.5.1)
 * generate DW_AT_high_pc as an offset from DW_AT_low_pc.
 *
 * "If the value of the DW_AT_high_pc is of class address, it is the
 * relocated address of the first location past the last instruction
 * associated with the entity; if it is of class constant, the value
 * is an unsigned integer offset which when added to the low PC gives
 * the address of the first location past the last instruction
 * associated with the entity."
 *
 * DWARF4 spec, section 2.17.2.
 */
static int
handle_high_pc (Dwarf_Die die, Dwarf_Unsigned lopc, Dwarf_Unsigned *hipc)
{
	Dwarf_Error de;
	Dwarf_Half form;
	Dwarf_Attribute at;
	int ret;

	ret = dwarf_attr(die, DW_AT_high_pc, &at, &de);
	if (ret == DW_DLV_ERROR) {
		warnx("dwarf_attr failed: %s", dwarf_errmsg(de));
		return (ret);
	}
	ret = dwarf_whatform(at, &form, &de);
	if (ret == DW_DLV_ERROR) {
		warnx("dwarf_whatform failed: %s", dwarf_errmsg(de));
		return (ret);
	}
	if (dwarf_get_form_class(2, 0, 0, form) == DW_FORM_CLASS_CONSTANT)
		*hipc += lopc;

	return (DW_DLV_OK);
}

static int32_t
get_dwarf_line_offset (struct genksymstab *re, uint64_t address)
{
	Dwarf_Die die;
	Dwarf_Error de;
	Dwarf_Unsigned offset = -1;
	Dwarf_Unsigned lopc, hipc;
	int ret;
	Dwarf_Signed linecount, srccount;
	Dwarf_Line *linebuf, ln;
	Dwarf_Unsigned fn;
	char **srcfiles;
	const char *dir, *file;
	Dwarf_Attribute at;
	Dwarf_Error error;

	while ((ret = dwarf_next_cu_header(re->dbg, NULL, NULL, NULL, NULL, NULL, &de)) ==  DW_DLV_OK) {
		if (dwarf_siblingof(re->dbg, NULL, &die, &de) != DW_DLV_OK)
			continue;

		if (dwarf_attrval_string(die, DW_AT_name, &file, &de) != DW_DLV_OK)
			file = NULL;
		if (dwarf_attrval_string(die, DW_AT_comp_dir, &dir, &de) != DW_DLV_OK)
			dir = NULL;

		if ((at = _dwarf_attr_find(die, DW_AT_stmt_list)) == NULL) {
			DWARF_SET_ERROR(re->dbg, &error, DW_DLE_NO_ENTRY);
			continue;
		}

		if (dwarf_srclines(die, &linebuf, &linecount, &de) != DW_DLV_OK)
			continue;

		dwarf_lineaddr(linebuf[0], &lopc, &de);
		dwarf_lineaddr(linebuf[linecount - 1], &hipc, &de);

		if ( address >= lopc && address < hipc )
			offset = at->u[0].u64;
	}

	/*
	 * Reset internal CU pointer, so we will start from the first CU
	 * next round.
	 */
	while (ret != DW_DLV_NO_ENTRY) {
		if (ret == DW_DLV_ERROR)
			errx(EXIT_FAILURE, "dwarf_next_cu_header: %s", dwarf_errmsg(de));
		ret = dwarf_next_cu_header(re->dbg, NULL, NULL, NULL, NULL, NULL, &de);
	}

	return offset;
}

static int
process_symtab (struct genksymstab *re, int symtabidx)
{
	struct section *symtab, *strtab;
	Elf_Data *symbols, *strings;
	uint32_t stridx, count;
	const char *name;
	size_t j, len;
	int elferr;

	symtab = &re->sl[symtabidx];
	if (symtab->link >= re->shnum)
		return EINVAL;

	if (!get_ent_count(symtab, &len))
		return EINVAL;

	stridx = symtab->link;
	(void) elf_errno();
	strtab = &re->sl[stridx];

	if ((symbols = elf_getdata(symtab->scn, NULL)) == NULL) {
		elferr = elf_errno();
		if (elferr != 0)
			warnx("elf_getdata failed: %s", elf_errmsg(elferr));
		return EFAULT;
	}

	if ((strings = elf_getdata(strtab->scn, NULL)) == NULL) {
		elferr = elf_errno();
		if (elferr != 0)
			warnx("elf_getdata failed: %s", elf_errmsg(elferr));
		return EFAULT;
	}

	if (symbols->d_size <= 0 || strings->d_size <= 0)
		return EINVAL;

	/* Sort the symbols table according to the symbols' names
	 * as pointed to by their `st_name' member of GElf_Sym.
	 */

	struct sym_comparator_fn_arg fn_arg = {
		.strtab		= strings->d_buf,
		.strtab_sz	= strings->d_size,
	};

	if (re->ec == ELFCLASS32)
		qsort_r(symbols->d_buf, len, sizeof(Elf32_Sym), sym32_name_comparator, &fn_arg);
	else /* (re->ec == ELFCLASS64) */
		qsort_r(symbols->d_buf, len, sizeof(Elf64_Sym), sym64_name_comparator, &fn_arg);

	ksyms_symbols_table_header_t symtabhdr = { 0 };
	if (write(re->symtab_out_fd, &symtabhdr, sizeof(symtabhdr)) != sizeof(symtabhdr))
		err(EXIT_FAILURE, "symtabhdr write failed");

	__compile_time_symbol_t sym;
	unsigned long sym_offset = 0;

	assert ( sizeof(sym) >= symtab->entsize );

	while ( sym_offset < symbols->d_size ) {
		memset(&sym, 0, sizeof(sym));
		memcpy(&sym, symbols->d_buf + sym_offset, symtab->entsize);
		if (write(re->symtab_out_fd, &sym, sizeof(sym)) != sizeof(sym))
			err(EXIT_FAILURE, "ksymstab write failed");
		sym_offset += symtab->entsize;
	}

	fsync(re->symtab_out_fd);

	if (write(re->strtab_out_fd, strings->d_buf, strings->d_size) != strings->d_size)
		err(EXIT_FAILURE, "kstrstab write failed");

	fsync(re->strtab_out_fd);

	re->symbols = symbols->d_buf;
	re->strings = strings->d_buf;

#if 0
	for (unsigned int sym_i = 0; sym_i < len; ++sym_i)
		fprintf(stdout, "sym[%u].name=‘%s’\n", sym_i, &re->strings[re->symbols[sym_i].st_name]);
#endif

	return 0;
}

static int
process_symtabs (struct genksymstab *re)
{
	struct section *s;
	Elf_Data *d;
	GElf_Sym sym;
	ksyms_symbols_table_header_t symtabhdr;
	symdirent_t symdirent;
	unsigned long nr_symbols = 0;
	size_t len, sec_idx = 0, symidx;
	int ret  = 0;

	/* create the symbols table header file */
	memset(&symtabhdr, 0, sizeof(symtabhdr));

	/* Find and process symbol tables. */
	for (sec_idx = 0; sec_idx < re->shnum; ++sec_idx) {

		s = &re->sl[sec_idx];
		if (s->type != SHT_SYMTAB)
			continue;

		ret = process_symtab(re, sec_idx);
		if (ret)
			break;

		if (!get_ent_count(s, &len))
			return EINVAL;

		nr_symbols += len;
	}

	re->symtab_nr_entries = nr_symbols;

	lseek(re->symtab_out_fd, 0, SEEK_SET);
	symtabhdr.sth_nr_symbols = re->symtab_nr_entries;

	if (write(re->symtab_out_fd, &symtabhdr, sizeof(symtabhdr)) != sizeof(symtabhdr))
		err(EXIT_FAILURE, "symtabhdr write failed");

	fsync(re->symtab_out_fd);

	if ((re->symdir = calloc(re->symtab_nr_entries, sizeof(re->symdir[0]))) == NULL)
		err(EXIT_FAILURE, "ksymsdir calloc failed");

	for (sec_idx = 0; sec_idx < re->shnum; ++sec_idx) {

		s = &re->sl[sec_idx];
		if (s->type != SHT_SYMTAB)
			continue;

		if ((d = elf_getdata(s->scn, NULL)) == NULL) {
			ret = elf_errno();
			if (ret != 0)
				errx(EXIT_FAILURE, "elf_getdata failed: %s", elf_errmsg(ret));
			return EFAULT;
		}

		if (!get_ent_count(s, &len))
			return EINVAL;

		for (symidx = 0; symidx < len; ++symidx) {

			if (gelf_getsym(d, symidx, &sym) != &sym)
				err(EXIT_FAILURE, "gelf_getsym failed: %s", elf_errmsg(-1));

			symdirent.stde_sym_address		= sym.st_value;
			symdirent.stde_sym_size			= sym.st_size;
			symdirent.stde_symtab_index	= symidx;
#ifdef CONFIG_KERNEL_DEBUGGING_DWARF_LINE
			/* Offset into the compilation unit in DWARF .debug_line */
			symdirent.stde_dwarf_lineinfo_offset = get_dwarf_line_offset(re, symdirent.stde_sym_address);
#endif /* CONFIG_KERNEL_DEBUGGING_DWARF_LINE */

			memcpy(&re->symdir[symidx], &symdirent, sizeof(symdirent));
		}
	}

	qsort_r(re->symdir, re->symtab_nr_entries, sizeof(re->symdir[0]), symdirent_address_comparator, NULL);

	for (unsigned int sym_i = 0; sym_i < re->symtab_nr_entries; ++sym_i) {
		const GElf_Sym* sym = &re->symbols[re->symdir[sym_i].stde_symtab_index];
		assert ( re->symdir[sym_i].stde_sym_address == sym->st_value);
		assert ( re->symdir[sym_i].stde_sym_size == sym->st_size);
	}

	size_t symdir_szbytes = re->symtab_nr_entries * sizeof(re->symdir[0]);
	if (write(re->symdir_out_fd, re->symdir, symdir_szbytes) != symdir_szbytes)
		err(EXIT_FAILURE, "ksymdir write failed");

	fsync(re->symdir_out_fd);

#ifdef CONFIG_KERNEL_DEBUGGING_DWARF_LINE
#	define _LINE_TITLE_FMT	"%8s "
#	define _LINE_TITLE_VAL	"Lidx",
#else
#	define _LINE_TITLE_FMT
#	define _LINE_TITLE_VAL
#endif

	fprintf(stdout, "\nSymbol table directory (%s)\n", ".ksymstabdir");
	fprintf(stdout, " contains %u entries:\n", re->symtab_nr_entries);
	fprintf(stdout, "%7s %-8s %16s %6s %8s %9s %8s" _LINE_TITLE_FMT " %s\n",
			  "Num:", "Address", "Size", "Sidx", "Ndx", "Shndx", "Info", _LINE_TITLE_VAL "Name");

	for (unsigned int i = 0; i < re->symtab_nr_entries; i++) {
		fprintf(stdout, "%6d:", i);
		fprintf(stdout, " %16.16lx", re->symdir[i].stde_sym_address);
		fprintf(stdout, " %8u",  re->symdir[i].stde_sym_size);
		fprintf(stdout, " %6u", re->symdir[i].stde_symtab_index);
		const GElf_Sym* sym = &re->symbols[re->symdir[i].stde_symtab_index];
		fprintf(stdout, " %8u", sym->st_name);
		fprintf(stdout, " %9u", sym->st_shndx);
		fprintf(stdout, " %8u", sym->st_info);
		fprintf(stdout, " %s", &re->strings[sym->st_name]);
		fputc('\n', stdout);
	}

#undef _LINE_TITLE_FMT
#undef _LINE_TITLE_VAL

	return 0;
}

static void
load_sections (struct genksymstab *re)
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
			warnx("section link %llu of ‘%s’ out of range", (unsigned long long)sh.sh_link, name);

		s = &re->sl[ndx];

		s->name	  = name;
		s->scn	  = scn;
		s->off	  = sh.sh_offset;
		s->sz		  = sh.sh_size;
		s->entsize = sh.sh_entsize;
		s->align	  = sh.sh_addralign;
		s->type 	  = sh.sh_type;
		s->flags	  = sh.sh_flags;
		s->addr	  = sh.sh_addr;
		s->link	  = sh.sh_link;
		s->info	  = sh.sh_info;

	} while ((scn = elf_nextscn(re->elf, scn)) != NULL);

	elferr = elf_errno();
	if (elferr != 0)
		warnx("elf_nextscn failed: %s", elf_errmsg(elferr));
}

static void
unload_sections (struct genksymstab *re)
{

	if (re->sl != NULL) {
		free(re->sl);
		re->sl = NULL;
	}
	re->shnum = 0;
}

static int
process_elf (struct genksymstab *re)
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
	ret = process_symtabs(re);
	unload_sections(re);

	return ret;
}

static int
process_object (struct genksymstab *re)
{
	Dwarf_Error de;
	int ret = EFAULT;

	if ((re->in_fd = open(re->in_filename, O_RDONLY)) == -1) {
		errx(errno, "open %s failed", re->in_filename);
		return errno;
	}

	/* symbols table backend file */
	if ((re->symtab_out_fd = open(re->symtab_out_filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)) == -1) {
		errx(errno, "open %s failed", re->symtab_out_filename);
		return errno;
	}

	/* strings table backend file */
	if ((re->strtab_out_fd = open(re->strtab_out_filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)) == -1) {
		errx(errno, "open %s failed", re->strtab_out_filename);
		return errno;
	}

	/* symbols directory backend file */
	if ((re->symdir_out_fd = open(re->symdir_out_filename, O_WRONLY | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)) == -1) {
		errx(errno, "open %s failed", re->symdir_out_filename);
		return errno;
	}

	if ((re->elf = elf_begin(re->in_fd, ELF_C_READ, NULL)) == NULL) {
		errx(errno, "elf_begin() failed: %s", elf_errmsg(-1));
		return errno;
	}

	if (dwarf_elf_init(re->elf, DW_DLC_READ, NULL, NULL, &re->dbg, &de)) {
		ret = dwarf_errno(de);
		errx(ret, "dwarf_elf_init failed: %s", dwarf_errmsg(de));
		return ret;
	}

	switch (elf_kind(re->elf)) {
	case ELF_K_NONE:
		close(re->symdir_out_fd);
		close(re->strtab_out_fd);
		close(re->symtab_out_fd);
		close(re->in_fd);
		warnx("Not an ELF file.");
		return EINVAL;
	case ELF_K_ELF:
		ret = process_elf(re);
		break;
	default:
		warnx("Internal: libelf returned unknown elf kind.");
		return EFAULT;
	}

	dwarf_finish(re->dbg, &de);
	elf_end(re->elf);

	close(re->symdir_out_fd);
	close(re->strtab_out_fd);
	close(re->symtab_out_fd);
	close(re->in_fd);

	return ret;
}

static uint64_t
_read_lsb (Elf_Data *d, uint64_t *offsetp, int bytes_to_read)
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
		return 0;
	}

	*offsetp += bytes_to_read;

	return ret;
}

static uint64_t
_read_msb (Elf_Data *d, uint64_t *offsetp, int bytes_to_read)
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
		return 0;
	}

	*offsetp += bytes_to_read;

	return ret;
}

static uint64_t
_decode_lsb (uint8_t **data, int bytes_to_read)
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
		return 0;
	}

	*data += bytes_to_read;

	return ret;
}

static uint64_t
_decode_msb (uint8_t **data, int bytes_to_read)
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
		return 0;
		break;
	}

	*data += bytes_to_read;

	return ret;
}

static void
genksymstab_version (void)
{
	printf("genksymstab %s (%s)\n", __SYBSILONII_VERSION__, __SYBSILONII_RELEASE_DATE__);
}

#define	USAGE_MESSAGE	"\
Usage: %s [options] <kernel-in-elf-file> <symtab-out-binfile> <strtab-out-binfile> <symdir-out-binfile>\n\
  Generate the kernel symbols table and directory and embed it into the kernel's ELF image.\n\n\
  Options:\n\
  -H | --help              Print a help message.\n\
  -V | --version-info      Print symbol versoning information.\n"

static void
genksymstab_usage (int status)
{
	fprintf(stderr, USAGE_MESSAGE, ELFTC_GETPROGNAME());
	exit(status);
}

int main (int argc, char **argv)
{
	struct genksymstab *re, re_storage;
	int opt, ret;

	re = &re_storage;
	memset(re, 0, sizeof(*re));

	while ((opt = getopt_long(argc, argv, "VH", longopts, NULL)) != -1) {
		switch(opt) {
		case '?':
		case 'H':
			genksymstab_usage(EXIT_SUCCESS);
			return EXIT_SUCCESS;
		case 'V':
			genksymstab_version();
			return EXIT_SUCCESS;
		}
	}

	argv += optind;
	argc -= optind;

	if (argc < 4)
		genksymstab_usage(EXIT_FAILURE);

	if (elf_version(EV_CURRENT) == EV_NONE)
		errx(EXIT_FAILURE, "ELF library initialization failed: %s", elf_errmsg(-1));

	re->in_filename = argv[0];
	re->symtab_out_filename = argv[1];
	re->strtab_out_filename = argv[2];
	re->symdir_out_filename = argv[3];

	if (strcmp(re->symdir_out_filename, "-") == 0)
		re->symdir_out_filename = "/dev/null";
	if (strcmp(re->symtab_out_filename, "-") == 0)
		re->symtab_out_filename = "/dev/null";
	if (strcmp(re->strtab_out_filename, "-") == 0)
		re->strtab_out_filename = "/dev/null";

	fprintf(stdout, "Processing input file: %s\n", re->in_filename);
	fprintf(stdout, "Output symbol table file: %s\n", re->symtab_out_filename);
	fprintf(stdout, "Output string table file: %s\n", re->strtab_out_filename);
	fprintf(stdout, "Output symbols directory file: %s\n", re->symdir_out_filename);

	ret = process_object(re);

	return ret == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
