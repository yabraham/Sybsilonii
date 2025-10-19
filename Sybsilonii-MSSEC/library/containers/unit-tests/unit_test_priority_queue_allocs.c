#include <unit-test.h>
#include <assertion.h>
#include <library/containers/priority-queue.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free, .reallocate = _realloc, };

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

	unsigned long i;
	unsigned long len = 100000UL;

	fprintf(stdout, "Allocating and deleting %lu static priority queues in great succession... ", len);

	fflush(stdout);

	for ( i = 0; i < len; ++i ) {
		unsigned long hint = 1 + lrand48() % (i + 1);
		define_static_priority_queue(static_priority_queue, 1000);
		if ( priority_queue_init(&static_priority_queue, &unit_test_malloc, hint, PriorityQ_Resize_Chained) == NULL ) {
			fprintf(stderr, "ERROR: Could not allocate memory (out of memory).\n");
			return EXIT_FAILURE;
		}
		priority_queue_delete(&static_priority_queue);
	}

	fprintf(stdout, "OK.\n");
	fprintf(stdout, "Allocating and deleting %lu dynamic priority queues in great succession... ", len);
	fflush(stdout);

	unsigned int prio_levels = lrand48() % 1000;

	for ( i = 0; i < len; ++i ) {
		unsigned long hint = 1 + lrand48() % (i + 1);
		dynamic_priority_queue_t* dyn_priority_queue =
			dynamic_priority_queue_allocate("priority_queue", &unit_test_malloc, prio_levels, hint, PriorityQ_Resize_Chained);
		if ( dyn_priority_queue == NULL ) {
			fprintf(stderr, "ERROR: Could not allocate memory (out of memory).\n");
			return EXIT_FAILURE;
		}
		priority_queue_delete(dyn_priority_queue);
	}

	fprintf(stderr, "OK.\n");

	return EXIT_SUCCESS;
}
