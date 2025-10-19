#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <atomics/atomic_compare_exchange.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_compare_exchange(void);

static void* cas_thread(void* p);

typedef struct {
	pthread_t thread;
	unsigned long tid;
	unsigned long n_threads;
} thread_cb_t;

static unsigned long n_threads_hint_range[2] = { 1, 10 };

unsigned char shared_byte = 1;

int
main(int argc, char ** argv)
{
	srand48(409709);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &n_threads_hint_range[0], &n_threads_hint_range[1]);

	if ( n_threads_hint_range[0] <= 0 )
		n_threads_hint_range[0] = 1;

	if ( n_threads_hint_range[1] <= n_threads_hint_range[0] )
		n_threads_hint_range[1] = n_threads_hint_range[0] + 1;

	fprintf(stdout, "Range for the numer of threads is [%lu..%lu].\n", n_threads_hint_range[0], n_threads_hint_range[1]);

	fprintf(stdout, "__________________________________________________________________\n");

	unsigned int n_cas_threads = n_threads_hint_range[0] + lrand48() % (n_threads_hint_range[1] - n_threads_hint_range[0]);
	thread_cb_t *cas_threads = malloc(sizeof(*cas_threads) * n_cas_threads);
	assert ( cas_threads != NULL );

	pthread_attr_t attr;
	assert ( pthread_attr_init(&attr) == 0 );

	unsigned long tid;

	fprintf(stdout, "__________________________________________________________________\n");
	fprintf(stdout, "-> Spawning %lu Compare-and-Swap threads...\n", n_cas_threads);

	for ( tid = 0; tid < n_cas_threads; ++tid ) {
		cas_threads[tid].tid = tid + 1;
		cas_threads[tid].n_threads = n_cas_threads;
	}

	for ( tid = 0; tid < n_cas_threads; ++tid )
		assert ( pthread_create(&cas_threads[tid].thread, &attr, cas_thread, &cas_threads[tid]) == 0 );

	for ( unsigned long tid = 0; tid < n_cas_threads; ++tid )
		pthread_join(cas_threads[tid].thread, NULL);

	assert ( pthread_attr_destroy(&attr) == 0 );

	free(cas_threads);

	return EXIT_SUCCESS;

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

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		unsigned char A = lrand48();
		unsigned char orig_A = A;
		unsigned char expected = match ? A : A + 1;
		unsigned char orig_expected = expected;
		unsigned char desired = lrand48();
		unsigned char orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);

		fprintf(stdout, "(%6lu) BYTE: atomic_compare_exchange(A=%u,expected=%u,desired=%u) == "
			"(A=%u, expected=%u, desired=%u) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		signed char A = lrand48();
		signed char orig_A = A;
		signed char expected = match ? A : A + 1;
		signed char orig_expected = expected;
		signed char desired = lrand48();
		signed char orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) SCHAR: atomic_compare_exchange(A=%d,expected=%d,desired=%d) == "
			"(A=%d,expected=%d,desired=%d) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		unsigned short A = lrand48();
		unsigned short orig_A = A;
		unsigned short expected = match ? A : A + 1;
		unsigned short orig_expected = expected;
		unsigned short desired = lrand48();
		unsigned short orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) USHORT: atomic_compare_exchange(A=%u,expected=%u,desired=%u) == "
			"(A=%u,expected=%u, desired=%u) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		unsigned int A = lrand48();
		unsigned int orig_A = A;
		unsigned int expected = match ? A : A + 1;
		unsigned int orig_expected = expected;
		unsigned int desired = lrand48();
		unsigned int orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) UINT: atomic_compare_exchange(A=%lu,expected=%lu,desired=%lu) == "
			"(A=%lu,expected=%lu,desired=%lu) regval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		int A = lrand48();
		int orig_A = A;
		int expected = match ? A : A + 1;
		int orig_expected = expected;
		int desired = lrand48();
		int orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) INT: atomic_compare_exchange(A=%ld,expected=%ld,desired=%ld) == "
			"(A=%ld,expected=%ld,desired=%ld) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		short A = lrand48();
		short orig_A = A;
		short expected = match ? A : A + 1;
		short orig_expected = expected;
		short desired = lrand48();
		short orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) SHORT: atomic_compare_exchange(A=%d,expected=%d,desired=%d) == "
			"(A=%d,expected=%d,desired=%d) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		unsigned long A = lrand48();
		unsigned long orig_A = A;
		unsigned long expected = match ? A : A + 1;
		unsigned long orig_expected = expected;
		unsigned long desired = lrand48();
		unsigned long orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) ULONG: atomic_compare_exchange(A=%lu,expected=%lu,desired=%lu) == "
			"(A=%lu,expected=%lu,desired=%lu) regval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		long A = lrand48();
		long orig_A = A;
		long expected = match ? A : A + 1;
		long orig_expected = expected;
		long desired = lrand48();
		long orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) LONG: atomic_compare_exchange(A=%ld,expected=%ld,desired=%ld) == "
			"(A=%ld,expected=%ld,desired=%ld) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		unsigned long long A = lrand48();
		unsigned long long orig_A = A;
		unsigned long long expected = match ? A : A + 1;
		unsigned long long orig_expected = expected;
		unsigned long long desired = lrand48();
		unsigned long long orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) ULLONG: atomic_compare_exchange(A=%llu,expected=%llu,desired=%llu) "
			"== (A=%llu,expected=%llu,desired=%llu) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		long long A = lrand48();
		long long orig_A = A;
		long long expected = match ? A : A + 1;
		long long orig_expected = expected;
		long long desired = lrand48();
		long long orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) LLONG: atomic_compare_exchange(A=%lld,expected=%lld,desired=%lld) == "
			"(A=%lld,expected=%lld,desired=%lld) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char match = lrand48() % 2;

		void* A = (void*) lrand48();
		void* orig_A = A;
		void* expected = match ? A : (char*)A + 1;
		void* orig_expected = expected;
		void* desired = (void*) lrand48();
		void* orig_desired = desired;

		bool retval = atomic_compare_exchange(&A, &expected, &desired);
		fprintf(stdout, "(%6lu) PTR: atomic_compare_exchange(A=%p,expected=%p,desired=%p) == "
			"(A=%p,expected=%p,desired=%p) retval=%d.\n",
			i, orig_A, orig_expected, orig_desired, A, expected, desired, retval);

		assert ( (match && retval == true) || (!match && retval == false) );
		assert ( orig_expected == expected );
		assert ( orig_desired == desired );
	}

	fprintf(stdout, "\n");
}

static void*
cas_thread(void* p)
{
	assert ( p != NULL);

	const thread_cb_t *const thread = p;

	unsigned long limit = lrand48() % 100000;

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char expected = 1 + lrand48() % thread->n_threads;
		unsigned char desired = 1 + lrand48() % thread->n_threads;

		bool success =
			atomic_compare_exchange(&shared_byte, &expected, &desired);
		fprintf(stdout, "thread %d: %s: shared variable is %u.\n", thread->tid, success ? "success" : "failure", shared_byte);

		assert ( shared_byte >= 1 && shared_byte <= thread->n_threads );

//		assert ( retval == true );
//		assert ( orig_expected == expected );
//		assert ( orig_desired == desired );


	}

	return NULL;
}
