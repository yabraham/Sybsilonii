#include <unit-test.h>
#include <assertion.h>
#include <library/containers/list.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	unsigned long num = 10000000;

	if ( argc > 1 )
		sscanf(argv[1], "%lu", &num);

	unsigned long i;

	fprintf(stderr, "Allocating and deleting %lu lists in great succession... ", num);
	for ( i = 0; i < num; ++i ) {
		list* list = list_allocate("list", &unit_test_malloc);
		list_delete(list);
	}
	fprintf(stderr, "OK.\n");

	return EXIT_SUCCESS;
}
