#include <unit-test.h>
#include <assertion.h>
#include <library/algorithms/binary_search.h>
#include <debugging.h>

typedef struct {
	unsigned long value;
	unsigned long key;
} record_t;

extern long int lrand48(void);
extern void srand48(long int seedval);

int compare_records (const void *const e1, const void *const e2, void*);

int
main(int argc, char ** argv)
{
	unsigned long size_range[2] = { 1, 16384 };

	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &size_range[0], &size_range[1]);

	if ( size_range[0] <= 0 )
		size_range[0] = 1;

	if ( size_range[1] < size_range[0] )
		size_range[1] = size_range[0];

	fprintf(stdout, "Size range is %lu..%lu.\n", size_range[0], size_range[1]);

	unsigned long j;
	unsigned long size = size_range[0] + (lrand48() % size_range[1]);

	fprintf(stdout, "__________________________________________________________________\n");
	fprintf(stdout, "-> Generating ascending array (size=%lu)...\n\n", size);

	if ( unlikely ( __check_for_addition_overflow(size, sizeof(*pn)) ) ) {
		fprintf(stdout, "ERROR: Multiplication overflow!" __CONSOLE_ENDL);
		return 255;
	}

	record_t *const pn = malloc(size * sizeof(*pn));

	if ( pn == NULL )
		return EXIT_FAILURE;

	for ( j = 0; j < size; ++j ) {
		pn[j].key = j + 13;
		pn[j].value = lrand48();
	}

	fprintf(stdout, "OK.\n");

	fprintf(stderr, "The array:\n");
	for ( j = 0; j < size; ++j )
		fprintf(stderr, "[%lu]={%lu,%lu}.\n", j, pn[j].key, pn[j].value);

	record_t rec = { .key = 10 };
	record_t* p = binary_search(&rec, pn, size, sizeof(pn[0]), compare_records, NULL);

	assert ( p == NULL );

	fprintf(stderr, "Element %lu could not be found in the array.\n", rec.key);

	rec.key = pn[size - 1].key + 1;
	p = binary_search(&rec, pn, size, sizeof(pn[0]), compare_records, NULL);

	if ( p )
		fprintf(stderr, "Found: The element is %lu=%lu.\n", p->key, p->value);
	else
		fprintf(stderr, "Element %lu could not be found in the array.\n", rec.key);

	for ( j = 0; j < size; ++j ) {

		record_t* p = binary_search(&pn[j], pn, size, sizeof(pn[0]), compare_records, NULL);

		assert ( p != NULL );

		fprintf(stderr, "Found: The element is %lu=%lu.\n", p->key, p->value);
		assert ( p == &pn[j] );
		assert ( p->key == pn[j].key );
		assert ( p->value == pn[j].value );
	}

	free(pn);

	return EXIT_SUCCESS;
}


int
compare_records(const void *const e1, const void *const e2, void*)
{
	assert ( e1 != NULL );
	assert ( e2 != NULL );
	const record_t *const r1 = e1;
	const record_t *const r2 = e2;
	return r1->key - r2->key;
}
