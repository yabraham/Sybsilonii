
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    uuid.h                                                                          **
 **  Description: Header file for the Universally Unique Identifier (UUID) type.                  **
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
 **       used (see section §4). The multicast bit must be set in such addresses, in order that   **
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

#if !defined ( __SYBSILONII_TYPES_UUID_H__ )
#define __SYBSILONII_TYPES_UUID_H__ __FILE__

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#include <types.h>
#include <string.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#define UUID_NODE_LEN		6
#define UUID_STRING_FMT		"%8.8X-%4.4X-%4.4X-%4.4x-%2.2X%2.2X%2.2X%2.2X%2.2X%2.2X%2.2X"

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                                 _                         ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Data layout definition (public) ░░░▒▒▓█  |                                          //
 //  V                                                   V                        ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

typedef struct uuid {
	uint32_t	timestamp_low;						/* [  0:31] The low field of the timestamp */
	uint16_t	timestamp_mid;						/* [ 32:47] The middle field of the timestamp */
	uint16_t	timestamp_hi_and_version;		/* [ 48:63] The high field of the timestamp multiplexed with the version number */
	uint8_t	clock_seq_hi_and_reserved;		/* [ 64:71] The high field of the clock sequence multiplexed with the variant */
	uint8_t	clock_seq_low;						/* [ 72:79] The low field of the clock sequence */
	uint8_t	node [UUID_NODE_LEN];			/* [80:127] The spatially unique node identifier */
} uuid_t;

_Static_assert_struct_layout(uuid_t, timestamp_low,				 0);
_Static_assert_struct_layout(uuid_t, timestamp_mid,				 4);
_Static_assert_struct_layout(uuid_t, timestamp_hi_and_version,	 6);
_Static_assert_struct_layout(uuid_t, clock_seq_hi_and_reserved, 8);
_Static_assert_struct_layout(uuid_t, clock_seq_low,				 9);
_Static_assert_struct_layout(uuid_t, node,							 10);

  ///////////////////////////////////////////////////////////////////////////////////////////////////
 //                                                                                                 //
 //   _                                            _                              ▌║█║▌│║▌│║▌║▌█║   //
 //  |  █▓▒▒░░░ Public function prototypes ░░░▒▒▓█  |                                               //
 //  V                                              V                             ▌│║▌║▌│║║▌█║▌║█   //
 //                                                                                                 //
  ///////////////////////////////////////////////////////////////////////////////////////////////////

extern uuid_t* uuid_generate (uuid_t* uuid, size_t len);

static inline int uuid_compare (const uuid_t* uuid1, const uuid_t* uuid2)
{
	return memcmp(uuid1, uuid2, sizeof(uuid_t));
}

extern int uuid_snprintf (char* buffer, size_t size, const uuid_t* uuid);

extern uuid_t* uuid_encode_be (void* buffer, const uuid_t* uuid);	/* Big-Endian encoding */
extern uuid_t* uuid_encode_le (void* buffer, const uuid_t* uuid);	/* Little-Endian encoding */
extern uuid_t* uuid_decode_be (uuid_t* uuid, const void* buffer);	/* Big-Endian decoding */
extern uuid_t* uuid_decode_le (uuid_t* uuid, const void* buffer);	/* Little-Endian decoding */

static inline bool uuid_is_buffer_valid (const char* buffer, size_t len)
{
	unsigned char orred = 0;

	while ( len-- > 0 )
		orred |= * (unsigned char*) buffer++;

	return orred != 0;
}

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_TYPES_UUID_H__ */
