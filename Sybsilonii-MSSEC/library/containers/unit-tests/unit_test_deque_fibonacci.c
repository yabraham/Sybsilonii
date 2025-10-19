#include <unit-test.h>
#include <assertion.h>
#include <library/containers/deque.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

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

	fprintf(stdout, "Size range is %lu..%lu.\n", hint_range[0], hint_range[1]);

	unsigned long i, j;
	unsigned long len;

	unsigned long hint;

	len = (hint_range[1] + 1) * 1000;
	unsigned long *const pn = malloc(len * sizeof(long));

	if ( pn == NULL ) {
		fprintf(stdout, "error: deque: Out of memory\n");
		return EXIT_FAILURE;
	}

	fprintf(stderr, "Checking fibonacci grow...\n");

#if 0

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		fprintf(stdout, "Allocating a new deque (hint=%lu)...\n", hint);
		deque* Deque = deque_allocate("user_deque_fibo", &unit_test_malloc, hint, Deque_Resize_Fibonacci);
		if ( Deque == NULL )
			fprintf(stdout, "error: user_deque_fibo: Out of memory\n");
		else {
			fprintf(stdout, "The deque capacity is %lu elements.\n", deque_debug_capacity(Deque));
			size_t prev_size = deque_debug_capacity(Deque);
			size_t prev2_size = 0UL;
			assert ( deque_debug_capacity(Deque) == prev_size + prev2_size );
			size_t curr_size;
			for ( j = 0, curr_size = 0; j < len; j += curr_size ) {
				prev2_size = deque_debug_capacity(Deque);
				for ( i = 0; i <= prev2_size; ++i ) {
					pn[i] = lrand48();
					if ( deque_insert_back(Deque, &pn[j]) == NULL ) {
						fprintf(stdout, "Failed!\n");
						continue;
					}
				}
				curr_size += i;
				prev_size = deque_debug_capacity(Deque);
				fprintf(stdout, "The deque capacity is %lu elements.\n", deque_debug_capacity(Deque));
				for ( i = 0; i <= prev_size; ++i ) {
					pn[i] = lrand48();
					if ( deque_insert_back(Deque, &pn[j]) == NULL ) {
						fprintf(stdout, "Failed!\n");
						continue;
					}
				}
				curr_size += i;
				assert ( deque_debug_capacity(Deque) == prev_size + prev2_size );
				fprintf(stdout, "The deque capacity is %lu elements.\n", deque_debug_capacity(Deque));
			}
		}

		deque_delete(Deque);
	}

	free(pn);
#endif

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		fprintf(stdout, "__________________________________________________________________\n");
		fprintf(stdout, "-> Allocating a new deque (hint=%lu)...\n\n", hint);
		deque* Deque = deque_allocate("user_deque_fibo", &unit_test_malloc, hint, Deque_Resize_Fibonacci);

		if ( Deque == NULL ) {
			fprintf(stdout, "error: deque: Out of memory\n");
			return EXIT_FAILURE;
		}

		assert ( deque_is_empty(Deque) );
		assert ( deque_remove_front(Deque) == NULL );
		assert ( deque_front(Deque) == NULL );
		assert ( deque_size(Deque) == 0 );

		fprintf(stdout, "The deque has %lu free slot(s).\n", deque_available_slots(Deque));
		assert ( deque_available_slots(Deque) == hint );

		const unsigned long l = (1 + lrand48() % (hint + 1)) * 5;

		for ( i = 0; i < l; ++i ) {

			unsigned long l1 = lrand48() % (i + 1);
			unsigned long n_added = 0;

			fprintf(stdout, "Inserting %lu elements into the deque...\n", l1);

			unsigned long* pn = malloc(l1 * sizeof(long));

			for ( j = 0; j < l1; ++j ) {

				pn[j] = lrand48();

				fprintf(stdout, "(%lu) inserting <%lu> into the \"%s\" deque... ", j, pn[j], deque_name(Deque));
				if ( deque_insert_back(Deque, &pn[j]) == NULL ) {
					fprintf(stdout, "Failed!\n");
					continue;
				}
				fprintf(stdout, "OK.\n");
				fprintf(stdout, "The deque has %lu free slot(s).\n", deque_available_slots(Deque));

				n_added++;
				assert ( n_added > 0 );

				assert ( deque_front(Deque) == &pn[0] );
			}

			fprintf(stdout, "The deque is%s empty.\n", deque_is_empty(Deque) ? "" : " not");
			fprintf(stdout, "The deque has %lu elements.\n", deque_size(Deque));
			fprintf(stdout, "The deque has %lu free slot(s).\n", deque_available_slots(Deque));

			if ( !deque_is_empty(Deque) ) {
				fprintf(stdout, "The deque front is %lu.\n", *(unsigned long*)deque_front(Deque));
				assert ( deque_front(Deque) == &pn[0] );
			}

			unsigned long l2 = lrand48() % (i + 1);
			const unsigned long* valp = NULL;

			fprintf(stdout, "Removing %lu elements from the deque...\n", l2);

			for ( j = 0; j < l2; ++j ) {
				fprintf(stdout, "(%lu) removing from the \"%s\" deque...", j, deque_name(Deque));
				if ( (valp = deque_remove_front(Deque)) == NULL ) {
					fprintf(stdout, "nothing to remove.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[j]);
				assert ( valp == &pn[j] );
				fprintf(stdout, "The deque has %lu free slot(s).\n", deque_available_slots(Deque));
				assert ( n_added > 0 );
				n_added--;
			}

			fprintf(stdout, "The deque is%s empty.\n", deque_is_empty(Deque) ? "" : " not");
			if ( !deque_is_empty(Deque) )
				fprintf(stdout, "The deque front is %lu.\n", *(unsigned long*)deque_front(Deque));
			fprintf(stdout, "The deque has %lu free slot(s).\n", deque_available_slots(Deque));

			unsigned long diffl = l2 > l1 ? l2 - l1 : l1 - l2;

			for ( j = 0; j < diffl; ++j ) {
				fprintf(stdout, "removing from the \"%s\" deque...", deque_name(Deque));
				if ( (valp = deque_remove_front(Deque)) == NULL ) {
					fprintf(stdout, "nothing to remove.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[l2 + j]);
				assert ( valp == &pn[l2 + j] );
				fprintf(stdout, "The deque has %lu free slot(s).\n", deque_available_slots(Deque));
				assert ( n_added > 0 );
				n_added--;
			}

			assert ( deque_is_empty(Deque) );
			assert ( deque_front(Deque) == NULL );
			assert ( deque_remove_front(Deque) == NULL );

			free(pn);
		}

		fprintf(stdout, "Deleting the deque \"%s\" and releasing resources...\n", deque_name(Deque));
		deque_delete(Deque);
	}

	return EXIT_SUCCESS;
}
