#include <unit-test.h>
#include <assertion.h>
#include <library/containers/unrolled_list.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	unsigned long num = 10000000;

	if ( argc > 1 )
		sscanf(argv[1], "%lu", &num);

	unsigned int i;

	fprintf(stderr, "Allocating and deleting %lu unrolled_lists in great succession... ", num);
	for ( i = 0; i < num; ++i ) {
		unrolled_list* unrolled_list = unrolled_list_allocate("unrolled_list", &unit_test_malloc);
		unrolled_list_delete(unrolled_list);
	}
	fprintf(stderr, "OK.\n");

	return EXIT_SUCCESS;
}
