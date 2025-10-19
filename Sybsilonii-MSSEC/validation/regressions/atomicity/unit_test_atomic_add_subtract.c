#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <atomics/atomic_add_subtract_primitives.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_addition(void);
static void test_atomic_subtraction(void);

int
main(int argc, char ** argv)
{
	srand48(304719);

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic addition:\n\n");
	test_atomic_addition();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic subtraction:\n\n");
	test_atomic_subtraction();

	fprintf(stdout, "%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

static void
test_atomic_addition(void)
{
	unsigned char byte_A = lrand48();
	unsigned char byte_B = lrand48();
	unsigned char byte_sum = byte_A;

	atomic_add(&byte_sum, &byte_B);
	fprintf(stdout, "BYTE: atomic(%d + %d) == %d.\n", byte_A, byte_B, byte_sum);

	assert ( byte_sum == (unsigned char)(byte_A + byte_B) );

	fprintf(stdout, "Byte summation loop... \n");

	for ( unsigned char i = 0; i < (unsigned char)~0; ++i ) {
		byte_sum = byte_A;
		atomic_add(&byte_sum, &i);
//		fprintf(stdout, "atomic(%lu + %lu) == %lu.\n", byte_A, i, byte_sum);
		assert ( byte_sum == (unsigned char)(byte_A + i) );
	}

	unsigned short short_A = lrand48();
	unsigned short short_B = lrand48();
	unsigned short short_sum = short_A;

	atomic_add(&short_sum, &short_B);
	fprintf(stdout, "USHORT: atomic(%ld + %ld) == %d.\n", short_A, short_B, short_sum);

	assert ( short_sum == (unsigned short)(short_A + short_B) );

	fprintf(stdout, "Short summation loop... \n");

	for ( unsigned short i = 0; i < (unsigned short)~0; ++i ) {
		short_sum = short_A;
		atomic_add(&short_sum, &i);
//		fprintf(stdout, "atomic(%lu + %lu) == %lu.\n", short_A, i, short_sum);
		assert ( short_sum == (unsigned short)(short_A + i) );
	}

	unsigned int int_A = lrand48();
	unsigned int int_B = lrand48() % int_A - 1;
	unsigned int int_sum = int_A;

	atomic_add(&int_sum, &int_B);
	fprintf(stdout, "UINT: atomic(%lu + %lu) == %d.\n", int_A, int_B, int_sum);

	assert ( int_sum == (unsigned int)(int_A + int_B) );

	fprintf(stdout, "Int summation loop... \n");

	for ( unsigned long i = 0; i < (unsigned long)80000000; ++i ) {
		int_sum = int_A;
		atomic_add(&int_sum, &i);
//		fprintf(stdout, "atomic(%lu + %lu) == %lu.\n", int_A, i, int_sum);
		assert ( int_sum == (unsigned int)(int_A + i) );
	}

	unsigned long long_A = lrand48();
	unsigned long long_B = lrand48() % long_A - 1;
	unsigned long long_sum = long_A;

	atomic_add(&long_sum, &long_B);
	fprintf(stdout, "ULONG: atomic(%lu + %lu) == %d.\n", long_A, long_B, long_sum);

	assert ( long_sum == (unsigned long)(long_A + long_B) );

	fprintf(stdout, "Long summation loop... \n");

	for ( unsigned long i = 0; i < (unsigned int)80000000; ++i ) {
		long_sum = long_A;
		atomic_add(&long_sum, &i);
//		fprintf(stdout, "atomic(%lu + %lu) == %lu.\n", long_A, i, long_sum);
		assert ( long_sum == (unsigned long)(long_A + i) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long llong_B = lrand48() % llong_A - 1;
	unsigned long long llong_sum = llong_A;

	atomic_add(&llong_sum, &llong_B);
	fprintf(stdout, "ULLONG: atomic(%llu + %llu) == %d.\n", llong_A, llong_B, llong_sum);

	assert ( llong_sum == (unsigned long long)(llong_A + llong_B) );

	fprintf(stdout, "Long long summation loop... \n");

	for ( unsigned long long i = 0; i < (unsigned long long)100000000; ++i ) {
		llong_sum = llong_A;
		atomic_add(&llong_sum, &i);
//		fprintf(stdout, "atomic(%lu + %lu) == %lu.\n", llong_A, i, llong_sum);
		assert ( llong_sum == (unsigned long long)(llong_A + i) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_subtraction(void)
{
	unsigned char byte_A = lrand48();
	unsigned char byte_B = lrand48() - byte_A;
	unsigned char byte_diff = byte_A;

	atomic_subtract(&byte_diff, &byte_B);
	fprintf(stdout, "BYTE: atomic(%d - %d) == %d.\n", byte_A, byte_B, byte_diff);

	assert ( byte_diff == (unsigned char)(byte_A - byte_B) );

	fprintf(stdout, "Byte subtraction loop... \n");

	for ( unsigned char i = 0; i < (unsigned char)~0; ++i ) {
		byte_diff = byte_A;
		atomic_subtract(&byte_diff, &i);
//		fprintf(stdout, "atomic(%d - %d) == %lu.\n", byte_A, i, byte_diff);
		assert ( byte_diff == (unsigned char)(byte_A - i) );
	}

	unsigned short short_A = lrand48();
	unsigned short short_B = lrand48() - short_A;
	unsigned short short_diff = short_A;

	atomic_subtract(&short_diff, &short_B);
	fprintf(stdout, "USHORT: atomic(%ld - %ld) == %d.\n", short_A, short_B, short_diff);

	assert ( short_diff == (unsigned short)(short_A - short_B) );

	fprintf(stdout, "Short subtraction loop... \n");

	for ( unsigned short i = 0; i < (unsigned short)~0; ++i ) {
		short_diff = short_A;
		atomic_subtract(&short_diff, &i);
//		fprintf(stdout, "atomic(%d - %d) == %lu.\n", byte_A, i, short_diff);
		assert ( short_diff == (unsigned short)(short_A - i) );
	}

	unsigned int int_A = lrand48();
	unsigned int int_B = lrand48() - int_A;
	unsigned int int_diff = int_A;

	atomic_subtract(&int_diff, &int_B);
	fprintf(stdout, "UINT: atomic(%lu - %lu) == %d.\n", int_A, int_B, int_diff);

	assert ( int_diff == (unsigned int)(int_A - int_B) );

	fprintf(stdout, "Int subtraction loop... \n");

	for ( unsigned int i = 0; i < (unsigned int)1000000; ++i ) {
		int_diff = int_A;
		atomic_subtract(&int_diff, &i);
//		fprintf(stdout, "atomic(%d - %d) == %lu.\n", byte_A, i, int_diff);
		assert ( int_diff == (unsigned int)(int_A - i) );
	}

	unsigned long long_A = lrand48();
	unsigned long long_B = lrand48() - long_A;
	unsigned long long_diff = long_A;

	atomic_subtract(&long_diff, &long_B);
	fprintf(stdout, "ULONG: atomic(%lu - %lu) == %d.\n", long_A, long_B, long_diff);

	assert ( long_diff == (unsigned long)(long_A - long_B) );

	fprintf(stdout, "Long subtraction loop... \n");

	for ( unsigned long i = 0; i < (unsigned long)~0; ++i ) {
		long_diff = long_A;
		atomic_subtract(&long_diff, &i);
//		fprintf(stdout, "atomic(%d - %d) == %lu.\n", byte_A, i, long_diff);
		assert ( long_diff == (unsigned long)(long_A - i) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long llong_B = lrand48() - llong_A;
	unsigned long long llong_diff = llong_A;

	atomic_subtract(&llong_diff, &llong_B);
	fprintf(stdout, "ULLONG: atomic(%llu - %llu) == %d.\n", llong_A, llong_B, llong_diff);

	assert ( llong_diff == (unsigned long long)(llong_A - llong_B) );

	fprintf(stdout, "Long long subtraction loop... \n");

	for ( unsigned long long i = 0; i < (unsigned long long)1000000000; ++i ) {
		llong_diff = llong_A;
		atomic_subtract(&llong_diff, &i);
//		fprintf(stdout, "atomic(%d - %d) == %lu.\n", byte_A, i, llong_diff);
		assert ( llong_diff == (unsigned long long)(llong_A - i) );
	}

	fprintf(stdout, "\n");
}
