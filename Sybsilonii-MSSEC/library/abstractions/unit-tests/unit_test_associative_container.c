#include <unit-test.h>
#include <library/associative_container.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	associative_container_t *const associative_containerp =
		new(__class_abstract_AssociativeContainer, &unit_test_malloc, "user_associative_container", NULL, NULL, &unit_test_malloc);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(associative_container)=%lu.\n", sizeof(*associative_containerp));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "associative_container type is \"%s\" (@%p).\n",
		associative_container_name(associative_container_type_of(associative_containerp)),
		(void*)associative_container_type_of(associative_containerp));
	fprintf(stderr, "associative_container name is \"%s\".\n", associative_container_name(associative_containerp));
	fprintf(stderr, "associative_container refcounter is \"%lu\".\n",
		reference_counter_value(associative_container_refcounter(associative_containerp)));
	fprintf(stderr, "associative_container parent is %p (\"%s\").\n",
		(void*)associative_container_parent(associative_containerp), associative_container_parent(associative_containerp) ?
		object_name(associative_container_parent(associative_containerp)) : "");

	object_delete(associative_containerp);

	return EXIT_SUCCESS;
}
