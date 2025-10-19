#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <atomics/atomic_pointer_primitives.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_compare_exchange(void);

int
main(int argc, char ** argv)
{
	srand48(789209);

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic compare-exchange (Compare-And-Swap):\n\n");
	test_atomic_compare_exchange();

	fprintf(stdout, "%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

static void
test_atomic_compare_exchange(void)
{
	unsigned long limit = lrand48() % 100000;

	void* A = (void*) lrand48();
	void* orig_A = A;
	void* expected = A;
	void* orig_expected = expected;
	void* desired = (void*) lrand48();
	void* orig_desired = desired;

	bool retval = atomic_pointer_compare_exchange(&A, expected, desired);
	fprintf(stdout, "(%6lu) PTR: atomic_compare_exchange(A=%p,expected=%p,desired=%p) == "
		"(A=%p,expected=%p,desired=%p) retval=%d.\n",
		0, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

	assert ( retval == true );
	assert ( A == desired );
	assert ( orig_expected == expected );
	assert ( orig_desired == desired );

	for ( unsigned long i = 1; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		void* A = (void*) lrand48();
		void* orig_A = A;
		void* expected = match ? A : (char*)A + 1;
		void* orig_expected = expected;
		void* desired = (void*) lrand48();
		void* orig_desired = desired;

		bool retval = atomic_pointer_compare_exchange(&A, expected, desired);
		fprintf(stdout, "(%6lu) PTR: atomic_compare_exchange(A=%p,expected=%p,desired=%p) == "
			"(A=%p,expected=%p,desired=%p) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && A == desired) || !match );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		const void* A = (void*) lrand48();
		const void* orig_A = A;
		const void* expected = match ? A : (char*)A + 1;
		const void* orig_expected = expected;
		const void* desired = (void*) lrand48();
		const void* orig_desired = desired;

		bool retval = atomic_pointer_compare_exchange(&A, expected, desired);
		fprintf(stdout, "(%6lu) CONST-PTR: atomic_compare_exchange(A=%p,expected=%p,desired=%p) == "
			"(A=%p,expected=%p,desired=%p) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && A == desired) || !match );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");
}
