#include <unit-test.h>
#include <assertion.h>
#include <library/containers/queue.h>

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
		fprintf(stdout, "error: queue: Out of memory\n");
		return EXIT_FAILURE;
	}

	fprintf(stderr, "Checking fibonacci grow...\n");

#if 0

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		fprintf(stdout, "Allocating a new queue (hint=%lu)...\n", hint);
		queue* Queue = queue_allocate("user_queue_fibo", &unit_test_malloc, hint, Queue_Resize_Fibonacci);
		if ( Queue == NULL )
			fprintf(stdout, "error: user_queue_fibo: Out of memory\n");
		else {
			fprintf(stdout, "The queue capacity is %lu elements.\n", queue_debug_capacity(Queue));
			size_t prev_size = queue_debug_capacity(Queue);
			size_t prev2_size = 0UL;
			assert ( queue_debug_capacity(Queue) == prev_size + prev2_size );
			size_t curr_size;
			for ( j = 0, curr_size = 0; j < len; j += curr_size ) {
				prev2_size = queue_debug_capacity(Queue);
				for ( i = 0; i <= prev2_size; ++i ) {
					pn[i] = lrand48();
					if ( queue_insert(Queue, &pn[j]) == NULL ) {
						fprintf(stdout, "Failed!\n");
						continue;
					}
				}
				curr_size += i;
				prev_size = queue_debug_capacity(Queue);
				fprintf(stdout, "The queue capacity is %lu elements.\n", queue_debug_capacity(Queue));
				for ( i = 0; i <= prev_size; ++i ) {
					pn[i] = lrand48();
					if ( queue_insert(Queue, &pn[j]) == NULL ) {
						fprintf(stdout, "Failed!\n");
						continue;
					}
				}
				curr_size += i;
				assert ( queue_debug_capacity(Queue) == prev_size + prev2_size );
				fprintf(stdout, "The queue capacity is %lu elements.\n", queue_debug_capacity(Queue));
			}
		}

		queue_delete(Queue);
	}

	free(pn);
#endif

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		fprintf(stdout, "__________________________________________________________________\n");
		fprintf(stdout, "-> Allocating a new queue (hint=%lu)...\n\n", hint);
		queue* Queue = queue_allocate("user_queue_fibo", &unit_test_malloc, hint, Queue_Resize_Fibonacci);

		if ( Queue == NULL ) {
			fprintf(stdout, "error: queue: Out of memory\n");
			return EXIT_FAILURE;
		}

		assert ( queue_is_empty(Queue) );
		assert ( queue_remove(Queue) == NULL );
		assert ( queue_front(Queue) == NULL );
		assert ( queue_size(Queue) == 0 );

		fprintf(stdout, "The queue has %lu free slot(s).\n", queue_available_slots(Queue));
		assert ( queue_available_slots(Queue) == hint );

		const unsigned long l = (1 + lrand48() % (hint + 1)) * 5;

		for ( i = 0; i < l; ++i ) {

			unsigned long l1 = lrand48() % (i + 1);
			unsigned long n_added = 0;

			fprintf(stdout, "Inserting %lu elements into the queue...\n", l1);

			unsigned long* pn = malloc(l1 * sizeof(long));

			for ( j = 0; j < l1; ++j ) {

				pn[j] = lrand48();

				fprintf(stdout, "(%lu) inserting <%lu> into the \"%s\" queue... ", j, pn[j], queue_name(Queue));
				if ( queue_insert(Queue, &pn[j]) == NULL ) {
					fprintf(stdout, "Failed!\n");
					continue;
				}
				fprintf(stdout, "OK.\n");
				fprintf(stdout, "The queue has %lu free slot(s).\n", queue_available_slots(Queue));

				n_added++;
				assert ( n_added > 0 );

				assert ( queue_front(Queue) == &pn[0] );
			}

			fprintf(stdout, "The queue is%s empty.\n", queue_is_empty(Queue) ? "" : " not");
			fprintf(stdout, "The queue has %lu elements.\n", queue_size(Queue));
			fprintf(stdout, "The queue has %lu free slot(s).\n", queue_available_slots(Queue));

			if ( !queue_is_empty(Queue) ) {
				fprintf(stdout, "The queue front is %lu.\n", *(unsigned long*)queue_front(Queue));
				assert ( queue_front(Queue) == &pn[0] );
			}

			unsigned long l2 = lrand48() % (i + 1);
			const unsigned long* valp = NULL;

			fprintf(stdout, "Removing %lu elements from the queue...\n", l2);

			for ( j = 0; j < l2; ++j ) {
				fprintf(stdout, "(%lu) removing from the \"%s\" queue...", j, queue_name(Queue));
				if ( (valp = queue_remove(Queue)) == NULL ) {
					fprintf(stdout, "nothing to remove.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[j]);
				assert ( valp == &pn[j] );
				fprintf(stdout, "The queue has %lu free slot(s).\n", queue_available_slots(Queue));
				assert ( n_added > 0 );
				n_added--;
			}

			fprintf(stdout, "The queue is%s empty.\n", queue_is_empty(Queue) ? "" : " not");
			if ( !queue_is_empty(Queue) )
				fprintf(stdout, "The queue front is %lu.\n", *(unsigned long*)queue_front(Queue));
			fprintf(stdout, "The queue has %lu free slot(s).\n", queue_available_slots(Queue));

			unsigned long diffl = l2 > l1 ? l2 - l1 : l1 - l2;

			for ( j = 0; j < diffl; ++j ) {
				fprintf(stdout, "removing from the \"%s\" queue...", queue_name(Queue));
				if ( (valp = queue_remove(Queue)) == NULL ) {
					fprintf(stdout, "nothing to remove.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[l2 + j]);
				assert ( valp == &pn[l2 + j] );
				fprintf(stdout, "The queue has %lu free slot(s).\n", queue_available_slots(Queue));
				assert ( n_added > 0 );
				n_added--;
			}

			assert ( queue_is_empty(Queue) );
			assert ( queue_front(Queue) == NULL );
			assert ( queue_remove(Queue) == NULL );

			free(pn);
		}

		fprintf(stdout, "Deleting the queue \"%s\" and releasing resources...\n", queue_name(Queue));
		queue_delete(Queue);
	}

	return EXIT_SUCCESS;
}
