#include <stdlib.h>
#include <stdio.h>
#include <types.h>
#include <vectorization/vector_types.h>
#include <vectorization/primitives/vector_primitives_compare.h>
#include <external/intel/immintrin.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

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


void test_vector_cmpeq(void);
void test_vector_cmpge(void);
void test_vector_cmple(void);
void test_vector_cmpgt(void);
void test_vector_cmplt(void);
void init_vectors_equal(void);
void init_vectors_different(void);
void init_vectors_random(void);

int
main(void)
{
	srand48(909909);

	fprintf(stdout, "\n__________________________________________________________________________\n");
	fprintf(stdout, " Vectorized compare for equality of different numbers (cmpeq):\n\n");

	init_vectors_different();
	test_vector_cmpeq();

	fprintf(stdout, "\n__________________________________________________________________________\n");
	fprintf(stdout, " Vectorized compare for equality of equal numbers (cmpeq):\n\n");

	init_vectors_equal();
	test_vector_cmpeq();

	fprintf(stdout, "\n__________________________________________________________________________\n");
	fprintf(stdout, " Vectorized compare for equality of random numbers (cmpeq):\n\n");

	init_vectors_random();
	test_vector_cmpeq();

	return 0;
}

void
test_vector_cmpeq(void)
{
	uint8_t 	serial_maskb_uint8_l2 = 0, vec_maskb_uint8_l2 = 0;
	uint8_t 	serial_maskb_uint16_l2 = 0, vec_maskb_uint16_l2 = 0;
	uint8_t 	serial_maskb_uint32_l2 = 0, vec_maskb_uint32_l2 = 0;
	uint8_t 	serial_maskb_uint64_l2 = 0, vec_maskb_uint64_l2 = 0;

	uint8_t 	serial_maskb_uint8_l4 = 0, vec_maskb_uint8_l4 = 0;
	uint8_t 	serial_maskb_uint16_l4 = 0, vec_maskb_uint16_l4 = 0;
	uint8_t 	serial_maskb_uint32_l4 = 0, vec_maskb_uint32_l4 = 0;
	uint8_t 	serial_maskb_uint64_l4 = 0, vec_maskb_uint64_l4 = 0;

	uint8_t 	serial_maskb_uint8_l8 = 0, vec_maskb_uint8_l8 = 0;
	uint8_t 	serial_maskb_uint16_l8 = 0, vec_maskb_uint16_l8 = 0;
	uint8_t 	serial_maskb_uint32_l8 = 0, vec_maskb_uint32_l8 = 0;
	uint8_t 	serial_maskb_uint64_l8 = 0, vec_maskb_uint64_l8 = 0;

	uint16_t	serial_masks_uint8_l16 = 0, vec_masks_uint8_l16 = 0;
	uint16_t	serial_masks_uint16_l16 = 0, vec_masks_uint16_l16 = 0;
	uint16_t	serial_masks_uint32_l16 = 0, vec_masks_uint32_l16 = 0;
	uint16_t	serial_masks_uint64_l16 = 0, vec_masks_uint64_l16 = 0;

	uint32_t	serial_maskl_uint8_l32 = 0, vec_maskl_uint8_l32 = 0;
	uint32_t	serial_maskl_uint16_l32 = 0, vec_maskl_uint16_l32 = 0;
	uint32_t	serial_maskl_uint32_l32 = 0, vec_maskl_uint32_l32 = 0;
	uint32_t	serial_maskl_uint64_l32 = 0, vec_maskl_uint64_l32 = 0;

	uint64_t	serial_maskll_uint8_l64 = 0, vec_maskll_uint8_l64 = 0;
	uint64_t	serial_maskll_uint16_l64 = 0, vec_maskll_uint16_l64 = 0;
	uint64_t	serial_maskll_uint32_l64 = 0, vec_maskll_uint32_l64 = 0;
	uint64_t	serial_maskll_uint64_l64 = 0, vec_maskll_uint64_l64 = 0;

	uint64_t	serial_maskll_uint8_l128[2] = { 0 }, vec_maskll_uint8_l128[2] = { 0 };
	uint64_t	serial_maskll_uint16_l128[2] = { 0 }, vec_maskll_uint16_l128[2] = { 0 };
	uint64_t	serial_maskll_uint32_l128[2] = { 0 }, vec_maskll_uint32_l128[2] = { 0 };

	uint64_t	serial_maskll_uint16_l256[4] = { 0 }, vec_maskll_uint16_l256[4] = { 0 };
	uint64_t	serial_maskll_uint8_l256[4] = { 0 }, vec_maskll_uint8_l256[4] = { 0 };

	uint64_t	serial_maskll_uint8_l512[8] = { 0 }, vec_maskll_uint8_l512[8] = { 0 };

	uint8_t 	serial_maskb_int8_l2 = 0, vec_maskb_int8_l2 = 0;
	uint8_t 	serial_maskb_int16_l2 = 0, vec_maskb_int16_l2 = 0;
	uint8_t 	serial_maskb_int32_l2 = 0, vec_maskb_int32_l2 = 0;
	uint8_t 	serial_maskb_int64_l2 = 0, vec_maskb_int64_l2 = 0;

	uint8_t 	serial_maskb_int8_l4 = 0, vec_maskb_int8_l4 = 0;
	uint8_t 	serial_maskb_int16_l4 = 0, vec_maskb_int16_l4 = 0;
	uint8_t 	serial_maskb_int32_l4 = 0, vec_maskb_int32_l4 = 0;
	uint8_t 	serial_maskb_int64_l4 = 0, vec_maskb_int64_l4 = 0;

	uint8_t 	serial_maskb_int8_l8 = 0, vec_maskb_int8_l8 = 0;
	uint8_t 	serial_maskb_int16_l8 = 0, vec_maskb_int16_l8 = 0;
	uint8_t 	serial_maskb_int32_l8 = 0, vec_maskb_int32_l8 = 0;
	uint8_t 	serial_maskb_int64_l8 = 0, vec_maskb_int64_l8 = 0;

	uint16_t	serial_masks_int8_l16 = 0, vec_masks_int8_l16 = 0;
	uint16_t	serial_masks_int16_l16 = 0, vec_masks_int16_l16 = 0;
	uint16_t	serial_masks_int32_l16 = 0, vec_masks_int32_l16 = 0;
	uint16_t	serial_masks_int64_l16 = 0, vec_masks_int64_l16 = 0;

	uint32_t	serial_maskl_int8_l32 = 0, vec_maskl_int8_l32 = 0;
	uint32_t	serial_maskl_int16_l32 = 0, vec_maskl_int16_l32 = 0;
	uint32_t	serial_maskl_int32_l32 = 0, vec_maskl_int32_l32 = 0;
	uint32_t	serial_maskl_int64_l32 = 0, vec_maskl_int64_l32 = 0;

	uint64_t	serial_maskll_int8_l64 = 0, vec_maskll_int8_l64 = 0;
	uint64_t	serial_maskll_int16_l64 = 0, vec_maskll_int16_l64 = 0;
	uint64_t	serial_maskll_int32_l64 = 0, vec_maskll_int32_l64 = 0;
	uint64_t	serial_maskll_int64_l64 = 0, vec_maskll_int64_l64 = 0;

	uint64_t	serial_maskll_int8_l128[2] = { 0 }, vec_maskll_int8_l128[2] = { 0 };
	uint64_t	serial_maskll_int16_l128[2] = { 0 }, vec_maskll_int16_l128[2] = { 0 };
	uint64_t	serial_maskll_int32_l128[2] = { 0 }, vec_maskll_int32_l128[2] = { 0 };

	uint64_t	serial_maskll_int16_l256[4] = { 0 }, vec_maskll_int16_l256[4] = { 0 };
	uint64_t	serial_maskll_int8_l256[4] = { 0 }, vec_maskll_int8_l256[4] = { 0 };

	uint64_t	serial_maskll_int8_l512[8] = { 0 }, vec_maskll_int8_l512[8] = { 0 };

	vector_primitive_cmpeq_uint8l2(&a_uint8_l2, &b_uint8_l2, &vec_maskb_uint8_l2);
	vector_primitive_cmpeq_uint16l2(&a_uint16_l2, &b_uint16_l2, &vec_maskb_uint16_l2);
	vector_primitive_cmpeq_uint32l2(&a_uint32_l2, &b_uint32_l2, &vec_maskb_uint32_l2);
	vector_primitive_cmpeq_uint64l2(&a_uint64_l2, &b_uint64_l2, &vec_maskb_uint64_l2);

	vector_primitive_cmpeq_uint8l4(&a_uint8_l4, &b_uint8_l4, &vec_maskb_uint8_l4);
	vector_primitive_cmpeq_uint16l4(&a_uint16_l4, &b_uint16_l4, &vec_maskb_uint16_l4);
	vector_primitive_cmpeq_uint32l4(&a_uint32_l4, &b_uint32_l4, &vec_maskb_uint32_l4);
	vector_primitive_cmpeq_uint64l4(&a_uint64_l4, &b_uint64_l4, &vec_maskb_uint64_l4);

	vector_primitive_cmpeq_uint8l8(&a_uint8_l8, &b_uint8_l8, &vec_maskb_uint8_l8);
	vector_primitive_cmpeq_uint16l8(&a_uint16_l8, &b_uint16_l8, &vec_maskb_uint16_l8);
	vector_primitive_cmpeq_uint32l8(&a_uint32_l8, &b_uint32_l8, &vec_maskb_uint32_l8);
	vector_primitive_cmpeq_uint64l8(&a_uint64_l8, &b_uint64_l8, &vec_maskb_uint64_l8);

	vector_primitive_cmpeq_uint8l16(&a_uint8_l16, &b_uint8_l16, &vec_masks_uint8_l16);
	vector_primitive_cmpeq_uint16l16(&a_uint16_l16, &b_uint16_l16, &vec_masks_uint16_l16);
	vector_primitive_cmpeq_uint32l16(&a_uint32_l16, &b_uint32_l16, &vec_masks_uint32_l16);
	vector_primitive_cmpeq_uint64l16(&a_uint64_l16, &b_uint64_l16, &vec_masks_uint64_l16);

	vector_primitive_cmpeq_uint8l32(&a_uint8_l32, &b_uint8_l32, &vec_maskl_uint8_l32);
	vector_primitive_cmpeq_uint16l32(&a_uint16_l32, &b_uint16_l32, &vec_maskl_uint16_l32);
	vector_primitive_cmpeq_uint32l32(&a_uint32_l32, &b_uint32_l32, NULL);//&vec_maskl_uint32_l32);
	vector_primitive_cmpeq_uint64l32(&a_uint64_l32, &b_uint64_l32, &vec_maskl_uint64_l32);

	vector_primitive_cmpeq_uint8l64(&a_uint8_l64, &b_uint8_l64, &vec_maskll_uint8_l64);
	vector_primitive_cmpeq_uint16l64(&a_uint16_l64, &b_uint16_l64, &vec_maskll_uint16_l64);
	vector_primitive_cmpeq_uint32l64(&a_uint32_l64, &b_uint32_l64, &vec_maskll_uint32_l64);
	vector_primitive_cmpeq_uint64l64(&a_uint64_l64, &b_uint64_l64, &vec_maskll_uint64_l64);

	vector_primitive_cmpeq_uint8l128(&a_uint8_l128, &b_uint8_l128, vec_maskll_uint8_l128);
	vector_primitive_cmpeq_uint16l128(&a_uint16_l128, &b_uint16_l128, vec_maskll_uint16_l128);
	vector_primitive_cmpeq_uint32l128(&a_uint32_l128, &b_uint32_l128, vec_maskll_uint32_l128);

	vector_primitive_cmpeq_uint8l256(&a_uint8_l256, &b_uint8_l256, vec_maskll_uint8_l256);
	vector_primitive_cmpeq_uint16l256(&a_uint16_l256, &b_uint16_l256, vec_maskll_uint16_l256);

	vector_primitive_cmpeq_uint8l512(&a_uint8_l512, &b_uint8_l512, vec_maskll_uint8_l512);

	vector_primitive_cmpeq_int8l2(&a_int8_l2, &b_int8_l2, &vec_maskb_int8_l2);
	vector_primitive_cmpeq_int16l2(&a_int16_l2, &b_int16_l2, &vec_maskb_int16_l2);
	vector_primitive_cmpeq_int32l2(&a_int32_l2, &b_int32_l2, &vec_maskb_int32_l2);
	vector_primitive_cmpeq_int64l2(&a_int64_l2, &b_int64_l2, &vec_maskb_int64_l2);

	vector_primitive_cmpeq_int8l4(&a_int8_l4, &b_int8_l4, &vec_maskb_int8_l4);
	vector_primitive_cmpeq_int16l4(&a_int16_l4, &b_int16_l4, &vec_maskb_int16_l4);
	vector_primitive_cmpeq_int32l4(&a_int32_l4, &b_int32_l4, &vec_maskb_int32_l4);
	vector_primitive_cmpeq_int64l4(&a_int64_l4, &b_int64_l4, &vec_maskb_int64_l4);

	vector_primitive_cmpeq_int8l8(&a_int8_l8, &b_int8_l8, &vec_maskb_int8_l8);
	vector_primitive_cmpeq_int16l8(&a_int16_l8, &b_int16_l8, &vec_maskb_int16_l8);
	vector_primitive_cmpeq_int32l8(&a_int32_l8, &b_int32_l8, &vec_maskb_int32_l8);
	vector_primitive_cmpeq_int64l8(&a_int64_l8, &b_int64_l8, &vec_maskb_int64_l8);

	vector_primitive_cmpeq_int8l16(&a_int8_l16, &b_int8_l16, &vec_masks_int8_l16);
	vector_primitive_cmpeq_int16l16(&a_int16_l16, &b_int16_l16, &vec_masks_int16_l16);
	vector_primitive_cmpeq_int32l16(&a_int32_l16, &b_int32_l16, &vec_masks_int32_l16);
	vector_primitive_cmpeq_int64l16(&a_int64_l16, &b_int64_l16, &vec_masks_int64_l16);

	vector_primitive_cmpeq_int8l32(&a_int8_l32, &b_int8_l32, &vec_maskl_int8_l32);
	vector_primitive_cmpeq_int16l32(&a_int16_l32, &b_int16_l32, &vec_maskl_int16_l32);
	vector_primitive_cmpeq_int32l32(&a_int32_l32, &b_int32_l32, &vec_maskl_int32_l32);
	vector_primitive_cmpeq_int64l32(&a_int64_l32, &b_int64_l32, &vec_maskl_int64_l32);

	vector_primitive_cmpeq_int8l64(&a_int8_l64, &b_int8_l64, &vec_maskll_int8_l64);
	vector_primitive_cmpeq_int16l64(&a_int16_l64, &b_int16_l64, &vec_maskll_int16_l64);
	vector_primitive_cmpeq_int32l64(&a_int32_l64, &b_int32_l64, &vec_maskll_int32_l64);
	vector_primitive_cmpeq_int64l64(&a_int64_l64, &b_int64_l64, &vec_maskll_int64_l64);

	vector_primitive_cmpeq_int8l128(&a_int8_l128, &b_int8_l128, vec_maskll_int8_l128);
	vector_primitive_cmpeq_int16l128(&a_int16_l128, &b_int16_l128, vec_maskll_int16_l128);
	vector_primitive_cmpeq_int32l128(&a_int32_l128, &b_int32_l128, vec_maskll_int32_l128);

	vector_primitive_cmpeq_int8l256(&a_int8_l256, &b_int8_l256, vec_maskll_int8_l256);
	vector_primitive_cmpeq_int16l256(&a_int16_l256, &b_int16_l256, vec_maskll_int16_l256);

	vector_primitive_cmpeq_int8l512(&a_int8_l512, &b_int8_l512, vec_maskll_int8_l512);

#define TEST_VECTOR_CMPEQ(serial_mask,vec_mask,type,length,tag,mask_length) \
	for_each_vector_element(a_ ## type ## _l ## length,type ## _t,index) { \
		fprintf(stdout, "%s: [%u]: %" # tag " ?= %" # tag ". (%d)\n", # type, index, a_ ## type ## _l ## length.tag[index], \
			b_ ## type ## _l ## length.tag[index], \
			(a_ ## type ## _l ## length.tag[index]) == (b_ ## type ## _l ## length.tag[index]) ? 1 : 0); \
	}	\
	if ( length > 64 ) { \
		for ( unsigned int mask_i = 0, index = 0; mask_i < (mask_length); ++mask_i ) { \
			(serial_mask)[mask_i] = 0; \
			unsigned int bit_i = 0; \
			while ( index < ((mask_i + 1) * sizeof((serial_mask)[0]) * 8) ) { \
				const ulonglong tmp = a_ ## type ## _l ## length.tag[index] == b_ ## type ## _l ## length.tag[index]; \
				(serial_mask)[mask_i] |= tmp << (bit_i++); \
				++index; \
			} \
		} \
		fprintf(stdout, " ==> serial_mask=0x"); \
		for ( unsigned int mask_i = (mask_length - 1); mask_i > 0; --mask_i ) \
			fprintf(stdout, "%8.8lx_", (serial_mask)[mask_i]); \
		fprintf(stdout, "%8.8lx.\n ==> vec_mask   =0x", (serial_mask)[0]); \
		for ( unsigned int mask_i = (mask_length - 1); mask_i > 0; --mask_i ) \
			fprintf(stdout, "%8.8lx_", (vec_mask)[mask_i]); \
		fprintf(stdout, "%8.8lx.\n", (vec_mask)[0]); \
		for ( unsigned int mask_i = 0; mask_i < (mask_length); ++mask_i ) \
			assert ( (serial_mask)[mask_i] == (vec_mask)[mask_i] ); \
	} else { \
		for ( unsigned int index = 0; index < (length); ++index ) { \
			const ulonglong tmp = a_ ## type ## _l ## length.tag[index] == b_ ## type ## _l ## length.tag[index]; \
			(serial_mask)[0] |= tmp << index; \
		} \
		fprintf(stdout, " ==> serial_mask=0x%lx \n ==> vec_mask   =0x%lx.\n", (serial_mask)[0], (vec_mask)[0]); \
		assert ( (serial_mask)[0] == (vec_mask)[0] ); \
	} \

	fprintf(stdout, "vector cmpeq results for 16bit unsigned:\n");
	TEST_VECTOR_CMPEQ(&serial_maskb_uint8_l2,&vec_maskb_uint8_l2,uint8,2,u,1);

	fprintf(stdout, "vector cmpeq results for 32bit unsigned:\n");
	TEST_VECTOR_CMPEQ(&serial_maskb_uint8_l4,&vec_maskb_uint8_l4,uint8,4,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint16_l2,&vec_maskb_uint16_l2,uint16,2,u,1);

	fprintf(stdout, "vector cmpeq results for 64bit unsigned:\n");
	TEST_VECTOR_CMPEQ(&serial_maskb_uint8_l8,&vec_maskb_uint8_l8,uint8,8,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint16_l4,&vec_maskb_uint16_l4,uint16,4,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint32_l2,&vec_maskb_uint32_l2,uint32,2,u,1);

	fprintf(stdout, "vector cmpeq results for 128bit unsigned:\n");
	TEST_VECTOR_CMPEQ(&serial_masks_uint8_l16,&vec_masks_uint8_l16,uint8,16,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint16_l8,&vec_maskb_uint16_l8,uint16,8,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint32_l4,&vec_maskb_uint32_l4,uint32,4,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint64_l2,&vec_maskb_uint64_l2,uint64,2,u,1);

	fprintf(stdout, "vector cmpeq results for 256bit unsigned:\n");
	TEST_VECTOR_CMPEQ(&serial_maskl_uint8_l32,&vec_maskl_uint8_l32,uint8,32,u,1);
	TEST_VECTOR_CMPEQ(&serial_masks_uint16_l16,&vec_masks_uint16_l16,uint16,16,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint32_l8,&vec_maskb_uint32_l8,uint32,8,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint64_l4,&vec_maskb_uint64_l4,uint64,4,u,1);

	fprintf(stdout, "vector cmpeq results for 512bit unsigned:\n");
	TEST_VECTOR_CMPEQ(&serial_maskll_uint8_l64,&vec_maskll_uint8_l64,uint8,64,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskl_uint16_l32,&vec_maskl_uint16_l32,uint16,32,u,1);
	TEST_VECTOR_CMPEQ(&serial_masks_uint32_l16,&vec_masks_uint32_l16,uint32,16,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_uint64_l8,&vec_maskb_uint64_l8,uint64,8,u,1);

	fprintf(stdout, "vector cmpeq results for 1024bit unsigned:\n");
	TEST_VECTOR_CMPEQ(serial_maskll_uint8_l128,vec_maskll_uint8_l128,uint8,128,u,2);
	TEST_VECTOR_CMPEQ(&serial_maskll_uint16_l64,&vec_maskll_uint16_l64,uint16,64,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskl_uint32_l32,&vec_maskl_uint32_l32,uint32,32,u,1);
	TEST_VECTOR_CMPEQ(&serial_masks_uint64_l16,&vec_masks_uint64_l16,uint64,16,u,1);

	fprintf(stdout, "vector cmpeq results for 2048bit unsigned:\n");
	TEST_VECTOR_CMPEQ(serial_maskll_uint8_l256,vec_maskll_uint8_l256,uint8,256,u,4);
	TEST_VECTOR_CMPEQ(serial_maskll_uint16_l128,vec_maskll_uint16_l128,uint16,128,u,2);
	TEST_VECTOR_CMPEQ(&serial_maskll_uint32_l64,&vec_maskll_uint32_l64,uint32,64,u,1);
	TEST_VECTOR_CMPEQ(&serial_maskl_uint64_l32,&vec_maskl_uint64_l32,uint64,32,u,1);

	fprintf(stdout, "vector cmpeq results for 4096bit unsigned:\n");
	TEST_VECTOR_CMPEQ(serial_maskll_uint8_l512,vec_maskll_uint8_l512,uint8,512,u,8);
	TEST_VECTOR_CMPEQ(serial_maskll_uint16_l256,vec_maskll_uint16_l256,uint16,256,u,4);
	TEST_VECTOR_CMPEQ(serial_maskll_uint32_l128,vec_maskll_uint32_l128,uint32,128,u,2);
	TEST_VECTOR_CMPEQ(&serial_maskll_uint64_l64,&vec_maskll_uint64_l64,uint64,64,u,1);

	fprintf(stdout, "vector cmpeq results for 16bit signed:\n");
	TEST_VECTOR_CMPEQ(&serial_maskb_int8_l2,&vec_maskb_int8_l2,int8,2,i,1);

	fprintf(stdout, "vector cmpeq results for 32bit signed:\n");
	TEST_VECTOR_CMPEQ(&serial_maskb_int8_l4,&vec_maskb_int8_l4,int8,4,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int16_l2,&vec_maskb_int16_l2,int16,2,i,1);

	fprintf(stdout, "vector cmpeq results for 64bit signed:\n");
	TEST_VECTOR_CMPEQ(&serial_maskb_int8_l8,&vec_maskb_int8_l8,int8,8,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int16_l4,&vec_maskb_int16_l4,int16,4,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int32_l2,&vec_maskb_int32_l2,int32,2,i,1);

	fprintf(stdout, "vector cmpeq results for 128bit signed:\n");
	TEST_VECTOR_CMPEQ(&serial_masks_int8_l16,&vec_masks_int8_l16,int8,16,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int16_l8,&vec_maskb_int16_l8,int16,8,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int32_l4,&vec_maskb_int32_l4,int32,4,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int64_l2,&vec_maskb_int64_l2,int64,2,i,1);

	fprintf(stdout, "vector cmpeq results for 256bit signed:\n");
	TEST_VECTOR_CMPEQ(&serial_maskl_int8_l32,&vec_maskl_int8_l32,int8,32,i,1);
	TEST_VECTOR_CMPEQ(&serial_masks_int16_l16,&vec_masks_int16_l16,int16,16,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int32_l8,&vec_maskb_int32_l8,int32,8,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int64_l4,&vec_maskb_int64_l4,int64,4,i,1);

	fprintf(stdout, "vector cmpeq results for 512bit signed:\n");
	TEST_VECTOR_CMPEQ(&serial_maskll_int8_l64,&vec_maskll_int8_l64,int8,64,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskl_int16_l32,&vec_maskl_int16_l32,int16,32,i,1);
	TEST_VECTOR_CMPEQ(&serial_masks_int32_l16,&vec_masks_int32_l16,int32,16,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskb_int64_l8,&vec_maskb_int64_l8,int64,8,i,1);

	fprintf(stdout, "vector cmpeq results for 1024bit signed:\n");
	TEST_VECTOR_CMPEQ(serial_maskll_int8_l128,vec_maskll_int8_l128,int8,128,i,2);
	TEST_VECTOR_CMPEQ(&serial_maskll_int16_l64,&vec_maskll_int16_l64,int16,64,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskl_int32_l32,&vec_maskl_int32_l32,int32,32,i,1);
	TEST_VECTOR_CMPEQ(&serial_masks_int64_l16,&vec_masks_int64_l16,int64,16,i,1);

	fprintf(stdout, "vector cmpeq results for 2048bit signed:\n");
	TEST_VECTOR_CMPEQ(serial_maskll_int8_l256,vec_maskll_int8_l256,int8,256,i,4);
	TEST_VECTOR_CMPEQ(serial_maskll_int16_l128,vec_maskll_int16_l128,int16,128,i,2);
	TEST_VECTOR_CMPEQ(&serial_maskll_int32_l64,&vec_maskll_int32_l64,int32,64,i,1);
	TEST_VECTOR_CMPEQ(&serial_maskl_int64_l32,&vec_maskl_int64_l32,int64,32,i,1);

	fprintf(stdout, "vector cmpeq results for 4096bit signed:\n");
	TEST_VECTOR_CMPEQ(serial_maskll_int8_l512,vec_maskll_int8_l512,int8,512,i,8);
	TEST_VECTOR_CMPEQ(serial_maskll_int16_l256,vec_maskll_int16_l256,int16,256,i,4);
	TEST_VECTOR_CMPEQ(serial_maskll_int32_l128,vec_maskll_int32_l128,int32,128,i,2);
	TEST_VECTOR_CMPEQ(&serial_maskll_int64_l64,&vec_maskll_int64_l64,int64,64,i,1);

#if 0
	/* ---------------------------------------------------------------- */

	vector_primitive_cmpge_uint8l2(&a_uint8_l2, &b_uint8_l2, maskb);
	vector_primitive_cmpge_uint8l4(&a_uint8_l4, &b_uint8_l4, maskb);
	vector_primitive_cmpge_uint8l8(&a_uint8_l8, &b_uint8_l8, maskb);
	vector_primitive_cmpge_uint8l16(&a_uint8_l16, &b_uint8_l16, masks);
	vector_primitive_cmpge_uint8l32(&a_uint8_l32, &b_uint8_l32, maskl);
	vector_primitive_cmpge_uint8l64(&a_uint8_l64, &b_uint8_l64, maskll);
	vector_primitive_cmpge_uint8l128(&a_uint8_l128, &b_uint8_l128, maskll);
	vector_primitive_cmpge_uint8l256(&a_uint8_l256, &b_uint8_l256, maskll);
	vector_primitive_cmpge_uint8l512(&a_uint8_l512, &b_uint8_l512, maskll);

	/* ---------------------------------------------------------------- */

	vector_primitive_cmple_uint8l2(&a_uint8_l2, &b_uint8_l2, maskb);
	vector_primitive_cmple_uint8l4(&a_uint8_l4, &b_uint8_l4, maskb);
	vector_primitive_cmple_uint8l8(&a_uint8_l8, &b_uint8_l8, maskb);
	vector_primitive_cmple_uint8l16(&a_uint8_l16, &b_uint8_l16, masks);
	vector_primitive_cmple_uint8l32(&a_uint8_l32, &b_uint8_l32, maskl);
	vector_primitive_cmple_uint8l64(&a_uint8_l64, &b_uint8_l64, maskll);
	vector_primitive_cmple_uint8l128(&a_uint8_l128, &b_uint8_l128, maskll);
	vector_primitive_cmple_uint8l256(&a_uint8_l256, &b_uint8_l256, maskll);
	vector_primitive_cmple_uint8l512(&a_uint8_l512, &b_uint8_l512, maskll);

	/* ---------------------------------------------------------------- */

	vector_primitive_cmpgt_uint8l2(&a_uint8_l2, &b_uint8_l2, maskb);
	vector_primitive_cmpgt_uint8l4(&a_uint8_l4, &b_uint8_l4, maskb);
	vector_primitive_cmpgt_uint8l8(&a_uint8_l8, &b_uint8_l8, maskb);
	vector_primitive_cmpgt_uint8l16(&a_uint8_l16, &b_uint8_l16, masks);
	vector_primitive_cmpgt_uint8l32(&a_uint8_l32, &b_uint8_l32, maskl);
	vector_primitive_cmpgt_uint8l64(&a_uint8_l64, &b_uint8_l64, maskll);
	vector_primitive_cmpgt_uint8l128(&a_uint8_l128, &b_uint8_l128, maskll);
	vector_primitive_cmpgt_uint8l256(&a_uint8_l256, &b_uint8_l256, maskll);
	vector_primitive_cmpgt_uint8l512(&a_uint8_l512, &b_uint8_l512, maskll);

	/* ---------------------------------------------------------------- */

	vector_primitive_cmplt_uint8l2(&a_uint8_l2, &b_uint8_l2, maskb);
	vector_primitive_cmplt_uint8l4(&a_uint8_l4, &b_uint8_l4, maskb);
	vector_primitive_cmplt_uint8l8(&a_uint8_l8, &b_uint8_l8, maskb);
	vector_primitive_cmplt_uint8l16(&a_uint8_l16, &b_uint8_l16, masks);
	vector_primitive_cmplt_uint8l32(&a_uint8_l32, &b_uint8_l32, maskl);
	vector_primitive_cmplt_uint8l64(&a_uint8_l64, &b_uint8_l64, maskll);
	vector_primitive_cmplt_uint8l128(&a_uint8_l128, &b_uint8_l128, maskll);
	vector_primitive_cmplt_uint8l256(&a_uint8_l256, &b_uint8_l256, maskll);
	vector_primitive_cmplt_uint8l512(&a_uint8_l512, &b_uint8_l512, maskll);

#endif

	fprintf(stdout, "_________________________________________________________\n");
}

void
init_vectors_equal(void)
{
	for ( int i = 0; i < 2; ++i ) {
		a_int8_l2.i[i] = b_int8_l2.i[i];
		a_int16_l2.i[i] = b_int16_l2.i[i];
		a_int32_l2.i[i] = b_int32_l2.i[i];
		a_int64_l2.i[i] = b_int64_l2.i[i];
		a_uint8_l2.u[i] = b_uint8_l2.u[i];
		a_uint16_l2.u[i] = b_uint16_l2.u[i];
		a_uint32_l2.u[i] = b_uint32_l2.u[i];
		a_uint64_l2.u[i] = b_uint64_l2.u[i];
	}

	for ( int i = 0; i < 4; ++i ) {
		a_int8_l4.i[i] = b_int8_l4.i[i];
		a_int16_l4.i[i] = b_int16_l4.i[i];
		a_int32_l4.i[i] = b_int32_l4.i[i];
		a_int64_l4.i[i] = b_int64_l4.i[i];
		a_uint8_l4.u[i] = b_uint8_l4.u[i];
		a_uint16_l4.u[i] = b_uint16_l4.u[i];
		a_uint32_l4.u[i] = b_uint32_l4.u[i];
		a_uint64_l4.u[i] = b_uint64_l4.u[i];
	}

	for ( int i = 0; i < 8; ++i ) {
		a_int8_l8.i[i] = b_int8_l8.i[i];
		a_int16_l8.i[i] = b_int16_l8.i[i];
		a_int32_l8.i[i] = b_int32_l8.i[i];
		a_int64_l8.i[i] = b_int64_l8.i[i];
		a_uint8_l8.u[i] = b_uint8_l8.u[i];
		a_uint16_l8.u[i] = b_uint16_l8.u[i];
		a_uint32_l8.u[i] = b_uint32_l8.u[i];
		a_uint64_l8.u[i] = b_uint64_l8.u[i];
	}

	for ( int i = 0; i < 16; ++i ) {
		a_int8_l16.i[i] = b_int8_l16.i[i];
		a_int16_l16.i[i] = b_int16_l16.i[i];
		a_int32_l16.i[i] = b_int32_l16.i[i];
		a_int64_l16.i[i] = b_int64_l16.i[i];
		a_uint8_l16.u[i] = b_uint8_l16.u[i];
		a_uint16_l16.u[i] = b_uint16_l16.u[i];
		a_uint32_l16.u[i] = b_uint32_l16.u[i];
		a_uint64_l16.u[i] = b_uint64_l16.u[i];
	}

	for ( int i = 0; i < 32; ++i ) {
		a_int8_l32.i[i] = b_int8_l32.i[i];
		a_int16_l32.i[i] = b_int16_l32.i[i];
		a_int32_l32.i[i] = b_int32_l32.i[i];
		a_int64_l32.i[i] = b_int64_l32.i[i];
		a_uint8_l32.u[i] = b_uint8_l32.u[i];
		a_uint16_l32.u[i] = b_uint16_l32.u[i];
		a_uint32_l32.u[i] = b_uint32_l32.u[i];
		a_uint64_l32.u[i] = b_uint64_l32.u[i];
	}

	for ( int i = 0; i < 64; ++i ) {
		a_int8_l64.i[i] = b_int8_l64.i[i];
		a_int16_l64.i[i] = b_int16_l64.i[i];
		a_int32_l64.i[i] = b_int32_l64.i[i];
		a_int64_l64.i[i] = b_int64_l64.i[i];
		a_uint8_l64.u[i] = b_uint8_l64.u[i];
		a_uint16_l64.u[i] = b_uint16_l64.u[i];
		a_uint32_l64.u[i] = b_uint32_l64.u[i];
		a_uint64_l64.u[i] = b_uint64_l64.u[i];
	}

	for ( int i = 0; i < 128; ++i ) {
		a_int8_l128.i[i] = b_int8_l128.i[i];
		a_int16_l128.i[i] = b_int16_l128.i[i];
		a_int32_l128.i[i] = b_int32_l128.i[i];
		a_uint8_l128.u[i] = b_uint8_l128.u[i];
		a_uint16_l128.u[i] = b_uint16_l128.u[i];
		a_uint32_l128.u[i] = b_uint32_l128.u[i];
	}

	for ( int i = 0; i < 256; ++i ) {
		a_int8_l256.i[i] = b_int8_l256.i[i];
		a_int16_l256.i[i] = b_int16_l256.i[i];
		a_uint8_l256.u[i] = b_uint8_l256.u[i];
		a_uint16_l256.u[i] = b_uint16_l256.u[i];
	}

	for ( int i = 0; i < 512; ++i ) {
		a_int8_l512.i[i] = b_int8_l512.i[i];
		a_uint8_l512.u[i] = b_uint8_l512.u[i];
	}
}

void
init_vectors_different(void)
{
	for ( int i = 0; i < 2; ++i ) {
		a_int8_l2.i[i] = 100;
		b_int8_l2.i[i] = -110;
		a_int16_l2.i[i] = 22000;
		b_int16_l2.i[i] = -23000;
		a_int32_l2.i[i] = 2147483618;
		b_int32_l2.i[i] = 1431655761;
		a_int64_l2.i[i] = 123424342345234;
		b_int64_l2.i[i] = 144346657567232;
		a_uint8_l2.u[i] = 1;
		b_uint8_l2.u[i] = 2;
		a_uint16_l2.u[i] = 1;
		b_uint16_l2.u[i] = 2;
		a_uint32_l2.u[i] = 4294967285;
		b_uint32_l2.u[i] = 1431655761;
		a_uint64_l2.u[i] = 3.6028797019e+16;
		b_uint64_l2.u[i] = 3.6028797013e+16;
	}

	for ( int i = 0; i < 4; ++i ) {
		a_int8_l4.i[i] = 1;
		b_int8_l4.i[i] = 2;
		a_int16_l4.i[i] = 1;
		b_int16_l4.i[i] = 2;
		a_int32_l4.i[i] = 1;
		b_int32_l4.i[i] = 2;
		a_int64_l4.i[i] = 1;
		b_int64_l4.i[i] = 2;
		a_uint8_l4.u[i] = 1;
		b_uint8_l4.u[i] = 2;
		a_uint16_l4.u[i] = 1;
		b_uint16_l4.u[i] = 2;
		a_uint32_l4.u[i] = 1;
		b_uint32_l4.u[i] = 2;
		a_uint64_l4.u[i] = 1;
		b_uint64_l4.u[i] = 2;
	}

	for ( int i = 0; i < 8; ++i ) {
		a_int8_l8.i[i] = 1;
		b_int8_l8.i[i] = -2;
		a_int16_l8.i[i] = -1;
		b_int16_l8.i[i] = 2;
		a_int32_l8.i[i] = -1;
		b_int32_l8.i[i] = 2;
		a_int64_l8.i[i] = -1;
		b_int64_l8.i[i] = -2;
		a_uint8_l8.u[i] = 1;
		b_uint8_l8.u[i] = 2;
		a_uint16_l8.u[i] = 1;
		b_uint16_l8.u[i] = 2;
		a_uint32_l8.u[i] = 1;
		b_uint32_l8.u[i] = 2;
		a_uint64_l8.u[i] = 1;
		b_uint64_l8.u[i] = 2;
	}

	for ( int i = 0; i < 16; ++i ) {
		a_int8_l16.i[i] = 100;
		b_int8_l16.i[i] = -102;
		a_int16_l16.i[i] = -32000;
		b_int16_l16.i[i] = -20000;
		a_int32_l16.i[i] = 434323455;
		b_int32_l16.i[i] = 322343112;
		a_int64_l16.i[i] = 3.6028797019e+16;
		b_int64_l16.i[i] = -3.6028797019e+15;
		a_uint8_l16.u[i] = 1;
		b_uint8_l16.u[i] = 2;
		a_uint16_l16.u[i] = 1;
		b_uint16_l16.u[i] = 2;
		a_uint32_l16.u[i] = 1;
		b_uint32_l16.u[i] = 2;
		a_uint64_l16.u[i] = 1;
		b_uint64_l16.u[i] = 2;
	}

	for ( int i = 0; i < 32; ++i ) {
		a_int8_l32.i[i] = 1;
		b_int8_l32.i[i] = 2;
		a_int16_l32.i[i] = 1;
		b_int16_l32.i[i] = 2;
		a_int32_l32.i[i] = 1;
		b_int32_l32.i[i] = 2;
		a_int64_l32.i[i] = 1;
		b_int64_l32.i[i] = 2;
		a_uint8_l32.u[i] = 1;
		b_uint8_l32.u[i] = 2;
		a_uint16_l32.u[i] = 1;
		b_uint16_l32.u[i] = 2;
		a_uint32_l32.u[i] = 1;
		b_uint32_l32.u[i] = 2;
		a_uint64_l32.u[i] = 1;
		b_uint64_l32.u[i] = 2;
	}

	for ( int i = 0; i < 64; ++i ) {
		a_int8_l64.i[i] = 1;
		b_int8_l64.i[i] = 2;
		a_int16_l64.i[i] = 1;
		b_int16_l64.i[i] = 2;
		a_int32_l64.i[i] = 1;
		b_int32_l64.i[i] = 2;
		a_int64_l64.i[i] = 1;
		b_int64_l64.i[i] = 2;
		a_uint8_l64.u[i] = 1;
		b_uint8_l64.u[i] = 2;
		a_uint16_l64.u[i] = 1;
		b_uint16_l64.u[i] = 2;
		a_uint32_l64.u[i] = 1;
		b_uint32_l64.u[i] = 2;
		a_uint64_l64.u[i] = 1;
		b_uint64_l64.u[i] = 2;
	}

	for ( int i = 0; i < 128; ++i ) {
		a_int8_l128.i[i] = 1;
		b_int8_l128.i[i] = 2;
		a_int16_l128.i[i] = 1;
		b_int16_l128.i[i] = 2;
		a_int32_l128.i[i] = 1;
		b_int32_l128.i[i] = 2;
		a_uint8_l128.u[i] = 1;
		b_uint8_l128.u[i] = 2;
		a_uint16_l128.u[i] = 1;
		b_uint16_l128.u[i] = 2;
		a_uint32_l128.u[i] = 1;
		b_uint32_l128.u[i] = 2;
	}

	for ( int i = 0; i < 256; ++i ) {
		a_int8_l256.i[i] = 1;
		b_int8_l256.i[i] = 2;
		a_int16_l256.i[i] = 1;
		b_int16_l256.i[i] = 2;
		a_uint8_l256.u[i] = 1;
		b_uint8_l256.u[i] = 2;
		a_uint16_l256.u[i] = 1;
		b_uint16_l256.u[i] = 2;
	}

	for ( int i = 0; i < 512; ++i ) {
		a_int8_l512.i[i] = 1;
		b_int8_l512.i[i] = 2;
		a_uint8_l512.u[i] = 1;
		b_uint8_l512.u[i] = 2;
	}
}

void
init_vectors_random(void)
{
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
		a_int8_l64.i[i] = lrand48() % 25;
		b_int8_l64.i[i] = lrand48() % 25;
		a_int16_l64.i[i] = lrand48() % 25;
		b_int16_l64.i[i] = lrand48() % 25;
		a_int32_l64.i[i] = lrand48() % 25;
		b_int32_l64.i[i] = lrand48() % 25;
		a_int64_l64.i[i] = lrand48() % 25;
		b_int64_l64.i[i] = lrand48() % 25;
		a_uint8_l64.u[i] = lrand48() % 25;
		b_uint8_l64.u[i] = lrand48() % 25;
		a_uint16_l64.u[i] = lrand48() % 25;
		b_uint16_l64.u[i] = lrand48() % 25;
		a_uint32_l64.u[i] = lrand48() % 25;
		b_uint32_l64.u[i] = lrand48() % 25;
		a_uint64_l64.u[i] = lrand48() % 25;
		b_uint64_l64.u[i] = lrand48() % 25;
	}

	for ( int i = 0; i < 128; ++i ) {
		a_int8_l128.i[i] = lrand48() % 40;
		b_int8_l128.i[i] = lrand48() % 40;
		a_int16_l128.i[i] = lrand48() % 40;
		b_int16_l128.i[i] = lrand48() % 40;
		a_int32_l128.i[i] = lrand48() % 40;
		b_int32_l128.i[i] = lrand48() % 40;
		a_uint8_l128.u[i] = lrand48() % 40;
		b_uint8_l128.u[i] = lrand48() % 40;
		a_uint16_l128.u[i] = lrand48() % 40;
		b_uint16_l128.u[i] = lrand48() % 40;
		a_uint32_l128.u[i] = lrand48() % 40;
		b_uint32_l128.u[i] = lrand48() % 40;
	}

	for ( int i = 0; i < 256; ++i ) {
		a_int8_l256.i[i] = lrand48() % 30;
		b_int8_l256.i[i] = lrand48() % 30;
		a_int16_l256.i[i] = lrand48() % 30;
		b_int16_l256.i[i] = lrand48() % 30;
		a_uint8_l256.u[i] = lrand48() % 30;
		b_uint8_l256.u[i] = lrand48() % 30;
		a_uint16_l256.u[i] = lrand48() % 30;
		b_uint16_l256.u[i] = lrand48() % 30;
	}

	for ( int i = 0; i < 512; ++i ) {
		a_int8_l512.i[i] = lrand48() % 60;
		b_int8_l512.i[i] = lrand48() % 60;
		a_uint8_l512.u[i] = lrand48() % 60;
		b_uint8_l512.u[i] = lrand48() % 60;
	}
}

