#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <atomics/atomic_increment_decrement_primitives.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_increment(void);
static void test_atomic_decrement(void);

int
main(int argc, char ** argv)
{
	srand48(309709);

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic increment:\n\n");
	test_atomic_increment();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic decrement:\n\n");
	test_atomic_decrement();

	fprintf(stdout, "%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

static void
test_atomic_increment(void)
{
	unsigned char byte_A = lrand48();
	unsigned char old_byte_A = atomic_increment(&byte_A);

	fprintf(stdout, "BYTE: atomic(++%d) == %d.\n", old_byte_A, byte_A);

	assert ( byte_A == (unsigned char)(old_byte_A + 1) );

	fprintf(stdout, "Byte increment loop... \n");

	for ( unsigned char i = 1; i < (unsigned char)~0; ++i ) {
		old_byte_A = atomic_increment(&byte_A);
//		fprintf(stdout, "atomic(++%lu) == %lu.\n", old_byte_A, byte_A);
		assert ( byte_A == (unsigned char)(old_byte_A + 1) );
	}

	unsigned short short_A = lrand48();
	unsigned short old_short_A = atomic_increment(&short_A);

	fprintf(stdout, "USHORT: atomic(++%ld) == %d.\n", old_short_A, short_A);

	assert ( short_A == (unsigned short)(old_short_A + 1) );

	fprintf(stdout, "Short increment loop... \n");

	for ( unsigned short i = 1; i < (unsigned short)~0; ++i ) {
		old_short_A = atomic_increment(&short_A);
//		fprintf(stdout, "atomic(%lu + %lu) == %lu.\n", old_short_A, i, short_A);
		assert ( short_A == (unsigned short)(old_short_A + 1) );
	}

	unsigned int int_A = lrand48();
	unsigned int old_int_A = atomic_increment(&int_A);

	fprintf(stdout, "UINT: atomic(++%lu) == %lu.\n", old_int_A, int_A);

	assert ( int_A == (unsigned int)(old_int_A + 1) );

	fprintf(stdout, "Int increment loop... \n");

	for ( unsigned long i = 1; i < (unsigned long)80000000; ++i ) {
		old_int_A = atomic_increment(&int_A);
//		fprintf(stdout, "atomic(++%lu) == %lu.\n", old_int_A, int_A);
		assert ( int_A == (unsigned int)(old_int_A + 1) );
	}

	unsigned long long_A = lrand48();
	unsigned long old_long_A = atomic_increment(&long_A);

	fprintf(stdout, "ULONG: atomic(++%lu) == %lu.\n", old_long_A, long_A);

	assert ( long_A == (unsigned long)(old_long_A + 1) );

	fprintf(stdout, "Long increment loop... \n");

	for ( unsigned long i = 1; i < (unsigned int)80000000; ++i ) {
		old_long_A = atomic_increment(&long_A);
//		fprintf(stdout, "atomic(++%lu) == %lu.\n", old_long_A, long_A);
		assert ( long_A == (unsigned long)(old_long_A + 1) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long old_llong_A = atomic_increment(&llong_A);

	fprintf(stdout, "ULLONG: atomic(++%llu) == %llu.\n", old_llong_A, llong_A);

	assert ( llong_A == (unsigned long long)(old_llong_A + 1) );

	fprintf(stdout, "Long long increment loop... \n");

	for ( unsigned long long i = 1; i < (unsigned long long)100000000; ++i ) {
		old_llong_A = atomic_increment(&llong_A);
//		fprintf(stdout, "atomic(++%llu) == %llu.\n", old_llong_A, llong_A);
		assert ( llong_A == (unsigned long long)(old_llong_A + 1) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_decrement(void)
{
	unsigned char byte_A = lrand48();
	unsigned char old_byte_A = byte_A;

	atomic_decrement(&byte_A);
	fprintf(stdout, "BYTE: atomic(--%d) == %d.\n", old_byte_A, byte_A);

	assert ( byte_A == (unsigned char)(old_byte_A - 1) );

	fprintf(stdout, "Byte decrement loop... \n");

	for ( unsigned char i = 1; i < (unsigned char)~0; ++i ) {
		atomic_decrement(&byte_A);
//		fprintf(stdout, "atomic(--%d) == %d.\n", old_byte_A, byte_A);
		assert ( byte_A == (unsigned char)(old_byte_A - i - 1) );
	}

	unsigned short short_A = lrand48();
	unsigned short old_short_A = short_A;

	atomic_decrement(&short_A);
	fprintf(stdout, "USHORT: atomic(--%ld) == %ld.\n", old_short_A, short_A);

	assert ( short_A == (unsigned short)(old_short_A - 1) );

	fprintf(stdout, "Short decrement loop... \n");

	for ( unsigned short i = 1; i < (unsigned short)~0; ++i ) {
		atomic_decrement(&short_A);
//		fprintf(stdout, "atomic(--%lu) == %lu.\n", old_byte_A, short_A);
		assert ( short_A == (unsigned short)(old_short_A - i - 1) );
	}

	unsigned int int_A = lrand48();
	unsigned int old_int_A = int_A;

	atomic_decrement(&int_A);
	fprintf(stdout, "UINT: atomic(--%lu) == %lu.\n", old_int_A, int_A);

	assert ( int_A == (unsigned int)(old_int_A - 1) );

	fprintf(stdout, "Int decrement loop... \n");

	for ( unsigned long i = 1; i < (unsigned long)100000; ++i ) {
		atomic_decrement(&int_A);
//		fprintf(stdout, "atomic(--%lu) == %lu.\n", old_byte_A, int_A);
		assert ( int_A == (unsigned int)(old_int_A - i - 1) );
	}

	unsigned long long_A = lrand48();
	unsigned long old_long_A = long_A;

	atomic_decrement(&long_A);
	fprintf(stdout, "ULONG: atomic(--%lu) == %lu.\n", old_long_A, long_A);

	assert ( long_A == (unsigned long)(old_long_A - 1) );

	fprintf(stdout, "Long decrement loop... \n");

	for ( unsigned long i = 1; i < (unsigned int)~0 / 100; ++i ) {
		atomic_decrement(&long_A);
//		fprintf(stdout, "atomic(--%lu) == %lu.\n", old_byte_A, long_A);
		assert ( long_A == (unsigned long)(old_long_A - i - 1) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long old_llong_A = llong_A;

	atomic_decrement(&llong_A);
	fprintf(stdout, "ULLONG: atomic(--%llu) == %llu.\n", old_llong_A, llong_A);

	assert ( llong_A == (unsigned long long)(old_llong_A - 1) );

	fprintf(stdout, "Long long decrement loop... \n");

	for ( unsigned long long i = 1; i < (unsigned long long)1000000000; ++i ) {
		atomic_decrement(&llong_A);
//		fprintf(stdout, "atomic(--%llu) == %llu.\n", old_llong_A, llong_A);
		assert ( llong_A == (unsigned long long)(old_llong_A - i - 1) );
	}

	fprintf(stdout, "\n");
}
