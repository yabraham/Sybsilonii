#include <unit-test.h>
#include <resource.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	resource_t *const resourcep = new(__class_Resource, &unit_test_malloc, "user_resource", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(resource)=%lu.\n", sizeof(*resourcep));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "resource type is \"%s\" (@%p).\n", resource_name(resource_type_of(resourcep)), (void*)resource_type_of(resourcep));
	fprintf(stderr, "resource name is \"%s\".\n", resource_name(resourcep));
	fprintf(stderr, "resource refcounter is \"%lu\".\n", reference_counter_value(resource_refcounter(resourcep)));
	fprintf(stderr, "resource parent is %p (\"%s\").\n", (void*)resource_parent(resourcep),
		resource_parent(resourcep) ? object_name(resource_parent(resourcep)) : "");
	fprintf(stderr, "-----------------\n");

	object_delete(resourcep);
	return EXIT_SUCCESS;
}
