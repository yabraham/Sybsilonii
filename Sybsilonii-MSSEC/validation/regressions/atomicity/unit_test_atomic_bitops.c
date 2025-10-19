#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <atomics/atomic_bitops_primitives.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_and(void);
static void test_atomic_or(void);
static void test_atomic_not(void);
static void test_atomic_xor(void);

int
main(int argc, char ** argv)
{
	srand48(309709);

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic AND'ing:\n\n");
	test_atomic_and();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic OR'ing:\n\n");
	test_atomic_or();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic NOT'ing (inversion):\n\n");
	test_atomic_not();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic XOR'ing:\n\n");
	test_atomic_xor();

	fprintf(stdout, "%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

static void
test_atomic_and(void)
{
	unsigned char byte_A = lrand48();
	unsigned char byte_B = lrand48();
	unsigned char byte_and = byte_A;

	atomic_and(&byte_and, &byte_B);
	fprintf(stdout, "BYTE: atomic(0x%x & 0x%x) == 0x%x.\n", byte_A, byte_B, byte_and);

	assert ( byte_and == (unsigned char)(byte_A & byte_B) );

	fprintf(stdout, "Byte AND'ing loop... \n");

	for ( unsigned char i = 0; i < (unsigned char)~0; ++i ) {
		byte_and = byte_A;
		atomic_and(&byte_and, &i);
//		fprintf(stdout, "atomic(0x%x & 0x%x) == 0x%x.\n", byte_A, i, byte_and);
		assert ( byte_and == (unsigned char)(byte_A & i) );
	}

	unsigned short short_A = lrand48();
	unsigned short short_B = lrand48();
	unsigned short short_and = short_A;

	atomic_and(&short_and, &short_B);
	fprintf(stdout, "USHORT: atomic(0x%x & 0x%x) == 0x%x.\n", short_A, short_B, short_and);

	assert ( short_and == (unsigned short)(short_A & short_B) );

	fprintf(stdout, "Short AND'ing loop... \n");

	for ( unsigned short i = 0; i < (unsigned short)~0; ++i ) {
		short_and = short_A;
		atomic_and(&short_and, &i);
//		fprintf(stdout, "atomic(0x%x & 0x%x) == 0x%x.\n", short_A, i, short_and);
		assert ( short_and == (unsigned short)(short_A & i) );
	}

	unsigned int int_A = lrand48();
	unsigned int int_B = lrand48();
	unsigned int int_and = int_A;

	atomic_and(&int_and, &int_B);
	fprintf(stdout, "UINT: atomic(0x%x & 0x%x) == 0x%x.\n", int_A, int_B, int_and);

	assert ( int_and == (unsigned int)(int_A & int_B) );

	fprintf(stdout, "UINT AND'ing loop... \n");

	for ( unsigned int i = 0; i < (unsigned int)~0; ++i ) {
		int_and = int_A;
		atomic_and(&int_and, &i);
//		fprintf(stdout, "atomic(0x%x & 0x%x) == 0x%x.\n", int_A, i, int_and);
		assert ( int_and == (unsigned int)(int_A & i) );
	}

	unsigned long long_A = lrand48();
	unsigned long long_B = lrand48() % long_A - 1;
	unsigned long long_and = long_A;

	atomic_and(&long_and, &long_B);
	fprintf(stdout, "ULONG: atomic(0x%lx & 0x%lx) == 0x%lx.\n", long_A, long_B, long_and);

	assert ( long_and == (unsigned long)(long_A & long_B) );

	fprintf(stdout, "Long AND'ing loop... \n");

	for ( unsigned long i = 0; i < (unsigned int)~0; ++i ) {
		long_and = long_A;
		atomic_and(&long_and, &i);
//		fprintf(stdout, "atomic(0x%lx & 0x%lx) == 0x%lx.\n", long_A, i, long_and);
		assert ( long_and == (unsigned long)(long_A & i) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long llong_B = lrand48() % llong_A - 1;
	unsigned long long llong_and = llong_A;

	atomic_and(&llong_and, &llong_B);
	fprintf(stdout, "ULLONG: atomic(0x%llx & 0x%llx) == 0x%llx.\n", llong_A, llong_B, llong_and);

	assert ( llong_and == (unsigned long long)(llong_A & llong_B) );

	fprintf(stdout, "Long long AND'ing loop... \n");

	for ( unsigned long long i = 0; i < (unsigned long long)~0; ++i ) {
		llong_and = llong_A;
		atomic_and(&llong_and, &i);
//		fprintf(stdout, "atomic(0x%llx & 0x%llx) == 0x%llx.\n", llong_A, i, llong_and);
		assert ( llong_and == (unsigned long long)(llong_A & i) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_or(void)
{
	unsigned char byte_A = lrand48();
	unsigned char byte_B = lrand48() - byte_A;
	unsigned char byte_or = byte_A;

	atomic_or(&byte_or, &byte_B);
	fprintf(stdout, "BYTE: atomic(0x%x | 0x%x) == 0x%x.\n", byte_A, byte_B, byte_or);

	assert ( byte_or == (unsigned char)(byte_A | byte_B) );

	fprintf(stdout, "Byte OR'ing loop... \n");

	for ( unsigned char i = 0; i < (unsigned char)~0; ++i ) {
		byte_or = byte_A;
		atomic_or(&byte_or, &i);
//		fprintf(stdout, "atomic(0x%x | 0x%x) == 0x%lx.\n", byte_A, i, byte_or);
		assert ( byte_or == (unsigned char)(byte_A | i) );
	}

	unsigned short short_A = lrand48();
	unsigned short short_B = lrand48() - short_A;
	unsigned short short_or = short_A;

	atomic_or(&short_or, &short_B);
	fprintf(stdout, "USHORT: atomic(0x%llx | 0x%llx) == 0x%x.\n", short_A, short_B, short_or);

	assert ( short_or == (unsigned short)(short_A | short_B) );

	fprintf(stdout, "Short OR'ing loop... \n");

	for ( unsigned short i = 0; i < (unsigned short)~0; ++i ) {
		short_or = short_A;
		atomic_or(&short_or, &i);
//		fprintf(stdout, "atomic(0x%x | 0x%x) == 0x%lx.\n", byte_A, i, short_or);
		assert ( short_or == (unsigned short)(short_A | i) );
	}

	unsigned int int_A = lrand48();
	unsigned int int_B = lrand48() - int_A;
	unsigned int int_or = int_A;

	atomic_or(&int_or, &int_B);
	fprintf(stdout, "UINT: atomic(0x%x | 0x%x) == 0x%x.\n", int_A, int_B, int_or);

	assert ( int_or == (unsigned int)(int_A | int_B) );

	fprintf(stdout, "UINT OR'ing loop... \n");

	for ( unsigned int i = 0; i < (unsigned int)~0; ++i ) {
		int_or = int_A;
		atomic_or(&int_or, &i);
//		fprintf(stdout, "atomic(0x%x | 0x%x) == 0x%x.\n", byte_A, i, int_or);
		assert ( int_or == (unsigned int)(int_A | i) );
	}

	unsigned long long_A = lrand48();
	unsigned long long_B = lrand48() - long_A;
	unsigned long long_or = long_A;

	atomic_or(&long_or, &long_B);
	fprintf(stdout, "ULONG: atomic(0x%lx | 0x%lx) == 0x%x.\n", long_A, long_B, long_or);

	assert ( long_or == (unsigned long)(long_A | long_B) );

	fprintf(stdout, "Long OR'ing loop... \n");

	for ( unsigned long i = 0; i < (unsigned int)~0; ++i ) {
		long_or = long_A;
		atomic_or(&long_or, &i);
//		fprintf(stdout, "atomic(0x%x | 0x%x) == 0x%lx.\n", byte_A, i, long_or);
		assert ( long_or == (unsigned long)(long_A | i) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long llong_B = lrand48() - llong_A;
	unsigned long long llong_or = llong_A;

	atomic_or(&llong_or, &llong_B);
	fprintf(stdout, "ULLONG: atomic(0x%llx | 0x%llx) == 0x%x.\n", llong_A, llong_B, llong_or);

	assert ( llong_or == (unsigned long long)(llong_A | llong_B) );

	fprintf(stdout, "Long long OR'ing loop... \n");

	for ( unsigned long long i = 0; i < (unsigned long long)~0; ++i ) {
		llong_or = llong_A;
		atomic_or(&llong_or, &i);
//		fprintf(stdout, "atomic(0x%x | 0x%x) == 0x%lx.\n", byte_A, i, llong_or);
		assert ( llong_or == (unsigned long long)(llong_A | i) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_not(void)
{
	unsigned char byte_A = lrand48();
	unsigned char byte_not = byte_A;

	atomic_not(&byte_not);
	fprintf(stdout, "BYTE: atomic(~0x%x) == 0x%x.\n", byte_A, byte_not);

	assert ( byte_not == (unsigned char)(~byte_A) );

	fprintf(stdout, "Byte NOT'ing loop... \n");

	for ( unsigned char i = 0; i < (unsigned char)~0; ++i ) {
		byte_not = i;
		atomic_not(&byte_not);
//		fprintf(stdout, "atomic(~0x%x) == 0x%x.\n", i, byte_not);
		assert ( byte_not == (unsigned char)(~i) );
	}

	unsigned short short_A = lrand48();
	unsigned short short_not = short_A;

	atomic_not(&short_not);
	fprintf(stdout, "USHORT: atomic(~0x%x) == 0x%x.\n", short_A, short_not);

	assert ( short_not == (unsigned short)(~short_A) );

	fprintf(stdout, "Short NOT'ing loop... \n");

	for ( unsigned short i = 0; i < (unsigned short)~0; ++i ) {
		short_not = i;
		atomic_not(&short_not);
//		fprintf(stdout, "atomic(0x%x & 0x%x) == 0x%x.\n", short_A, i, short_not);
		assert ( short_not == (unsigned short)(~i) );
	}

	unsigned int int_A = lrand48();
	unsigned int int_not = int_A;

	atomic_not(&int_not);
	fprintf(stdout, "UINT: atomic(~0x%x) == 0x%x.\n", int_A, int_not);

	assert ( int_not == (unsigned int)(~int_A) );

	fprintf(stdout, "UINT NOT'ing loop... \n");

	for ( unsigned int i = 0; i < (unsigned int)~0; ++i ) {
		int_not = i;
		atomic_not(&int_not);
//		fprintf(stdout, "atomic(0x%x & 0x%x) == 0x%x.\n", int_A, i, int_not);
		assert ( int_not == (unsigned int)(~i) );
	}

	unsigned long long_A = lrand48();
	unsigned long long_not = long_A;

	atomic_not(&long_not);
	fprintf(stdout, "ULONG: atomic(~0x%lx) == 0x%lx.\n", long_A, long_not);

	assert ( long_not == (unsigned long)(~long_A) );

	fprintf(stdout, "Long NOT'ing loop... \n");

	for ( unsigned long i = 0; i < (unsigned int)~0; ++i ) {
		long_not = i;
		atomic_not(&long_not);
//		fprintf(stdout, "atomic(~0x%lx) == 0x%lx.\n", i, long_not);
		assert ( long_not == (unsigned long)(~i) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long llong_not = llong_A;

	atomic_not(&llong_not);
	fprintf(stdout, "ULLONG: atomic(~0x%llx) == 0x%llx.\n", llong_A, llong_not);

	assert ( llong_not == (unsigned long long)(~llong_A) );

	fprintf(stdout, "Long long NOT'ing loop... \n");

	for ( unsigned long long i = 0; i < (unsigned long long)~0; ++i ) {
		llong_not = i;
		atomic_not(&llong_not);
//		fprintf(stdout, "atomic(~0x%llx) == 0x%llx.\n", i, llong_not);
		assert ( llong_not == (unsigned long long)(~i) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_xor(void)
{
	unsigned char byte_A = lrand48();
	unsigned char byte_B = lrand48() - byte_A;
	unsigned char byte_xor = byte_A;

	atomic_xor(&byte_xor, &byte_B);
	fprintf(stdout, "BYTE: atomic(0x%x ^ 0x%x) == 0x%x.\n", byte_A, byte_B, byte_xor);

	assert ( byte_xor == (unsigned char)(byte_A ^ byte_B) );

	fprintf(stdout, "Byte XOR'ing loop... \n");

	for ( unsigned char i = 0; i < (unsigned char)~0; ++i ) {
		byte_xor = byte_A;
		atomic_xor(&byte_xor, &i);
//		fprintf(stdout, "atomic(0x%x ^ 0x%x) == 0x%lx.\n", byte_A, i, byte_xor);
		assert ( byte_xor == (unsigned char)(byte_A ^ i) );
	}

	unsigned short short_A = lrand48();
	unsigned short short_B = lrand48() - short_A;
	unsigned short short_xor = short_A;

	atomic_xor(&short_xor, &short_B);
	fprintf(stdout, "USHORT: atomic(0x%llx ^ 0x%llx) == 0x%x.\n", short_A, short_B, short_xor);

	assert ( short_xor == (unsigned short)(short_A ^ short_B) );

	fprintf(stdout, "Shxort XOR'ing loop... \n");

	for ( unsigned short i = 0; i < (unsigned short)~0; ++i ) {
		short_xor = short_A;
		atomic_xor(&short_xor, &i);
//		fprintf(stdout, "atomic(0x%x ^ 0x%x) == 0x%lx.\n", byte_A, i, short_xor);
		assert ( short_xor == (unsigned short)(short_A ^ i) );
	}

	unsigned int int_A = lrand48();
	unsigned int int_B = lrand48() - int_A;
	unsigned int int_xor = int_A;

	atomic_xor(&int_xor, &int_B);
	fprintf(stdout, "UINT: atomic(0x%x ^ 0x%x) == 0x%x.\n", int_A, int_B, int_xor);

	assert ( int_xor == (unsigned int)(int_A ^ int_B) );

	fprintf(stdout, "UINT XOR'ing loop... \n");

	for ( unsigned int i = 0; i < (unsigned int)~0; ++i ) {
		int_xor = int_A;
		atomic_xor(&int_xor, &i);
//		fprintf(stdout, "atomic(0x%x ^ 0x%x) == 0x%x.\n", byte_A, i, int_xor);
		assert ( int_xor == (unsigned int)(int_A ^ i) );
	}

	unsigned long long_A = lrand48();
	unsigned long long_B = lrand48() - long_A;
	unsigned long long_xor = long_A;

	atomic_xor(&long_xor, &long_B);
	fprintf(stdout, "ULONG: atomic(0x%lx ^ 0x%lx) == 0x%x.\n", long_A, long_B, long_xor);

	assert ( long_xor == (unsigned long)(long_A ^ long_B) );

	fprintf(stdout, "Long XOR'ing loop... \n");

	for ( unsigned long i = 0; i < (unsigned long)~0; ++i ) {
		long_xor = long_A;
		atomic_xor(&long_xor, &i);
//		fprintf(stdout, "atomic(0x%x ^ 0x%x) == 0x%lx.\n", byte_A, i, long_xor);
		assert ( long_xor == (unsigned long)(long_A ^ i) );
	}

	unsigned long long llong_A = lrand48();
	unsigned long long llong_B = lrand48() - llong_A;
	unsigned long long llong_xor = llong_A;

	atomic_xor(&llong_xor, &llong_B);
	fprintf(stdout, "ULLONG: atomic(0x%llx ^ 0x%llx) == 0x%x.\n", llong_A, llong_B, llong_xor);

	assert ( llong_xor == (unsigned long long)(llong_A ^ llong_B) );

	fprintf(stdout, "Long long XOR'ing loop... \n");

	for ( unsigned long long i = 0; i < (unsigned long long)~0; ++i ) {
		llong_xor = llong_A;
		atomic_xor(&llong_xor, &i);
//		fprintf(stdout, "atomic(0x%x ^ 0x%x) == 0x%lx.\n", byte_A, i, llong_xor);
		assert ( llong_xor == (unsigned long long)(llong_A ^ i) );
	}

	fprintf(stdout, "\n");
}


