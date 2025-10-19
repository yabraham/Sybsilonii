
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    uuid.c                                                                          **
 **  Description: Implementation of the Universally Unique Identifier (UUID) type.                **
 **               A Distributed Computing Environment (DCE) compatible represnetation.            **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **   The UUID is a 128bit fixed-length number scheme with exreme likelihood of being unique      **
 **   across global and diverse copmuter systems that also employ the 128bit UUID number scheme.  **
 **                                                                                               **
 **   The UUID is comprised of several fields:                                                    **
 **                                                                                               **
 **     Version                                                                                   **
 **       The version number is in the most significant 4 bits of the time stamp.                 **
 **                                                                                               **
 **     Timestamp:                                                                                **
 **       The timestamp is a 60 bit value. For UUID version 1, this is represented by Coordinated **
 **       Universal Time (UTC) as a count of 100-nanosecond intervals since 00:00:00.00,          **
 **       15 October 1582 (the date of Gregorian reform to the Christian calendar).               **
 **       For systems that do not have UTC available, but do have local time, they MAY use local  **
 **       time instead of UTC, as long as they do so consistently throughout the system. This is  **
 **       NOT RECOMMENDED, however, and it should be noted that all that is needed to generate    **
 **       UTC, given local time, is a time zone offset.                                           **
 **       For UUID version 3, it is a 60 bit value constructed from a name.                       **
 **       For UUID version 4, it is a randomly or pseudo-randomly generated 60 bit value.         **
 **                                                                                               **
 **     Clock:                                                                                    **
 **       For UUID version 1, the clock sequence is used to help avoid duplicates that could      **
 **       arise when the clock is set backwards in time or if the node ID changes.                **
 **       If the clock is set backwards, or even might have been set backwards (e.g., while the   **
 **       system was powered off), and the UUID generator can not be sure that no UUIDs were      **
 **       generated with timestamps larger than the value to which the clock was set, then the    **
 **       clock sequence has to be changed. If the previous value of the clock sequence is known, **
 **       it can be just incremented; otherwise it should be set to a random or high-quality      **
 **       pseudo random value.                                                                    **
 **       Similarly, if the node ID changes (e.g. because a network card has been moved between   **
 **       machines), setting the clock sequence to a random number minimizes the probability of a **
 **       duplicate due to slight differences in the clock settings of the machines. (If the      **
 **       value of clock sequence associated with the changed node ID were known, then the clock  **
 **       sequence could just be incremented, but that is unlikely.)                              **
 **       The clock sequence MUST be originally (i.e., once in the lifetime of a system)          **
 **       initialized to a random number to minimize the correlation across systems. This         **
 **       provides maximum protection against node identifiers that may move or switch from       **
 **       system to system rapidly.  The initial value MUST NOT be correlated to the node         **
 **       identifier.                                                                             **
 **       For UUID version 3, it is a 14 bit value constructed from a name.                       **
 **       For UUID version 4, it is a randomly or pseudo-randomly generated 14 bit value.         **
 **                                                                                               **
 **     Node:                                                                                     **
 **       For UUID version 1, the node field consists of the IEEE address, usually the host       **
 **       address. For systems with multiple IEEE 802 addresses, any available address can be     **
 **       used. The lowest addressed octet (octet number 10) contains the global/local bit and    **
 **       the unicast/multicast bit, and is the first octet of the address transmitted on an      **
 **       802.3 LAN.                                                                              **
 **       For systems with no IEEE address, a randomly or pseudo-randomly generated value may be  **
 **       used (see section 4). The multicast bit must be set in such addresses, in order that    **
 **       they will never conflict with addresses obtained from network cards.                    **
 **       For UUID version 3, the node field is a 48 bit value constructed from a name.           **
 **       For UUID version 4, the node field is a randomly or pseudo-randomly generated 48 bit    **
 **       value.                                                                                  **
 **                                                                                               **
 **     Nil UUID:                                                                                 **
 **       The nil UUID is special form of UUID that is specified to have all 128 bits set to 0    **
 **       (zero).                                                                                 **
 **                                                                                               **
 **   See also:                                                                                   **
 **      http://www.opengroup.org/dce/info/draft-leach-uuids-guids-01.txt                         **
 **      http://www.opengroup.org/onlinepubs/009629399/apdxa.htm                                  **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * SPDX-License-Identifier: BSD-2-Clause-FreeBSD
 *
 * Copyright © 2002 Marcel Moolenaar
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE AUTHOR “AS IS” AND ANY EXPRESS OR
 * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES
 * OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE DISCLAIMED.
 * IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT
 * NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF
 * THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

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

#include <types.h>
#include <types/uuid.h>

/*
 * See also:
 *	http://www.opengroup.org/dce/info/draft-leach-uuids-guids-01.txt
 *	http://www.opengroup.org/onlinepubs/009629399/apdxa.htm
 *
 * Note that the generator state is itself an UUID, but the time and clock
 * sequence fields are written in the native byte order.
 */

_Static_assert(sizeof(uuid_t) == 16);

/* We use an alternative, more convenient representation in the generator. */
typedef struct uuid_private {
	union {
		uint64_t		ll;	/* internal, for uuid_last only */
		struct {
			uint32_t	low;
			uint16_t	mid;
			uint16_t	hi;
		} x;
	} time;
	uint16_t			seq;						/* Big-endian. */
	uint16_t			node [UUID_NODE_LEN >> 1];
} uuid_private_t;

CTASSERT(sizeof(uuid_private_t) == 16);

typedef struct uuid_macaddr {
	uint16_t	state;
#define	UUID_ETHER_EMPTY	0
#define	UUID_ETHER_RANDOM	1
#define	UUID_ETHER_UNIQUE	2
	uint16_t	node [UUID_NODE_LEN >> 1];
} uuid_macaddr_t;

static uuid_private_t uuid_last;

#define UUID_NETHER_LEN	4
static uuid_macaddr_t uuid_ether[UUID_NETHER_LEN];

static struct mtx uuid_mutex;
MTX_SYSINIT(uuid_lock, &uuid_mutex, "UUID generator mutex lock", MTX_DEF);

/*
 * Return the first MAC address added in the array. If it's empty, then
 * construct a sufficiently random multicast MAC address first. Any
 * addresses added later will bump the random MAC address up tp the next
 * index.
 */
static void
uuid_node (uint16_t* node)
{
	if (uuid_ether[0].state == UUID_ETHER_EMPTY) {
		for (unsigned int i = 0; i < (UUID_NODE_LEN >> 1); i++)
			uuid_ether[0].node[i] = (uint16_t)arc4random();
		*((uint8_t*)uuid_ether[0].node) |= 0x01;
		uuid_ether[0].state = UUID_ETHER_RANDOM;
	}
	for (unsigned int i = 0; i < (UUID_NODE_LEN >> 1); i++)
		node[i] = uuid_ether[0].node[i];
}

/*
 * Get the current time as a 60 bit count of 100-nanosecond intervals
 * since 00:00:00.00, October 15,1582. We apply a magic offset to convert
 * the Unix time since 00:00:00.00, January 1, 1970 to the date of the
 * Gregorian reform to the Christian calendar.
 */
static uint64_t
uuid_time (void)
{
	struct bintime bt;
	uint64_t time = 0x01B21DD213814000LL;

	bintime(&bt);
	time += (uint64_t)bt.sec * 10000000LL;
	time += (10000000LL * (uint32_t)(bt.frac >> 32)) >> 32;

	return time & ((1LL << 60) - 1LL);
}

extern uuid_t*
uuid_generate (uuid_t* store, size_t len)
{
	function_precondition ( store != NULL );
	function_precondition ( len > 0 );

	uuid_private_t uuid;
	uint64_t time;
	size_t n;

	mtx_lock(&uuid_mutex);

	uuid_node(uuid.node);
	time = uuid_time();

	if ( uuid_last.time.ll == 0LL || uuid_last.node[0] != uuid.node[0] || uuid_last.node[1] != uuid.node[1]
			|| uuid_last.node[2] != uuid.node[2] ) {

		uuid.seq = (uint16_t) arc4random() & 0x3fff;
	} else if ( uuid_last.time.ll >= time )
		uuid.seq = (uuid_last.seq + 1) & 0x3fff;
	else
		uuid.seq = uuid_last.seq;

	uuid_last = uuid;
	uuid_last.time.ll = (time + len - 1) & ((1LL << 60) - 1LL);

	mtx_unlock(&uuid_mutex);

	/* Set sequence and variant and deal with byte order. */
	uuid.seq = htobe16(uuid.seq | 0x8000);

	for (n = 0; n < len; n++) {
		/* Set time and version (=1). */
		uuid.time.x.low = (uint32_t)time;
		uuid.time.x.mid = (uint16_t)(time >> 32);
		uuid.time.x.hi = ((uint16_t)(time >> 48) & 0xfff) | (1 << 12);
		store[n] = *(uuid_t *) &uuid;
		time++;
	}

	return store;
}

extern status_code_t
uuid_ethernet_add (const uint8_t* addr)
{
	function_precondition ( addr != NULL );

	int i, sum;

	/*
	 * Validate input. No multicast (flag 0x1), no locally administered
	 * (flag 0x2) and no 'all-zeroes' addresses.
	 */
	if (addr[0] & 0x03)
		return Status_ERROR_Invalid_Argument;
	sum = 0;
	for (i = 0; i < UUID_NODE_LEN; i++)
		sum += addr[i];
	if (sum == 0)
		return Status_ERROR_Invalid_Argument;

	mtx_lock(&uuid_mutex);

	/* Make sure the MAC isn't known already and that there's space. */
	i = 0;
	while (i < UUID_NETHER_LEN && uuid_ether[i].state == UUID_ETHER_UNIQUE) {
		if (!bcmp(addr, uuid_ether[i].node, UUID_NODE_LEN)) {
			mtx_unlock(&uuid_mutex);
			return Status_ERROR_Already_Exist;
		}
		i++;
	}
	if (i == UUID_NETHER_LEN) {
		mtx_unlock(&uuid_mutex);
		return Status_ERROR_No_Space;
	}

	/* Insert MAC at index, moving the non-empty entry if possible. */
	if (uuid_ether[i].state == UUID_ETHER_RANDOM && i < UUID_NETHER_LEN - 1)
		uuid_ether[i + 1] = uuid_ether[i];
	uuid_ether[i].state = UUID_ETHER_UNIQUE;
	bcopy(addr, uuid_ether[i].node, UUID_NODE_LEN);
	mtx_unlock(&uuid_mutex);

	return Status_Code_OK;
}

extern status_code_t
uuid_ether_delete (const uint8_t* addr)
{
	function_precondition ( addr != NULL );

	int i;

	mtx_lock(&uuid_mutex);
	i = 0;
	while (i < UUID_NETHER_LEN && uuid_ether[i].state == UUID_ETHER_UNIQUE &&
	    bcmp(addr, uuid_ether[i].node, UUID_NODE_LEN))
		i++;
	if (i == UUID_NETHER_LEN || uuid_ether[i].state != UUID_ETHER_UNIQUE) {
		mtx_unlock(&uuid_mutex);
		return Status_ERROR_No_Entry;
	}

	/* Remove it by shifting higher index entries down. */
	while (i < UUID_NETHER_LEN - 1 && uuid_ether[i].state != UUID_ETHER_EMPTY) {
		uuid_ether[i] = uuid_ether[i + 1];
		i++;
	}
	if (uuid_ether[i].state != UUID_ETHER_EMPTY) {
		uuid_ether[i].state = UUID_ETHER_EMPTY;
		bzero(uuid_ether[i].node, UUID_NODE_LEN);
	}
	mtx_unlock(&uuid_mutex);

	return Status_Code_OK;
}

extern int
uuid_snprintf (char* buffer, size_t size, const uuid_t* uuid)
{
	function_precondition ( buffer != NULL );
	function_precondition ( uuid != NULL );
	function_precondition ( size > 0 );

	const uuid_private_t* id = (const uuid_private_t *) uuid;

	return snprintf(buffer, size, "%08x-%04x-%04x-%04x-%04x%04x%04x",
		id->time.x.low, id->time.x.mid, id->time.x.hi, be16toh(id->seq),
		be16toh(id->node[0]), be16toh(id->node[1]), be16toh(id->node[2]));
}

/*
 * Encode/Decode UUID into byte-stream.
 *   http://www.opengroup.org/dce/info/draft-leach-uuids-guids-01.txt
 *
 *   0                 1                   2                   3
 *   0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  |                        timestamp_low                          |
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  |        timestamp_mid          |   timestamp_hi_and_version    |
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  |clk_seq_hi_res |  clk_seq_low  |         node (0-1)            |
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 *  |                         node (2-5)                            |
 *  +-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+-+
 */

extern void
uuid_encode_le (void* buffer, const uuid_t* uuid)
{
	function_precondition ( buffer != NULL );
	function_precondition ( uuid != NULL );

	unsigned char* p = buffer;

	le32enc(p, uuid->timestamp_low);
	le16enc(p + 4, uuid->timestamp_mid);
	le16enc(p + 6, uuid->timestamp_hi_and_version);
	p[8] = uuid->clock_seq_hi_and_reserved;
	p[9] = uuid->clock_seq_low;

	for (unsigned int i = 0; i < _UUID_NODE_LEN; ++i)
		p[10 + i] = uuid->node[i];
}

extern void
uuid_decode_le (uuid_t* uuid, const void* buffer)
{
	function_precondition ( buffer != NULL );
	function_precondition ( uuid != NULL );

	unsigned char const* p = buffer;

	uuid->timestamp_low = le32dec(p);
	uuid->timestamp_mid = le16dec(p + 4);
	uuid->timestamp_hi_and_version = le16dec(p + 6);
	uuid->clock_seq_hi_and_reserved = p[8];
	uuid->clock_seq_low = p[9];

	for (unsigned int i = 0; i < _UUID_NODE_LEN; ++i)
		uuid->node[i] = p[10 + i];
}

extern void
uuid_encode_be (void* buffer, const uuid_t* uuid)
{
	function_precondition ( buffer != NULL );
	function_precondition ( uuid != NULL );

	unsigned char* p = buffer;

	be32enc(p, uuid->timestamp_low);
	be16enc(p + 4, uuid->timestamp_mid);
	be16enc(p + 6, uuid->timestamp_hi_and_version);
	p[8] = uuid->clock_seq_hi_and_reserved;
	p[9] = uuid->clock_seq_low;

	for (unsigned int i = 0; i < _UUID_NODE_LEN; ++i)
		p[10 + i] = uuid->node[i];
}

extern void
uuid_decode_be (uuid_t* uuid,, const void* buffer)
{
	function_precondition ( buffer != NULL );
	function_precondition ( uuid != NULL );

	unsigned char const *p = buffer;

	uuid->timestamp_low = be32dec(p);
	uuid->timestamp_mid = be16dec(p + 4);
	uuid->timestamp_hi_and_version = be16dec(p + 6);
	uuid->clock_seq_hi_and_reserved = p[8];
	uuid->clock_seq_low = p[9];

	for (unsigned int i = 0; i < _UUID_NODE_LEN; ++i)
		uuid->node[i] = p[10 + i];
}

int
parse_uuid(const char *str, uuid_t *uuid)
{
	u_int c[11];
	int n;

	/* An empty string represents a nil UUID. */
	if (*str == '\0') {
		bzero(uuid, sizeof(*uuid));
		return (0);
	}

	/* The UUID string representation has a fixed length. */
	if (strlen(str) != 36)
		return (EINVAL);

	/*
	 * We only work with "new" UUIDs. New UUIDs have the form:
	 *      01234567-89ab-cdef-0123-456789abcdef
	 * The so called "old" UUIDs, which we don't support, have the form:
	 *      0123456789ab.cd.ef.01.23.45.67.89.ab
	 */
	if (str[8] != '-')
		return (EINVAL);

	n = sscanf(str, "%8x-%4x-%4x-%2x%2x-%2x%2x%2x%2x%2x%2x", c + 0, c + 1,
	    c + 2, c + 3, c + 4, c + 5, c + 6, c + 7, c + 8, c + 9, c + 10);
	/* Make sure we have all conversions. */
	if (n != 11)
		return (EINVAL);

	/* Successful scan. Build the UUID. */
	uuid->timestamp_low = c[0];
	uuid->timestamp_mid = c[1];
	uuid->timestamp_hi_and_version = c[2];
	uuid->clock_seq_hi_and_reserved = c[3];
	uuid->clock_seq_low = c[4];
	for (n = 0; n < 6; n++)
		uuid->node[n] = c[n + 5];

	/* Check semantics... */
	return (((c[3] & 0x80) != 0x00 &&		/* variant 0? */
	    (c[3] & 0xc0) != 0x80 &&			/* variant 1? */
	    (c[3] & 0xe0) != 0xc0) ? EINVAL : 0);	/* variant 2? */
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
/* Sof (EOF) */
