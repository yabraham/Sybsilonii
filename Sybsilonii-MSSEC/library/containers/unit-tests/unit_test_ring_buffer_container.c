#include <unit-test.h>
#include <library/containers/ring_buffer.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container *const ring_buffer = new(Ring_Buffer_Container_Type, &unit_test_malloc, "user_ring_buffer_container", NULL, NULL, &unit_test_malloc, 1, false);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(ring_buffer)), (void*)container_type_of(ring_buffer));
	fprintf(stderr, "container name is \"%s\".\n", container_name(ring_buffer));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(ring_buffer)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(ring_buffer),
		container_parent(ring_buffer) ? object_name(container_parent(ring_buffer)) : "");

	assert ( ring_buffer->insert != NULL );

	int var = 10;
	ring_buffer->insert(ring_buffer, &var);

	fprintf(stderr, "-----------------\n");
	object_delete(ring_buffer);

	return EXIT_SUCCESS;
}
