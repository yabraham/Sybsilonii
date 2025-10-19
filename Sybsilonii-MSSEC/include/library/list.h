
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    list.h                                                                          **
 **  Description: The BSD embedded lists and queues data structures.                              **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  This file defines the five BSD types of data structures: singly-linked lists, lists, simple  **
 **  queues, tail queues, and circular queues.                                                    **
 **                                                                                               **
 **  A singly-linked list is headed by a single forward pointer. The elements are singly linked   **
 **  for minimum space and pointer manipulation overhead at the expense of O(n) removal for arbi- **
 **  -trary elements. New elements can be added to the list after an existing element or at the   **
 **  head of the list.  Elements being removed from the head of the list should use the explicit  **
 **  macro for this purpose for optimum efficiency. A singly-linked list may only be traversed in **
 **  the forward direction.  Singly-linked lists are ideal for applications with large datasets   **
 **  and few or no removals or for implementing a LIFO queue.                                     **
 **                                                                                               **
 **  A list is headed by a single forward pointer (or an array of forward pointers for a hash ta- **
 **  -ble header). The elements are doubly linked so that an arbitrary element can be removed wi- **
 **  -thout a need to traverse the list. New elements can be added to the list before or after an **
 **  existing element or at the head of the list. A list may only be traversed in the forward di- **
 **  -rection.                                                                                    **
 **                                                                                               **
 **  A simple queue is headed by a pair of pointers, one the head of the list and the other to    **
 **  the tail of the list. The elements are singly linked to save space, so elements can only be  **
 **  removed from the head of the list. New elements can be added to the list after an existing   **
 **  element, at the head of the list, or at the end of the list. A simple queue may only be tra- **
 **  -versed in the forward direction.                                                            **
 **                                                                                               **
 **  A tail queue is headed by a pair of pointers, one to the head of the list and the other to   **
 **  the tail of the list. The elements are doubly linked so that an arbitrary element can be re- **
 **  -moved without a need to traverse the list. New elements can be added to the list before or  **
 **  after an existing element, at the head of the list, or at the end of the list. A tail queue  **
 **  may be traversed in either direction.                                                        **
 **                                                                                               **
 **  (description taken from the BSD code)                                                        **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  The code in this file conforms to the ISO/IEC 9899:2024 (C23) and ANSI C standard.           **
 **  This file was typeset in Unicode UTF-8 (ISO10646) character set with tabstop set to 3.       **
 **  Please refer to the LICENSE file in the top-level directory for license information.         **
 **                                                                                               **
 ***************************************************************************************************/

/*-
 * Copyright © 1991, 1993, The Regents of the University of California. All rights reserved.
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
 * LERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER
 * CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY,
 * OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

/*	$NetBSD: queue.h,v 1.76 2021/01/16 23:51:51 chs Exp $	*/

/*
 * Copyright © 1991, 1993
 *	The Regents of the University of California.  All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS “AS IS” AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 *
 *	@(#)queue.h	8.5 (Berkeley) 8/20/94
 */

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

#if !defined ( __SYBSILONII_LIBRARY_BSD_LIST_H__ )
#define __SYBSILONII_LIBRARY_BSD_LIST_H__ __FILE__

#if !defined(__KERNEL__) && !defined(STANDALONE)
#  error This is a Sybsilonii kernel module and should NOT be compiled as user space program!
#endif

#include <types.h>
#include <utilities/function_macros.h>
#include <assertion.h>
#include <compiler/optimizations.h>

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */

/*
 * Doubly-linked List definitions.
 */

#define _list_head_t(name, type, qual)											\
struct name {																			\
	qual type *tqh_first;		/* first element */							\
	qual type *qual *tqh_last;	/* addr of last next element */			\
}

#define list_head_t(type)	_list_head_t(,struct type,)
#define list_head_named_t(name, type)	_list_head_t(name,struct type,)

#define list_initializer(list)	{ .tqh_first = list_end(list), .tqh_last = &(list).tqh_first, }

#define _list_entry_t(type, qual)														\
struct {																							\
	qual type *tqe_next;			/* next element */									\
	qual type *qual *tqe_prev;	/* address of previous next element */			\
}

#define list_entry_t(type)	_list_entry_t(struct type,)

#define list_first(head)							((head)->tqh_first)
#define list_last(head)								(((head)->tqh_last != NULL) ? *((head)->tqh_last) : NULL)
#define list_end(head)								(NULL)
#define list_next(elm, field)						((elm)->field.tqe_next)
#define list_list(head, headname)				(*(((struct headname *)(void *)((head)->tqh_last))->tqh_last))
#define list_previous(elm, headname, field)	(*(((struct headname *)(void *)((elm)->field.tqe_prev))->tqh_last))
#define list_is_empty(head)						(list_first(head) == list_end(head))

#define list_foreach(var, head, field)			\
	for ((var) = ((head)->tqh_first);			\
	    (var) != list_end(head);					\
	    (var) = ((var)->field.tqe_next))

#define list_foreach_next(var, head, field)		\
	for ((var) = (var)->field.tqe_next;				\
	    (var) != list_end(head);						\
	    (var) = ((var)->field.tqe_next))

#define list_foreach_safe(var, head, field, next)						\
	for ((var) = ((head)->tqh_first);										\
	    (var) != list_end(head) &&											\
	    ((next) = list_next(var, field), 1); (var) = (next))

#define list_foreach_safe_next(var, head, field, next)				\
	for ((next) = list_next(var, field);									\
	    (var) != list_end(head) &&											\
	    ((next) = list_next(var, field), 1); (var) = (next))

#define list_foreach_backwards(var, head, headname, field)			\
	for ((var) = list_list((head), headname);								\
	    (var) != list_end(head);												\
	    (var) = list_previous((var), headname, field))

#define list_foreach_backwards_safe(var, head, headname, field, prev)				\
	for ((var) = list_list((head), headname);													\
	    (var) != list_end(head) && 																\
	    ((prev) = list_previous((var), headname, field), 1); (var) = (prev))

#define list_init(head)									\
	do {														\
		(head)->tqh_first = list_end(head);			\
		(head)->tqh_last = &(head)->tqh_first;		\
	} while (0)

#define __list_insert_lock(head, elm, field, _lock, _unlock)	\
	do {																								\
		_lock;																						\
		if ( ((elm)->field.tqe_next = (head)->tqh_first) != list_end(head) )		\
			(head)->tqh_first->field.tqe_prev =	&(elm)->field.tqe_next;				\
		else																							\
			(head)->tqh_last = &(elm)->field.tqe_next;									\
		(head)->tqh_first = (elm);																\
		(elm)->field.tqe_prev = &(head)->tqh_first;										\
		_unlock;																						\
} while (0)

#define list_insert(head, elm, field)	__list_insert_lock(head, elm, field, ,)

#define __list_append_lock(head, elm, field, _lock, _unlock)	\
	do {																			\
		_lock;																	\
		(elm)->field.tqe_next = list_end(head);						\
		(elm)->field.tqe_prev = (head)->tqh_last;						\
		*(head)->tqh_last = (elm);											\
		(head)->tqh_last = &(elm)->field.tqe_next;					\
		_unlock;																	\
	} while (0)

#define list_append(head, elm, field)	__list_append_lock(head, elm, field, ,)

#define __list_insert_after_lock(head, listelm, elm, field, _lock, _unlock)	\
	do {																											\
		_lock;																									\
		if (((elm)->field.tqe_next = (listelm)->field.tqe_next) != list_end(head))			\
			(elm)->field.tqe_next->field.tqe_prev = &(elm)->field.tqe_next;					\
		else {																									\
			(head)->tqh_last = &(elm)->field.tqe_next;												\
		}																											\
		(listelm)->field.tqe_next = (elm);																\
		(elm)->field.tqe_prev = &(listelm)->field.tqe_next;										\
		_unlock;																									\
	} while (0)

#define list_insert_after(head, listelm, elm, field)	__list_insert_after(head, listelm, elm, field, ,)

#define __list_insert_before_lock(listelm, elm, field, _lock, _unlock)	\
	do {																				\
		_lock;																		\
		(elm)->field.tqe_prev = (listelm)->field.tqe_prev;				\
		(elm)->field.tqe_next = (listelm);									\
		*(listelm)->field.tqe_prev = (elm);									\
		(listelm)->field.tqe_prev = &(elm)->field.tqe_next;			\
		_unlock;																		\
	} while (0)

#define list_insert_before(listelm, elm, field)	__list_insert_before_lock(listem, elm, ,)

#define __list_remove_lock(head, elm, field, _lock, _unlock)					\
	do {																							\
		_lock;																					\
		if ( ((elm)->field.tqe_next) != list_end(head) ) 							\
			(elm)->field.tqe_next->field.tqe_prev = (elm)->field.tqe_prev;		\
		else																						\
			(head)->tqh_last = (elm)->field.tqe_prev;									\
		*(elm)->field.tqe_prev = (elm)->field.tqe_next;								\
		_unlock;																					\
	} while (0)

#define list_remove(head, elm, field) __list_remove_lock(head, elm, field, ,)

#define __list_replace(head, elm, elm2, field, _lock, _unlock)	\
	do {																										\
		_lock;																								\
		if ( ((elm2)->field.tqe_next = (elm)->field.tqe_next) != list_end(head) ) 		\
			(elm2)->field.tqe_next->field.tqe_prev =	&(elm2)->field.tqe_next;			\
		else																									\
			(head)->tqh_last = &(elm2)->field.tqe_next;											\
		(elm2)->field.tqe_prev = (elm)->field.tqe_prev;											\
		*(elm2)->field.tqe_prev = (elm2);															\
		_unlock;																								\
	} while (0)

#define list_replace(head, elm, elm2, field)	__list_replace(head, elm, elm2, field, ,)

#define list_concat(head1, head2, field)										\
	do {																					\
		if ( !list_is_empty(head2) ) {											\
			*(head1)->tqh_last = (head2)->tqh_first;							\
			(head2)->tqh_first->field.tqe_prev = (head1)->tqh_last;		\
			(head1)->tqh_last = (head2)->tqh_last;								\
			list_init((head2));														\
		}																					\
	} while (0)

/*
 * Singly-linked List definitions.
 */

#define _slist_head_t(name, type, qual)						\
	struct name {														\
		qual type *slh_first;	/* first element */			\
	}

#define slist_head_t(type)	_slist_head_t(,struct type,)
#define slist_head_named_t(name, type)	_slist_head_t(name,struct type,)

#define slist_head_initializer(head)	\
	{ NULL }

#define _slist_entry_t(type,qual)							\
	struct {															\
		qual type *sle_next;	/* next element */			\
	}

#define slist_entry_t(type)	_slist_entry_t(struct type,)

/*
 * Singly-linked List access methods.
 */
#define slist_first(head)			((head)->slh_first)
#define slist_end(head)				NULL
#define slist_is_empty(head)		((head)->slh_first == NULL)
#define slist_next(elm, field)	((elm)->field.sle_next)

#define slist_foreach(var, head, field)				\
	for((var) = (head)->slh_first;						\
	    (var) != slist_end(head);							\
	    (var) = (var)->field.sle_next)

#define slist_foreach_safe(var, head, field, tvar)			\
	for ((var) = slist_first((head));							\
	    (var) != slist_end(head) &&								\
	    ((tvar) = slist_next((var), field), 1);				\
	    (var) = (tvar))

/*
 * Singly-linked List functions.
 */
#define slist_init(head) do {							\
	(head)->slh_first = slist_end(head);			\
} while (0)

#define slist_insert_after(slistelm, elm, field) do {			\
	(elm)->field.sle_next = (slistelm)->field.sle_next;		\
	(slistelm)->field.sle_next = (elm);								\
} while (0)

#define slist_insert_head(head, elm, field) do {			\
	(elm)->field.sle_next = (head)->slh_first;				\
	(head)->slh_first = (elm);										\
} while (0)

#define slist_remove_after(slistelm, field) do {				\
	(slistelm)->field.sle_next =										\
	    slist_next(slist_next((slistelm), field), field);		\
} while (0)

#define slist_remove_head(head, field) do {							\
	(head)->slh_first = (head)->slh_first->field.sle_next;		\
} while (0)

#define slist_remove(head, elm, type, field) do {			\
	if ((head)->slh_first == (elm)) {							\
		slist_remove_head((head), field);						\
	}																		\
	else {																\
		struct type *curelm = (head)->slh_first;				\
		while(curelm->field.sle_next != (elm))					\
			curelm = curelm->field.sle_next;						\
		curelm->field.sle_next =									\
		    curelm->field.sle_next->field.sle_next;			\
	}																		\
} while (0)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_LIBRARY_BSD_LIST_H__ */
