#include <unit-test.h>
#include <library/containers/deque.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container *const deque = new(Deque_Container_Type, &unit_test_malloc, "user_deque_container", NULL, NULL, &unit_test_malloc, 1, Deque_Resize_Chained);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(deque)), (void*)container_type_of(deque));
	fprintf(stderr, "container name is \"%s\".\n", container_name(deque));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(deque)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(deque),
		container_parent(deque) ? object_name(container_parent(deque)) : "");

	assert ( deque->insert != NULL );

	int var = 8;
	deque->insert(deque, &var);

	fprintf(stderr, "-----------------\n");
	object_delete(deque);

	return EXIT_SUCCESS;
}
