
/***************************************************************************************************
 **                                                                                               **
 **             _.: Sybsilonii- Management Software System for Embedded Computers :._             **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Filename:    vector_utility_macros.h                                                         **
 **  Description: Utility macros for composing vector primitives.                                 **
 **  ___________________________________________________________________________________________  **
 **                                                                                               **
 **  Implementation notes:                                                                        **
 **  A pointer to a union can be cast to a pointer to each of its members (if a union has bit     **
 **  field members, the pointer to a union can be cast to the pointer to the bit field's          **
 **  underlying type).  Likewise, a pointer to any member of a union can be cast to a pointer to  **
 **  the enclosing union. If the member used to access the contents of a union is not the same as **
 **  the member last used to store a value, the object representation of the value that was       **
 **  stored is reinterpreted as an object representation of the new type (this is known as type   **
 **  punning). If the size of the new type is larger than the size of the last-written type, the  **
 **  contents of the excess bytes are unspecified (and may be a trap representation).             **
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

#if !defined ( __SYBSILONII_SYSTEM_VECTOR_UTILITY_MACROS_H__ )
#define __SYBSILONII_SYSTEM_VECTOR_UTILITY_MACROS_H__ __FILE__

/* ______________________________________________________________________________________ */

#include <standards.h>

/* ______________________________________________________________________________________
 *  Macros for vector data types
 */

#define vector_typename(name,length)	\
	vec_ ## name ## _l ## length ## _t

#define basic_vector_typename(name,length)	\
	vec_basic_ ## name ## _l ## length ## _t

#define declare_basic_vector_type(name,basic_type,length)			\
	typedef basic_type basic_vector_typename(name,length) [length]

#define declare_vector_type(name,basic_type,length,element_tag)														\
	typedef union {																													\
		alignas(sizeof(basic_vector_typename(name,length)))																\
			basic_vector_typename(name,length)	vector;																		\
		basic_type										element_tag	[length];													\
		unsigned char 									byte			[sizeof(basic_vector_typename(name,length))];	\
	} vector_typename(name,length)

#define declare_basic_vector_types_set(name,basic_type)		\
	declare_basic_vector_type(name,basic_type,1);				\
	declare_basic_vector_type(name,basic_type,2);				\
	declare_basic_vector_type(name,basic_type,4);				\
	declare_basic_vector_type(name,basic_type,8);				\
	declare_basic_vector_type(name,basic_type,16);				\
	declare_basic_vector_type(name,basic_type,32);				\
	declare_basic_vector_type(name,basic_type,64);				\
	declare_basic_vector_type(name,basic_type,128);				\
	declare_basic_vector_type(name,basic_type,256);				\
	declare_basic_vector_type(name,basic_type,512)

#define declare_vector_types_set(name,basic_type,element_tag)		\
	declare_vector_type(name,basic_type,1,element_tag);				\
	declare_vector_type(name,basic_type,2,element_tag);				\
	declare_vector_type(name,basic_type,4,element_tag);				\
	declare_vector_type(name,basic_type,8,element_tag);				\
	declare_vector_type(name,basic_type,16,element_tag);				\
	declare_vector_type(name,basic_type,32,element_tag);				\
	declare_vector_type(name,basic_type,64,element_tag);				\
	declare_vector_type(name,basic_type,128,element_tag);				\
	declare_vector_type(name,basic_type,256,element_tag);				\
	declare_vector_type(name,basic_type,512,element_tag)

#define for_each_vector_element(name,elem_type,index_name)																				\
	for ( register unsigned long index_name = 0; (index_name) < (sizeof(name) / sizeof(elem_type)); ++(index_name) )

#define for_each_vector_typename(vec_type,length,index_name)																			\
	for ( register unsigned long index_name = 0; (index_name) < (length); ++(index_name) )

/* ______________________________________________________________________________________
 *  Macros for vector primitives
 */

#define vector_primitive_name(prefix,name,vec_type,length)				\
	prefix ## name ## _ ## vec_type ## l ## length

#define vector_primitive_macro_name(prefix,name,vec_type,length)		\
	prefix ## name ## _ ## vec_type ## l ## length ## _macro

#define vector_primitive(name,vec_type,length,...)					\
	vector_primitive_name(,name,vec_type,length) (__VA_ARGS__)

#define vector_primitive_macro(name,vec_type,length,...)					\
	vector_primitive_macro_name(,name,vec_type,length) (__VA_ARGS__)

/* vector_primitive_load_TYPE_LENGTH (vector,mem_addr) */
#define declare_vector_primitive_load(spec,prefix,vec_type,length)								\
	spec void																										\
	vector_primitive_name(prefix,vector_primitive_load,vec_type,length) 							\
		(vector_typename(vec_type,length) * vector, const void * mem_addr)

/* vector_primitive_store_TYPE_LENGTH (mem_addr,vector) */
#define declare_vector_primitive_store(spec,prefix,vec_type,length)								\
	spec void																										\
	vector_primitive_name(prefix,vector_primitive_store,vec_type,length) 						\
		(void * mem_addr, const vector_typename(vec_type,length) * vector)

/* vector_primitive_shift_DIR_TYPE_LENGTH (vector,nbits) */
#define declare_vector_primitive_shift(spec,prefix,vec_type,length,dir)							\
	spec void																										\
	vector_primitive_name(prefix,vector_primitive_shift_ ## dir,vec_type,length) 				\
		(vector_typename(vec_type,length) * vector, int nbits)

/* vector_primitive_NAME_TYPE_LENGTH (vector) */
#define declare_vector_primitive_of_1_params(spec,prefix,name,vec_type,length,spec1)		\
	spec void																										\
	vector_primitive_name(prefix,name,vec_type,length) 												\
		(spec1 vector_typename(vec_type,length) * vector)

/* vector_primitive_NAME_TYPE_LENGTH (vec1, vec2) */
#define declare_vector_primitive_of_2_params(spec,prefix,name,vec_type,length,spec1,spec2)		\
	spec void																												\
	vector_primitive_name(prefix,name,vec_type,length)															\
		(spec1 vector_typename(vec_type,length) * vector, 														\
		 spec2 vector_typename(vec_type,length) * results)

/* vector_primitive_NAME_TYPE_LENGTH (vec1, vec2, vec3) */
#define declare_vector_primitive_of_3_params(spec,prefix,name,vec_type,length,spec1,spec2,spec3)		\
	spec void																														\
	vector_primitive_name(prefix,name,vec_type,length)																	\
		(spec1 vector_typename(vec_type,length) * vec1,		 															\
		 spec2 vector_typename(vec_type,length) * vec2, 																\
		 spec3 vector_typename(vec_type,length) * results)

/* vector_primitive_NAME_TYPE_LENGTH (vect1, vec2, vec3, vec4) */
#define declare_vector_primitive_of_4_params(spec,prefix,name,vec_type,length,spec1,spec2,spec3,spec4)		\
	spec void																																\
	vector_primitive_name(prefix,name,vec_type,length)																			\
		(spec1 vector_typename(vec_type,length) * vec1,					 														\
		 spec2 vector_typename(vec_type,length) * vec2, 																		\
		 spec3 vector_typename(vec_type,length) * vec3, 																		\
		 spec4 vector_typename(vec_type,length) * results)

#define declare_vector_primitives_of_n_params(spec,prefix,name,n,signed_vec_type,unsigned_vec_type,length,...)		\
	declare_vector_primitive_of_ ## n ## _params(spec,prefix,name,signed_vec_type,length,__VA_ARGS__);					\
	declare_vector_primitive_of_ ## n ## _params(spec,prefix,name,unsigned_vec_type,length,__VA_ARGS__)

/* vector_primitive_cmp_TYPE_LENGTH (vector) */
#define declare_vector_primitive_cmp_generic(spec,prefix,name,vec_type,length,result_type)	\
	spec void																											\
	vector_primitive_name(prefix,name,vec_type,length) 													\
		(const vector_typename(vec_type,length) * vec1,														\
		 const vector_typename(vec_type,length) * vec2,														\
		 result_type * results_bitmap)

#define declare_vector_primitives_of_1_params(spec,prefix,name,signed_vec_type,unsigned_vec_type,length,spec1)	\
	declare_vector_primitives_of_n_params(spec,prefix,name,1,signed_vec_type,unsigned_vec_type,length,spec1)
#define declare_vector_primitives_of_2_params(spec,prefix,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2)	\
	declare_vector_primitives_of_n_params(spec,prefix,name,2,signed_vec_type,unsigned_vec_type,length,spec1,spec2)
#define declare_vector_primitives_of_3_params(spec,prefix,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3)	\
	declare_vector_primitives_of_n_params(spec,prefix,name,3,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3)
#define declare_vector_primitives_of_4_params(spec,prefix,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3,spec4)	\
	declare_vector_primitives_of_n_params(spec,prefix,name,4,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3,spec4)

/* ______________________________________________________________________________________
 *  Utility macros for architecture-specific code
 */

#define __arch_vector_primitive_name(arch,name,vec_type,length)		\
	vector_primitive_name(__arch_ ## arch ## _,name,vec_type,length)

#define __arch_declare_vector_primitive_of_1_params(arch,spec,name,vec_type,length,spec1)		\
	declare_vector_primitive_of_1_params(spec,__arch_ ## arch ## _,name,vec_type,length,spec1)
#define __arch_declare_vector_primitive_of_2_params(arch,spec,name,vec_type,length,spec1,spec2)		\
	declare_vector_primitive_of_2_params(spec,__arch_ ## arch ## _,name,vec_type,length,spec1,spec2)
#define __arch_declare_vector_primitive_of_3_params(arch,spec,name,vec_type,length,spec1,spec2,spec3)		\
	declare_vector_primitive_of_3_params(spec,__arch_ ## arch ## _,name,vec_type,length,spec1,spec2,spec3)
#define __arch_declare_vector_primitive_of_4_params(arch,spec,name,vec_type,length,spec1,spec2,spec3,spec4)		\
	declare_vector_primitive_of_4_params(spec,__arch_ ## arch ##_,name,vec_type,length,spec1,spec2,spec3,spec4)

#define __arch_declare_vector_primitives_of_n_params(arch,spec,name,n,signed_vec_type,unsigned_vec_type,length,...)		\
	__arch_declare_vector_primitive_of_ ## n ## _params(arch,spec,name,signed_vec_type,length,__VA_ARGS__);					\
	__arch_declare_vector_primitive_of_ ## n ## _params(arch,spec,name,unsigned_vec_type,length,__VA_ARGS__)

#define __arch_declare_vector_primitives_of_1_params(arch,spec,name,signed_vec_type,unsigned_vec_type,length,spec1)	\
	__arch_declare_vector_primitives_of_n_params(arch,spec,name,1,signed_vec_type,unsigned_vec_type,length,spec1)
#define __arch_declare_vector_primitives_of_2_params(arch,spec,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2)	\
	__arch_declare_vector_primitives_of_n_params(arch,spec,name,2,signed_vec_type,unsigned_vec_type,length,spec1,spec2)
#define __arch_declare_vector_primitives_of_3_params(arch,spec,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3)	\
	__arch_declare_vector_primitives_of_n_params(arch,spec,name,3,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3)
#define __arch_declare_vector_primitives_of_4_params(arch,spec,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3,spec4)	\
	__arch_declare_vector_primitives_of_n_params(arch,spec,name,4,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3,spec4)

#define __arch_vector_primitive(arch,name,vec_type,length,...)			\
	vector_primitive_name(__arch_ ## arch ## _,name,vec_type,length) (__VA_ARGS__)

/* ______________________________________________________________________________________
 *  Utility macros for compiler-specific intrinsics (built-ins)
 */

#define __compiler_vector_primitive_name(name,vec_type,length)		\
	vector_primitive_name(__compiler_,name,vec_type,length)

#define __compiler_declare_vector_primitive_of_1_params(spec,name,vec_type,length,spec1)		\
	declare_vector_primitive_of_1_params(spec,__compiler_,name,vec_type,length,spec1)
#define __compiler_declare_vector_primitive_of_2_params(spec,name,vec_type,length,spec1,spec2)		\
	declare_vector_primitive_of_2_params(spec,__compiler_,name,vec_type,length,spec1,spec2)
#define __compiler_declare_vector_primitive_of_3_params(spec,name,vec_type,length,spec1,spec2,spec3)		\
	declare_vector_primitive_of_3_params(spec,__compiler_,name,vec_type,length,spec1,spec2,spec3)
#define __compiler_declare_vector_primitive_of_4_params(spec,name,vec_type,length,spec1,spec2,spec3,spec4)		\
	declare_vector_primitive_of_4_params(spec,__compiler_,name,vec_type,length,spec1,spec2,spec3,spec4)

#define __compiler_declare_vector_primitives_of_n_params(spec,name,n,signed_vec_type,unsigned_vec_type,length,...)		\
	__compiler_declare_vector_primitive_of_ ## n ## _params(spec,name,signed_vec_type,length,__VA_ARGS__);					\
	__compiler_declare_vector_primitive_of_ ## n ## _params(spec,name,unsigned_vec_type,length,__VA_ARGS__)

#define __compiler_declare_vector_primitives_of_1_params(spec,name,signed_vec_type,unsigned_vec_type,length,spec1)	\
	__compiler_declare_vector_primitives_of_n_params(spec,name,1,signed_vec_type,unsigned_vec_type,length,spec1)
#define __compiler_declare_vector_primitives_of_2_params(spec,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2)	\
	__compiler_declare_vector_primitives_of_n_params(spec,name,2,signed_vec_type,unsigned_vec_type,length,spec1,spec2)
#define __compiler_declare_vector_primitives_of_3_params(spec,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3)	\
	__compiler_declare_vector_primitives_of_n_params(spec,name,3,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3)
#define __compiler_declare_vector_primitives_of_4_params(spec,name,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3,spec4)	\
	__compiler_declare_vector_primitives_of_n_params(spec,name,4,signed_vec_type,unsigned_vec_type,length,spec1,spec2,spec3,spec4)

#define __compiler_vector_primitive(name,vec_type,length,...)			\
	vector_primitive_name(__compiler_,name,vec_type,length) (__VA_ARGS__)

/* ___________________________________________________________________________________________ ░░░▒▒▓█ */
#endif /* __SYBSILONII_SYSTEM_VECTOR_UTILITY_MACROS_H__ */
