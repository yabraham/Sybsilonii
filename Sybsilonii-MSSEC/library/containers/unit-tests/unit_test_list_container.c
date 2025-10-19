#include <unit-test.h>
#include <library/containers/list.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container *const list = new(List_Container_Type, &unit_test_malloc, "user_list_container", NULL, NULL, &unit_test_malloc);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(list)=%lu.\n", sizeof(*list));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(list)), (void*)container_type_of(list));
	fprintf(stderr, "container name is \"%s\".\n", container_name(list));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(list)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(list),
		container_parent(list) ? object_name(container_parent(list)) : "");

	assert ( list->insert != NULL );

	int var = 12;
	list->insert(list, &var);

	fprintf(stderr, "-----------------\n");
	object_delete(list);

	return EXIT_SUCCESS;
}
