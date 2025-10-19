#include <unit-test.h>
#include <library/containers/AVL-BSTree.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");
	return EXIT_SUCCESS;
}
