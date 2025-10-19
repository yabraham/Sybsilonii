#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <atomics/atomic_counter_primitives.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_counter_increment(void);
static void test_atomic_counter_decrement(void);
static void test_atomic_counter_add(void);
static void test_atomic_counter_subtract(void);

int
main(int argc, char ** argv)
{
	srand48(529709);

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic counter increment:\n\n");
	test_atomic_counter_increment();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic counter decrement:\n\n");
	test_atomic_counter_decrement();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic counter add:\n\n");
	test_atomic_counter_add();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic counter subtract:\n\n");
	test_atomic_counter_subtract();

	fprintf(stdout, "%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

static void
test_atomic_counter_increment(void)
{
	atomic_counter_t A;
	atomic_counter_write(&A, lrand48());
	unsigned long old_A = atomic_counter_increment(&A);

	unsigned long n_A = atomic_counter_read(&A);

	fprintf(stdout, "COUNTER: atomic_counter(++%lu) == %lu.\n", old_A, n_A);

	assert ( n_A == (old_A + 1) );

	fprintf(stdout, "Counter increment loop... \n");

	atomic_counter_write(&A, 0);
	for ( unsigned int i = 0; i < ~0U; ++i ) {
		old_A = atomic_counter_increment(&A);
		n_A = atomic_counter_read(&A);
//		fprintf(stdout, "atomic_counter(++%lu) == %lu.\n", old_A, n_A);
		assert ( n_A == (old_A + 1) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_counter_decrement(void)
{
	atomic_counter_t A;
	atomic_counter_write(&A, lrand48());
	unsigned long old_A = atomic_counter_decrement(&A);

	unsigned long n_A = atomic_counter_read(&A);

	fprintf(stdout, "COUNTER: atomic_counter(--%lu) == %lu.\n", old_A, n_A);

	assert ( n_A == (old_A - 1) );

	fprintf(stdout, "Counter decrement loop... \n");

	atomic_counter_write(&A, ~0UL);
	for ( unsigned int i = 0; i < ~0U; ++i ) {
		old_A = atomic_counter_decrement(&A);
		n_A = atomic_counter_read(&A);
//		fprintf(stdout, "atomic_counter(--%lu) == %lu.\n", old_A, n_A);
		assert ( n_A == (old_A - 1) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_counter_add(void)
{
	atomic_counter_t A;
	atomic_counter_write(&A, lrand48());
	unsigned long addend = lrand48();
	unsigned long old_A = atomic_counter_add(&A, addend);

	unsigned long n_A = atomic_counter_read(&A);

	fprintf(stdout, "COUNTER: atomic_add(%lu, %lu) == %lu.\n", old_A, addend, n_A);

	assert ( n_A == (old_A + addend) );

	fprintf(stdout, "Counter addition loop... \n");

	atomic_counter_write(&A, 0);
	for ( unsigned int i = 0; i < ~0U; ++i ) {
		unsigned long addend = lrand48();
		old_A = atomic_counter_add(&A, addend);
		n_A = atomic_counter_read(&A);
//		fprintf(stdout, "atomic_counter(++%lu) == %lu.\n", old_A, n_A);
		assert ( n_A == (old_A + addend) );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_counter_subtract(void)
{
	atomic_counter_t A;
	atomic_counter_write(&A, lrand48());
	unsigned long subed = lrand48();
	unsigned long old_A = atomic_counter_subtract(&A, subed);

	unsigned long n_A = atomic_counter_read(&A);

	fprintf(stdout, "COUNTER: atomic_subtract(%lu, %lu) == %lu.\n", old_A, subed, n_A);

	assert ( n_A == (old_A - subed) );

	fprintf(stdout, "Counter subtraction loop... \n");

	atomic_counter_write(&A, 0);
	for ( unsigned int i = 0; i < ~0U; ++i ) {
		unsigned long subed = lrand48();
		old_A = atomic_counter_subtract(&A, subed);
		n_A = atomic_counter_read(&A);
//		fprintf(stdout, "atomic_counter(++%lu) == %lu.\n", old_A, n_A);
		assert ( n_A == (old_A - subed) );
	}

	fprintf(stdout, "\n");
}


