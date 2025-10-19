
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    tools/patchbin/patchbin.c                                                       **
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

static struct option longopts[] = {
	{"help", no_argument, 0, 'H'},
	{"version", no_argument, 0, 'V'},
	{NULL, 0, NULL, 0}
};

static void
patch_bin_version (void)
{
	printf("patch_bin %s (%s)\n", __SYBSILONII_VERSION__, __SYBSILONII_RELEASE_DATE__);
}

#define	USAGE_MESSAGE	"\
Usage: %s [options] <outbinfile> <offset> <inbinfile>\n\
  Patch a binary file <outbinfile> with that of <inbinfile> at offset <offset>.\n\n\
  Options:\n\
  -H | --help              Print a help message.\n\
  -V | --version-info      Print symbol versoning information.\n"

static void
patch_bin_usage (int status)
{
	fprintf(stderr, USAGE_MESSAGE, ELFTC_GETPROGNAME());
	exit(status);
}

int
main (int argc, char **argv)
{
	int opt, ret;

	while ((opt = getopt_long(argc, argv, "VH", longopts, NULL)) != -1) {
		switch(opt) {
		case '?':
		case 'H':
			patch_bin_usage(EXIT_SUCCESS);
			return EXIT_SUCCESS;
		case 'V':
			patch_bin_version();
			return EXIT_SUCCESS;
		}
	}

	argv += optind;
	argc -= optind;

	if (argc != 3)
		patch_bin_usage(EXIT_FAILURE);

	const char* outbinfile = argv[0];
	unsigned long offset = strtoul(argv[1], NULL, 0);
	const char* inbinfile = argv[2];

	printf("Patching the binary file ‘%s’ with file ‘%s’ at offset %lxh...\n",
			 outbinfile, inbinfile, offset);

	int outfd = open(outbinfile, O_WRONLY);

	if (outfd < 0) {
		perror("error opening target file");
		return errno;
	}

	int infd = open(inbinfile, O_RDONLY);

	if (infd < 0) {
		close(outfd);
		perror("error opening source file");
		return errno;
	}

	off_t off = lseek(outfd, offset, SEEK_SET);

	if (off == (off_t) -1) {
		close(infd);
		close(outfd);
		perror("error");
		return errno;
	}

	ret = EXIT_SUCCESS;

	unsigned char byte;
	while (read(infd, &byte, 1) > 0)
		if (write(outfd, &byte, 1) < 0) {
			perror("write error");
			ret = EXIT_FAILURE;
			break;
		}

	fsync(outfd);

	close(infd);
	close(outfd);

	return ret;
}
