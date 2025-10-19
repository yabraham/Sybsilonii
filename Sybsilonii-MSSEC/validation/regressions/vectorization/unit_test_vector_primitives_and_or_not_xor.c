#define SYSTEM_VECTOR_PRIMITIVES_WIDTH 128
#include <stdlib.h>
#include <stdio.h>
#include <types.h>
#include <vectorization/vector_types.h>
#include <vectorization/primitives/bitsmanip/vector_primitives_and.h>
#include <vectorization/primitives/bitsmanip/vector_primitives_or.h>
#include <vectorization/primitives/bitsmanip/vector_primitives_not.h>
#include <vectorization/primitives/bitsmanip/vector_primitives_xor.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	extern long int lrand48(void);
	extern void srand48(long int seedval);

	srand48(909909);

	vector_typename(uint8,2) a_uint8_l2;
	vector_typename(uint8,2) b_uint8_l2;
	vector_typename(uint16,2) a_uint16_l2;
	vector_typename(uint16,2) b_uint16_l2;
	vector_typename(uint32,2) a_uint32_l2;
	vector_typename(uint32,2) b_uint32_l2;
	vector_typename(uint64,2) a_uint64_l2;
	vector_typename(uint64,2) b_uint64_l2;

	vector_typename(uint8,2) o_uint8_l2;
	vector_typename(uint16,2) o_uint16_l2;
	vector_typename(uint32,2) o_uint32_l2;
	vector_typename(uint64,2) o_uint64_l2;

	vector_typename(uint8,4) a_uint8_l4;
	vector_typename(uint8,4) b_uint8_l4;
	vector_typename(uint16,4) a_uint16_l4;
	vector_typename(uint16,4) b_uint16_l4;
	vector_typename(uint32,4) a_uint32_l4;
	vector_typename(uint32,4) b_uint32_l4;
	vector_typename(uint64,4) a_uint64_l4;
	vector_typename(uint64,4) b_uint64_l4;

	vector_typename(uint8,4) o_uint8_l4;
	vector_typename(uint16,4) o_uint16_l4;
	vector_typename(uint32,4) o_uint32_l4;
	vector_typename(uint64,4) o_uint64_l4;

	vector_typename(uint8,8) a_uint8_l8;
	vector_typename(uint8,8) b_uint8_l8;
	vector_typename(uint16,8) a_uint16_l8;
	vector_typename(uint16,8) b_uint16_l8;
	vector_typename(uint32,8) a_uint32_l8;
	vector_typename(uint32,8) b_uint32_l8;
	vector_typename(uint64,8) a_uint64_l8;
	vector_typename(uint64,8) b_uint64_l8;

	vector_typename(uint8,8) o_uint8_l8;
	vector_typename(uint16,8) o_uint16_l8;
	vector_typename(uint32,8) o_uint32_l8;
	vector_typename(uint64,8) o_uint64_l8;

	vector_typename(uint8,16) a_uint8_l16;
	vector_typename(uint8,16) b_uint8_l16;
	vector_typename(uint16,16) a_uint16_l16;
	vector_typename(uint16,16) b_uint16_l16;
	vector_typename(uint32,16) a_uint32_l16;
	vector_typename(uint32,16) b_uint32_l16;
	vector_typename(uint64,16) a_uint64_l16;
	vector_typename(uint64,16) b_uint64_l16;

	vector_typename(uint8,16) o_uint8_l16;
	vector_typename(uint16,16) o_uint16_l16;
	vector_typename(uint32,16) o_uint32_l16;
	vector_typename(uint64,16) o_uint64_l16;

	vector_typename(uint8,32) a_uint8_l32;
	vector_typename(uint8,32) b_uint8_l32;
	vector_typename(uint16,32) a_uint16_l32;
	vector_typename(uint16,32) b_uint16_l32;
	vector_typename(uint32,32) a_uint32_l32;
	vector_typename(uint32,32) b_uint32_l32;
	vector_typename(uint64,32) a_uint64_l32;
	vector_typename(uint64,32) b_uint64_l32;

	vector_typename(uint8,32) o_uint8_l32;
	vector_typename(uint16,32) o_uint16_l32;
	vector_typename(uint32,32) o_uint32_l32;
	vector_typename(uint64,32) o_uint64_l32;

	vector_typename(uint8,64) a_uint8_l64;
	vector_typename(uint8,64) b_uint8_l64;
	vector_typename(uint16,64) a_uint16_l64;
	vector_typename(uint16,64) b_uint16_l64;
	vector_typename(uint32,64) a_uint32_l64;
	vector_typename(uint32,64) b_uint32_l64;
	vector_typename(uint64,64) a_uint64_l64;
	vector_typename(uint64,64) b_uint64_l64;

	vector_typename(uint8,64) o_uint8_l64;
	vector_typename(uint16,64) o_uint16_l64;
	vector_typename(uint32,64) o_uint32_l64;
	vector_typename(uint64,64) o_uint64_l64;

	vector_typename(uint8,128) a_uint8_l128;
	vector_typename(uint8,128) b_uint8_l128;
	vector_typename(uint16,128) a_uint16_l128;
	vector_typename(uint16,128) b_uint16_l128;
	vector_typename(uint32,128) a_uint32_l128;
	vector_typename(uint32,128) b_uint32_l128;

	vector_typename(uint8,128) o_uint8_l128;
	vector_typename(uint16,128) o_uint16_l128;
	vector_typename(uint32,128) o_uint32_l128;

	vector_typename(uint8,256) a_uint8_l256;
	vector_typename(uint8,256) b_uint8_l256;
	vector_typename(uint16,256) a_uint16_l256;
	vector_typename(uint16,256) b_uint16_l256;

	vector_typename(uint8,256) o_uint8_l256;
	vector_typename(uint16,256) o_uint16_l256;

	vector_typename(uint8,512) a_uint8_l512;
	vector_typename(uint8,512) b_uint8_l512;

	vector_typename(uint8,512) o_uint8_l512;

	vector_typename(int8,2) a_int8_l2;
	vector_typename(int8,2) b_int8_l2;
	vector_typename(int16,2) a_int16_l2;
	vector_typename(int16,2) b_int16_l2;
	vector_typename(int32,2) a_int32_l2;
	vector_typename(int32,2) b_int32_l2;
	vector_typename(int64,2) a_int64_l2;
	vector_typename(int64,2) b_int64_l2;

	vector_typename(int8,2) o_int8_l2;
	vector_typename(int16,2) o_int16_l2;
	vector_typename(int32,2) o_int32_l2;
	vector_typename(int64,2) o_int64_l2;

	vector_typename(int8,4) a_int8_l4;
	vector_typename(int8,4) b_int8_l4;
	vector_typename(int16,4) a_int16_l4;
	vector_typename(int16,4) b_int16_l4;
	vector_typename(int32,4) a_int32_l4;
	vector_typename(int32,4) b_int32_l4;
	vector_typename(int64,4) a_int64_l4;
	vector_typename(int64,4) b_int64_l4;

	vector_typename(int8,4) o_int8_l4;
	vector_typename(int16,4) o_int16_l4;
	vector_typename(int32,4) o_int32_l4;
	vector_typename(int64,4) o_int64_l4;

	vector_typename(int8,8) a_int8_l8;
	vector_typename(int8,8) b_int8_l8;
	vector_typename(int16,8) a_int16_l8;
	vector_typename(int16,8) b_int16_l8;
	vector_typename(int32,8) a_int32_l8;
	vector_typename(int32,8) b_int32_l8;
	vector_typename(int64,8) a_int64_l8;
	vector_typename(int64,8) b_int64_l8;

	vector_typename(int8,8) o_int8_l8;
	vector_typename(int16,8) o_int16_l8;
	vector_typename(int32,8) o_int32_l8;
	vector_typename(int64,8) o_int64_l8;

	vector_typename(int8,16) a_int8_l16;
	vector_typename(int8,16) b_int8_l16;
	vector_typename(int16,16) a_int16_l16;
	vector_typename(int16,16) b_int16_l16;
	vector_typename(int32,16) a_int32_l16;
	vector_typename(int32,16) b_int32_l16;
	vector_typename(int64,16) a_int64_l16;
	vector_typename(int64,16) b_int64_l16;

	vector_typename(int8,16) o_int8_l16;
	vector_typename(int16,16) o_int16_l16;
	vector_typename(int32,16) o_int32_l16;
	vector_typename(int64,16) o_int64_l16;

	vector_typename(int8,32) a_int8_l32;
	vector_typename(int8,32) b_int8_l32;
	vector_typename(int16,32) a_int16_l32;
	vector_typename(int16,32) b_int16_l32;
	vector_typename(int32,32) a_int32_l32;
	vector_typename(int32,32) b_int32_l32;
	vector_typename(int64,32) a_int64_l32;
	vector_typename(int64,32) b_int64_l32;

	vector_typename(int8,32) o_int8_l32;
	vector_typename(int16,32) o_int16_l32;
	vector_typename(int32,32) o_int32_l32;
	vector_typename(int64,32) o_int64_l32;

	vector_typename(int8,64) a_int8_l64;
	vector_typename(int8,64) b_int8_l64;
	vector_typename(int16,64) a_int16_l64;
	vector_typename(int16,64) b_int16_l64;
	vector_typename(int32,64) a_int32_l64;
	vector_typename(int32,64) b_int32_l64;
	vector_typename(int64,64) a_int64_l64;
	vector_typename(int64,64) b_int64_l64;

	vector_typename(int8,64) o_int8_l64;
	vector_typename(int16,64) o_int16_l64;
	vector_typename(int32,64) o_int32_l64;
	vector_typename(int64,64) o_int64_l64;

	vector_typename(int8,128) a_int8_l128;
	vector_typename(int8,128) b_int8_l128;
	vector_typename(int16,128) a_int16_l128;
	vector_typename(int16,128) b_int16_l128;
	vector_typename(int32,128) a_int32_l128;
	vector_typename(int32,128) b_int32_l128;

	vector_typename(int8,128) o_int8_l128;
	vector_typename(int16,128) o_int16_l128;
	vector_typename(int32,128) o_int32_l128;

	vector_typename(int8,256) a_int8_l256;
	vector_typename(int8,256) b_int8_l256;
	vector_typename(int16,256) a_int16_l256;
	vector_typename(int16,256) b_int16_l256;

	vector_typename(int8,256) o_int8_l256;
	vector_typename(int16,256) o_int16_l256;

	vector_typename(int8,512) a_int8_l512;
	vector_typename(int8,512) b_int8_l512;

	vector_typename(int8,512) o_int8_l512;

	vector_typename(uchar,2) a_uchar_l2;
	vector_typename(uchar,2) b_uchar_l2;
	vector_typename(uchar,2) o_uchar_l2;

	vector_typename(ushort,2) a_ushort_l2;
	vector_typename(ushort,2) b_ushort_l2;
	vector_typename(ushort,2) o_ushort_l2;

	vector_typename(uint,2) a_uint_l2;
	vector_typename(uint,2) b_uint_l2;
	vector_typename(uint,2) o_uint_l2;

	vector_typename(ulong,2) a_ulong_l2;
	vector_typename(ulong,2) b_ulong_l2;
	vector_typename(ulong,2) o_ulong_l2;

	vector_typename(char,2) a_char_l2;
	vector_typename(char,2) b_char_l2;
	vector_typename(char,2) o_char_l2;

	vector_typename(short,2) a_short_l2;
	vector_typename(short,2) b_short_l2;
	vector_typename(short,2) o_short_l2;

	vector_typename(int,2) a_int_l2;
	vector_typename(int,2) b_int_l2;
	vector_typename(int,2) o_int_l2;

	vector_typename(long,2) a_long_l2;
	vector_typename(long,2) b_long_l2;
	vector_typename(long,2) o_long_l2;

	/* ---------------------------------------------------------------- */

	for ( int i = 0; i < 2; ++i ) {
		a_int8_l2.i[i] = lrand48();
		b_int8_l2.i[i] = lrand48();
		a_int16_l2.i[i] = lrand48();
		b_int16_l2.i[i] = lrand48();
		a_int32_l2.i[i] = lrand48();
		b_int32_l2.i[i] = lrand48();
		a_int64_l2.i[i] = lrand48();
		b_int64_l2.i[i] = lrand48();
		a_uint8_l2.u[i] = lrand48();
		b_uint8_l2.u[i] = lrand48();
		a_uint16_l2.u[i] = lrand48();
		b_uint16_l2.u[i] = lrand48();
		a_uint32_l2.u[i] = lrand48();
		b_uint32_l2.u[i] = lrand48();
		a_uint64_l2.u[i] = lrand48();
		b_uint64_l2.u[i] = lrand48();
	}

	for ( int i = 0; i < 4; ++i ) {
		a_int8_l4.i[i] = lrand48();
		b_int8_l4.i[i] = lrand48();
		a_int16_l4.i[i] = lrand48();
		b_int16_l4.i[i] = lrand48();
		a_int32_l4.i[i] = lrand48();
		b_int32_l4.i[i] = lrand48();
		a_int64_l4.i[i] = lrand48();
		b_int64_l4.i[i] = lrand48();
		a_uint8_l4.u[i] = lrand48();
		b_uint8_l4.u[i] = lrand48();
		a_uint16_l4.u[i] = lrand48();
		b_uint16_l4.u[i] = lrand48();
		a_uint32_l4.u[i] = lrand48();
		b_uint32_l4.u[i] = lrand48();
		a_uint64_l4.u[i] = lrand48();
		b_uint64_l4.u[i] = lrand48();
	}

	for ( int i = 0; i < 8; ++i ) {
		a_int8_l8.i[i] = lrand48();
		b_int8_l8.i[i] = lrand48();
		a_int16_l8.i[i] = lrand48();
		b_int16_l8.i[i] = lrand48();
		a_int32_l8.i[i] = lrand48();
		b_int32_l8.i[i] = lrand48();
		a_int64_l8.i[i] = lrand48();
		b_int64_l8.i[i] = lrand48();
		a_uint8_l8.u[i] = lrand48();
		b_uint8_l8.u[i] = lrand48();
		a_uint16_l8.u[i] = lrand48();
		b_uint16_l8.u[i] = lrand48();
		a_uint32_l8.u[i] = lrand48();
		b_uint32_l8.u[i] = lrand48();
		a_uint64_l8.u[i] = lrand48();
		b_uint64_l8.u[i] = lrand48();
	}

	for ( int i = 0; i < 16; ++i ) {
		a_int8_l16.i[i] = lrand48();
		b_int8_l16.i[i] = lrand48();
		a_int16_l16.i[i] = lrand48();
		b_int16_l16.i[i] = lrand48();
		a_int32_l16.i[i] = lrand48();
		b_int32_l16.i[i] = lrand48();
		a_int64_l16.i[i] = lrand48();
		b_int64_l16.i[i] = lrand48();
		a_uint8_l16.u[i] = lrand48();
		b_uint8_l16.u[i] = lrand48();
		a_uint16_l16.u[i] = lrand48();
		b_uint16_l16.u[i] = lrand48();
		a_uint32_l16.u[i] = lrand48();
		b_uint32_l16.u[i] = lrand48();
		a_uint64_l16.u[i] = lrand48();
		b_uint64_l16.u[i] = lrand48();
	}

	for ( int i = 0; i < 32; ++i ) {
		a_int8_l32.i[i] = lrand48();
		b_int8_l32.i[i] = lrand48();
		a_int16_l32.i[i] = lrand48();
		b_int16_l32.i[i] = lrand48();
		a_int32_l32.i[i] = lrand48();
		b_int32_l32.i[i] = lrand48();
		a_int64_l32.i[i] = lrand48();
		b_int64_l32.i[i] = lrand48();
		a_uint8_l32.u[i] = lrand48();
		b_uint8_l32.u[i] = lrand48();
		a_uint16_l32.u[i] = lrand48();
		b_uint16_l32.u[i] = lrand48();
		a_uint32_l32.u[i] = lrand48();
		b_uint32_l32.u[i] = lrand48();
		a_uint64_l32.u[i] = lrand48();
		b_uint64_l32.u[i] = lrand48();
	}

	for ( int i = 0; i < 64; ++i ) {
		a_int8_l64.i[i] = lrand48();
		b_int8_l64.i[i] = lrand48();
		a_int16_l64.i[i] = lrand48();
		b_int16_l64.i[i] = lrand48();
		a_int32_l64.i[i] = lrand48();
		b_int32_l64.i[i] = lrand48();
		a_int64_l64.i[i] = lrand48();
		b_int64_l64.i[i] = lrand48();
		a_uint8_l64.u[i] = lrand48();
		b_uint8_l64.u[i] = lrand48();
		a_uint16_l64.u[i] = lrand48();
		b_uint16_l64.u[i] = lrand48();
		a_uint32_l64.u[i] = lrand48();
		b_uint32_l64.u[i] = lrand48();
		a_uint64_l64.u[i] = lrand48();
		b_uint64_l64.u[i] = lrand48();
	}
	for ( int i = 0; i < 128; ++i ) {
		a_int8_l128.i[i] = lrand48();
		b_int8_l128.i[i] = lrand48();
		a_int16_l128.i[i] = lrand48();
		b_int16_l128.i[i] = lrand48();
		a_int32_l128.i[i] = lrand48();
		b_int32_l128.i[i] = lrand48();
		a_uint8_l128.u[i] = lrand48();
		b_uint8_l128.u[i] = lrand48();
		a_uint16_l128.u[i] = lrand48();
		b_uint16_l128.u[i] = lrand48();
		a_uint32_l128.u[i] = lrand48();
		b_uint32_l128.u[i] = lrand48();
	}

	for ( int i = 0; i < 256; ++i ) {
		a_int8_l256.i[i] = lrand48();
		b_int8_l256.i[i] = lrand48();
		a_int16_l256.i[i] = lrand48();
		b_int16_l256.i[i] = lrand48();
		a_uint8_l256.u[i] = lrand48();
		b_uint8_l256.u[i] = lrand48();
		a_uint16_l256.u[i] = lrand48();
		b_uint16_l256.u[i] = lrand48();
	}

	for ( int i = 0; i < 512; ++i ) {
		a_int8_l512.i[i] = lrand48();
		b_int8_l512.i[i] = lrand48();
		a_uint8_l512.u[i] = lrand48();
		b_uint8_l512.u[i] = lrand48();
	}

	/* ---------------------------------------------------------------- */

	fprintf(stdout, "\n_________________________________________________________\n");
	fprintf(stdout, " Vectorized AND:\n\n");

	vector_primitive_and_uint8l2(&a_uint8_l2, &b_uint8_l2, &o_uint8_l2);
	vector_primitive_and_uint16l2(&a_uint16_l2, &b_uint16_l2, &o_uint16_l2);
	vector_primitive_and_uint32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);
	vector_primitive_and_uint64l2(&a_uint64_l2, &b_uint64_l2, &o_uint64_l2);

	vector_primitive_and_uint8l4(&a_uint8_l4, &b_uint8_l4, &o_uint8_l4);
	vector_primitive_and_uint16l4(&a_uint16_l4, &b_uint16_l4, &o_uint16_l4);
	vector_primitive_and_uint32l4(&a_uint32_l4, &b_uint32_l4, &o_uint32_l4);
	vector_primitive_and_uint64l4(&a_uint64_l4, &b_uint64_l4, &o_uint64_l4);

	vector_primitive_and_uint8l8(&a_uint8_l8, &b_uint8_l8, &o_uint8_l8);
	vector_primitive_and_uint16l8(&a_uint16_l8, &b_uint16_l8, &o_uint16_l8);
	vector_primitive_and_uint32l8(&a_uint32_l8, &b_uint32_l8, &o_uint32_l8);
	vector_primitive_and_uint64l8(&a_uint64_l8, &b_uint64_l8, &o_uint64_l8);

	vector_primitive_and_uint8l16(&a_uint8_l16, &b_uint8_l16, &o_uint8_l16);
	vector_primitive_and_uint16l16(&a_uint16_l16, &b_uint16_l16, &o_uint16_l16);
	vector_primitive_and_uint32l16(&a_uint32_l16, &b_uint32_l16, &o_uint32_l16);
	vector_primitive_and_uint64l16(&a_uint64_l16, &b_uint64_l16, &o_uint64_l16);

	vector_primitive_and_uint8l32(&a_uint8_l32, &b_uint8_l32, &o_uint8_l32);
	vector_primitive_and_uint16l32(&a_uint16_l32, &b_uint16_l32, &o_uint16_l32);
	vector_primitive_and_uint32l32(&a_uint32_l32, &b_uint32_l32, &o_uint32_l32);
	vector_primitive_and_uint64l32(&a_uint64_l32, &b_uint64_l32, &o_uint64_l32);

	vector_primitive_and_uint8l64(&a_uint8_l64, &b_uint8_l64, &o_uint8_l64);
	vector_primitive_and_uint16l64(&a_uint16_l64, &b_uint16_l64, &o_uint16_l64);
	vector_primitive_and_uint32l64(&a_uint32_l64, &b_uint32_l64, &o_uint32_l64);
	vector_primitive_and_uint64l64(&a_uint64_l64, &b_uint64_l64, &o_uint64_l64);

	vector_primitive_and_uint8l128(&a_uint8_l128, &b_uint8_l128, &o_uint8_l128);
	vector_primitive_and_uint16l128(&a_uint16_l128, &b_uint16_l128, &o_uint16_l128);
	vector_primitive_and_uint32l128(&a_uint32_l128, &b_uint32_l128, &o_uint32_l128);

	vector_primitive_and_uint8l256(&a_uint8_l256, &b_uint8_l256, &o_uint8_l256);
	vector_primitive_and_uint16l256(&a_uint16_l256, &b_uint16_l256, &o_uint16_l256);

	vector_primitive_and_uint8l512(&a_uint8_l512, &b_uint8_l512, &o_uint8_l512);

	vector_primitive_and_int8l2(&a_int8_l2, &b_int8_l2, &o_int8_l2);
	vector_primitive_and_int16l2(&a_int16_l2, &b_int16_l2, &o_int16_l2);
	vector_primitive_and_int32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	vector_primitive_and_int64l2(&a_int64_l2, &b_int64_l2, &o_int64_l2);

	vector_primitive_and_int8l4(&a_int8_l4, &b_int8_l4, &o_int8_l4);
	vector_primitive_and_int16l4(&a_int16_l4, &b_int16_l4, &o_int16_l4);
	vector_primitive_and_int32l4(&a_int32_l4, &b_int32_l4, &o_int32_l4);
	vector_primitive_and_int64l4(&a_int64_l4, &b_int64_l4, &o_int64_l4);

	vector_primitive_and_int8l8(&a_int8_l8, &b_int8_l8, &o_int8_l8);
	vector_primitive_and_int16l8(&a_int16_l8, &b_int16_l8, &o_int16_l8);
	vector_primitive_and_int32l8(&a_int32_l8, &b_int32_l8, &o_int32_l8);
	vector_primitive_and_int64l8(&a_int64_l8, &b_int64_l8, &o_int64_l8);

	vector_primitive_and_int8l16(&a_int8_l16, &b_int8_l16, &o_int8_l16);
	vector_primitive_and_int16l16(&a_int16_l16, &b_int16_l16, &o_int16_l16);
	vector_primitive_and_int32l16(&a_int32_l16, &b_int32_l16, &o_int32_l16);
	vector_primitive_and_int64l16(&a_int64_l16, &b_int64_l16, &o_int64_l16);

	vector_primitive_and_int8l32(&a_int8_l32, &b_int8_l32, &o_int8_l32);
	vector_primitive_and_int16l32(&a_int16_l32, &b_int16_l32, &o_int16_l32);
	vector_primitive_and_int32l32(&a_int32_l32, &b_int32_l32, &o_int32_l32);
	vector_primitive_and_int64l32(&a_int64_l32, &b_int64_l32, &o_int64_l32);

	vector_primitive_and_int8l64(&a_int8_l64, &b_int8_l64, &o_int8_l64);
	vector_primitive_and_int16l64(&a_int16_l64, &b_int16_l64, &o_int16_l64);
	vector_primitive_and_int32l64(&a_int32_l64, &b_int32_l64, &o_int32_l64);
	vector_primitive_and_int64l64(&a_int64_l64, &b_int64_l64, &o_int64_l64);

	vector_primitive_and_int8l128(&a_int8_l128, &b_int8_l128, &o_int8_l128);
	vector_primitive_and_int16l128(&a_int16_l128, &b_int16_l128, &o_int16_l128);
	vector_primitive_and_int32l128(&a_int32_l128, &b_int32_l128, &o_int32_l128);

	vector_primitive_and_int8l256(&a_int8_l256, &b_int8_l256, &o_int8_l256);
	vector_primitive_and_int16l256(&a_int16_l256, &b_int16_l256, &o_int16_l256);

	vector_primitive_and_int8l512(&a_int8_l512, &b_int8_l512, &o_int8_l512);

#define TEST_VECTOR_AND(type,length,tag) \
	for_each_vector_element(a_ ## type ## _l ## length,type ## _t,index) { \
		const type ## _t tmp = a_ ## type ## _l ## length.tag[index] & b_ ## type ## _l ## length.tag[index]; \
		fprintf(stdout, "%s: [%u]: AND(%ll" # tag ", %ll" # tag ") = %ll" # tag ". (%ll" # tag ").\n", \
			# type, index, a_ ## type ## _l ## length.tag[index], b_ ## type ## _l ## length.tag[index], \
			o_ ## type ## _l ## length.tag[index], tmp); \
		assert ( o_ ## type ## _l ## length.tag[index] == tmp ); \
	}

	fprintf(stdout, "vector bitwise AND'ing (&) results for 16bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,2,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 32bit unsigned vector:\n");
	TEST_VECTOR_AND(uint16,2,u);
	TEST_VECTOR_AND(uint8,4,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 64bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,8,u);
	TEST_VECTOR_AND(uint16,4,u);
	TEST_VECTOR_AND(uint32,2,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 128bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,16,u);
	TEST_VECTOR_AND(uint16,8,u);
	TEST_VECTOR_AND(uint32,4,u);
	TEST_VECTOR_AND(uint64,2,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 256bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,32,u);
	TEST_VECTOR_AND(uint16,16,u);
	TEST_VECTOR_AND(uint32,8,u);
	TEST_VECTOR_AND(uint64,4,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 512bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,64,u);
	TEST_VECTOR_AND(uint16,32,u);
	TEST_VECTOR_AND(uint32,16,u);
	TEST_VECTOR_AND(uint64,8,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 1024bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,128,u);
	TEST_VECTOR_AND(uint16,64,u);
	TEST_VECTOR_AND(uint32,32,u);
	TEST_VECTOR_AND(uint64,16,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 2048bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,256,u);
	TEST_VECTOR_AND(uint16,128,u);
	TEST_VECTOR_AND(uint32,64,u);
	TEST_VECTOR_AND(uint64,32,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 4096bit unsigned vector:\n");
	TEST_VECTOR_AND(uint8,512,u);
	TEST_VECTOR_AND(uint16,256,u);
	TEST_VECTOR_AND(uint32,128,u);
	TEST_VECTOR_AND(uint64,64,u);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 16bit signed:\n");
	TEST_VECTOR_AND(int8,2,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 32bit signed:\n");
	TEST_VECTOR_AND(int16,2,i);
	TEST_VECTOR_AND(int8,4,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 64bit signed:\n");
	TEST_VECTOR_AND(int8,8,i);
	TEST_VECTOR_AND(int16,4,i);
	TEST_VECTOR_AND(int32,2,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 128bit signed:\n");
	TEST_VECTOR_AND(int8,16,i);
	TEST_VECTOR_AND(int16,8,i);
	TEST_VECTOR_AND(int32,4,i);
	TEST_VECTOR_AND(int64,2,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 256bit signed:\n");
	TEST_VECTOR_AND(int8,32,i);
	TEST_VECTOR_AND(int16,16,i);
	TEST_VECTOR_AND(int32,8,i);
	TEST_VECTOR_AND(int64,4,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 512bit signed:\n");
	TEST_VECTOR_AND(int8,64,i);
	TEST_VECTOR_AND(int16,32,i);
	TEST_VECTOR_AND(int32,16,i);
	TEST_VECTOR_AND(int64,8,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 1024bit signed:\n");
	TEST_VECTOR_AND(int8,128,i);
	TEST_VECTOR_AND(int16,64,i);
	TEST_VECTOR_AND(int32,32,i);
	TEST_VECTOR_AND(int64,16,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 2048bit signed:\n");
	TEST_VECTOR_AND(int8,256,i);
	TEST_VECTOR_AND(int16,128,i);
	TEST_VECTOR_AND(int32,64,i);
	TEST_VECTOR_AND(int64,32,i);

	fprintf(stdout, "vector bitwise AND'ing (&) results for 4096bit signed:\n");
	TEST_VECTOR_AND(int8,512,i);
	TEST_VECTOR_AND(int16,256,i);
	TEST_VECTOR_AND(int32,128,i);
	TEST_VECTOR_AND(int64,64,i);

	andvc(&a_char_l2, &b_char_l2, &o_char_l2);
	andvuc(&a_uchar_l2, &b_uchar_l2, &o_uchar_l2);

	andvs(&a_short_l2, &b_short_l2, &o_short_l2);
	andvus(&a_ushort_l2, &b_ushort_l2, &o_ushort_l2);

	andvi(&a_int_l2, &b_int_l2, &o_int_l2);
	andvui(&a_uint_l2, &b_uint_l2, &o_uint_l2);

	andvl(&a_long_l2, &b_long_l2, &o_long_l2);
	andvul(&a_ulong_l2, &b_ulong_l2, &o_ulong_l2);

	/* ---------------------------------------------------------------- */

	fprintf(stdout, "\n_________________________________________________________\n");
	fprintf(stdout, " Vectorized OR:\n\n");

	vector_primitive_or_uint8l2(&a_uint8_l2, &b_uint8_l2, &o_uint8_l2);
	vector_primitive_or_uint16l2(&a_uint16_l2, &b_uint16_l2, &o_uint16_l2);
	vector_primitive_or_uint32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);
	vector_primitive_or_uint64l2(&a_uint64_l2, &b_uint64_l2, &o_uint64_l2);

	vector_primitive_or_uint8l4(&a_uint8_l4, &b_uint8_l4, &o_uint8_l4);
	vector_primitive_or_uint16l4(&a_uint16_l4, &b_uint16_l4, &o_uint16_l4);
	vector_primitive_or_uint32l4(&a_uint32_l4, &b_uint32_l4, &o_uint32_l4);
	vector_primitive_or_uint64l4(&a_uint64_l4, &b_uint64_l4, &o_uint64_l4);

	vector_primitive_or_uint8l8(&a_uint8_l8, &b_uint8_l8, &o_uint8_l8);
	vector_primitive_or_uint16l8(&a_uint16_l8, &b_uint16_l8, &o_uint16_l8);
	vector_primitive_or_uint32l8(&a_uint32_l8, &b_uint32_l8, &o_uint32_l8);
	vector_primitive_or_uint64l8(&a_uint64_l8, &b_uint64_l8, &o_uint64_l8);

	vector_primitive_or_uint8l16(&a_uint8_l16, &b_uint8_l16, &o_uint8_l16);
	vector_primitive_or_uint16l16(&a_uint16_l16, &b_uint16_l16, &o_uint16_l16);
	vector_primitive_or_uint32l16(&a_uint32_l16, &b_uint32_l16, &o_uint32_l16);
	vector_primitive_or_uint64l16(&a_uint64_l16, &b_uint64_l16, &o_uint64_l16);

	vector_primitive_or_uint8l32(&a_uint8_l32, &b_uint8_l32, &o_uint8_l32);
	vector_primitive_or_uint16l32(&a_uint16_l32, &b_uint16_l32, &o_uint16_l32);
	vector_primitive_or_uint32l32(&a_uint32_l32, &b_uint32_l32, &o_uint32_l32);
	vector_primitive_or_uint64l32(&a_uint64_l32, &b_uint64_l32, &o_uint64_l32);

	vector_primitive_or_uint8l64(&a_uint8_l64, &b_uint8_l64, &o_uint8_l64);
	vector_primitive_or_uint16l64(&a_uint16_l64, &b_uint16_l64, &o_uint16_l64);
	vector_primitive_or_uint32l64(&a_uint32_l64, &b_uint32_l64, &o_uint32_l64);
	vector_primitive_or_uint64l64(&a_uint64_l64, &b_uint64_l64, &o_uint64_l64);

	vector_primitive_or_uint8l128(&a_uint8_l128, &b_uint8_l128, &o_uint8_l128);
	vector_primitive_or_uint16l128(&a_uint16_l128, &b_uint16_l128, &o_uint16_l128);
	vector_primitive_or_uint32l128(&a_uint32_l128, &b_uint32_l128, &o_uint32_l128);

	vector_primitive_or_uint8l256(&a_uint8_l256, &b_uint8_l256, &o_uint8_l256);
	vector_primitive_or_uint16l256(&a_uint16_l256, &b_uint16_l256, &o_uint16_l256);

	vector_primitive_or_uint8l512(&a_uint8_l512, &b_uint8_l512, &o_uint8_l512);

	vector_primitive_or_int8l2(&a_int8_l2, &b_int8_l2, &o_int8_l2);
	vector_primitive_or_int16l2(&a_int16_l2, &b_int16_l2, &o_int16_l2);
	vector_primitive_or_int32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	vector_primitive_or_int64l2(&a_int64_l2, &b_int64_l2, &o_int64_l2);

	vector_primitive_or_int8l4(&a_int8_l4, &b_int8_l4, &o_int8_l4);
	vector_primitive_or_int16l4(&a_int16_l4, &b_int16_l4, &o_int16_l4);
	vector_primitive_or_int32l4(&a_int32_l4, &b_int32_l4, &o_int32_l4);
	vector_primitive_or_int64l4(&a_int64_l4, &b_int64_l4, &o_int64_l4);

	vector_primitive_or_int8l8(&a_int8_l8, &b_int8_l8, &o_int8_l8);
	vector_primitive_or_int16l8(&a_int16_l8, &b_int16_l8, &o_int16_l8);
	vector_primitive_or_int32l8(&a_int32_l8, &b_int32_l8, &o_int32_l8);
	vector_primitive_or_int64l8(&a_int64_l8, &b_int64_l8, &o_int64_l8);

	vector_primitive_or_int8l16(&a_int8_l16, &b_int8_l16, &o_int8_l16);
	vector_primitive_or_int16l16(&a_int16_l16, &b_int16_l16, &o_int16_l16);
	vector_primitive_or_int32l16(&a_int32_l16, &b_int32_l16, &o_int32_l16);
	vector_primitive_or_int64l16(&a_int64_l16, &b_int64_l16, &o_int64_l16);

	vector_primitive_or_int8l32(&a_int8_l32, &b_int8_l32, &o_int8_l32);
	vector_primitive_or_int16l32(&a_int16_l32, &b_int16_l32, &o_int16_l32);
	vector_primitive_or_int32l32(&a_int32_l32, &b_int32_l32, &o_int32_l32);
	vector_primitive_or_int64l32(&a_int64_l32, &b_int64_l32, &o_int64_l32);

	vector_primitive_or_int8l64(&a_int8_l64, &b_int8_l64, &o_int8_l64);
	vector_primitive_or_int16l64(&a_int16_l64, &b_int16_l64, &o_int16_l64);
	vector_primitive_or_int32l64(&a_int32_l64, &b_int32_l64, &o_int32_l64);
	vector_primitive_or_int64l64(&a_int64_l64, &b_int64_l64, &o_int64_l64);

	vector_primitive_or_int8l128(&a_int8_l128, &b_int8_l128, &o_int8_l128);
	vector_primitive_or_int16l128(&a_int16_l128, &b_int16_l128, &o_int16_l128);
	vector_primitive_or_int32l128(&a_int32_l128, &b_int32_l128, &o_int32_l128);

	vector_primitive_or_int8l256(&a_int8_l256, &b_int8_l256, &o_int8_l256);
	vector_primitive_or_int16l256(&a_int16_l256, &b_int16_l256, &o_int16_l256);

	vector_primitive_or_int8l512(&a_int8_l512, &b_int8_l512, &o_int8_l512);

#define TEST_VECTOR_OR(type,length,tag) \
	for_each_vector_element(a_ ## type ## _l ## length,type ## _t,index) { \
		const type ## _t tmp = a_ ## type ## _l ## length.tag[index] | b_ ## type ## _l ## length.tag[index]; \
		fprintf(stdout, "%s: [%u]: OR(%ll" # tag ", %ll" # tag ") = %ll" # tag ". (%ll" # tag ")\n", \
			# type, index, a_ ## type ## _l ## length.tag[index], \
			b_ ## type ## _l ## length.tag[index], o_ ## type ## _l ## length.tag[index]); \
		assert ( o_ ## type ## _l ## length.tag[index] == tmp ); \
	}

	fprintf(stdout, "vector bitwise OR'ing (|) results for 16bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,2,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 32bit unsigned vector:\n");
	TEST_VECTOR_OR(uint16,2,u);
	TEST_VECTOR_OR(uint8,4,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 64bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,8,u);
	TEST_VECTOR_OR(uint16,4,u);
	TEST_VECTOR_OR(uint32,2,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 128bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,16,u);
	TEST_VECTOR_OR(uint16,8,u);
	TEST_VECTOR_OR(uint32,4,u);
	TEST_VECTOR_OR(uint64,2,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 256bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,32,u);
	TEST_VECTOR_OR(uint16,16,u);
	TEST_VECTOR_OR(uint32,8,u);
	TEST_VECTOR_OR(uint64,4,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 512bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,64,u);
	TEST_VECTOR_OR(uint16,32,u);
	TEST_VECTOR_OR(uint32,16,u);
	TEST_VECTOR_OR(uint64,8,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 1024bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,128,u);
	TEST_VECTOR_OR(uint16,64,u);
	TEST_VECTOR_OR(uint32,32,u);
	TEST_VECTOR_OR(uint64,16,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 2048bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,256,u);
	TEST_VECTOR_OR(uint16,128,u);
	TEST_VECTOR_OR(uint32,64,u);
	TEST_VECTOR_OR(uint64,32,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 4096bit unsigned vector:\n");
	TEST_VECTOR_OR(uint8,512,u);
	TEST_VECTOR_OR(uint16,256,u);
	TEST_VECTOR_OR(uint32,128,u);
	TEST_VECTOR_OR(uint64,64,u);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 16bit signed:\n");
	TEST_VECTOR_OR(int8,2,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 32bit signed:\n");
	TEST_VECTOR_OR(int16,2,i);
	TEST_VECTOR_OR(int8,4,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 64bit signed:\n");
	TEST_VECTOR_OR(int8,8,i);
	TEST_VECTOR_OR(int16,4,i);
	TEST_VECTOR_OR(int32,2,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 128bit signed:\n");
	TEST_VECTOR_OR(int8,16,i);
	TEST_VECTOR_OR(int16,8,i);
	TEST_VECTOR_OR(int32,4,i);
	TEST_VECTOR_OR(int64,2,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 256bit signed:\n");
	TEST_VECTOR_OR(int8,32,i);
	TEST_VECTOR_OR(int16,16,i);
	TEST_VECTOR_OR(int32,8,i);
	TEST_VECTOR_OR(int64,4,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 512bit signed:\n");
	TEST_VECTOR_OR(int8,64,i);
	TEST_VECTOR_OR(int16,32,i);
	TEST_VECTOR_OR(int32,16,i);
	TEST_VECTOR_OR(int64,8,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 1024bit signed:\n");
	TEST_VECTOR_OR(int8,128,i);
	TEST_VECTOR_OR(int16,64,i);
	TEST_VECTOR_OR(int32,32,i);
	TEST_VECTOR_OR(int64,16,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 2048bit signed:\n");
	TEST_VECTOR_OR(int8,256,i);
	TEST_VECTOR_OR(int16,128,i);
	TEST_VECTOR_OR(int32,64,i);
	TEST_VECTOR_OR(int64,32,i);

	fprintf(stdout, "vector bitwise OR'ing (|) results for 4096bit signed:\n");
	TEST_VECTOR_OR(int8,512,i);
	TEST_VECTOR_OR(int16,256,i);
	TEST_VECTOR_OR(int32,128,i);
	TEST_VECTOR_OR(int64,64,i);

	orvc(&a_char_l2, &b_char_l2, &o_char_l2);
	orvuc(&a_uchar_l2, &b_uchar_l2, &o_uchar_l2);

	orvs(&a_short_l2, &b_short_l2, &o_short_l2);
	orvus(&a_ushort_l2, &b_ushort_l2, &o_ushort_l2);

	orvi(&a_int_l2, &b_int_l2, &o_int_l2);
	orvui(&a_uint_l2, &b_uint_l2, &o_uint_l2);

	orvl(&a_long_l2, &b_long_l2, &o_long_l2);
	orvul(&a_ulong_l2, &b_ulong_l2, &o_ulong_l2);

	fprintf(stdout, "_________________________________________________________\n");

	fprintf(stdout, "\n_________________________________________________________\n");
	fprintf(stdout, " Vectorized NOT:\n\n");

	vector_primitive_not_uint8l2(&a_uint8_l2, &o_uint8_l2);
	vector_primitive_not_uint16l2(&a_uint16_l2, &o_uint16_l2);
	vector_primitive_not_uint32l2(&a_uint32_l2, &o_uint32_l2);
	vector_primitive_not_uint64l2(&a_uint64_l2, &o_uint64_l2);

	vector_primitive_not_uint8l4(&a_uint8_l4, &o_uint8_l4);
	vector_primitive_not_uint16l4(&a_uint16_l4, &o_uint16_l4);
	vector_primitive_not_uint32l4(&a_uint32_l4, &o_uint32_l4);
	vector_primitive_not_uint64l4(&a_uint64_l4, &o_uint64_l4);

	vector_primitive_not_uint8l8(&a_uint8_l8, &o_uint8_l8);
	vector_primitive_not_uint16l8(&a_uint16_l8, &o_uint16_l8);
	vector_primitive_not_uint32l8(&a_uint32_l8, &o_uint32_l8);
	vector_primitive_not_uint64l8(&a_uint64_l8, &o_uint64_l8);

	vector_primitive_not_uint8l16(&a_uint8_l16, &o_uint8_l16);
	vector_primitive_not_uint16l16(&a_uint16_l16, &o_uint16_l16);
	vector_primitive_not_uint32l16(&a_uint32_l16, &o_uint32_l16);
	vector_primitive_not_uint64l16(&a_uint64_l16, &o_uint64_l16);

	vector_primitive_not_uint8l32(&a_uint8_l32, &o_uint8_l32);
	vector_primitive_not_uint16l32(&a_uint16_l32, &o_uint16_l32);
	vector_primitive_not_uint32l32(&a_uint32_l32, &o_uint32_l32);
	vector_primitive_not_uint64l32(&a_uint64_l32, &o_uint64_l32);

	vector_primitive_not_uint8l64(&a_uint8_l64, &o_uint8_l64);
	vector_primitive_not_uint16l64(&a_uint16_l64, &o_uint16_l64);
	vector_primitive_not_uint32l64(&a_uint32_l64, &o_uint32_l64);
	vector_primitive_not_uint64l64(&a_uint64_l64, &o_uint64_l64);

	vector_primitive_not_uint8l128(&a_uint8_l128, &o_uint8_l128);
	vector_primitive_not_uint16l128(&a_uint16_l128, &o_uint16_l128);
	vector_primitive_not_uint32l128(&a_uint32_l128, &o_uint32_l128);

	vector_primitive_not_uint8l256(&a_uint8_l256, &o_uint8_l256);
	vector_primitive_not_uint16l256(&a_uint16_l256, &o_uint16_l256);

	vector_primitive_not_uint8l512(&a_uint8_l512, &o_uint8_l512);

	vector_primitive_not_int8l2(&a_int8_l2, &o_int8_l2);
	vector_primitive_not_int16l2(&a_int16_l2, &o_int16_l2);
	vector_primitive_not_int32l2(&a_int32_l2, &o_int32_l2);
	vector_primitive_not_int64l2(&a_int64_l2, &o_int64_l2);

	vector_primitive_not_int8l4(&a_int8_l4, &o_int8_l4);
	vector_primitive_not_int16l4(&a_int16_l4, &o_int16_l4);
	vector_primitive_not_int32l4(&a_int32_l4, &o_int32_l4);
	vector_primitive_not_int64l4(&a_int64_l4, &o_int64_l4);

	vector_primitive_not_int8l8(&a_int8_l8, &o_int8_l8);
	vector_primitive_not_int16l8(&a_int16_l8, &o_int16_l8);
	vector_primitive_not_int32l8(&a_int32_l8, &o_int32_l8);
	vector_primitive_not_int64l8(&a_int64_l8, &o_int64_l8);

	vector_primitive_not_int8l16(&a_int8_l16, &o_int8_l16);
	vector_primitive_not_int16l16(&a_int16_l16, &o_int16_l16);
	vector_primitive_not_int32l16(&a_int32_l16, &o_int32_l16);
	vector_primitive_not_int64l16(&a_int64_l16, &o_int64_l16);

	vector_primitive_not_int8l32(&a_int8_l32, &o_int8_l32);
	vector_primitive_not_int16l32(&a_int16_l32, &o_int16_l32);
	vector_primitive_not_int32l32(&a_int32_l32, &o_int32_l32);
	vector_primitive_not_int64l32(&a_int64_l32, &o_int64_l32);

	vector_primitive_not_int8l64(&a_int8_l64, &o_int8_l64);
	vector_primitive_not_int16l64(&a_int16_l64, &o_int16_l64);
	vector_primitive_not_int32l64(&a_int32_l64, &o_int32_l64);
	vector_primitive_not_int64l64(&a_int64_l64, &o_int64_l64);

	vector_primitive_not_int8l128(&a_int8_l128, &o_int8_l128);
	vector_primitive_not_int16l128(&a_int16_l128, &o_int16_l128);
	vector_primitive_not_int32l128(&a_int32_l128, &o_int32_l128);

	vector_primitive_not_int8l256(&a_int8_l256, &o_int8_l256);
	vector_primitive_not_int16l256(&a_int16_l256, &o_int16_l256);

	vector_primitive_not_int8l512(&a_int8_l512, &o_int8_l512);

#define TEST_VECTOR_NOT(type,length,tag) \
	for_each_vector_element(a_ ## type ## _l ## length,type ## _t,index) { \
		const type ## _t tmp = (~(a_ ## type ## _l ## length.tag[index])); \
		fprintf(stdout, "%s: [%u]: NOT(%ll" # tag ") = %ll" # tag ". (%ll" # tag ")\n", \
			# type, index, a_ ## type ## _l ## length.tag[index], o_ ## type ## _l ## length.tag[index], tmp); \
		assert ( o_ ## type ## _l ## length.tag[index] == tmp ); \
	}

	fprintf(stdout, "vector bitwise NOT (~) results for 16bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,2,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 32bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint16,2,u);
	TEST_VECTOR_NOT(uint8,4,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 64bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,8,u);
	TEST_VECTOR_NOT(uint16,4,u);
	TEST_VECTOR_NOT(uint32,2,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 128bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,16,u);
	TEST_VECTOR_NOT(uint16,8,u);
	TEST_VECTOR_NOT(uint32,4,u);
	TEST_VECTOR_NOT(uint64,2,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 256bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,32,u);
	TEST_VECTOR_NOT(uint16,16,u);
	TEST_VECTOR_NOT(uint32,8,u);
	TEST_VECTOR_NOT(uint64,4,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 512bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,64,u);
	TEST_VECTOR_NOT(uint16,32,u);
	TEST_VECTOR_NOT(uint32,16,u);
	TEST_VECTOR_NOT(uint64,8,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 1024bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,128,u);
	TEST_VECTOR_NOT(uint16,64,u);
	TEST_VECTOR_NOT(uint32,32,u);
	TEST_VECTOR_NOT(uint64,16,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 2048bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,256,u);
	TEST_VECTOR_NOT(uint16,128,u);
	TEST_VECTOR_NOT(uint32,64,u);
	TEST_VECTOR_NOT(uint64,32,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 4096bit unsigned vector:\n");
	TEST_VECTOR_NOT(uint8,512,u);
	TEST_VECTOR_NOT(uint16,256,u);
	TEST_VECTOR_NOT(uint32,128,u);
	TEST_VECTOR_NOT(uint64,64,u);

	fprintf(stdout, "vector bitwise NOT (~) results for 16bit signed:\n");
	TEST_VECTOR_NOT(int8,2,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 32bit signed:\n");
	TEST_VECTOR_NOT(int16,2,i);
	TEST_VECTOR_NOT(int8,4,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 64bit signed:\n");
	TEST_VECTOR_NOT(int8,8,i);
	TEST_VECTOR_NOT(int16,4,i);
	TEST_VECTOR_NOT(int32,2,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 128bit signed:\n");
	TEST_VECTOR_NOT(int8,16,i);
	TEST_VECTOR_NOT(int16,8,i);
	TEST_VECTOR_NOT(int32,4,i);
	TEST_VECTOR_NOT(int64,2,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 256bit signed:\n");
	TEST_VECTOR_NOT(int8,32,i);
	TEST_VECTOR_NOT(int16,16,i);
	TEST_VECTOR_NOT(int32,8,i);
	TEST_VECTOR_NOT(int64,4,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 512bit signed:\n");
	TEST_VECTOR_NOT(int8,64,i);
	TEST_VECTOR_NOT(int16,32,i);
	TEST_VECTOR_NOT(int32,16,i);
	TEST_VECTOR_NOT(int64,8,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 1024bit signed:\n");
	TEST_VECTOR_NOT(int8,128,i);
	TEST_VECTOR_NOT(int16,64,i);
	TEST_VECTOR_NOT(int32,32,i);
	TEST_VECTOR_NOT(int64,16,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 2048bit signed:\n");
	TEST_VECTOR_NOT(int8,256,i);
	TEST_VECTOR_NOT(int16,128,i);
	TEST_VECTOR_NOT(int32,64,i);
	TEST_VECTOR_NOT(int64,32,i);

	fprintf(stdout, "vector bitwise NOT (~) results for 4096bit signed:\n");
	TEST_VECTOR_NOT(int8,512,i);
	TEST_VECTOR_NOT(int16,256,i);
	TEST_VECTOR_NOT(int32,128,i);
	TEST_VECTOR_NOT(int64,64,i);

	notvc(&a_char_l2, &o_char_l2);
	notvuc(&a_uchar_l2, &o_uchar_l2);

	notvs(&a_short_l2, &o_short_l2);
	notvus(&a_ushort_l2, &o_ushort_l2);

	notvi(&a_int_l2, &o_int_l2);
	notvui(&a_uint_l2, &o_uint_l2);

	notvl(&a_long_l2, &o_long_l2);
	notvul(&a_ulong_l2, &o_ulong_l2);

	fprintf(stdout, "_________________________________________________________\n");

	fprintf(stdout, "\n_________________________________________________________\n");
	fprintf(stdout, " Vectorized XOR:\n\n");

	vector_primitive_xor_uint8l2(&a_uint8_l2, &b_uint8_l2, &o_uint8_l2);
	vector_primitive_xor_uint16l2(&a_uint16_l2, &b_uint16_l2, &o_uint16_l2);
	vector_primitive_xor_uint32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);
	vector_primitive_xor_uint64l2(&a_uint64_l2, &b_uint64_l2, &o_uint64_l2);

	vector_primitive_xor_uint8l4(&a_uint8_l4, &b_uint8_l4, &o_uint8_l4);
	vector_primitive_xor_uint16l4(&a_uint16_l4, &b_uint16_l4, &o_uint16_l4);
	vector_primitive_xor_uint32l4(&a_uint32_l4, &b_uint32_l4, &o_uint32_l4);
	vector_primitive_xor_uint64l4(&a_uint64_l4, &b_uint64_l4, &o_uint64_l4);

	vector_primitive_xor_uint8l8(&a_uint8_l8, &b_uint8_l8, &o_uint8_l8);
	vector_primitive_xor_uint16l8(&a_uint16_l8, &b_uint16_l8, &o_uint16_l8);
	vector_primitive_xor_uint32l8(&a_uint32_l8, &b_uint32_l8, &o_uint32_l8);
	vector_primitive_xor_uint64l8(&a_uint64_l8, &b_uint64_l8, &o_uint64_l8);

	vector_primitive_xor_uint8l16(&a_uint8_l16, &b_uint8_l16, &o_uint8_l16);
	vector_primitive_xor_uint16l16(&a_uint16_l16, &b_uint16_l16, &o_uint16_l16);
	vector_primitive_xor_uint32l16(&a_uint32_l16, &b_uint32_l16, &o_uint32_l16);
	vector_primitive_xor_uint64l16(&a_uint64_l16, &b_uint64_l16, &o_uint64_l16);

	vector_primitive_xor_uint8l32(&a_uint8_l32, &b_uint8_l32, &o_uint8_l32);
	vector_primitive_xor_uint16l32(&a_uint16_l32, &b_uint16_l32, &o_uint16_l32);
	vector_primitive_xor_uint32l32(&a_uint32_l32, &b_uint32_l32, &o_uint32_l32);
	vector_primitive_xor_uint64l32(&a_uint64_l32, &b_uint64_l32, &o_uint64_l32);

	vector_primitive_xor_uint8l64(&a_uint8_l64, &b_uint8_l64, &o_uint8_l64);
	vector_primitive_xor_uint16l64(&a_uint16_l64, &b_uint16_l64, &o_uint16_l64);
	vector_primitive_xor_uint32l64(&a_uint32_l64, &b_uint32_l64, &o_uint32_l64);
	vector_primitive_xor_uint64l64(&a_uint64_l64, &b_uint64_l64, &o_uint64_l64);

	vector_primitive_xor_uint8l128(&a_uint8_l128, &b_uint8_l128, &o_uint8_l128);
	vector_primitive_xor_uint16l128(&a_uint16_l128, &b_uint16_l128, &o_uint16_l128);
	vector_primitive_xor_uint32l128(&a_uint32_l128, &b_uint32_l128, &o_uint32_l128);

	vector_primitive_xor_uint8l256(&a_uint8_l256, &b_uint8_l256, &o_uint8_l256);
	vector_primitive_xor_uint16l256(&a_uint16_l256, &b_uint16_l256, &o_uint16_l256);

	vector_primitive_xor_uint8l512(&a_uint8_l512, &b_uint8_l512, &o_uint8_l512);

	vector_primitive_xor_int8l2(&a_int8_l2, &b_int8_l2, &o_int8_l2);
	vector_primitive_xor_int16l2(&a_int16_l2, &b_int16_l2, &o_int16_l2);
	vector_primitive_xor_int32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	vector_primitive_xor_int64l2(&a_int64_l2, &b_int64_l2, &o_int64_l2);

	vector_primitive_xor_int8l4(&a_int8_l4, &b_int8_l4, &o_int8_l4);
	vector_primitive_xor_int16l4(&a_int16_l4, &b_int16_l4, &o_int16_l4);
	vector_primitive_xor_int32l4(&a_int32_l4, &b_int32_l4, &o_int32_l4);
	vector_primitive_xor_int64l4(&a_int64_l4, &b_int64_l4, &o_int64_l4);

	vector_primitive_xor_int8l8(&a_int8_l8, &b_int8_l8, &o_int8_l8);
	vector_primitive_xor_int16l8(&a_int16_l8, &b_int16_l8, &o_int16_l8);
	vector_primitive_xor_int32l8(&a_int32_l8, &b_int32_l8, &o_int32_l8);
	vector_primitive_xor_int64l8(&a_int64_l8, &b_int64_l8, &o_int64_l8);

	vector_primitive_xor_int8l16(&a_int8_l16, &b_int8_l16, &o_int8_l16);
	vector_primitive_xor_int16l16(&a_int16_l16, &b_int16_l16, &o_int16_l16);
	vector_primitive_xor_int32l16(&a_int32_l16, &b_int32_l16, &o_int32_l16);
	vector_primitive_xor_int64l16(&a_int64_l16, &b_int64_l16, &o_int64_l16);

	vector_primitive_xor_int8l32(&a_int8_l32, &b_int8_l32, &o_int8_l32);
	vector_primitive_xor_int16l32(&a_int16_l32, &b_int16_l32, &o_int16_l32);
	vector_primitive_xor_int32l32(&a_int32_l32, &b_int32_l32, &o_int32_l32);
	vector_primitive_xor_int64l32(&a_int64_l32, &b_int64_l32, &o_int64_l32);

	vector_primitive_xor_int8l64(&a_int8_l64, &b_int8_l64, &o_int8_l64);
	vector_primitive_xor_int16l64(&a_int16_l64, &b_int16_l64, &o_int16_l64);
	vector_primitive_xor_int32l64(&a_int32_l64, &b_int32_l64, &o_int32_l64);
	vector_primitive_xor_int64l64(&a_int64_l64, &b_int64_l64, &o_int64_l64);

	vector_primitive_xor_int8l128(&a_int8_l128, &b_int8_l128, &o_int8_l128);
	vector_primitive_xor_int16l128(&a_int16_l128, &b_int16_l128, &o_int16_l128);
	vector_primitive_xor_int32l128(&a_int32_l128, &b_int32_l128, &o_int32_l128);

	vector_primitive_xor_int8l256(&a_int8_l256, &b_int8_l256, &o_int8_l256);
	vector_primitive_xor_int16l256(&a_int16_l256, &b_int16_l256, &o_int16_l256);

	vector_primitive_xor_int8l512(&a_int8_l512, &b_int8_l512, &o_int8_l512);

#define TEST_VECTOR_XOR(type,length,tag) \
	for_each_vector_element(a_ ## type ## _l ## length,type ## _t,index) { \
		const type ## _t tmp = (a_ ## type ## _l ## length.tag[index]) ^ (b_ ## type ## _l ## length.tag[index]); \
		fprintf(stdout, "%s: [%u]: XOR(%ll" # tag ", %ll" # tag ") = %ll" # tag ". (%ll" # tag ")\n", \
			# type, index, a_ ## type ## _l ## length.tag[index], \
			b_ ## type ## _l ## length.tag[index], o_ ## type ## _l ## length.tag[index], tmp); \
		assert ( o_ ## type ## _l ## length.tag[index] == tmp ); \
	}

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 16bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,2,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 32bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint16,2,u);
	TEST_VECTOR_XOR(uint8,4,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 64bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,8,u);
	TEST_VECTOR_XOR(uint16,4,u);
	TEST_VECTOR_XOR(uint32,2,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 128bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,16,u);
	TEST_VECTOR_XOR(uint16,8,u);
	TEST_VECTOR_XOR(uint32,4,u);
	TEST_VECTOR_XOR(uint64,2,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 256bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,32,u);
	TEST_VECTOR_XOR(uint16,16,u);
	TEST_VECTOR_XOR(uint32,8,u);
	TEST_VECTOR_XOR(uint64,4,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 512bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,64,u);
	TEST_VECTOR_XOR(uint16,32,u);
	TEST_VECTOR_XOR(uint32,16,u);
	TEST_VECTOR_XOR(uint64,8,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 1024bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,128,u);
	TEST_VECTOR_XOR(uint16,64,u);
	TEST_VECTOR_XOR(uint32,32,u);
	TEST_VECTOR_XOR(uint64,16,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 2048bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,256,u);
	TEST_VECTOR_XOR(uint16,128,u);
	TEST_VECTOR_XOR(uint32,64,u);
	TEST_VECTOR_XOR(uint64,32,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 4096bit unsigned vector:\n");
	TEST_VECTOR_XOR(uint8,512,u);
	TEST_VECTOR_XOR(uint16,256,u);
	TEST_VECTOR_XOR(uint32,128,u);
	TEST_VECTOR_XOR(uint64,64,u);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 16bit signed:\n");
	TEST_VECTOR_XOR(int8,2,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 32bit signed:\n");
	TEST_VECTOR_XOR(int16,2,i);
	TEST_VECTOR_XOR(int8,4,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 64bit signed:\n");
	TEST_VECTOR_XOR(int8,8,i);
	TEST_VECTOR_XOR(int16,4,i);
	TEST_VECTOR_XOR(int32,2,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 128bit signed:\n");
	TEST_VECTOR_XOR(int8,16,i);
	TEST_VECTOR_XOR(int16,8,i);
	TEST_VECTOR_XOR(int32,4,i);
	TEST_VECTOR_XOR(int64,2,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 256bit signed:\n");
	TEST_VECTOR_XOR(int8,32,i);
	TEST_VECTOR_XOR(int16,16,i);
	TEST_VECTOR_XOR(int32,8,i);
	TEST_VECTOR_XOR(int64,4,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 512bit signed:\n");
	TEST_VECTOR_XOR(int8,64,i);
	TEST_VECTOR_XOR(int16,32,i);
	TEST_VECTOR_XOR(int32,16,i);
	TEST_VECTOR_XOR(int64,8,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 1024bit signed:\n");
	TEST_VECTOR_XOR(int8,128,i);
	TEST_VECTOR_XOR(int16,64,i);
	TEST_VECTOR_XOR(int32,32,i);
	TEST_VECTOR_XOR(int64,16,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 2048bit signed:\n");
	TEST_VECTOR_XOR(int8,256,i);
	TEST_VECTOR_XOR(int16,128,i);
	TEST_VECTOR_XOR(int32,64,i);
	TEST_VECTOR_XOR(int64,32,i);

	fprintf(stdout, "vector bitwise XOR'ing (^) results for 4096bit signed:\n");
	TEST_VECTOR_XOR(int8,512,i);
	TEST_VECTOR_XOR(int16,256,i);
	TEST_VECTOR_XOR(int32,128,i);
	TEST_VECTOR_XOR(int64,64,i);

	xorvc(&a_char_l2, &b_char_l2, &o_char_l2);
	xorvuc(&a_uchar_l2, &b_uchar_l2, &o_uchar_l2);

	xorvs(&a_short_l2, &b_short_l2, &o_short_l2);
	xorvus(&a_ushort_l2, &b_ushort_l2, &o_ushort_l2);

	xorvi(&a_int_l2, &b_int_l2, &o_int_l2);
	xorvui(&a_uint_l2, &b_uint_l2, &o_uint_l2);

	xorvl(&a_long_l2, &b_long_l2, &o_long_l2);
	xorvul(&a_ulong_l2, &b_ulong_l2, &o_ulong_l2);

	fprintf(stdout, "_________________________________________________________\n");

	andv_s32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	andv_u32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);

	assert ( o_int32_l2.i[0] == (a_int32_l2.i[0] & b_int32_l2.i[0]) );
	assert ( o_uint32_l2.u[0] == (a_uint32_l2.u[0] & b_uint32_l2.u[0]) );

	orv_s32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	orv_u32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);

	assert ( o_int32_l2.i[0] == (a_int32_l2.i[0] | b_int32_l2.i[0]) );
	assert ( o_uint32_l2.u[0] == (a_uint32_l2.u[0] | b_uint32_l2.u[0]) );

	notv_s32l2(&a_int32_l2, &o_int32_l2);
	notv_u32l2(&a_uint32_l2, &o_uint32_l2);

	assert ( o_int32_l2.i[0] == ~a_int32_l2.i[0] );
	assert ( o_uint32_l2.u[0] == ~a_uint32_l2.u[0] );

	xorv_s32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	xorv_u32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);

	assert ( o_int32_l2.i[0] == (a_int32_l2.i[0] ^ b_int32_l2.i[0]) );
	assert ( o_uint32_l2.u[0] == (a_uint32_l2.u[0] ^ b_uint32_l2.u[0]) );

	fprintf(stdout, "_________________________________________________________\n");

	return 0;
}
