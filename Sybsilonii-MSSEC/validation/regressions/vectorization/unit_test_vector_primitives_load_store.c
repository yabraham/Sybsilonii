#include <stdlib.h>
#include <stdio.h>
#include <types.h>
#include <strings.h>
#include <vectorization/vector_types.h>
#include <vectorization/primitives/vector_primitives_load.h>
#include <vectorization/primitives/vector_primitives_store.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	extern long int lrand48(void);
	extern void srand48(long int seedval);

	srand48(909909);

	vector_typename(uint8,2) a_uint8_l2;
	vector_typename(uint16,2) a_uint16_l2;
	vector_typename(uint32,2) a_uint32_l2;
	vector_typename(uint64,2) a_uint64_l2;

	vector_typename(uint8,2) o_uint8_l2 = { { 0 } };
	vector_typename(uint16,2) o_uint16_l2 = { { 0 } };
	vector_typename(uint32,2) o_uint32_l2 = { { 0 } };
	vector_typename(uint64,2) o_uint64_l2 = { { 0 } };

	vector_typename(uint8,4) a_uint8_l4;
	vector_typename(uint16,4) a_uint16_l4;
	vector_typename(uint32,4) a_uint32_l4;
	vector_typename(uint64,4) a_uint64_l4;

	vector_typename(uint8,4) o_uint8_l4 = { { 0 } };
	vector_typename(uint16,4) o_uint16_l4 = { { 0 } };
	vector_typename(uint32,4) o_uint32_l4 = { { 0 } };
	vector_typename(uint64,4) o_uint64_l4 = { { 0 } };

	vector_typename(uint8,8) a_uint8_l8;
	vector_typename(uint16,8) a_uint16_l8;
	vector_typename(uint32,8) a_uint32_l8;
	vector_typename(uint64,8) a_uint64_l8;

	vector_typename(uint8,8) o_uint8_l8 = { { 0 } };
	vector_typename(uint16,8) o_uint16_l8 = { { 0 } };
	vector_typename(uint32,8) o_uint32_l8 = { { 0 } };
	vector_typename(uint64,8) o_uint64_l8 = { { 0 } };

	vector_typename(uint8,16) a_uint8_l16;
	vector_typename(uint16,16) a_uint16_l16;
	vector_typename(uint32,16) a_uint32_l16;
	vector_typename(uint64,16) a_uint64_l16;

	vector_typename(uint8,16) o_uint8_l16 = { { 0 } };
	vector_typename(uint16,16) o_uint16_l16 = { { 0 } };
	vector_typename(uint32,16) o_uint32_l16 = { { 0 } };
	vector_typename(uint64,16) o_uint64_l16 = { { 0 } };

	vector_typename(uint8,32) a_uint8_l32;
	vector_typename(uint16,32) a_uint16_l32;
	vector_typename(uint32,32) a_uint32_l32;
	vector_typename(uint64,32) a_uint64_l32;

	vector_typename(uint8,32) o_uint8_l32 = { { 0 } };
	vector_typename(uint16,32) o_uint16_l32 = { { 0 } };
	vector_typename(uint32,32) o_uint32_l32 = { { 0 } };
	vector_typename(uint64,32) o_uint64_l32 = { { 0 } };

	vector_typename(uint8,64) a_uint8_l64;
	vector_typename(uint16,64) a_uint16_l64;
	vector_typename(uint32,64) a_uint32_l64;
	vector_typename(uint64,64) a_uint64_l64;

	vector_typename(uint8,64) o_uint8_l64 = { { 0 } };
	vector_typename(uint16,64) o_uint16_l64 = { { 0 } };
	vector_typename(uint32,64) o_uint32_l64 = { { 0 } };
	vector_typename(uint64,64) o_uint64_l64 = { { 0 } };

	vector_typename(uint8,128) a_uint8_l128;
	vector_typename(uint16,128) a_uint16_l128;
	vector_typename(uint32,128) a_uint32_l128;

	vector_typename(uint8,128) o_uint8_l128 = { { 0 } };
	vector_typename(uint16,128) o_uint16_l128 = { { 0 } };
	vector_typename(uint32,128) o_uint32_l128 = { { 0 } };

	vector_typename(uint8,256) a_uint8_l256;
	vector_typename(uint16,256) a_uint16_l256;

	vector_typename(uint8,256) o_uint8_l256 = { { 0 } };
	vector_typename(uint16,256) o_uint16_l256 = { { 0 } };

	vector_typename(uint8,512) a_uint8_l512;

	vector_typename(uint8,512) o_uint8_l512 = { { 0 } };

	vector_typename(int8,2) a_int8_l2;
	vector_typename(int16,2) a_int16_l2;
	vector_typename(int32,2) a_int32_l2;
	vector_typename(int64,2) a_int64_l2;

	vector_typename(int8,2) o_int8_l2 = { { 0 } };
	vector_typename(int16,2) o_int16_l2 = { { 0 } };
	vector_typename(int32,2) o_int32_l2 = { { 0 } };
	vector_typename(int64,2) o_int64_l2 = { { 0 } };

	vector_typename(int8,4) a_int8_l4;
	vector_typename(int16,4) a_int16_l4;
	vector_typename(int32,4) a_int32_l4;
	vector_typename(int64,4) a_int64_l4;

	vector_typename(int8,4) o_int8_l4 = { { 0 } };
	vector_typename(int16,4) o_int16_l4 = { { 0 } };
	vector_typename(int32,4) o_int32_l4 = { { 0 } };
	vector_typename(int64,4) o_int64_l4 = { { 0 } };

	vector_typename(int8,8) a_int8_l8;
	vector_typename(int16,8) a_int16_l8;
	vector_typename(int32,8) a_int32_l8;
	vector_typename(int64,8) a_int64_l8;

	vector_typename(int8,8) o_int8_l8 = { { 0 } };
	vector_typename(int16,8) o_int16_l8 = { { 0 } };
	vector_typename(int32,8) o_int32_l8 = { { 0 } };
	vector_typename(int64,8) o_int64_l8 = { { 0 } };

	vector_typename(int8,16) a_int8_l16;
	vector_typename(int16,16) a_int16_l16;
	vector_typename(int32,16) a_int32_l16;
	vector_typename(int64,16) a_int64_l16;

	vector_typename(int8,16) o_int8_l16 = { { 0 } };
	vector_typename(int16,16) o_int16_l16 = { { 0 } };
	vector_typename(int32,16) o_int32_l16 = { { 0 } };
	vector_typename(int64,16) o_int64_l16 = { { 0 } };

	vector_typename(int8,32) a_int8_l32;
	vector_typename(int16,32) a_int16_l32;
	vector_typename(int32,32) a_int32_l32;
	vector_typename(int64,32) a_int64_l32;

	vector_typename(int8,32) o_int8_l32 = { { 0 } };
	vector_typename(int16,32) o_int16_l32 = { { 0 } };
	vector_typename(int32,32) o_int32_l32 = { { 0 } };
	vector_typename(int64,32) o_int64_l32 = { { 0 } };

	vector_typename(int8,64) a_int8_l64;
	vector_typename(int16,64) a_int16_l64;
	vector_typename(int32,64) a_int32_l64;
	vector_typename(int64,64) a_int64_l64;

	vector_typename(int8,64) o_int8_l64 = { { 0 } };
	vector_typename(int16,64) o_int16_l64 = { { 0 } };
	vector_typename(int32,64) o_int32_l64 = { { 0 } };
	vector_typename(int64,64) o_int64_l64 = { { 0 } };

	vector_typename(int8,128) a_int8_l128;
	vector_typename(int16,128) a_int16_l128;
	vector_typename(int32,128) a_int32_l128;

	vector_typename(int8,128) o_int8_l128 = { { 0 } };
	vector_typename(int16,128) o_int16_l128 = { { 0 } };
	vector_typename(int32,128) o_int32_l128 = { { 0 } };

	vector_typename(int8,256) a_int8_l256;
	vector_typename(int16,256) a_int16_l256;

	vector_typename(int8,256) o_int8_l256 = { { 0 } };
	vector_typename(int16,256) o_int16_l256 = { { 0 } };

	vector_typename(int8,512) a_int8_l512;

	vector_typename(int8,512) o_int8_l512 = { { 0 } };

	/* ---------------------------------------------------------------- */

	for ( int i = 0; i < 2; ++i ) {
		a_uint8_l2.u[i] = lrand48() + 1;
		a_uint16_l2.u[i] = lrand48() + 1;
		a_uint32_l2.u[i] = lrand48() + 1;
		a_uint64_l2.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 4; ++i ) {
		a_uint8_l4.u[i] = lrand48() + 1;
		a_uint16_l4.u[i] = lrand48() + 1;
		a_uint32_l4.u[i] = lrand48() + 1;
		a_uint64_l4.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 8; ++i ) {
		a_uint8_l8.u[i] = lrand48() + 1;
		a_uint16_l8.u[i] = lrand48() + 1;
		a_uint32_l8.u[i] = lrand48() + 1;
		a_uint64_l8.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 16; ++i ) {
		a_uint8_l16.u[i] = lrand48() + 1;
		a_uint16_l16.u[i] = lrand48() + 1;
		a_uint32_l16.u[i] = lrand48() + 1;
		a_uint64_l16.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 32; ++i ) {
		a_uint8_l32.u[i] = lrand48() + 1;
		a_uint16_l32.u[i] = lrand48() + 1;
		a_uint32_l32.u[i] = lrand48() + 1;
		a_uint64_l32.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 64; ++i ) {
		a_uint8_l64.u[i] = lrand48() + 1;
		a_uint16_l64.u[i] = lrand48() + 1;
		a_uint32_l64.u[i] = lrand48() + 1;
		a_uint64_l64.u[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 128; ++i ) {
		a_uint8_l128.u[i] = lrand48() + 1;
		a_uint16_l128.u[i] = lrand48() + 1;
		a_uint32_l128.u[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 256; ++i ) {
		a_uint8_l256.u[i] = lrand48() + 1;
		a_uint16_l256.u[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 512; ++i ) {
		a_uint8_l512.u[i] = lrand48() + 1;
	}

	/* ---------------------------------------------------------------- */

	for ( int i = 0; i < 2; ++i ) {
		a_int8_l2.i[i] = lrand48() + 1;
		a_int16_l2.i[i] = lrand48() + 1;
		a_int32_l2.i[i] = lrand48() + 1;
		a_int64_l2.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 4; ++i ) {
		a_int8_l4.i[i] = lrand48() + 1;
		a_int16_l4.i[i] = lrand48() + 1;
		a_int32_l4.i[i] = lrand48() + 1;
		a_int64_l4.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 8; ++i ) {
		a_int8_l8.i[i] = lrand48() + 1;
		a_int16_l8.i[i] = lrand48() + 1;
		a_int32_l8.i[i] = lrand48() + 1;
		a_int64_l8.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 16; ++i ) {
		a_int8_l16.i[i] = lrand48() + 1;
		a_int16_l16.i[i] = lrand48() + 1;
		a_int32_l16.i[i] = lrand48() + 1;
		a_int64_l16.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 32; ++i ) {
		a_int8_l32.i[i] = lrand48() + 1;
		a_int16_l32.i[i] = lrand48() + 1;
		a_int32_l32.i[i] = lrand48() + 1;
		a_int64_l32.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 64; ++i ) {
		a_int8_l64.i[i] = lrand48() + 1;
		a_int16_l64.i[i] = lrand48() + 1;
		a_int32_l64.i[i] = lrand48() + 1;
		a_int64_l64.i[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 128; ++i ) {
		a_int8_l128.i[i] = lrand48() + 1;
		a_int16_l128.i[i] = lrand48() + 1;
		a_int32_l128.i[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 256; ++i ) {
		a_int8_l256.i[i] = lrand48() + 1;
		a_int16_l256.i[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 512; ++i ) {
		a_int8_l512.i[i] = lrand48() + 1;
	}

	/* ---------------------------------------------------------------- */

	fprintf(stdout, "\n_________________________________________________________\n");
	fprintf(stdout, " Vectorized load (o <- a):\n\n");

	vector_primitive_load_uint8l2(&o_uint8_l2, &a_uint8_l2);
	vector_primitive_load_uint16l2(&o_uint16_l2, &a_uint16_l2);
	vector_primitive_load_uint32l2(&o_uint32_l2, &a_uint32_l2);
	vector_primitive_load_uint64l2(&o_uint64_l2, &a_uint64_l2);

	vector_primitive_load_uint8l4(&o_uint8_l4, &a_uint8_l4);
	vector_primitive_load_uint16l4(&o_uint16_l4, &a_uint16_l4);
	vector_primitive_load_uint32l4(&o_uint32_l4, &a_uint32_l4);
	vector_primitive_load_uint64l4(&o_uint64_l4, &a_uint64_l4);

	vector_primitive_load_uint8l8(&o_uint8_l8, &a_uint8_l8);
	vector_primitive_load_uint16l8(&o_uint16_l8, &a_uint16_l8);
	vector_primitive_load_uint32l8(&o_uint32_l8, &a_uint32_l8);
	vector_primitive_load_uint64l8(&o_uint64_l8, &a_uint64_l8);

	vector_primitive_load_uint8l16(&o_uint8_l16, &a_uint8_l16);
	vector_primitive_load_uint16l16(&o_uint16_l16, &a_uint16_l16);
	vector_primitive_load_uint32l16(&o_uint32_l16, &a_uint32_l16);
	vector_primitive_load_uint64l16(&o_uint64_l16, &a_uint64_l16);

	vector_primitive_load_uint8l32(&o_uint8_l32, &a_uint8_l32);
	vector_primitive_load_uint16l32(&o_uint16_l32, &a_uint16_l32);
	vector_primitive_load_uint32l32(&o_uint32_l32, &a_uint32_l32);
	vector_primitive_load_uint64l32(&o_uint64_l32, &a_uint64_l32);

	vector_primitive_load_uint8l64(&o_uint8_l64, &a_uint8_l64);
	vector_primitive_load_uint16l64(&o_uint16_l64, &a_uint16_l64);
	vector_primitive_load_uint32l64(&o_uint32_l64, &a_uint32_l64);
	vector_primitive_load_uint64l64(&o_uint64_l64, &a_uint64_l64);

	vector_primitive_load_uint8l128(&o_uint8_l128, &a_uint8_l128);
	vector_primitive_load_uint16l128(&o_uint16_l128, &a_uint16_l128);
	vector_primitive_load_uint32l128(&o_uint32_l128, &a_uint32_l128);

	vector_primitive_load_uint8l256(&o_uint8_l256, &a_uint8_l256);
	vector_primitive_load_uint16l256(&o_uint16_l256, &a_uint16_l256);

	vector_primitive_load_uint8l512(&o_uint8_l512, &a_uint8_l512);

	fprintf(stdout, "sizeof(a_uint8_l2)=%u | a_uint8_l2=", sizeof(a_uint8_l2));
	for_each_vector_element(a_uint8_l2,uint8_t,index)
		fprintf(stdout, "%lu,", a_uint8_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l2)=%u | o_uint8_l2=", sizeof(o_uint8_l2));
	for_each_vector_element(o_uint8_l2,uint8_t,index)
		fprintf(stdout, "%lu,", o_uint8_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l2, &a_uint8_l2, sizeof(a_uint8_l2)) == 0 );
	assert ( bcmp(&o_uint8_l2, &a_uint8_l2, sizeof(a_uint8_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l4)=%u | a_uint8_l4=", sizeof(a_uint8_l4));
	for_each_vector_element(a_uint8_l4,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l4)=%u | o_uint8_l4=", sizeof(o_uint8_l4));
	for_each_vector_element(o_uint8_l4,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l4, &a_uint8_l4, sizeof(a_uint8_l4)) == 0 );
	assert ( bcmp(&o_uint8_l4, &a_uint8_l4, sizeof(a_uint8_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l8)=%u | a_uint8_l8=", sizeof(a_uint8_l8));
	for_each_vector_element(a_uint8_l8,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l8)=%u | o_uint8_l8=", sizeof(o_uint8_l8));
	for_each_vector_element(o_uint8_l8,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l8, &a_uint8_l8, sizeof(a_uint8_l8)) == 0 );
	assert ( bcmp(&o_uint8_l8, &a_uint8_l8, sizeof(a_uint8_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l16)=%u | a_uint8_l16=", sizeof(a_uint8_l16));
	for_each_vector_element(a_uint8_l16,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l16)=%u | o_uint8_l16=", sizeof(o_uint8_l16));
	for_each_vector_element(o_uint8_l16,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l16, &a_uint8_l16, sizeof(a_uint8_l16)) == 0 );
	assert ( bcmp(&o_uint8_l16, &a_uint8_l16, sizeof(a_uint8_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l32)=%u | a_uint8_l32=", sizeof(a_uint8_l32));
	for_each_vector_element(a_uint8_l32,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l32)=%u | o_uint8_l32=", sizeof(o_uint8_l32));
	for_each_vector_element(o_uint8_l32,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l32, &a_uint8_l32, sizeof(a_uint8_l32)) == 0 );
	assert ( bcmp(&o_uint8_l32, &a_uint8_l32, sizeof(a_uint8_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l64)=%u | a_uint8_l64=", sizeof(a_uint8_l64));
	for_each_vector_element(a_uint8_l64,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l64)=%u | o_uint8_l64=", sizeof(o_uint8_l64));
	for_each_vector_element(o_uint8_l64,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l64, &a_uint8_l64, sizeof(a_uint8_l64)) == 0 );
	assert ( bcmp(&o_uint8_l64, &a_uint8_l64, sizeof(a_uint8_l64)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l128)=%u | a_uint8_l128=", sizeof(a_uint8_l128));
	for_each_vector_element(a_uint8_l128,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l128.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l128)=%u | o_uint8_l128=", sizeof(o_uint8_l128));
	for_each_vector_element(o_uint8_l128,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l128.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l128, &a_uint8_l128, sizeof(a_uint8_l128)) == 0 );
	assert ( bcmp(&o_uint8_l128, &a_uint8_l128, sizeof(a_uint8_l128)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l256)=%u | a_uint8_l256=", sizeof(a_uint8_l256));
	for_each_vector_element(a_uint8_l256,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l256.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l256)=%u | o_uint8_l256=", sizeof(o_uint8_l256));
	for_each_vector_element(o_uint8_l256,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l256.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l256, &a_uint8_l256, sizeof(a_uint8_l256)) == 0 );
	assert ( bcmp(&o_uint8_l256, &a_uint8_l256, sizeof(a_uint8_l256)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l512)=%u | a_uint8_l512=", sizeof(a_uint8_l512));
	for_each_vector_element(a_uint8_l512,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l512.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l512)=%u | o_uint8_l512=", sizeof(o_uint8_l512));
	for_each_vector_element(o_uint8_l512,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l512.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l512, &a_uint8_l512, sizeof(a_uint8_l512)) == 0 );
	assert ( bcmp(&o_uint8_l512, &a_uint8_l512, sizeof(a_uint8_l512)) == 0 );



	fprintf(stdout, "sizeof(a_uint16_l2)=%u | a_uint16_l2=", sizeof(a_uint16_l2));
	for_each_vector_element(a_uint16_l2,uint16_t,index)
		fprintf(stdout, "%lu,", a_uint16_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l2)=%u | o_uint16_l2=", sizeof(o_uint16_l2));
	for_each_vector_element(o_uint16_l2,uint16_t,index)
		fprintf(stdout, "%lu,", o_uint16_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l2, &a_uint16_l2, sizeof(a_uint16_l2)) == 0 );
	assert ( bcmp(&o_uint16_l2, &a_uint16_l2, sizeof(a_uint16_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l4)=%u | a_uint16_l4=", sizeof(a_uint16_l4));
	for_each_vector_element(a_uint16_l4,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l4)=%u | o_uint16_l4=", sizeof(o_uint16_l4));
	for_each_vector_element(o_uint16_l4,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l4, &a_uint16_l4, sizeof(a_uint16_l4)) == 0 );
	assert ( bcmp(&o_uint16_l4, &a_uint16_l4, sizeof(a_uint16_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l8)=%u | a_uint16_l8=", sizeof(a_uint16_l8));
	for_each_vector_element(a_uint16_l8,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l8)=%u | o_uint16_l8=", sizeof(o_uint16_l8));
	for_each_vector_element(o_uint16_l8,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l8, &a_uint16_l8, sizeof(a_uint16_l8)) == 0 );
	assert ( bcmp(&o_uint16_l8, &a_uint16_l8, sizeof(a_uint16_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l16)=%u | a_uint16_l16=", sizeof(a_uint16_l16));
	for_each_vector_element(a_uint16_l16,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l16)=%u | o_uint16_l16=", sizeof(o_uint16_l16));
	for_each_vector_element(o_uint16_l16,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l16, &a_uint16_l16, sizeof(a_uint16_l16)) == 0 );
	assert ( bcmp(&o_uint16_l16, &a_uint16_l16, sizeof(a_uint16_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l32)=%u | a_uint16_l32=", sizeof(a_uint16_l32));
	for_each_vector_element(a_uint16_l32,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l32)=%u | o_uint16_l32=", sizeof(o_uint16_l32));
	for_each_vector_element(o_uint16_l32,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l32, &a_uint16_l32, sizeof(a_uint16_l32)) == 0 );
	assert ( bcmp(&o_uint16_l32, &a_uint16_l32, sizeof(a_uint16_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l64)=%u | a_uint16_l64=", sizeof(a_uint16_l64));
	for_each_vector_element(a_uint16_l64,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l64)=%u | o_uint16_l64=", sizeof(o_uint16_l64));
	for_each_vector_element(o_uint16_l64,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l64, &a_uint16_l64, sizeof(a_uint16_l64)) == 0 );
	assert ( bcmp(&o_uint16_l64, &a_uint16_l64, sizeof(a_uint16_l64)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l128)=%u | a_uint16_l128=", sizeof(a_uint16_l128));
	for_each_vector_element(a_uint16_l128,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l128.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l128)=%u | o_uint16_l128=", sizeof(o_uint16_l128));
	for_each_vector_element(o_uint16_l128,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l128.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l128, &a_uint16_l128, sizeof(a_uint16_l128)) == 0 );
	assert ( bcmp(&o_uint16_l128, &a_uint16_l128, sizeof(a_uint16_l128)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l256)=%u | a_uint16_l256=", sizeof(a_uint16_l256));
	for_each_vector_element(a_uint16_l256,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l256.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l256)=%u | o_uint16_l256=", sizeof(o_uint16_l256));
	for_each_vector_element(o_uint16_l256,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l256.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l256, &a_uint16_l256, sizeof(a_uint16_l256)) == 0 );
	assert ( bcmp(&o_uint16_l256, &a_uint16_l256, sizeof(a_uint16_l256)) == 0 );


	fprintf(stdout, "sizeof(a_uint32_l2)=%u | a_uint32_l2=", sizeof(a_uint32_l2));
	for_each_vector_element(a_uint32_l2,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l2)=%u | o_uint32_l2=", sizeof(o_uint32_l2));
	for_each_vector_element(o_uint32_l2,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l2, &a_uint32_l2, sizeof(a_uint32_l2)) == 0 );
	assert ( bcmp(&o_uint32_l2, &a_uint32_l2, sizeof(a_uint32_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l4)=%u | a_uint32_l4=", sizeof(a_uint32_l4));
	for_each_vector_element(a_uint32_l4,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l4)=%u | o_uint32_l4=", sizeof(o_uint32_l4));
	for_each_vector_element(o_uint32_l4,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l4, &a_uint32_l4, sizeof(a_uint32_l4)) == 0 );
	assert ( bcmp(&o_uint32_l4, &a_uint32_l4, sizeof(a_uint32_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l8)=%u | a_uint32_l8=", sizeof(a_uint32_l8));
	for_each_vector_element(a_uint32_l8,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l8)=%u | o_uint32_l8=", sizeof(o_uint32_l8));
	for_each_vector_element(o_uint32_l8,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l8, &a_uint32_l8, sizeof(a_uint32_l8)) == 0 );
	assert ( bcmp(&o_uint32_l8, &a_uint32_l8, sizeof(a_uint32_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l16)=%u | a_uint32_l16=", sizeof(a_uint32_l16));
	for_each_vector_element(a_uint32_l16,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l16)=%u | o_uint32_l16=", sizeof(o_uint32_l16));
	for_each_vector_element(o_uint32_l16,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l16, &a_uint32_l16, sizeof(a_uint32_l16)) == 0 );
	assert ( bcmp(&o_uint32_l16, &a_uint32_l16, sizeof(a_uint32_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l32)=%u | a_uint32_l32=", sizeof(a_uint32_l32));
	for_each_vector_element(a_uint32_l32,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l32)=%u | o_uint32_l32=", sizeof(o_uint32_l32));
	for_each_vector_element(o_uint32_l32,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l32, &a_uint32_l32, sizeof(a_uint32_l32)) == 0 );
	assert ( bcmp(&o_uint32_l32, &a_uint32_l32, sizeof(a_uint32_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l64)=%u | a_uint32_l64=", sizeof(a_uint32_l64));
	for_each_vector_element(a_uint32_l64,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l64)=%u | o_uint32_l64=", sizeof(o_uint32_l64));
	for_each_vector_element(o_uint32_l64,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l64, &a_uint32_l64, sizeof(a_uint32_l64)) == 0 );
	assert ( bcmp(&o_uint32_l64, &a_uint32_l64, sizeof(a_uint32_l64)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l128)=%u | a_uint32_l128=", sizeof(a_uint32_l128));
	for_each_vector_element(a_uint32_l128,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l128.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l128)=%u | o_uint32_l128=", sizeof(o_uint32_l128));
	for_each_vector_element(o_uint32_l128,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l128.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l128, &a_uint32_l128, sizeof(a_uint32_l128)) == 0 );
	assert ( bcmp(&o_uint32_l128, &a_uint32_l128, sizeof(a_uint32_l128)) == 0 );


	fprintf(stdout, "sizeof(a_uint64_l2)=%u | a_uint64_l2=", sizeof(a_uint64_l2));
	for_each_vector_element(a_uint64_l2,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l2)=%u | o_uint64_l2=", sizeof(o_uint64_l2));
	for_each_vector_element(o_uint64_l2,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l2, &a_uint64_l2, sizeof(a_uint64_l2)) == 0 );
	assert ( bcmp(&o_uint64_l2, &a_uint64_l2, sizeof(a_uint64_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l4)=%u | a_uint64_l4=", sizeof(a_uint64_l4));
	for_each_vector_element(a_uint64_l4,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l4)=%u | o_uint64_l4=", sizeof(o_uint64_l4));
	for_each_vector_element(o_uint64_l4,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l4, &a_uint64_l4, sizeof(a_uint64_l4)) == 0 );
	assert ( bcmp(&o_uint64_l4, &a_uint64_l4, sizeof(a_uint64_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l8)=%u | a_uint64_l8=", sizeof(a_uint64_l8));
	for_each_vector_element(a_uint64_l8,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l8)=%u | o_uint64_l8=", sizeof(o_uint64_l8));
	for_each_vector_element(o_uint64_l8,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l8, &a_uint64_l8, sizeof(a_uint64_l8)) == 0 );
	assert ( bcmp(&o_uint64_l8, &a_uint64_l8, sizeof(a_uint64_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l16)=%u | a_uint64_l16=", sizeof(a_uint64_l16));
	for_each_vector_element(a_uint64_l16,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l16)=%u | o_uint64_l16=", sizeof(o_uint64_l16));
	for_each_vector_element(o_uint64_l16,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l16, &a_uint64_l16, sizeof(a_uint64_l16)) == 0 );
	assert ( bcmp(&o_uint64_l16, &a_uint64_l16, sizeof(a_uint64_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l32)=%u | a_uint64_l32=", sizeof(a_uint64_l32));
	for_each_vector_element(a_uint64_l32,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l32)=%u | o_uint64_l32=", sizeof(o_uint64_l32));
	for_each_vector_element(o_uint64_l32,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l32, &a_uint64_l32, sizeof(a_uint64_l32)) == 0 );
	assert ( bcmp(&o_uint64_l32, &a_uint64_l32, sizeof(a_uint64_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l64)=%u | a_uint64_l64=", sizeof(a_uint64_l64));
	for_each_vector_element(a_uint64_l64,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l64)=%u | o_uint64_l64=", sizeof(o_uint64_l64));
	for_each_vector_element(o_uint64_l64,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l64, &a_uint64_l64, sizeof(a_uint64_l64)) == 0 );
	assert ( bcmp(&o_uint64_l64, &a_uint64_l64, sizeof(a_uint64_l64)) == 0 );

	/* ---------------------------------------------------------------- */

	vector_primitive_load_int8l2(&o_int8_l2, &a_int8_l2);
	vector_primitive_load_int16l2(&o_int16_l2, &a_int16_l2);
	vector_primitive_load_int32l2(&o_int32_l2, &a_int32_l2);
	vector_primitive_load_int64l2(&o_int64_l2, &a_int64_l2);

	vector_primitive_load_int8l4(&o_int8_l4, &a_int8_l4);
	vector_primitive_load_int16l4(&o_int16_l4, &a_int16_l4);
	vector_primitive_load_int32l4(&o_int32_l4, &a_int32_l4);
	vector_primitive_load_int64l4(&o_int64_l4, &a_int64_l4);

	vector_primitive_load_int8l8(&o_int8_l8, &a_int8_l8);
	vector_primitive_load_int16l8(&o_int16_l8, &a_int16_l8);
	vector_primitive_load_int32l8(&o_int32_l8, &a_int32_l8);
	vector_primitive_load_int64l8(&o_int64_l8, &a_int64_l8);

	vector_primitive_load_int8l16(&o_int8_l16, &a_int8_l16);
	vector_primitive_load_int16l16(&o_int16_l16, &a_int16_l16);
	vector_primitive_load_int32l16(&o_int32_l16, &a_int32_l16);
	vector_primitive_load_int64l16(&o_int64_l16, &a_int64_l16);

	vector_primitive_load_int8l32(&o_int8_l32, &a_int8_l32);
	vector_primitive_load_int16l32(&o_int16_l32, &a_int16_l32);
	vector_primitive_load_int32l32(&o_int32_l32, &a_int32_l32);
	vector_primitive_load_int64l32(&o_int64_l32, &a_int64_l32);

	vector_primitive_load_int8l64(&o_int8_l64, &a_int8_l64);
	vector_primitive_load_int16l64(&o_int16_l64, &a_int16_l64);
	vector_primitive_load_int32l64(&o_int32_l64, &a_int32_l64);
	vector_primitive_load_int64l64(&o_int64_l64, &a_int64_l64);

	vector_primitive_load_int8l128(&o_int8_l128, &a_int8_l128);
	vector_primitive_load_int16l128(&o_int16_l128, &a_int16_l128);
	vector_primitive_load_int32l128(&o_int32_l128, &a_int32_l128);

	vector_primitive_load_int8l256(&o_int8_l256, &a_int8_l256);
	vector_primitive_load_int16l256(&o_int16_l256, &a_int16_l256);

	vector_primitive_load_int8l512(&o_int8_l512, &a_int8_l512);

	fprintf(stdout, "sizeof(a_int8_l2)=%u | a_int8_l2=", sizeof(a_int8_l2));
	for_each_vector_element(a_int8_l2,int8_t,index)
		fprintf(stdout, "%lu,", a_int8_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l2)=%u | o_int8_l2=", sizeof(o_int8_l2));
	for_each_vector_element(o_int8_l2,int8_t,index)
		fprintf(stdout, "%lu,", o_int8_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l2, &a_int8_l2, sizeof(a_int8_l2)) == 0 );
	assert ( bcmp(&o_int8_l2, &a_int8_l2, sizeof(a_int8_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l4)=%u | a_int8_l4=", sizeof(a_int8_l4));
	for_each_vector_element(a_int8_l4,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l4)=%u | o_int8_l4=", sizeof(o_int8_l4));
	for_each_vector_element(o_int8_l4,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l4, &a_int8_l4, sizeof(a_int8_l4)) == 0 );
	assert ( bcmp(&o_int8_l4, &a_int8_l4, sizeof(a_int8_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l8)=%u | a_int8_l8=", sizeof(a_int8_l8));
	for_each_vector_element(a_int8_l8,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l8)=%u | o_int8_l8=", sizeof(o_int8_l8));
	for_each_vector_element(o_int8_l8,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l8, &a_int8_l8, sizeof(a_int8_l8)) == 0 );
	assert ( bcmp(&o_int8_l8, &a_int8_l8, sizeof(a_int8_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l16)=%u | a_int8_l16=", sizeof(a_int8_l16));
	for_each_vector_element(a_int8_l16,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l16)=%u | o_int8_l16=", sizeof(o_int8_l16));
	for_each_vector_element(o_int8_l16,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l16, &a_int8_l16, sizeof(a_int8_l16)) == 0 );
	assert ( bcmp(&o_int8_l16, &a_int8_l16, sizeof(a_int8_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l32)=%u | a_int8_l32=", sizeof(a_int8_l32));
	for_each_vector_element(a_int8_l32,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l32)=%u | o_int8_l32=", sizeof(o_int8_l32));
	for_each_vector_element(o_int8_l32,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l32, &a_int8_l32, sizeof(a_int8_l32)) == 0 );
	assert ( bcmp(&o_int8_l32, &a_int8_l32, sizeof(a_int8_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l64)=%u | a_int8_l64=", sizeof(a_int8_l64));
	for_each_vector_element(a_int8_l64,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l64)=%u | o_int8_l64=", sizeof(o_int8_l64));
	for_each_vector_element(o_int8_l64,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l64, &a_int8_l64, sizeof(a_int8_l64)) == 0 );
	assert ( bcmp(&o_int8_l64, &a_int8_l64, sizeof(a_int8_l64)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l128)=%u | a_int8_l128=", sizeof(a_int8_l128));
	for_each_vector_element(a_int8_l128,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l128.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l128)=%u | o_int8_l128=", sizeof(o_int8_l128));
	for_each_vector_element(o_int8_l128,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l128.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l128, &a_int8_l128, sizeof(a_int8_l128)) == 0 );
	assert ( bcmp(&o_int8_l128, &a_int8_l128, sizeof(a_int8_l128)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l256)=%u | a_int8_l256=", sizeof(a_int8_l256));
	for_each_vector_element(a_int8_l256,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l256.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l256)=%u | o_int8_l256=", sizeof(o_int8_l256));
	for_each_vector_element(o_int8_l256,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l256.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l256, &a_int8_l256, sizeof(a_int8_l256)) == 0 );
	assert ( bcmp(&o_int8_l256, &a_int8_l256, sizeof(a_int8_l256)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l512)=%u | a_int8_l512=", sizeof(a_int8_l512));
	for_each_vector_element(a_int8_l512,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l512.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l512)=%u | o_int8_l512=", sizeof(o_int8_l512));
	for_each_vector_element(o_int8_l512,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l512.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l512, &a_int8_l512, sizeof(a_int8_l512)) == 0 );
	assert ( bcmp(&o_int8_l512, &a_int8_l512, sizeof(a_int8_l512)) == 0 );



	fprintf(stdout, "sizeof(a_int16_l2)=%u | a_int16_l2=", sizeof(a_int16_l2));
	for_each_vector_element(a_int16_l2,int16_t,index)
		fprintf(stdout, "%lu,", a_int16_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l2)=%u | o_int16_l2=", sizeof(o_int16_l2));
	for_each_vector_element(o_int16_l2,int16_t,index)
		fprintf(stdout, "%lu,", o_int16_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l2, &a_int16_l2, sizeof(a_int16_l2)) == 0 );
	assert ( bcmp(&o_int16_l2, &a_int16_l2, sizeof(a_int16_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l4)=%u | a_int16_l4=", sizeof(a_int16_l4));
	for_each_vector_element(a_int16_l4,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l4)=%u | o_int16_l4=", sizeof(o_int16_l4));
	for_each_vector_element(o_int16_l4,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l4, &a_int16_l4, sizeof(a_int16_l4)) == 0 );
	assert ( bcmp(&o_int16_l4, &a_int16_l4, sizeof(a_int16_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l8)=%u | a_int16_l8=", sizeof(a_int16_l8));
	for_each_vector_element(a_int16_l8,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l8)=%u | o_int16_l8=", sizeof(o_int16_l8));
	for_each_vector_element(o_int16_l8,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l8, &a_int16_l8, sizeof(a_int16_l8)) == 0 );
	assert ( bcmp(&o_int16_l8, &a_int16_l8, sizeof(a_int16_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l16)=%u | a_int16_l16=", sizeof(a_int16_l16));
	for_each_vector_element(a_int16_l16,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l16)=%u | o_int16_l16=", sizeof(o_int16_l16));
	for_each_vector_element(o_int16_l16,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l16, &a_int16_l16, sizeof(a_int16_l16)) == 0 );
	assert ( bcmp(&o_int16_l16, &a_int16_l16, sizeof(a_int16_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l32)=%u | a_int16_l32=", sizeof(a_int16_l32));
	for_each_vector_element(a_int16_l32,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l32)=%u | o_int16_l32=", sizeof(o_int16_l32));
	for_each_vector_element(o_int16_l32,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l32, &a_int16_l32, sizeof(a_int16_l32)) == 0 );
	assert ( bcmp(&o_int16_l32, &a_int16_l32, sizeof(a_int16_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l64)=%u | a_int16_l64=", sizeof(a_int16_l64));
	for_each_vector_element(a_int16_l64,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l64)=%u | o_int16_l64=", sizeof(o_int16_l64));
	for_each_vector_element(o_int16_l64,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l64, &a_int16_l64, sizeof(a_int16_l64)) == 0 );
	assert ( bcmp(&o_int16_l64, &a_int16_l64, sizeof(a_int16_l64)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l128)=%u | a_int16_l128=", sizeof(a_int16_l128));
	for_each_vector_element(a_int16_l128,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l128.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l128)=%u | o_int16_l128=", sizeof(o_int16_l128));
	for_each_vector_element(o_int16_l128,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l128.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l128, &a_int16_l128, sizeof(a_int16_l128)) == 0 );
	assert ( bcmp(&o_int16_l128, &a_int16_l128, sizeof(a_int16_l128)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l256)=%u | a_int16_l256=", sizeof(a_int16_l256));
	for_each_vector_element(a_int16_l256,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l256.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l256)=%u | o_int16_l256=", sizeof(o_int16_l256));
	for_each_vector_element(o_int16_l256,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l256.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l256, &a_int16_l256, sizeof(a_int16_l256)) == 0 );
	assert ( bcmp(&o_int16_l256, &a_int16_l256, sizeof(a_int16_l256)) == 0 );


	fprintf(stdout, "sizeof(a_int32_l2)=%u | a_int32_l2=", sizeof(a_int32_l2));
	for_each_vector_element(a_int32_l2,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l2)=%u | o_int32_l2=", sizeof(o_int32_l2));
	for_each_vector_element(o_int32_l2,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l2, &a_int32_l2, sizeof(a_int32_l2)) == 0 );
	assert ( bcmp(&o_int32_l2, &a_int32_l2, sizeof(a_int32_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l4)=%u | a_int32_l4=", sizeof(a_int32_l4));
	for_each_vector_element(a_int32_l4,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l4)=%u | o_int32_l4=", sizeof(o_int32_l4));
	for_each_vector_element(o_int32_l4,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l4, &a_int32_l4, sizeof(a_int32_l4)) == 0 );
	assert ( bcmp(&o_int32_l4, &a_int32_l4, sizeof(a_int32_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l8)=%u | a_int32_l8=", sizeof(a_int32_l8));
	for_each_vector_element(a_int32_l8,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l8)=%u | o_int32_l8=", sizeof(o_int32_l8));
	for_each_vector_element(o_int32_l8,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l8, &a_int32_l8, sizeof(a_int32_l8)) == 0 );
	assert ( bcmp(&o_int32_l8, &a_int32_l8, sizeof(a_int32_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l16)=%u | a_int32_l16=", sizeof(a_int32_l16));
	for_each_vector_element(a_int32_l16,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l16)=%u | o_int32_l16=", sizeof(o_int32_l16));
	for_each_vector_element(o_int32_l16,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l16, &a_int32_l16, sizeof(a_int32_l16)) == 0 );
	assert ( bcmp(&o_int32_l16, &a_int32_l16, sizeof(a_int32_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l32)=%u | a_int32_l32=", sizeof(a_int32_l32));
	for_each_vector_element(a_int32_l32,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l32)=%u | o_int32_l32=", sizeof(o_int32_l32));
	for_each_vector_element(o_int32_l32,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l32, &a_int32_l32, sizeof(a_int32_l32)) == 0 );
	assert ( bcmp(&o_int32_l32, &a_int32_l32, sizeof(a_int32_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l64)=%u | a_int32_l64=", sizeof(a_int32_l64));
	for_each_vector_element(a_int32_l64,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l64)=%u | o_int32_l64=", sizeof(o_int32_l64));
	for_each_vector_element(o_int32_l64,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l64, &a_int32_l64, sizeof(a_int32_l64)) == 0 );
	assert ( bcmp(&o_int32_l64, &a_int32_l64, sizeof(a_int32_l64)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l128)=%u | a_int32_l128=", sizeof(a_int32_l128));
	for_each_vector_element(a_int32_l128,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l128.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l128)=%u | o_int32_l128=", sizeof(o_int32_l128));
	for_each_vector_element(o_int32_l128,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l128.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l128, &a_int32_l128, sizeof(a_int32_l128)) == 0 );
	assert ( bcmp(&o_int32_l128, &a_int32_l128, sizeof(a_int32_l128)) == 0 );


	fprintf(stdout, "sizeof(a_int64_l2)=%u | a_int64_l2=", sizeof(a_int64_l2));
	for_each_vector_element(a_int64_l2,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l2)=%u | o_int64_l2=", sizeof(o_int64_l2));
	for_each_vector_element(o_int64_l2,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l2, &a_int64_l2, sizeof(a_int64_l2)) == 0 );
	assert ( bcmp(&o_int64_l2, &a_int64_l2, sizeof(a_int64_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l4)=%u | a_int64_l4=", sizeof(a_int64_l4));
	for_each_vector_element(a_int64_l4,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l4)=%u | o_int64_l4=", sizeof(o_int64_l4));
	for_each_vector_element(o_int64_l4,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l4, &a_int64_l4, sizeof(a_int64_l4)) == 0 );
	assert ( bcmp(&o_int64_l4, &a_int64_l4, sizeof(a_int64_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l8)=%u | a_int64_l8=", sizeof(a_int64_l8));
	for_each_vector_element(a_int64_l8,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l8)=%u | o_int64_l8=", sizeof(o_int64_l8));
	for_each_vector_element(o_int64_l8,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l8, &a_int64_l8, sizeof(a_int64_l8)) == 0 );
	assert ( bcmp(&o_int64_l8, &a_int64_l8, sizeof(a_int64_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l16)=%u | a_int64_l16=", sizeof(a_int64_l16));
	for_each_vector_element(a_int64_l16,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l16)=%u | o_int64_l16=", sizeof(o_int64_l16));
	for_each_vector_element(o_int64_l16,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l16, &a_int64_l16, sizeof(a_int64_l16)) == 0 );
	assert ( bcmp(&o_int64_l16, &a_int64_l16, sizeof(a_int64_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l32)=%u | a_int64_l32=", sizeof(a_int64_l32));
	for_each_vector_element(a_int64_l32,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l32)=%u | o_int64_l32=", sizeof(o_int64_l32));
	for_each_vector_element(o_int64_l32,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l32, &a_int64_l32, sizeof(a_int64_l32)) == 0 );
	assert ( bcmp(&o_int64_l32, &a_int64_l32, sizeof(a_int64_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l64)=%u | a_int64_l64=", sizeof(a_int64_l64));
	for_each_vector_element(a_int64_l64,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l64)=%u | o_int64_l64=", sizeof(o_int64_l64));
	for_each_vector_element(o_int64_l64,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l64, &a_int64_l64, sizeof(a_int64_l64)) == 0 );
	assert ( bcmp(&o_int64_l64, &a_int64_l64, sizeof(a_int64_l64)) == 0 );

	/* ---------------------------------------------------------------- */

	for ( int i = 0; i < 2; ++i ) {
		a_uint8_l2.u[i] = lrand48() + 1;
		a_uint16_l2.u[i] = lrand48() + 1;
		a_uint32_l2.u[i] = lrand48() + 1;
		a_uint64_l2.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 4; ++i ) {
		a_uint8_l4.u[i] = lrand48() + 1;
		a_uint16_l4.u[i] = lrand48() + 1;
		a_uint32_l4.u[i] = lrand48() + 1;
		a_uint64_l4.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 8; ++i ) {
		a_uint8_l8.u[i] = lrand48() + 1;
		a_uint16_l8.u[i] = lrand48() + 1;
		a_uint32_l8.u[i] = lrand48() + 1;
		a_uint64_l8.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 16; ++i ) {
		a_uint8_l16.u[i] = lrand48() + 1;
		a_uint16_l16.u[i] = lrand48() + 1;
		a_uint32_l16.u[i] = lrand48() + 1;
		a_uint64_l16.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 32; ++i ) {
		a_uint8_l32.u[i] = lrand48() + 1;
		a_uint16_l32.u[i] = lrand48() + 1;
		a_uint32_l32.u[i] = lrand48() + 1;
		a_uint64_l32.u[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 64; ++i ) {
		a_uint8_l64.u[i] = lrand48() + 1;
		a_uint16_l64.u[i] = lrand48() + 1;
		a_uint32_l64.u[i] = lrand48() + 1;
		a_uint64_l64.u[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 128; ++i ) {
		a_uint8_l128.u[i] = lrand48() + 1;
		a_uint16_l128.u[i] = lrand48() + 1;
		a_uint32_l128.u[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 256; ++i ) {
		a_uint8_l256.u[i] = lrand48() + 1;
		a_uint16_l256.u[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 512; ++i ) {
		a_uint8_l512.u[i] = lrand48() + 1;
	}

	/* ---------------------------------------------------------------- */

	for ( int i = 0; i < 2; ++i ) {
		a_int8_l2.i[i] = lrand48() + 1;
		a_int16_l2.i[i] = lrand48() + 1;
		a_int32_l2.i[i] = lrand48() + 1;
		a_int64_l2.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 4; ++i ) {
		a_int8_l4.i[i] = lrand48() + 1;
		a_int16_l4.i[i] = lrand48() + 1;
		a_int32_l4.i[i] = lrand48() + 1;
		a_int64_l4.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 8; ++i ) {
		a_int8_l8.i[i] = lrand48() + 1;
		a_int16_l8.i[i] = lrand48() + 1;
		a_int32_l8.i[i] = lrand48() + 1;
		a_int64_l8.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 16; ++i ) {
		a_int8_l16.i[i] = lrand48() + 1;
		a_int16_l16.i[i] = lrand48() + 1;
		a_int32_l16.i[i] = lrand48() + 1;
		a_int64_l16.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 32; ++i ) {
		a_int8_l32.i[i] = lrand48() + 1;
		a_int16_l32.i[i] = lrand48() + 1;
		a_int32_l32.i[i] = lrand48() + 1;
		a_int64_l32.i[i] = lrand48() + 1;
	}

	for ( int i = 0; i < 64; ++i ) {
		a_int8_l64.i[i] = lrand48() + 1;
		a_int16_l64.i[i] = lrand48() + 1;
		a_int32_l64.i[i] = lrand48() + 1;
		a_int64_l64.i[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 128; ++i ) {
		a_int8_l128.i[i] = lrand48() + 1;
		a_int16_l128.i[i] = lrand48() + 1;
		a_int32_l128.i[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 256; ++i ) {
		a_int8_l256.i[i] = lrand48() + 1;
		a_int16_l256.i[i] = lrand48() + 1;
	}
	for ( int i = 0; i < 512; ++i ) {
		a_int8_l512.i[i] = lrand48() + 1;
	}

	/* ---------------------------------------------------------------- */

	fprintf(stdout, "\n_________________________________________________________\n");
	fprintf(stdout, " Vectorized store (o <- a):\n\n");

	vector_primitive_store_uint8l2(&o_uint8_l2, &a_uint8_l2);
	vector_primitive_store_uint16l2(&o_uint16_l2, &a_uint16_l2);
	vector_primitive_store_uint32l2(&o_uint32_l2, &a_uint32_l2);
	vector_primitive_store_uint64l2(&o_uint64_l2, &a_uint64_l2);

	vector_primitive_store_uint8l4(&o_uint8_l4, &a_uint8_l4);
	vector_primitive_store_uint16l4(&o_uint16_l4, &a_uint16_l4);
	vector_primitive_store_uint32l4(&o_uint32_l4, &a_uint32_l4);
	vector_primitive_store_uint64l4(&o_uint64_l4, &a_uint64_l4);

	vector_primitive_store_uint8l8(&o_uint8_l8, &a_uint8_l8);
	vector_primitive_store_uint16l8(&o_uint16_l8, &a_uint16_l8);
	vector_primitive_store_uint32l8(&o_uint32_l8, &a_uint32_l8);
	vector_primitive_store_uint64l8(&o_uint64_l8, &a_uint64_l8);

	vector_primitive_store_uint8l16(&o_uint8_l16, &a_uint8_l16);
	vector_primitive_store_uint16l16(&o_uint16_l16, &a_uint16_l16);
	vector_primitive_store_uint32l16(&o_uint32_l16, &a_uint32_l16);
	vector_primitive_store_uint64l16(&o_uint64_l16, &a_uint64_l16);

	vector_primitive_store_uint8l32(&o_uint8_l32, &a_uint8_l32);
	vector_primitive_store_uint16l32(&o_uint16_l32, &a_uint16_l32);
	vector_primitive_store_uint32l32(&o_uint32_l32, &a_uint32_l32);
	vector_primitive_store_uint64l32(&o_uint64_l32, &a_uint64_l32);

	vector_primitive_store_uint8l64(&o_uint8_l64, &a_uint8_l64);
	vector_primitive_store_uint16l64(&o_uint16_l64, &a_uint16_l64);
	vector_primitive_store_uint32l64(&o_uint32_l64, &a_uint32_l64);
	vector_primitive_store_uint64l64(&o_uint64_l64, &a_uint64_l64);

	vector_primitive_store_uint8l128(&o_uint8_l128, &a_uint8_l128);
	vector_primitive_store_uint16l128(&o_uint16_l128, &a_uint16_l128);
	vector_primitive_store_uint32l128(&o_uint32_l128, &a_uint32_l128);

	vector_primitive_store_uint8l256(&o_uint8_l256, &a_uint8_l256);
	vector_primitive_store_uint16l256(&o_uint16_l256, &a_uint16_l256);

	vector_primitive_store_uint8l512(&o_uint8_l512, &a_uint8_l512);

	fprintf(stdout, "sizeof(a_uint8_l2)=%u | a_uint8_l2=", sizeof(a_uint8_l2));
	for_each_vector_element(a_uint8_l2,uint8_t,index)
		fprintf(stdout, "%lu,", a_uint8_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l2)=%u | o_uint8_l2=", sizeof(o_uint8_l2));
	for_each_vector_element(o_uint8_l2,uint8_t,index)
		fprintf(stdout, "%lu,", o_uint8_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l2, &a_uint8_l2, sizeof(a_uint8_l2)) == 0 );
	assert ( bcmp(&o_uint8_l2, &a_uint8_l2, sizeof(a_uint8_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l4)=%u | a_uint8_l4=", sizeof(a_uint8_l4));
	for_each_vector_element(a_uint8_l4,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l4)=%u | o_uint8_l4=", sizeof(o_uint8_l4));
	for_each_vector_element(o_uint8_l4,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l4, &a_uint8_l4, sizeof(a_uint8_l4)) == 0 );
	assert ( bcmp(&o_uint8_l4, &a_uint8_l4, sizeof(a_uint8_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l8)=%u | a_uint8_l8=", sizeof(a_uint8_l8));
	for_each_vector_element(a_uint8_l8,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l8)=%u | o_uint8_l8=", sizeof(o_uint8_l8));
	for_each_vector_element(o_uint8_l8,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l8, &a_uint8_l8, sizeof(a_uint8_l8)) == 0 );
	assert ( bcmp(&o_uint8_l8, &a_uint8_l8, sizeof(a_uint8_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l16)=%u | a_uint8_l16=", sizeof(a_uint8_l16));
	for_each_vector_element(a_uint8_l16,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l16)=%u | o_uint8_l16=", sizeof(o_uint8_l16));
	for_each_vector_element(o_uint8_l16,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l16, &a_uint8_l16, sizeof(a_uint8_l16)) == 0 );
	assert ( bcmp(&o_uint8_l16, &a_uint8_l16, sizeof(a_uint8_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l32)=%u | a_uint8_l32=", sizeof(a_uint8_l32));
	for_each_vector_element(a_uint8_l32,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l32)=%u | o_uint8_l32=", sizeof(o_uint8_l32));
	for_each_vector_element(o_uint8_l32,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l32, &a_uint8_l32, sizeof(a_uint8_l32)) == 0 );
	assert ( bcmp(&o_uint8_l32, &a_uint8_l32, sizeof(a_uint8_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l64)=%u | a_uint8_l64=", sizeof(a_uint8_l64));
	for_each_vector_element(a_uint8_l64,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l64)=%u | o_uint8_l64=", sizeof(o_uint8_l64));
	for_each_vector_element(o_uint8_l64,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l64, &a_uint8_l64, sizeof(a_uint8_l64)) == 0 );
	assert ( bcmp(&o_uint8_l64, &a_uint8_l64, sizeof(a_uint8_l64)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l128)=%u | a_uint8_l128=", sizeof(a_uint8_l128));
	for_each_vector_element(a_uint8_l128,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l128.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l128)=%u | o_uint8_l128=", sizeof(o_uint8_l128));
	for_each_vector_element(o_uint8_l128,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l128.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l128, &a_uint8_l128, sizeof(a_uint8_l128)) == 0 );
	assert ( bcmp(&o_uint8_l128, &a_uint8_l128, sizeof(a_uint8_l128)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l256)=%u | a_uint8_l256=", sizeof(a_uint8_l256));
	for_each_vector_element(a_uint8_l256,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l256.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l256)=%u | o_uint8_l256=", sizeof(o_uint8_l256));
	for_each_vector_element(o_uint8_l256,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l256.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l256, &a_uint8_l256, sizeof(a_uint8_l256)) == 0 );
	assert ( bcmp(&o_uint8_l256, &a_uint8_l256, sizeof(a_uint8_l256)) == 0 );

	fprintf(stdout, "sizeof(a_uint8_l512)=%u | a_uint8_l512=", sizeof(a_uint8_l512));
	for_each_vector_element(a_uint8_l512,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint8_l512.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint8_l512)=%u | o_uint8_l512=", sizeof(o_uint8_l512));
	for_each_vector_element(o_uint8_l512,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint8_l512.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint8_l512, &a_uint8_l512, sizeof(a_uint8_l512)) == 0 );
	assert ( bcmp(&o_uint8_l512, &a_uint8_l512, sizeof(a_uint8_l512)) == 0 );



	fprintf(stdout, "sizeof(a_uint16_l2)=%u | a_uint16_l2=", sizeof(a_uint16_l2));
	for_each_vector_element(a_uint16_l2,uint16_t,index)
		fprintf(stdout, "%lu,", a_uint16_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l2)=%u | o_uint16_l2=", sizeof(o_uint16_l2));
	for_each_vector_element(o_uint16_l2,uint16_t,index)
		fprintf(stdout, "%lu,", o_uint16_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l2, &a_uint16_l2, sizeof(a_uint16_l2)) == 0 );
	assert ( bcmp(&o_uint16_l2, &a_uint16_l2, sizeof(a_uint16_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l4)=%u | a_uint16_l4=", sizeof(a_uint16_l4));
	for_each_vector_element(a_uint16_l4,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l4)=%u | o_uint16_l4=", sizeof(o_uint16_l4));
	for_each_vector_element(o_uint16_l4,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l4, &a_uint16_l4, sizeof(a_uint16_l4)) == 0 );
	assert ( bcmp(&o_uint16_l4, &a_uint16_l4, sizeof(a_uint16_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l8)=%u | a_uint16_l8=", sizeof(a_uint16_l8));
	for_each_vector_element(a_uint16_l8,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l8)=%u | o_uint16_l8=", sizeof(o_uint16_l8));
	for_each_vector_element(o_uint16_l8,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l8, &a_uint16_l8, sizeof(a_uint16_l8)) == 0 );
	assert ( bcmp(&o_uint16_l8, &a_uint16_l8, sizeof(a_uint16_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l16)=%u | a_uint16_l16=", sizeof(a_uint16_l16));
	for_each_vector_element(a_uint16_l16,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l16)=%u | o_uint16_l16=", sizeof(o_uint16_l16));
	for_each_vector_element(o_uint16_l16,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l16, &a_uint16_l16, sizeof(a_uint16_l16)) == 0 );
	assert ( bcmp(&o_uint16_l16, &a_uint16_l16, sizeof(a_uint16_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l32)=%u | a_uint16_l32=", sizeof(a_uint16_l32));
	for_each_vector_element(a_uint16_l32,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l32)=%u | o_uint16_l32=", sizeof(o_uint16_l32));
	for_each_vector_element(o_uint16_l32,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l32, &a_uint16_l32, sizeof(a_uint16_l32)) == 0 );
	assert ( bcmp(&o_uint16_l32, &a_uint16_l32, sizeof(a_uint16_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l64)=%u | a_uint16_l64=", sizeof(a_uint16_l64));
	for_each_vector_element(a_uint16_l64,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l64)=%u | o_uint16_l64=", sizeof(o_uint16_l64));
	for_each_vector_element(o_uint16_l64,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l64, &a_uint16_l64, sizeof(a_uint16_l64)) == 0 );
	assert ( bcmp(&o_uint16_l64, &a_uint16_l64, sizeof(a_uint16_l64)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l128)=%u | a_uint16_l128=", sizeof(a_uint16_l128));
	for_each_vector_element(a_uint16_l128,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l128.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l128)=%u | o_uint16_l128=", sizeof(o_uint16_l128));
	for_each_vector_element(o_uint16_l128,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l128.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l128, &a_uint16_l128, sizeof(a_uint16_l128)) == 0 );
	assert ( bcmp(&o_uint16_l128, &a_uint16_l128, sizeof(a_uint16_l128)) == 0 );

	fprintf(stdout, "sizeof(a_uint16_l256)=%u | a_uint16_l256=", sizeof(a_uint16_l256));
	for_each_vector_element(a_uint16_l256,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint16_l256.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint16_l256)=%u | o_uint16_l256=", sizeof(o_uint16_l256));
	for_each_vector_element(o_uint16_l256,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint16_l256.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint16_l256, &a_uint16_l256, sizeof(a_uint16_l256)) == 0 );
	assert ( bcmp(&o_uint16_l256, &a_uint16_l256, sizeof(a_uint16_l256)) == 0 );


	fprintf(stdout, "sizeof(a_uint32_l2)=%u | a_uint32_l2=", sizeof(a_uint32_l2));
	for_each_vector_element(a_uint32_l2,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l2)=%u | o_uint32_l2=", sizeof(o_uint32_l2));
	for_each_vector_element(o_uint32_l2,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l2, &a_uint32_l2, sizeof(a_uint32_l2)) == 0 );
	assert ( bcmp(&o_uint32_l2, &a_uint32_l2, sizeof(a_uint32_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l4)=%u | a_uint32_l4=", sizeof(a_uint32_l4));
	for_each_vector_element(a_uint32_l4,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l4)=%u | o_uint32_l4=", sizeof(o_uint32_l4));
	for_each_vector_element(o_uint32_l4,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l4, &a_uint32_l4, sizeof(a_uint32_l4)) == 0 );
	assert ( bcmp(&o_uint32_l4, &a_uint32_l4, sizeof(a_uint32_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l8)=%u | a_uint32_l8=", sizeof(a_uint32_l8));
	for_each_vector_element(a_uint32_l8,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l8)=%u | o_uint32_l8=", sizeof(o_uint32_l8));
	for_each_vector_element(o_uint32_l8,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l8, &a_uint32_l8, sizeof(a_uint32_l8)) == 0 );
	assert ( bcmp(&o_uint32_l8, &a_uint32_l8, sizeof(a_uint32_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l16)=%u | a_uint32_l16=", sizeof(a_uint32_l16));
	for_each_vector_element(a_uint32_l16,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l16)=%u | o_uint32_l16=", sizeof(o_uint32_l16));
	for_each_vector_element(o_uint32_l16,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l16, &a_uint32_l16, sizeof(a_uint32_l16)) == 0 );
	assert ( bcmp(&o_uint32_l16, &a_uint32_l16, sizeof(a_uint32_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l32)=%u | a_uint32_l32=", sizeof(a_uint32_l32));
	for_each_vector_element(a_uint32_l32,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l32)=%u | o_uint32_l32=", sizeof(o_uint32_l32));
	for_each_vector_element(o_uint32_l32,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l32, &a_uint32_l32, sizeof(a_uint32_l32)) == 0 );
	assert ( bcmp(&o_uint32_l32, &a_uint32_l32, sizeof(a_uint32_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l64)=%u | a_uint32_l64=", sizeof(a_uint32_l64));
	for_each_vector_element(a_uint32_l64,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l64)=%u | o_uint32_l64=", sizeof(o_uint32_l64));
	for_each_vector_element(o_uint32_l64,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l64, &a_uint32_l64, sizeof(a_uint32_l64)) == 0 );
	assert ( bcmp(&o_uint32_l64, &a_uint32_l64, sizeof(a_uint32_l64)) == 0 );

	fprintf(stdout, "sizeof(a_uint32_l128)=%u | a_uint32_l128=", sizeof(a_uint32_l128));
	for_each_vector_element(a_uint32_l128,uint32_t,index)
		fprintf(stdout, "%lu,", a_uint32_l128.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint32_l128)=%u | o_uint32_l128=", sizeof(o_uint32_l128));
	for_each_vector_element(o_uint32_l128,uint32_t,index)
		fprintf(stdout, "%lu,", o_uint32_l128.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint32_l128, &a_uint32_l128, sizeof(a_uint32_l128)) == 0 );
	assert ( bcmp(&o_uint32_l128, &a_uint32_l128, sizeof(a_uint32_l128)) == 0 );


	fprintf(stdout, "sizeof(a_uint64_l2)=%u | a_uint64_l2=", sizeof(a_uint64_l2));
	for_each_vector_element(a_uint64_l2,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l2.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l2)=%u | o_uint64_l2=", sizeof(o_uint64_l2));
	for_each_vector_element(o_uint64_l2,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l2.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l2, &a_uint64_l2, sizeof(a_uint64_l2)) == 0 );
	assert ( bcmp(&o_uint64_l2, &a_uint64_l2, sizeof(a_uint64_l2)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l4)=%u | a_uint64_l4=", sizeof(a_uint64_l4));
	for_each_vector_element(a_uint64_l4,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l4.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l4)=%u | o_uint64_l4=", sizeof(o_uint64_l4));
	for_each_vector_element(o_uint64_l4,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l4.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l4, &a_uint64_l4, sizeof(a_uint64_l4)) == 0 );
	assert ( bcmp(&o_uint64_l4, &a_uint64_l4, sizeof(a_uint64_l4)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l8)=%u | a_uint64_l8=", sizeof(a_uint64_l8));
	for_each_vector_element(a_uint64_l8,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l8.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l8)=%u | o_uint64_l8=", sizeof(o_uint64_l8));
	for_each_vector_element(o_uint64_l8,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l8.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l8, &a_uint64_l8, sizeof(a_uint64_l8)) == 0 );
	assert ( bcmp(&o_uint64_l8, &a_uint64_l8, sizeof(a_uint64_l8)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l16)=%u | a_uint64_l16=", sizeof(a_uint64_l16));
	for_each_vector_element(a_uint64_l16,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l16.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l16)=%u | o_uint64_l16=", sizeof(o_uint64_l16));
	for_each_vector_element(o_uint64_l16,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l16.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l16, &a_uint64_l16, sizeof(a_uint64_l16)) == 0 );
	assert ( bcmp(&o_uint64_l16, &a_uint64_l16, sizeof(a_uint64_l16)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l32)=%u | a_uint64_l32=", sizeof(a_uint64_l32));
	for_each_vector_element(a_uint64_l32,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l32.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l32)=%u | o_uint64_l32=", sizeof(o_uint64_l32));
	for_each_vector_element(o_uint64_l32,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l32.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l32, &a_uint64_l32, sizeof(a_uint64_l32)) == 0 );
	assert ( bcmp(&o_uint64_l32, &a_uint64_l32, sizeof(a_uint64_l32)) == 0 );

	fprintf(stdout, "sizeof(a_uint64_l64)=%u | a_uint64_l64=", sizeof(a_uint64_l64));
	for_each_vector_element(a_uint64_l64,uint64_t,index)
		fprintf(stdout, "%lu,", a_uint64_l64.u[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_uint64_l64)=%u | o_uint64_l64=", sizeof(o_uint64_l64));
	for_each_vector_element(o_uint64_l64,uint64_t,index)
		fprintf(stdout, "%lu,", o_uint64_l64.u[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_uint64_l64, &a_uint64_l64, sizeof(a_uint64_l64)) == 0 );
	assert ( bcmp(&o_uint64_l64, &a_uint64_l64, sizeof(a_uint64_l64)) == 0 );

	/* ---------------------------------------------------------------- */

	vector_primitive_store_int8l2(&o_int8_l2, &a_int8_l2);
	vector_primitive_store_int16l2(&o_int16_l2, &a_int16_l2);
	vector_primitive_store_int32l2(&o_int32_l2, &a_int32_l2);
	vector_primitive_store_int64l2(&o_int64_l2, &a_int64_l2);

	vector_primitive_store_int8l4(&o_int8_l4, &a_int8_l4);
	vector_primitive_store_int16l4(&o_int16_l4, &a_int16_l4);
	vector_primitive_store_int32l4(&o_int32_l4, &a_int32_l4);
	vector_primitive_store_int64l4(&o_int64_l4, &a_int64_l4);

	vector_primitive_store_int8l8(&o_int8_l8, &a_int8_l8);
	vector_primitive_store_int16l8(&o_int16_l8, &a_int16_l8);
	vector_primitive_store_int32l8(&o_int32_l8, &a_int32_l8);
	vector_primitive_store_int64l8(&o_int64_l8, &a_int64_l8);

	vector_primitive_store_int8l16(&o_int8_l16, &a_int8_l16);
	vector_primitive_store_int16l16(&o_int16_l16, &a_int16_l16);
	vector_primitive_store_int32l16(&o_int32_l16, &a_int32_l16);
	vector_primitive_store_int64l16(&o_int64_l16, &a_int64_l16);

	vector_primitive_store_int8l32(&o_int8_l32, &a_int8_l32);
	vector_primitive_store_int16l32(&o_int16_l32, &a_int16_l32);
	vector_primitive_store_int32l32(&o_int32_l32, &a_int32_l32);
	vector_primitive_store_int64l32(&o_int64_l32, &a_int64_l32);

	vector_primitive_store_int8l64(&o_int8_l64, &a_int8_l64);
	vector_primitive_store_int16l64(&o_int16_l64, &a_int16_l64);
	vector_primitive_store_int32l64(&o_int32_l64, &a_int32_l64);
	vector_primitive_store_int64l64(&o_int64_l64, &a_int64_l64);

	vector_primitive_store_int8l128(&o_int8_l128, &a_int8_l128);
	vector_primitive_store_int16l128(&o_int16_l128, &a_int16_l128);
	vector_primitive_store_int32l128(&o_int32_l128, &a_int32_l128);

	vector_primitive_store_int8l256(&o_int8_l256, &a_int8_l256);
	vector_primitive_store_int16l256(&o_int16_l256, &a_int16_l256);

	vector_primitive_store_int8l512(&o_int8_l512, &a_int8_l512);

	fprintf(stdout, "sizeof(a_int8_l2)=%u | a_int8_l2=", sizeof(a_int8_l2));
	for_each_vector_element(a_int8_l2,int8_t,index)
		fprintf(stdout, "%lu,", a_int8_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l2)=%u | o_int8_l2=", sizeof(o_int8_l2));
	for_each_vector_element(o_int8_l2,int8_t,index)
		fprintf(stdout, "%lu,", o_int8_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l2, &a_int8_l2, sizeof(a_int8_l2)) == 0 );
	assert ( bcmp(&o_int8_l2, &a_int8_l2, sizeof(a_int8_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l4)=%u | a_int8_l4=", sizeof(a_int8_l4));
	for_each_vector_element(a_int8_l4,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l4)=%u | o_int8_l4=", sizeof(o_int8_l4));
	for_each_vector_element(o_int8_l4,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l4, &a_int8_l4, sizeof(a_int8_l4)) == 0 );
	assert ( bcmp(&o_int8_l4, &a_int8_l4, sizeof(a_int8_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l8)=%u | a_int8_l8=", sizeof(a_int8_l8));
	for_each_vector_element(a_int8_l8,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l8)=%u | o_int8_l8=", sizeof(o_int8_l8));
	for_each_vector_element(o_int8_l8,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l8, &a_int8_l8, sizeof(a_int8_l8)) == 0 );
	assert ( bcmp(&o_int8_l8, &a_int8_l8, sizeof(a_int8_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l16)=%u | a_int8_l16=", sizeof(a_int8_l16));
	for_each_vector_element(a_int8_l16,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l16)=%u | o_int8_l16=", sizeof(o_int8_l16));
	for_each_vector_element(o_int8_l16,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l16, &a_int8_l16, sizeof(a_int8_l16)) == 0 );
	assert ( bcmp(&o_int8_l16, &a_int8_l16, sizeof(a_int8_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l32)=%u | a_int8_l32=", sizeof(a_int8_l32));
	for_each_vector_element(a_int8_l32,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l32)=%u | o_int8_l32=", sizeof(o_int8_l32));
	for_each_vector_element(o_int8_l32,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l32, &a_int8_l32, sizeof(a_int8_l32)) == 0 );
	assert ( bcmp(&o_int8_l32, &a_int8_l32, sizeof(a_int8_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l64)=%u | a_int8_l64=", sizeof(a_int8_l64));
	for_each_vector_element(a_int8_l64,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l64)=%u | o_int8_l64=", sizeof(o_int8_l64));
	for_each_vector_element(o_int8_l64,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l64, &a_int8_l64, sizeof(a_int8_l64)) == 0 );
	assert ( bcmp(&o_int8_l64, &a_int8_l64, sizeof(a_int8_l64)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l128)=%u | a_int8_l128=", sizeof(a_int8_l128));
	for_each_vector_element(a_int8_l128,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l128.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l128)=%u | o_int8_l128=", sizeof(o_int8_l128));
	for_each_vector_element(o_int8_l128,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l128.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l128, &a_int8_l128, sizeof(a_int8_l128)) == 0 );
	assert ( bcmp(&o_int8_l128, &a_int8_l128, sizeof(a_int8_l128)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l256)=%u | a_int8_l256=", sizeof(a_int8_l256));
	for_each_vector_element(a_int8_l256,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l256.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l256)=%u | o_int8_l256=", sizeof(o_int8_l256));
	for_each_vector_element(o_int8_l256,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l256.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l256, &a_int8_l256, sizeof(a_int8_l256)) == 0 );
	assert ( bcmp(&o_int8_l256, &a_int8_l256, sizeof(a_int8_l256)) == 0 );

	fprintf(stdout, "sizeof(a_int8_l512)=%u | a_int8_l512=", sizeof(a_int8_l512));
	for_each_vector_element(a_int8_l512,int32_t,index)
		fprintf(stdout, "%lu,", a_int8_l512.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int8_l512)=%u | o_int8_l512=", sizeof(o_int8_l512));
	for_each_vector_element(o_int8_l512,int32_t,index)
		fprintf(stdout, "%lu,", o_int8_l512.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int8_l512, &a_int8_l512, sizeof(a_int8_l512)) == 0 );
	assert ( bcmp(&o_int8_l512, &a_int8_l512, sizeof(a_int8_l512)) == 0 );



	fprintf(stdout, "sizeof(a_int16_l2)=%u | a_int16_l2=", sizeof(a_int16_l2));
	for_each_vector_element(a_int16_l2,int16_t,index)
		fprintf(stdout, "%lu,", a_int16_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l2)=%u | o_int16_l2=", sizeof(o_int16_l2));
	for_each_vector_element(o_int16_l2,int16_t,index)
		fprintf(stdout, "%lu,", o_int16_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l2, &a_int16_l2, sizeof(a_int16_l2)) == 0 );
	assert ( bcmp(&o_int16_l2, &a_int16_l2, sizeof(a_int16_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l4)=%u | a_int16_l4=", sizeof(a_int16_l4));
	for_each_vector_element(a_int16_l4,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l4)=%u | o_int16_l4=", sizeof(o_int16_l4));
	for_each_vector_element(o_int16_l4,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l4, &a_int16_l4, sizeof(a_int16_l4)) == 0 );
	assert ( bcmp(&o_int16_l4, &a_int16_l4, sizeof(a_int16_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l8)=%u | a_int16_l8=", sizeof(a_int16_l8));
	for_each_vector_element(a_int16_l8,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l8)=%u | o_int16_l8=", sizeof(o_int16_l8));
	for_each_vector_element(o_int16_l8,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l8, &a_int16_l8, sizeof(a_int16_l8)) == 0 );
	assert ( bcmp(&o_int16_l8, &a_int16_l8, sizeof(a_int16_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l16)=%u | a_int16_l16=", sizeof(a_int16_l16));
	for_each_vector_element(a_int16_l16,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l16)=%u | o_int16_l16=", sizeof(o_int16_l16));
	for_each_vector_element(o_int16_l16,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l16, &a_int16_l16, sizeof(a_int16_l16)) == 0 );
	assert ( bcmp(&o_int16_l16, &a_int16_l16, sizeof(a_int16_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l32)=%u | a_int16_l32=", sizeof(a_int16_l32));
	for_each_vector_element(a_int16_l32,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l32)=%u | o_int16_l32=", sizeof(o_int16_l32));
	for_each_vector_element(o_int16_l32,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l32, &a_int16_l32, sizeof(a_int16_l32)) == 0 );
	assert ( bcmp(&o_int16_l32, &a_int16_l32, sizeof(a_int16_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l64)=%u | a_int16_l64=", sizeof(a_int16_l64));
	for_each_vector_element(a_int16_l64,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l64)=%u | o_int16_l64=", sizeof(o_int16_l64));
	for_each_vector_element(o_int16_l64,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l64, &a_int16_l64, sizeof(a_int16_l64)) == 0 );
	assert ( bcmp(&o_int16_l64, &a_int16_l64, sizeof(a_int16_l64)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l128)=%u | a_int16_l128=", sizeof(a_int16_l128));
	for_each_vector_element(a_int16_l128,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l128.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l128)=%u | o_int16_l128=", sizeof(o_int16_l128));
	for_each_vector_element(o_int16_l128,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l128.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l128, &a_int16_l128, sizeof(a_int16_l128)) == 0 );
	assert ( bcmp(&o_int16_l128, &a_int16_l128, sizeof(a_int16_l128)) == 0 );

	fprintf(stdout, "sizeof(a_int16_l256)=%u | a_int16_l256=", sizeof(a_int16_l256));
	for_each_vector_element(a_int16_l256,int32_t,index)
		fprintf(stdout, "%lu,", a_int16_l256.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int16_l256)=%u | o_int16_l256=", sizeof(o_int16_l256));
	for_each_vector_element(o_int16_l256,int32_t,index)
		fprintf(stdout, "%lu,", o_int16_l256.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int16_l256, &a_int16_l256, sizeof(a_int16_l256)) == 0 );
	assert ( bcmp(&o_int16_l256, &a_int16_l256, sizeof(a_int16_l256)) == 0 );


	fprintf(stdout, "sizeof(a_int32_l2)=%u | a_int32_l2=", sizeof(a_int32_l2));
	for_each_vector_element(a_int32_l2,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l2)=%u | o_int32_l2=", sizeof(o_int32_l2));
	for_each_vector_element(o_int32_l2,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l2, &a_int32_l2, sizeof(a_int32_l2)) == 0 );
	assert ( bcmp(&o_int32_l2, &a_int32_l2, sizeof(a_int32_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l4)=%u | a_int32_l4=", sizeof(a_int32_l4));
	for_each_vector_element(a_int32_l4,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l4)=%u | o_int32_l4=", sizeof(o_int32_l4));
	for_each_vector_element(o_int32_l4,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l4, &a_int32_l4, sizeof(a_int32_l4)) == 0 );
	assert ( bcmp(&o_int32_l4, &a_int32_l4, sizeof(a_int32_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l8)=%u | a_int32_l8=", sizeof(a_int32_l8));
	for_each_vector_element(a_int32_l8,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l8)=%u | o_int32_l8=", sizeof(o_int32_l8));
	for_each_vector_element(o_int32_l8,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l8, &a_int32_l8, sizeof(a_int32_l8)) == 0 );
	assert ( bcmp(&o_int32_l8, &a_int32_l8, sizeof(a_int32_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l16)=%u | a_int32_l16=", sizeof(a_int32_l16));
	for_each_vector_element(a_int32_l16,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l16)=%u | o_int32_l16=", sizeof(o_int32_l16));
	for_each_vector_element(o_int32_l16,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l16, &a_int32_l16, sizeof(a_int32_l16)) == 0 );
	assert ( bcmp(&o_int32_l16, &a_int32_l16, sizeof(a_int32_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l32)=%u | a_int32_l32=", sizeof(a_int32_l32));
	for_each_vector_element(a_int32_l32,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l32)=%u | o_int32_l32=", sizeof(o_int32_l32));
	for_each_vector_element(o_int32_l32,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l32, &a_int32_l32, sizeof(a_int32_l32)) == 0 );
	assert ( bcmp(&o_int32_l32, &a_int32_l32, sizeof(a_int32_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l64)=%u | a_int32_l64=", sizeof(a_int32_l64));
	for_each_vector_element(a_int32_l64,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l64)=%u | o_int32_l64=", sizeof(o_int32_l64));
	for_each_vector_element(o_int32_l64,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l64, &a_int32_l64, sizeof(a_int32_l64)) == 0 );
	assert ( bcmp(&o_int32_l64, &a_int32_l64, sizeof(a_int32_l64)) == 0 );

	fprintf(stdout, "sizeof(a_int32_l128)=%u | a_int32_l128=", sizeof(a_int32_l128));
	for_each_vector_element(a_int32_l128,int32_t,index)
		fprintf(stdout, "%lu,", a_int32_l128.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int32_l128)=%u | o_int32_l128=", sizeof(o_int32_l128));
	for_each_vector_element(o_int32_l128,int32_t,index)
		fprintf(stdout, "%lu,", o_int32_l128.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int32_l128, &a_int32_l128, sizeof(a_int32_l128)) == 0 );
	assert ( bcmp(&o_int32_l128, &a_int32_l128, sizeof(a_int32_l128)) == 0 );


	fprintf(stdout, "sizeof(a_int64_l2)=%u | a_int64_l2=", sizeof(a_int64_l2));
	for_each_vector_element(a_int64_l2,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l2.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l2)=%u | o_int64_l2=", sizeof(o_int64_l2));
	for_each_vector_element(o_int64_l2,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l2.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l2, &a_int64_l2, sizeof(a_int64_l2)) == 0 );
	assert ( bcmp(&o_int64_l2, &a_int64_l2, sizeof(a_int64_l2)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l4)=%u | a_int64_l4=", sizeof(a_int64_l4));
	for_each_vector_element(a_int64_l4,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l4.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l4)=%u | o_int64_l4=", sizeof(o_int64_l4));
	for_each_vector_element(o_int64_l4,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l4.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l4, &a_int64_l4, sizeof(a_int64_l4)) == 0 );
	assert ( bcmp(&o_int64_l4, &a_int64_l4, sizeof(a_int64_l4)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l8)=%u | a_int64_l8=", sizeof(a_int64_l8));
	for_each_vector_element(a_int64_l8,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l8.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l8)=%u | o_int64_l8=", sizeof(o_int64_l8));
	for_each_vector_element(o_int64_l8,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l8.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l8, &a_int64_l8, sizeof(a_int64_l8)) == 0 );
	assert ( bcmp(&o_int64_l8, &a_int64_l8, sizeof(a_int64_l8)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l16)=%u | a_int64_l16=", sizeof(a_int64_l16));
	for_each_vector_element(a_int64_l16,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l16.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l16)=%u | o_int64_l16=", sizeof(o_int64_l16));
	for_each_vector_element(o_int64_l16,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l16.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l16, &a_int64_l16, sizeof(a_int64_l16)) == 0 );
	assert ( bcmp(&o_int64_l16, &a_int64_l16, sizeof(a_int64_l16)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l32)=%u | a_int64_l32=", sizeof(a_int64_l32));
	for_each_vector_element(a_int64_l32,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l32.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l32)=%u | o_int64_l32=", sizeof(o_int64_l32));
	for_each_vector_element(o_int64_l32,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l32.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l32, &a_int64_l32, sizeof(a_int64_l32)) == 0 );
	assert ( bcmp(&o_int64_l32, &a_int64_l32, sizeof(a_int64_l32)) == 0 );

	fprintf(stdout, "sizeof(a_int64_l64)=%u | a_int64_l64=", sizeof(a_int64_l64));
	for_each_vector_element(a_int64_l64,int64_t,index)
		fprintf(stdout, "%lu,", a_int64_l64.i[index]);
	fprintf(stdout, "\b \n");
	fprintf(stdout, "sizeof(o_int64_l64)=%u | o_int64_l64=", sizeof(o_int64_l64));
	for_each_vector_element(o_int64_l64,int64_t,index)
		fprintf(stdout, "%lu,", o_int64_l64.i[index]);
	fprintf(stdout, "\b \n\n");
	assert ( memcmp(&o_int64_l64, &a_int64_l64, sizeof(a_int64_l64)) == 0 );
	assert ( bcmp(&o_int64_l64, &a_int64_l64, sizeof(a_int64_l64)) == 0 );

	return 0;
}
