#include <unit-test.h>
#include <stdlib.h>
#include <stdio.h>
#include <assertion.h>
#include <library/containers/dynamic_table.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free, .reallocate = _realloc };

int
main(int argc, char ** argv)
{
	unsigned long hint_range[2] = { 1, 16384 };

	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &hint_range[0], &hint_range[1]);

	if ( hint_range[0] <= 0 )
		hint_range[0] = 1;

	if ( hint_range[1] < hint_range[0] )
		hint_range[1] = hint_range[0];

	fprintf(stderr, "Size range is %lu..%lu.\n", hint_range[0], hint_range[1]);

	unsigned long i, j;
	unsigned long len;

	unsigned long hint;

	len = (hint_range[1] + 1) * 1000;
	unsigned long* pn = malloc(len * sizeof(long));
	if ( pn == NULL ) {
		fprintf(stderr, "error: dynamic_table: Out of memory\n");
		return EXIT_FAILURE;
	}

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		fprintf(stderr, "__________________________________________________________________\n");
		fprintf(stderr, "-> Allocating a new dynamic_table (hint=%lu)...\n\n", hint);

		dynamic_table* Dynamic_Table = dynamic_table_allocate("user_dynamic_table", &unit_test_malloc, hint);

		if ( Dynamic_Table == NULL ) {
			fprintf(stderr, "error: dynamic_table: Out of memory\n");
			return EXIT_FAILURE;
		}

		const unsigned long l = (1 + lrand48() % (hint + 1)) * 5;

		for ( i = 0; i < l; ++i ) {

			unsigned long l1 = lrand48() % (i + 1);
			unsigned long n_added = 0;

			fprintf(stderr, "Adding %lu elements at the dynamic table...\n", l1);

			unsigned long* pn = malloc(l1 * sizeof(long));

			for ( j = 0; j < l1; ++j ) {

				pn[j] = lrand48();

				fprintf(stderr, "(%lu) adding <%lu> at %lu into the \"%s\" dynamic table... ", j, pn[j], j, dynamic_table_name(Dynamic_Table));
				if ( dynamic_table_put_e_at(Dynamic_Table, &pn[j], j) == NULL ) {
					fprintf(stderr, "Failed!\n");
					continue;
				}
				fprintf(stderr, "OK.\n");

				n_added++;
				assert ( n_added > 0 );

				assert ( dynamic_table_get_e_at(Dynamic_Table, j) == &pn[j] );
			}

			fprintf(stderr, "The capacity of the dynamic table is %lu.\n", dynamic_table_capacity(Dynamic_Table));

			if ( n_added > 0 ) {
				fprintf(stderr, "The first row in the dynamic table is %lu.\n", *(unsigned long*)dynamic_table_get_e_at(Dynamic_Table, 0));
				assert ( dynamic_table_get_e_at(Dynamic_Table, 0) == &pn[0] );
			}

			assert ( dynamic_table_capacity(Dynamic_Table) > 0 );

			const size_t capacity = dynamic_table_capacity(Dynamic_Table);
			const unsigned long bigindex = ~0UL;

			fprintf(stderr, "checking unbounded dynamic table growth of \"%s\"... \n", dynamic_table_name(Dynamic_Table));

			assert ( dynamic_table_put_e_at(Dynamic_Table, &pn[0], bigindex) == NULL );

			assert ( dynamic_table_capacity(Dynamic_Table) == capacity
				|| dynamic_table_capacity(Dynamic_Table) == (capacity * 3) / 2 + 1 );

			const size_t capacity2 = dynamic_table_capacity(Dynamic_Table);

			assert ( dynamic_table_put_e_at(Dynamic_Table, &pn[0], (capacity2 * 3) / 2 + 2 ) == NULL );

			assert ( dynamic_table_capacity(Dynamic_Table) == capacity2
				|| dynamic_table_capacity(Dynamic_Table) == (capacity2 * 3) / 2 + 1 );

			const unsigned long* valp = NULL;

			fprintf(stderr, "Accessing %lu elements from the dynamic_table...\n", n_added);

			for ( j = 0; j < n_added; ++j ) {
				fprintf(stderr, "(%lu) accessing the \"%s\" dynamic table at index %lu...", j, dynamic_table_name(Dynamic_Table), j);
				if ( (valp = dynamic_table_get_e_at(Dynamic_Table, j)) == NULL ) {
					fprintf(stderr, "no element at that index.\n");
					continue;
				}
				fprintf(stderr, "<%lu> [%lu]\n", *valp, pn[j]);
				assert ( valp == &pn[j] );
			}

			assert ( j == n_added );

			free(pn);
		}

		fprintf(stderr, "Deleting the dynamic_table \"%s\" and releasing resources...\n", dynamic_table_name(Dynamic_Table));
		dynamic_table_delete(Dynamic_Table);
	}

	return EXIT_SUCCESS;
}
