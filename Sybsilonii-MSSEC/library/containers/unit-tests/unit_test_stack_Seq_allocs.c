#include <unit-test.h>
#include <assertion.h>
#include <library/containers/stack.h>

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

	unsigned long i;
	unsigned long len = 10000000UL;

	fprintf(stderr, "Allocating and deleting %lu stacks in great succession... ", len);
	for ( i = 0; i < len; ++i ) {
		unsigned long hint = 1 + lrand48() % (i + 1);
		stack* stack = stack_allocate("stack", &unit_test_malloc, hint, Stack_Resize_Chained);
		if ( stack == NULL ) {
			fprintf(stdout, "error: stack: Out of memory\n");
			return EXIT_FAILURE;
		}
//		assert ( stack_num_of_free_slots(stack) == hint );
		stack_delete(stack);
	}

	fprintf(stderr, "OK.\n");

	return EXIT_SUCCESS;
}
