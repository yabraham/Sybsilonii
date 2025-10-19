#include <unit-test.h>
#include <library/containers/priority-queue.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .reallocate = _realloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container *const priority_queue_container = new(PriorityQ_Container_Type, &unit_test_malloc, "user_priority_queue", NULL, NULL, &unit_test_malloc, 1000, 1000, PriorityQ_Resize_Chained);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(priority_queue_container)), (void*)container_type_of(priority_queue_container));
	fprintf(stderr, "container name is \"%s\".\n", container_name(priority_queue_container));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(priority_queue_container)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(priority_queue_container),
		container_parent(priority_queue_container) ? object_name(container_parent(priority_queue_container)) : "");
	fprintf(stderr, "-----------------\n");

	assert ( priority_queue_container->insert != NULL );

	fprintf(stderr, "-----------------\n");

	object_delete(priority_queue_container);

	return EXIT_SUCCESS;
}
