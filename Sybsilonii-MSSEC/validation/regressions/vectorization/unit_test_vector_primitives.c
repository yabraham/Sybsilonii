#include <stdlib.h>
#include <stdio.h>
#include <types.h>
#include <vectorization/vector_types.h>
#include <vectorization/vector_primitives.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	extern long int lrand48(void);
	extern void srand48(long int seedval);

	srand48(909909);
#if 0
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
		a_uint8_l128.u[i] = lrand48();
		b_uint8_l128.u[i] = lrand48();
		a_uint16_l128.u[i] = lrand48();
		b_uint16_l128.u[i] = lrand48();
		a_uint32_l128.u[i] = lrand48();
		b_uint32_l128.u[i] = lrand48();
	}
	for ( int i = 0; i < 256; ++i ) {
		a_uint8_l256.u[i] = lrand48();
		b_uint8_l256.u[i] = lrand48();
		a_uint16_l256.u[i] = lrand48();
		b_uint16_l256.u[i] = lrand48();
	}
#endif

	fprintf(stdout, "_________________________________________________________\n");

	return 0;
}
