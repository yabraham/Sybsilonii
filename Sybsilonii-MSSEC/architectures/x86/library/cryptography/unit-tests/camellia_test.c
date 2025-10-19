/* camellia_test.c ver 1.0
 *
 * Copyright (C) 2012 Jussi Kivilinna <jussi.kivilinna@mbnet.fi>
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice,
 *    this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>
#include <memory.h>
#include "camellia.h"

#define block_to_str(buf, block) (const char*)( { \
		if (sizeof(buf) < 36) \
			exit(0); \
		__block_to_str(buf, sizeof(buf), (uint8_t*) block); \
	} )
static char *__block_to_str(char *buf, int buflen, uint8_t *block)
{
	snprintf(buf, buflen, "%02x%02x%02x%02x:%02x%02x%02x%02x:%02x%02x%02x%02x:%02x%02x%02x%02x",
		 block[0], block[1], block[2], block[3], block[4], block[5], block[6], block[7],
		 block[8], block[9], block[10], block[11], block[12], block[13], block[14], block[15]);

	return buf;
}

int main(void)
{
	struct {
		KEY_TABLE_TYPE ctx128;
		KEY_TABLE_TYPE ctx192;
		KEY_TABLE_TYPE ctx256;

		uint8_t key128[16];
		uint32_t data128[4];
		uint32_t data128_16[2][16][4];
		uint32_t in128_16[2][16][4];
		uint32_t ref128[4];

		uint8_t key192[24];
		uint32_t data192[4];
		uint32_t data192_16[2][16][4];
		uint32_t in192_16[2][16][4];
		uint32_t ref192[4];

		uint8_t key256[32];
		uint32_t data256[4];
		uint32_t data256_16[2][16][4];
		uint32_t in256_16[2][16][4];
		uint32_t ref256[4];
	} s;
	char buf[80];
	int i, j;

	memset(&s, 0, sizeof(s));

	memcpy(s.key128, "\x01\x23\x45\x67\x89\xab\xcd\xef\xfe\xdc\xba\x98\x76\x54\x32\x10", 16);
	memcpy(s.data128, "\x01\x23\x45\x67\x89\xab\xcd\xef\xfe\xdc\xba\x98\x76\x54\x32\x10", 16);
	memcpy(s.ref128, "\x67\x67\x31\x38\x54\x96\x69\x73\x08\x57\x06\x56\x48\xea\xbe\x43", 16);

	memcpy(s.key192, "\x01\x23\x45\x67\x89\xab\xcd\xef"
			  "\xfe\xdc\xba\x98\x76\x54\x32\x10"
			  "\x00\x11\x22\x33\x44\x55\x66\x77", 24);
	memcpy(s.data192, "\x01\x23\x45\x67\x89\xab\xcd\xef"
			  "\xfe\xdc\xba\x98\x76\x54\x32\x10", 16);
	memcpy(s.ref192, "\xb4\x99\x34\x01\xb3\xe9\x96\xf8"
			  "\x4e\xe5\xce\xe7\xd7\x9b\x09\xb9", 16);

	memcpy(s.key256, "\x01\x23\x45\x67\x89\xab\xcd\xef\xfe\xdc\xba\x98\x76\x54\x32\x10"
			 "\x00\x11\x22\x33\x44\x55\x66\x77\x88\x99\xaa\xbb\xcc\xdd\xee\xff", 32);
	memcpy(s.data256, "\x01\x23\x45\x67\x89\xab\xcd\xef"
			  "\xfe\xdc\xba\x98\x76\x54\x32\x10", 16);
	memcpy(s.ref256, "\x9a\xcc\x23\x7d\xff\x16\xd7\x6c"
			 "\x20\xef\x7c\x91\x9e\x3a\x75\x09", 16);

	for (i = 0; i < 16; i++) {
		memcpy(s.data128_16[0][i], s.data128, 16);
		memcpy(s.data128_16[1][i], s.data128, 16);
		memcpy(s.data192_16[0][i], s.data192, 16);
		memcpy(s.data192_16[1][i], s.data192, 16);
		memcpy(s.data256_16[0][i], s.data256, 16);
		memcpy(s.data256_16[1][i], s.data256, 16);
		s.data128_16[1][i][0] += i;
		s.data192_16[1][i][0] += i;
		s.data256_16[1][i][0] += i;
	}

	memcpy(s.in128_16, s.data128_16, sizeof(s.data128_16));
	memcpy(s.in192_16, s.data192_16, sizeof(s.data192_16));
	memcpy(s.in256_16, s.data256_16, sizeof(s.data256_16));

	printf("128bit encrypt:\n");
	Camellia_Ekeygen(128, (unsigned char *)&s.key128, s.ctx128);

	Camellia_EncryptBlock(128, (unsigned char *)&s.data128, s.ctx128,
			      (unsigned char *)&s.data128);

	printf("    ref128: %s\n", block_to_str(buf, s.ref128));
	printf("   data128: %s\n", block_to_str(buf, s.data128));
	if (memcmp(s.ref128, s.data128, 16))
		exit(1);

	Camellia_EncryptBlocks_AESNI(128, (unsigned char *)&s.data128_16[0][0],
				     s.ctx128,
				     (unsigned char *)&s.data128_16[0][0]);

	/* data[0] has identical input blocks, expect uniform output */
	for (i = 0; i < 16; i++) {
		printf("d[0][%x]128: %s\n", i,
		       block_to_str(buf, s.data128_16[0][i]));
		if (memcmp(s.ref128, s.data128_16[0][i], 16))
			exit(1);
	}

	Camellia_EncryptBlocks_AESNI(128, (unsigned char *)&s.data128_16[1][0],
				     s.ctx128,
				     (unsigned char *)&s.data128_16[1][0]);

	/* data[1] has differing input blocks, expect differing output */
	for (i = 0; i < 16; i++) {
		printf("d[1][%x]128: %s\n", i,
		       block_to_str(buf, s.data128_16[1][i]));
		if (i == 0 && memcmp(s.ref128, s.data128_16[1][i], 16))
			exit(1);

		for (j = 0; j < 16; j++) {
			if (i == j)
				continue;

			if (!memcmp(s.data128_16[1][i], s.data128_16[1][j], 16))
				exit(1);
		}
	}

	printf("128bit decrypt:\n");

	Camellia_DecryptBlock(128, (unsigned char *)&s.data128, s.ctx128,
			      (unsigned char *)&s.data128);

	printf("     in128: %s\n", block_to_str(buf, s.in128_16[0][0]));
	printf("   data128: %s\n", block_to_str(buf, s.data128));
	if (memcmp(s.in128_16[0][0], s.data128, 16))
		exit(1);

	Camellia_DecryptECB(128, (unsigned char *)&s.data128_16[0][0],
			    s.ctx128, (unsigned char *)&s.data128_16[0][0],
			    2 * 16);

	for (i = 0; i < 16; i++) {
		printf("d[0][%x]128: %s\n", i,
		       block_to_str(buf, s.data128_16[0][i]));
		printf("i[0][%x]128: %s\n", i,
		       block_to_str(buf, s.in128_16[0][i]));
		printf("d[1][%x]128: %s\n", i,
		       block_to_str(buf, s.data128_16[1][i]));
		printf("i[1][%x]128: %s\n", i,
		       block_to_str(buf, s.in128_16[1][i]));
		if (memcmp(&s.data128_16[0][i], &s.in128_16[0][i], 16))
			exit(1);
		if (memcmp(&s.data128_16[1][i], &s.in128_16[1][i], 16))
			exit(1);
	}

	Camellia_Ekeygen(192, (unsigned char *)&s.key192, s.ctx192);

	Camellia_EncryptBlock(192, (unsigned char *)&s.data192, s.ctx192,
			      (unsigned char *)&s.data192);

	printf("    ref192: %s\n", block_to_str(buf, s.ref192));
	printf("   data192: %s\n", block_to_str(buf, s.data192));
	if (memcmp(s.ref192, s.data192, 16))
		exit(1);

	Camellia_EncryptBlocks_AESNI(192, (unsigned char *)&s.data192_16[0][0],
				     s.ctx192,
				     (unsigned char *)&s.data192_16[0][0]);

	/* data[0] has identical input blocks, expect uniform output */
	for (i = 0; i < 16; i++) {
		printf("d[0][%x]192: %s\n", i,
		       block_to_str(buf, s.data192_16[0][i]));
		if (memcmp(s.ref192, s.data192_16[0][i], 16))
			exit(1);
	}

	Camellia_EncryptBlocks_AESNI(192, (unsigned char *)&s.data192_16[1][0],
				     s.ctx192,
				     (unsigned char *)&s.data192_16[1][0]);

	/* data[1] has differing input blocks, expect differing output */
	for (i = 0; i < 16; i++) {
		printf("d[1][%x]192: %s\n", i,
		       block_to_str(buf, s.data192_16[1][i]));
		if (i == 0 && memcmp(s.ref192, s.data192_16[1][i], 16))
			exit(1);

		for (j = 0; j < 16; j++) {
			if (i == j)
				continue;

			if (!memcmp(s.data192_16[1][i], s.data192_16[1][j], 16))
				exit(1);
		}
	}

	printf("192bit decrypt:\n");

	Camellia_DecryptBlock(192, (unsigned char *)&s.data192, s.ctx192,
			      (unsigned char *)&s.data192);

	printf("     in192: %s\n", block_to_str(buf, s.in192_16[0][0]));
	printf("   data192: %s\n", block_to_str(buf, s.data192));
	if (memcmp(s.in192_16[0][0], s.data192, 16))
		exit(1);

	Camellia_DecryptECB(192, (unsigned char *)&s.data192_16[0][0],
			    s.ctx192, (unsigned char *)&s.data192_16[0][0],
			    2 * 16);

	for (i = 0; i < 16; i++) {
		printf("d[0][%x]192: %s\n", i,
		       block_to_str(buf, s.data192_16[0][i]));
		printf("i[0][%x]192: %s\n", i,
		       block_to_str(buf, s.in192_16[0][i]));
		printf("d[1][%x]192: %s\n", i,
		       block_to_str(buf, s.data192_16[1][i]));
		printf("i[1][%x]192: %s\n", i,
		       block_to_str(buf, s.in192_16[1][i]));
		if (memcmp(&s.data192_16[0][i], &s.in192_16[0][i], 16))
			exit(1);
		if (memcmp(&s.data192_16[1][i], &s.in192_16[1][i], 16))
			exit(1);
	}

	Camellia_Ekeygen(256, (unsigned char *)&s.key256, s.ctx256);

	Camellia_EncryptBlock(256, (unsigned char *)&s.data256, s.ctx256,
			      (unsigned char *)&s.data256);

	printf("    ref256: %s\n", block_to_str(buf, s.ref256));
	printf("   data256: %s\n", block_to_str(buf, s.data256));
	if (memcmp(s.ref256, s.data256, 16))
		exit(1);

	Camellia_EncryptBlocks_AESNI(256, (unsigned char *)&s.data256_16[0][0],
				     s.ctx256,
				     (unsigned char *)&s.data256_16[0][0]);

	/* data[0] has identical input blocks, expect uniform output */
	for (i = 0; i < 16; i++) {
		printf("d[0][%x]256: %s\n", i,
		       block_to_str(buf, s.data256_16[0][i]));
		if (memcmp(s.ref256, s.data256_16[0][i], 16))
			exit(1);
	}

	Camellia_EncryptBlocks_AESNI(256, (unsigned char *)&s.data256_16[1][0],
				     s.ctx256,
				     (unsigned char *)&s.data256_16[1][0]);

	/* data[1] has differing input blocks, expect differing output */
	for (i = 0; i < 16; i++) {
		printf("d[1][%x]256: %s\n", i,
		       block_to_str(buf, s.data256_16[1][i]));
		if (i == 0 && memcmp(s.ref256, s.data256_16[1][i], 16))
			exit(1);

		for (j = 0; j < 16; j++) {
			if (i == j)
				continue;

			if (!memcmp(s.data256_16[1][i], s.data256_16[1][j], 16))
				exit(1);
		}
	}

	printf("256bit decrypt:\n");

	Camellia_DecryptBlock(256, (unsigned char *)&s.data256, s.ctx256,
			      (unsigned char *)&s.data256);

	printf("     in256: %s\n", block_to_str(buf, s.in256_16[0][0]));
	printf("   data256: %s\n", block_to_str(buf, s.data256));
	if (memcmp(s.in256_16[0][0], s.data256, 16))
		exit(1);

	Camellia_DecryptECB(256, (unsigned char *)&s.data256_16[0][0],
			    s.ctx256, (unsigned char *)&s.data256_16[0][0],
			    2 * 16);

	for (i = 0; i < 16; i++) {
		printf("d[0][%x]256: %s\n", i,
		       block_to_str(buf, s.data256_16[0][i]));
		printf("i[0][%x]256: %s\n", i,
		       block_to_str(buf, s.in256_16[0][i]));
		printf("d[1][%x]256: %s\n", i,
		       block_to_str(buf, s.data256_16[1][i]));
		printf("i[1][%x]256: %s\n", i,
		       block_to_str(buf, s.in256_16[1][i]));
		if (memcmp(&s.data256_16[0][i], &s.in256_16[0][i], 16))
			exit(1);
		if (memcmp(&s.data256_16[1][i], &s.in256_16[1][i], 16))
			exit(1);
	}

	printf("Tests OK\n");

	return 0;
}
