#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <atomics/atomic_exchange.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_exchange(void);

int
main(int argc, char ** argv)
{
	srand48(409709);

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic exchange:\n\n");
	test_atomic_exchange();

	fprintf(stdout, "%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

static void
test_atomic_exchange(void)
{
	unsigned long limit = lrand48() % 1000000;

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char A = lrand48();
		unsigned char B = lrand48();
		unsigned char orig_A = A;
		unsigned char orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "BYTE: atomic_exchange(A=%u,B=%u) == A=%u, B=%u.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		signed char A = lrand48();
		signed char B = lrand48();
		signed char orig_A = A;
		signed char orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "SCHAR: atomic_exchange(A=%d,B=%d) == A=%d, B=%d.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned short A = lrand48();
		unsigned short B = lrand48();
		unsigned short orig_A = A;
		unsigned short orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "USHORT: atomic_exchange(A=%u,B=%u) == A=%u, B=%u.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		short A = lrand48();
		short B = lrand48();
		short orig_A = A;
		short orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "SHORT: atomic_exchange(A=%d,B=%d) == A=%d, B=%d.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned int i = 0; i < limit; ++i ) {

		unsigned int A = lrand48();
		unsigned int B = lrand48();
		unsigned int orig_A = A;
		unsigned int orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "UINT: atomic_exchange(A=%lu,B=%lu) == A=%lu, B=%lu.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned int i = 0; i < limit; ++i ) {

		int A = lrand48();
		int B = lrand48();
		int orig_A = A;
		int orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "INT: atomic_exchange(A=%ld,B=%ld) == A=%ld, B=%ld.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned long A = lrand48();
		unsigned long B = lrand48();
		unsigned long orig_A = A;
		unsigned long orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "ULONG: atomic_exchange(A=%lu,B=%lu) == A=%lu, B=%lu.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		long A = lrand48();
		long B = lrand48();
		long orig_A = A;
		long orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "LONG: atomic_exchange(A=%ld,B=%ld) == A=%ld, B=%ld.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned long long A = lrand48();
		unsigned long long B = lrand48();
		unsigned long long orig_A = A;
		unsigned long long orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "ULLONG: atomic_exchange(A=%llu,B=%llu) == A=%llu, B=%llu.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		long long A = lrand48();
		long long B = lrand48();
		long long orig_A = A;
		long long orig_B = B;

		atomic_exchange(&A, &B);
		fprintf(stdout, "LLONG: atomic_exchange(A=%lld,B=%lld) == A=%lld, B=%lld.\n", orig_A, orig_B, A, B);

		assert ( A == orig_B );
		assert ( B == orig_A );
	}

	fprintf(stdout, "\n");
}
