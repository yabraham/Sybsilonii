#include <unit-test.h>
#include <assertion.h>
#include <library/containers/stack.h>
#include <pthread.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

static void* allocator_thread(void* p);

int
main(int argc, char ** argv)
{
	unsigned long hint_range[2] = { 1, 16384 };

	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &hint_range[0], &hint_range[1]);

	if ( hint_range[0] <= 0 )
		hint_range[0] = 1;

	if ( hint_range[1] <= hint_range[0] )
		hint_range[1] = hint_range[0] + 1;

	fprintf(stdout, "Size range is %lu..%lu.\n", hint_range[0], hint_range[1]);

	unsigned int n_threads = hint_range[0] + lrand48() % (hint_range[1] - hint_range[0]);

	pthread_t *threads = malloc(sizeof(*threads) * n_threads);
	assert ( threads != NULL );

	fprintf(stdout, "Spawning %lu allocator threads...\n", n_threads);

	pthread_attr_t attr;
	assert ( pthread_attr_init(&attr) == 0 );

	for ( unsigned long tid = 0; tid < n_threads; ++tid )
		assert ( pthread_create(&threads[tid], &attr, allocator_thread, NULL) == 0 );

	for ( unsigned long tid = 0; tid < n_threads; ++tid )
		pthread_join(threads[tid], NULL);

	assert ( pthread_attr_destroy(&attr) == 0 );

	free(threads);

	return EXIT_SUCCESS;
}

static void*
allocator_thread(void* p)
{
	unsigned long len = 1000;
	fprintf(stdout, "-> Allocating and deleting %lu stacks in great succession... \n", len);

	for ( unsigned long i = 0; i < len; ++i ) {
		unsigned long hint = 1 + lrand48() % (i + 1);
		stack* stack = stack_allocate("stack", &unit_test_malloc, hint, Stack_Resize_Chained);
		if ( stack == NULL ) {
			fprintf(stderr, "error: stack: Out of memory\n");
			exit(EXIT_FAILURE);
		}
//		assert ( stack_num_of_free_slots(stack) == hint );
		stack_delete(stack);
	}

	return NULL;
}
