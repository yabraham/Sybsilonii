#include <unit-test.h>
#include <library/containers/queue.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container *const queue = new(Queue_Container_Type, &unit_test_malloc, "user_queue_container", NULL, NULL, &unit_test_malloc, 1, Queue_Resize_Chained);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(queue)), (void*)container_type_of(queue));
	fprintf(stderr, "container name is \"%s\".\n", container_name(queue));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(queue)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(queue),
		container_parent(queue) ? object_name(container_parent(queue)) : "");

	assert ( queue->insert != NULL );

	int var = 8;
	queue->insert(queue, &var);

	fprintf(stderr, "-----------------\n");
	object_delete(queue);

	return EXIT_SUCCESS;
}
