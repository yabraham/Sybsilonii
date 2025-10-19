#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <atomics/atomic_load_store_primitives.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

static void test_atomic_load(void);
static void test_atomic_store(void);

int
main(int argc, char ** argv)
{
	srand48(409709);

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic load:\n\n");
	test_atomic_load();

	fprintf(stdout, "_________________________________________________\n");
	fprintf(stdout, "Atomic store:\n\n");
	test_atomic_store();

	fprintf(stdout, "%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

static void
test_atomic_load(void)
{
	unsigned long limit = lrand48() % 1000000;

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char mem = 1 + lrand48();
		unsigned char value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "BYTE: atomic_load(%p,%u) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		char mem = 1 + lrand48();
		char value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "CHAR: atomic_load(%p,%d) == %d.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned short mem = 1 + lrand48();
		unsigned short value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "USHORT: atomic_load(%p,%u) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		short mem = 1 + lrand48();
		short value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "SHORT: atomic_load(%p,%d) == %d.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned int mem = 1 + lrand48();
		unsigned int value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "UINT: atomic_load(%p,%u) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		int mem = 1 + lrand48();
		int value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "INT: atomic_load(%p,%d) == %d.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned long mem = 1 + lrand48();
		unsigned long value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "ULONG: atomic_load(%p,%lu) == %lu.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		long mem = 1 + lrand48();
		long value = 0;

		atomic_load(&mem, &value);
		fprintf(stdout, "LONG: atomic_load(%p,%ld) == %ld.\n", &mem, mem, value);

		assert ( value == mem );
	}

	fprintf(stdout, "\n");
}

static void
test_atomic_store(void)
{
	unsigned long limit = lrand48() % 1000000;

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned char mem = 0;
		unsigned char value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "BYTE: atomic_store(%p,%u).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "BYTE: atomic_load(%p,%u) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		char mem = 0;
		char value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "CHAR: atomic_store(%p,%d).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "CHAR: atomic_load(%p,%d) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned short mem = 0;
		unsigned short value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "USHORT: atomic_store(%p,%lu).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "USHORT: atomic_load(%p,%lu) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		short mem = 0;
		short value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "SHORT: atomic_store(%p,%ld).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "SHORT: atomic_load(%p,%ld) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned int mem = 0;
		unsigned int value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "UINT: atomic_store(%p,%u).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "UINT: atomic_load(%p,%u) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		int mem = 0;
		int value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "INT: atomic_store(%p,%d).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "INT: atomic_load(%p,%d) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		unsigned long mem = 0;
		unsigned long value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "ULONG: atomic_store(%p,%lu).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "ULONG: atomic_load(%p,%lu) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	for ( unsigned long i = 0; i < limit; ++i ) {

		long mem = 0;
		long value = 1 + lrand48();

		atomic_store(&mem, &value);
		fprintf(stdout, "LONG: atomic_store(%p,%ld).\n", &mem, value);
		value = !mem;
		atomic_load(&mem, &value);
		fprintf(stdout, "LONG: atomic_load(%p,%ld) == %u.\n", &mem, mem, value);

		assert ( value == mem );
	}

	fprintf(stdout, "\n");
}
