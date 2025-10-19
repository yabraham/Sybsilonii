#include <unit-test.h>
#include <library/container.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container *const containerp = new(Container_Type, &unit_test_malloc, "user_container", NULL, NULL, &unit_test_malloc);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(container)=%lu.\n", sizeof(*containerp));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(containerp)),
		(void*)container_type_of(containerp));
	fprintf(stderr, "container name is \"%s\".\n", container_name(containerp));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(containerp)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(containerp),
		container_parent(containerp) ? object_name(container_parent(containerp)) : "");

	object_delete(containerp);
	return EXIT_SUCCESS;
}
