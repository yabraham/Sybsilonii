#define SYSTEM_VECTOR_PRIMITIVES_WIDTH 128
#include <stdlib.h>
#include <stdio.h>
#include <types.h>
#include <vectorization/vector_types.h>
#include <vectorization/primitives/logical/vector_primitives_max.h>
#include <vectorization/primitives/logical/vector_primitives_min.h>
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
	fprintf(stdout, " Vectorized max(x,y):\n\n");

	vector_primitive_max_uint8l2(&a_uint8_l2, &b_uint8_l2, &o_uint8_l2);
	vector_primitive_max_uint16l2(&a_uint16_l2, &b_uint16_l2, &o_uint16_l2);
	vector_primitive_max_uint32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);
	vector_primitive_max_uint64l2(&a_uint64_l2, &b_uint64_l2, &o_uint64_l2);

	vector_primitive_max_uint8l4(&a_uint8_l4, &b_uint8_l4, &o_uint8_l4);
	vector_primitive_max_uint16l4(&a_uint16_l4, &b_uint16_l4, &o_uint16_l4);
	vector_primitive_max_uint32l4(&a_uint32_l4, &b_uint32_l4, &o_uint32_l4);
	vector_primitive_max_uint64l4(&a_uint64_l4, &b_uint64_l4, &o_uint64_l4);

	vector_primitive_max_uint8l8(&a_uint8_l8, &b_uint8_l8, &o_uint8_l8);
	vector_primitive_max_uint16l8(&a_uint16_l8, &b_uint16_l8, &o_uint16_l8);
	vector_primitive_max_uint32l8(&a_uint32_l8, &b_uint32_l8, &o_uint32_l8);
	vector_primitive_max_uint64l8(&a_uint64_l8, &b_uint64_l8, &o_uint64_l8);

	vector_primitive_max_uint8l16(&a_uint8_l16, &b_uint8_l16, &o_uint8_l16);
	vector_primitive_max_uint16l16(&a_uint16_l16, &b_uint16_l16, &o_uint16_l16);
	vector_primitive_max_uint32l16(&a_uint32_l16, &b_uint32_l16, &o_uint32_l16);
	vector_primitive_max_uint64l16(&a_uint64_l16, &b_uint64_l16, &o_uint64_l16);

	vector_primitive_max_uint8l32(&a_uint8_l32, &b_uint8_l32, &o_uint8_l32);
	vector_primitive_max_uint16l32(&a_uint16_l32, &b_uint16_l32, &o_uint16_l32);
	vector_primitive_max_uint32l32(&a_uint32_l32, &b_uint32_l32, &o_uint32_l32);
	vector_primitive_max_uint64l32(&a_uint64_l32, &b_uint64_l32, &o_uint64_l32);

	vector_primitive_max_uint8l64(&a_uint8_l64, &b_uint8_l64, &o_uint8_l64);
	vector_primitive_max_uint16l64(&a_uint16_l64, &b_uint16_l64, &o_uint16_l64);
	vector_primitive_max_uint32l64(&a_uint32_l64, &b_uint32_l64, &o_uint32_l64);
	vector_primitive_max_uint64l64(&a_uint64_l64, &b_uint64_l64, &o_uint64_l64);

	vector_primitive_max_uint8l128(&a_uint8_l128, &b_uint8_l128, &o_uint8_l128);
	vector_primitive_max_uint16l128(&a_uint16_l128, &b_uint16_l128, &o_uint16_l128);
	vector_primitive_max_uint32l128(&a_uint32_l128, &b_uint32_l128, &o_uint32_l128);

	vector_primitive_max_uint8l256(&a_uint8_l256, &b_uint8_l256, &o_uint8_l256);
	vector_primitive_max_uint16l256(&a_uint16_l256, &b_uint16_l256, &o_uint16_l256);

	vector_primitive_max_uint8l512(&a_uint8_l512, &b_uint8_l512, &o_uint8_l512);

	vector_primitive_max_int8l2(&a_int8_l2, &b_int8_l2, &o_int8_l2);
	vector_primitive_max_int16l2(&a_int16_l2, &b_int16_l2, &o_int16_l2);
	vector_primitive_max_int32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	vector_primitive_max_int64l2(&a_int64_l2, &b_int64_l2, &o_int64_l2);

	vector_primitive_max_int8l4(&a_int8_l4, &b_int8_l4, &o_int8_l4);
	vector_primitive_max_int16l4(&a_int16_l4, &b_int16_l4, &o_int16_l4);
	vector_primitive_max_int32l4(&a_int32_l4, &b_int32_l4, &o_int32_l4);
	vector_primitive_max_int64l4(&a_int64_l4, &b_int64_l4, &o_int64_l4);

	vector_primitive_max_int8l8(&a_int8_l8, &b_int8_l8, &o_int8_l8);
	vector_primitive_max_int16l8(&a_int16_l8, &b_int16_l8, &o_int16_l8);
	vector_primitive_max_int32l8(&a_int32_l8, &b_int32_l8, &o_int32_l8);
	vector_primitive_max_int64l8(&a_int64_l8, &b_int64_l8, &o_int64_l8);

	vector_primitive_max_int8l16(&a_int8_l16, &b_int8_l16, &o_int8_l16);
	vector_primitive_max_int16l16(&a_int16_l16, &b_int16_l16, &o_int16_l16);
	vector_primitive_max_int32l16(&a_int32_l16, &b_int32_l16, &o_int32_l16);
	vector_primitive_max_int64l16(&a_int64_l16, &b_int64_l16, &o_int64_l16);

	vector_primitive_max_int8l32(&a_int8_l32, &b_int8_l32, &o_int8_l32);
	vector_primitive_max_int16l32(&a_int16_l32, &b_int16_l32, &o_int16_l32);
	vector_primitive_max_int32l32(&a_int32_l32, &b_int32_l32, &o_int32_l32);
	vector_primitive_max_int64l32(&a_int64_l32, &b_int64_l32, &o_int64_l32);

	vector_primitive_max_int8l64(&a_int8_l64, &b_int8_l64, &o_int8_l64);
	vector_primitive_max_int16l64(&a_int16_l64, &b_int16_l64, &o_int16_l64);
	vector_primitive_max_int32l64(&a_int32_l64, &b_int32_l64, &o_int32_l64);
	vector_primitive_max_int64l64(&a_int64_l64, &b_int64_l64, &o_int64_l64);

	vector_primitive_max_int8l128(&a_int8_l128, &b_int8_l128, &o_int8_l128);
	vector_primitive_max_int16l128(&a_int16_l128, &b_int16_l128, &o_int16_l128);
	vector_primitive_max_int32l128(&a_int32_l128, &b_int32_l128, &o_int32_l128);

	vector_primitive_max_int8l256(&a_int8_l256, &b_int8_l256, &o_int8_l256);
	vector_primitive_max_int16l256(&a_int16_l256, &b_int16_l256, &o_int16_l256);

	vector_primitive_max_int8l512(&a_int8_l512, &b_int8_l512, &o_int8_l512);

#define TEST_VECTOR_MAX(type,length,tag) \
	for_each_vector_element(a_ ## type ## _l ## length,type ## _t,index) { \
		const type ## _t tmp = max(a_ ## type ## _l ## length.tag[index], b_ ## type ## _l ## length.tag[index]); \
		fprintf(stdout, "%s: [%u]: max(%ll" # tag ", %ll" # tag ") = %ll" # tag ". (%ll" # tag ").\n", \
			# type, index, a_ ## type ## _l ## length.tag[index], \
			b_ ## type ## _l ## length.tag[index], o_ ## type ## _l ## length.tag[index], tmp); \
		assert ( o_ ## type ## _l ## length.tag[index] == tmp ); \
	}

	fprintf(stdout, "vector max(x,y) results for 16bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,2,u);

	fprintf(stdout, "vector max(x,y) results for 32bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint16,2,u);
	TEST_VECTOR_MAX(uint8,4,u);

	fprintf(stdout, "vector max(x,y) results for 64bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,8,u);
	TEST_VECTOR_MAX(uint16,4,u);
	TEST_VECTOR_MAX(uint32,2,u);

	fprintf(stdout, "vector max(x,y) results for 128bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,16,u);
	TEST_VECTOR_MAX(uint16,8,u);
	TEST_VECTOR_MAX(uint32,4,u);
	TEST_VECTOR_MAX(uint64,2,u);

	fprintf(stdout, "vector max(x,y) results for 256bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,32,u);
	TEST_VECTOR_MAX(uint16,16,u);
	TEST_VECTOR_MAX(uint32,8,u);
	TEST_VECTOR_MAX(uint64,4,u);

	fprintf(stdout, "vector max(x,y) results for 512bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,64,u);
	TEST_VECTOR_MAX(uint16,32,u);
	TEST_VECTOR_MAX(uint32,16,u);
	TEST_VECTOR_MAX(uint64,8,u);

	fprintf(stdout, "vector max(x,y) results for 1024bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,128,u);
	TEST_VECTOR_MAX(uint16,64,u);
	TEST_VECTOR_MAX(uint32,32,u);
	TEST_VECTOR_MAX(uint64,16,u);

	fprintf(stdout, "vector max(x,y) results for 2048bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,256,u);
	TEST_VECTOR_MAX(uint16,128,u);
	TEST_VECTOR_MAX(uint32,64,u);
	TEST_VECTOR_MAX(uint64,32,u);

	fprintf(stdout, "vector max(x,y) results for 4096bit unsigned vector:\n");
	TEST_VECTOR_MAX(uint8,512,u);
	TEST_VECTOR_MAX(uint16,256,u);
	TEST_VECTOR_MAX(uint32,128,u);
	TEST_VECTOR_MAX(uint64,64,u);

	fprintf(stdout, "vector max(x,y) results for 16bit signed:\n");
	TEST_VECTOR_MAX(int8,2,i);

	fprintf(stdout, "vector max(x,y) results for 32bit signed:\n");
	TEST_VECTOR_MAX(int16,2,i);
	TEST_VECTOR_MAX(int8,4,i);

	fprintf(stdout, "vector max(x,y) results for 64bit signed:\n");
	TEST_VECTOR_MAX(int8,8,i);
	TEST_VECTOR_MAX(int16,4,i);
	TEST_VECTOR_MAX(int32,2,i);

	fprintf(stdout, "vector max(x,y) results for 128bit signed:\n");
	TEST_VECTOR_MAX(int8,16,i);
	TEST_VECTOR_MAX(int16,8,i);
	TEST_VECTOR_MAX(int32,4,i);
	TEST_VECTOR_MAX(int64,2,i);

	fprintf(stdout, "vector max(x,y) results for 256bit signed:\n");
	TEST_VECTOR_MAX(int8,32,i);
	TEST_VECTOR_MAX(int16,16,i);
	TEST_VECTOR_MAX(int32,8,i);
	TEST_VECTOR_MAX(int64,4,i);

	fprintf(stdout, "vector max(x,y) results for 512bit signed:\n");
	TEST_VECTOR_MAX(int8,64,i);
	TEST_VECTOR_MAX(int16,32,i);
	TEST_VECTOR_MAX(int32,16,i);
	TEST_VECTOR_MAX(int64,8,i);

	fprintf(stdout, "vector max(x,y) results for 1024bit signed:\n");
	TEST_VECTOR_MAX(int8,128,i);
	TEST_VECTOR_MAX(int16,64,i);
	TEST_VECTOR_MAX(int32,32,i);
	TEST_VECTOR_MAX(int64,16,i);

	fprintf(stdout, "vector max(x,y) results for 2048bit signed:\n");
	TEST_VECTOR_MAX(int8,256,i);
	TEST_VECTOR_MAX(int16,128,i);
	TEST_VECTOR_MAX(int32,64,i);
	TEST_VECTOR_MAX(int64,32,i);

	fprintf(stdout, "vector max(x,y) results for 4096bit signed:\n");
	TEST_VECTOR_MAX(int8,512,i);
	TEST_VECTOR_MAX(int16,256,i);
	TEST_VECTOR_MAX(int32,128,i);
	TEST_VECTOR_MAX(int64,64,i);

	/* ---------------------------------------------------------------- */

	fprintf(stdout, "\n_________________________________________________________\n");
	fprintf(stdout, " Vectorized min(x,y):\n\n");

	vector_primitive_min_uint8l2(&a_uint8_l2, &b_uint8_l2, &o_uint8_l2);
	vector_primitive_min_uint16l2(&a_uint16_l2, &b_uint16_l2, &o_uint16_l2);
	vector_primitive_min_uint32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);
	vector_primitive_min_uint64l2(&a_uint64_l2, &b_uint64_l2, &o_uint64_l2);

	vector_primitive_min_uint8l4(&a_uint8_l4, &b_uint8_l4, &o_uint8_l4);
	vector_primitive_min_uint16l4(&a_uint16_l4, &b_uint16_l4, &o_uint16_l4);
	vector_primitive_min_uint32l4(&a_uint32_l4, &b_uint32_l4, &o_uint32_l4);
	vector_primitive_min_uint64l4(&a_uint64_l4, &b_uint64_l4, &o_uint64_l4);

	vector_primitive_min_uint8l8(&a_uint8_l8, &b_uint8_l8, &o_uint8_l8);
	vector_primitive_min_uint16l8(&a_uint16_l8, &b_uint16_l8, &o_uint16_l8);
	vector_primitive_min_uint32l8(&a_uint32_l8, &b_uint32_l8, &o_uint32_l8);
	vector_primitive_min_uint64l8(&a_uint64_l8, &b_uint64_l8, &o_uint64_l8);

	vector_primitive_min_uint8l16(&a_uint8_l16, &b_uint8_l16, &o_uint8_l16);
	vector_primitive_min_uint16l16(&a_uint16_l16, &b_uint16_l16, &o_uint16_l16);
	vector_primitive_min_uint32l16(&a_uint32_l16, &b_uint32_l16, &o_uint32_l16);
	vector_primitive_min_uint64l16(&a_uint64_l16, &b_uint64_l16, &o_uint64_l16);

	vector_primitive_min_uint8l32(&a_uint8_l32, &b_uint8_l32, &o_uint8_l32);
	vector_primitive_min_uint16l32(&a_uint16_l32, &b_uint16_l32, &o_uint16_l32);
	vector_primitive_min_uint32l32(&a_uint32_l32, &b_uint32_l32, &o_uint32_l32);
	vector_primitive_min_uint64l32(&a_uint64_l32, &b_uint64_l32, &o_uint64_l32);

	vector_primitive_min_uint8l64(&a_uint8_l64, &b_uint8_l64, &o_uint8_l64);
	vector_primitive_min_uint16l64(&a_uint16_l64, &b_uint16_l64, &o_uint16_l64);
	vector_primitive_min_uint32l64(&a_uint32_l64, &b_uint32_l64, &o_uint32_l64);
	vector_primitive_min_uint64l64(&a_uint64_l64, &b_uint64_l64, &o_uint64_l64);

	vector_primitive_min_uint8l128(&a_uint8_l128, &b_uint8_l128, &o_uint8_l128);
	vector_primitive_min_uint16l128(&a_uint16_l128, &b_uint16_l128, &o_uint16_l128);
	vector_primitive_min_uint32l128(&a_uint32_l128, &b_uint32_l128, &o_uint32_l128);

	vector_primitive_min_uint8l256(&a_uint8_l256, &b_uint8_l256, &o_uint8_l256);
	vector_primitive_min_uint16l256(&a_uint16_l256, &b_uint16_l256, &o_uint16_l256);

	vector_primitive_min_uint8l512(&a_uint8_l512, &b_uint8_l512, &o_uint8_l512);

	vector_primitive_min_int8l2(&a_int8_l2, &b_int8_l2, &o_int8_l2);
	vector_primitive_min_int16l2(&a_int16_l2, &b_int16_l2, &o_int16_l2);
	vector_primitive_min_int32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	vector_primitive_min_int64l2(&a_int64_l2, &b_int64_l2, &o_int64_l2);

	vector_primitive_min_int8l4(&a_int8_l4, &b_int8_l4, &o_int8_l4);
	vector_primitive_min_int16l4(&a_int16_l4, &b_int16_l4, &o_int16_l4);
	vector_primitive_min_int32l4(&a_int32_l4, &b_int32_l4, &o_int32_l4);
	vector_primitive_min_int64l4(&a_int64_l4, &b_int64_l4, &o_int64_l4);

	vector_primitive_min_int8l8(&a_int8_l8, &b_int8_l8, &o_int8_l8);
	vector_primitive_min_int16l8(&a_int16_l8, &b_int16_l8, &o_int16_l8);
	vector_primitive_min_int32l8(&a_int32_l8, &b_int32_l8, &o_int32_l8);
	vector_primitive_min_int64l8(&a_int64_l8, &b_int64_l8, &o_int64_l8);

	vector_primitive_min_int8l16(&a_int8_l16, &b_int8_l16, &o_int8_l16);
	vector_primitive_min_int16l16(&a_int16_l16, &b_int16_l16, &o_int16_l16);
	vector_primitive_min_int32l16(&a_int32_l16, &b_int32_l16, &o_int32_l16);
	vector_primitive_min_int64l16(&a_int64_l16, &b_int64_l16, &o_int64_l16);

	vector_primitive_min_int8l32(&a_int8_l32, &b_int8_l32, &o_int8_l32);
	vector_primitive_min_int16l32(&a_int16_l32, &b_int16_l32, &o_int16_l32);
	vector_primitive_min_int32l32(&a_int32_l32, &b_int32_l32, &o_int32_l32);
	vector_primitive_min_int64l32(&a_int64_l32, &b_int64_l32, &o_int64_l32);

	vector_primitive_min_int8l64(&a_int8_l64, &b_int8_l64, &o_int8_l64);
	vector_primitive_min_int16l64(&a_int16_l64, &b_int16_l64, &o_int16_l64);
	vector_primitive_min_int32l64(&a_int32_l64, &b_int32_l64, &o_int32_l64);
	vector_primitive_min_int64l64(&a_int64_l64, &b_int64_l64, &o_int64_l64);

	vector_primitive_min_int8l128(&a_int8_l128, &b_int8_l128, &o_int8_l128);
	vector_primitive_min_int16l128(&a_int16_l128, &b_int16_l128, &o_int16_l128);
	vector_primitive_min_int32l128(&a_int32_l128, &b_int32_l128, &o_int32_l128);

	vector_primitive_min_int8l256(&a_int8_l256, &b_int8_l256, &o_int8_l256);
	vector_primitive_min_int16l256(&a_int16_l256, &b_int16_l256, &o_int16_l256);

	vector_primitive_min_int8l512(&a_int8_l512, &b_int8_l512, &o_int8_l512);

#define TEST_VECTOR_MIN(type,length,tag) \
	for_each_vector_element(a_ ## type ## _l ## length,type ## _t,index) { \
		const type ## _t tmp = min(a_ ## type ## _l ## length.tag[index], b_ ## type ## _l ## length.tag[index]); \
		fprintf(stdout, "%s: [%u]: min(%ll" # tag ", %ll" # tag ") = %ll" # tag ". (%ll" # tag ") \n", \
			# type, index, a_ ## type ## _l ## length.tag[index], \
			b_ ## type ## _l ## length.tag[index], o_ ## type ## _l ## length.tag[index], tmp); \
		assert ( o_ ## type ## _l ## length.tag[index] == tmp ); \
	}

	fprintf(stdout, "vector min(x,y) results for 16bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,2,u);

	fprintf(stdout, "vector min(x,y) results for 32bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint16,2,u);
	TEST_VECTOR_MIN(uint8,4,u);

	fprintf(stdout, "vector min(x,y) results for 64bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,8,u);
	TEST_VECTOR_MIN(uint16,4,u);
	TEST_VECTOR_MIN(uint32,2,u);

	fprintf(stdout, "vector min(x,y) results for 128bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,16,u);
	TEST_VECTOR_MIN(uint16,8,u);
	TEST_VECTOR_MIN(uint32,4,u);
	TEST_VECTOR_MIN(uint64,2,u);

	fprintf(stdout, "vector min(x,y) results for 256bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,32,u);
	TEST_VECTOR_MIN(uint16,16,u);
	TEST_VECTOR_MIN(uint32,8,u);
	TEST_VECTOR_MIN(uint64,4,u);

	fprintf(stdout, "vector min(x,y) results for 512bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,64,u);
	TEST_VECTOR_MIN(uint16,32,u);
	TEST_VECTOR_MIN(uint32,16,u);
	TEST_VECTOR_MIN(uint64,8,u);

	fprintf(stdout, "vector min(x,y) results for 1024bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,128,u);
	TEST_VECTOR_MIN(uint16,64,u);
	TEST_VECTOR_MIN(uint32,32,u);
	TEST_VECTOR_MIN(uint64,16,u);

	fprintf(stdout, "vector min(x,y) results for 2048bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,256,u);
	TEST_VECTOR_MIN(uint16,128,u);
	TEST_VECTOR_MIN(uint32,64,u);
	TEST_VECTOR_MIN(uint64,32,u);

	fprintf(stdout, "vector min(x,y) results for 4096bit unsigned vector:\n");
	TEST_VECTOR_MIN(uint8,512,u);
	TEST_VECTOR_MIN(uint16,256,u);
	TEST_VECTOR_MIN(uint32,128,u);
	TEST_VECTOR_MIN(uint64,64,u);

	fprintf(stdout, "vector min(x,y) results for 16bit signed:\n");
	TEST_VECTOR_MIN(int8,2,i);

	fprintf(stdout, "vector min(x,y) results for 32bit signed:\n");
	TEST_VECTOR_MIN(int16,2,i);
	TEST_VECTOR_MIN(int8,4,i);

	fprintf(stdout, "vector min(x,y) results for 64bit signed:\n");
	TEST_VECTOR_MIN(int8,8,i);
	TEST_VECTOR_MIN(int16,4,i);
	TEST_VECTOR_MIN(int32,2,i);

	fprintf(stdout, "vector min(x,y) results for 128bit signed:\n");
	TEST_VECTOR_MIN(int8,16,i);
	TEST_VECTOR_MIN(int16,8,i);
	TEST_VECTOR_MIN(int32,4,i);
	TEST_VECTOR_MIN(int64,2,i);

	fprintf(stdout, "vector min(x,y) results for 256bit signed:\n");
	TEST_VECTOR_MIN(int8,32,i);
	TEST_VECTOR_MIN(int16,16,i);
	TEST_VECTOR_MIN(int32,8,i);
	TEST_VECTOR_MIN(int64,4,i);

	fprintf(stdout, "vector min(x,y) results for 512bit signed:\n");
	TEST_VECTOR_MIN(int8,64,i);
	TEST_VECTOR_MIN(int16,32,i);
	TEST_VECTOR_MIN(int32,16,i);
	TEST_VECTOR_MIN(int64,8,i);

	fprintf(stdout, "vector min(x,y) results for 1024bit signed:\n");
	TEST_VECTOR_MIN(int8,128,i);
	TEST_VECTOR_MIN(int16,64,i);
	TEST_VECTOR_MIN(int32,32,i);
	TEST_VECTOR_MIN(int64,16,i);

	fprintf(stdout, "vector min(x,y) results for 2048bit signed:\n");
	TEST_VECTOR_MIN(int8,256,i);
	TEST_VECTOR_MIN(int16,128,i);
	TEST_VECTOR_MIN(int32,64,i);
	TEST_VECTOR_MIN(int64,32,i);

	fprintf(stdout, "vector min(x,y) results for 4096bit signed:\n");
	TEST_VECTOR_MIN(int8,512,i);
	TEST_VECTOR_MIN(int16,256,i);
	TEST_VECTOR_MIN(int32,128,i);
	TEST_VECTOR_MIN(int64,64,i);

	fprintf(stdout, "_________________________________________________________\n");

	maxv_s32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	maxv_u32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);

	assert ( o_int32_l2.i[0] == maxl(a_int32_l2.i[0], b_int32_l2.i[0]) );
	assert ( o_uint32_l2.u[0] == maxul(a_uint32_l2.u[0], b_uint32_l2.u[0]) );

	minv_s32l2(&a_int32_l2, &b_int32_l2, &o_int32_l2);
	minv_u32l2(&a_uint32_l2, &b_uint32_l2, &o_uint32_l2);

	assert ( o_int32_l2.i[0] == minl(a_int32_l2.i[0], b_int32_l2.i[0]) );
	assert ( o_uint32_l2.u[0] == minul(a_uint32_l2.u[0], b_uint32_l2.u[0]) );

	fprintf(stdout, "_________________________________________________________\n");

	return 0;
}
