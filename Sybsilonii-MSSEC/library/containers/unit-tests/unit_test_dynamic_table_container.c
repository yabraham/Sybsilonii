#include <unit-test.h>
#include <stdlib.h>
#include <stdio.h>
#include <library/containers/dynamic_table.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container* dynamic_table = new(DynamicTable_Container_Type, &unit_test_malloc, "user_dynamic_table_container", NULL, NULL, &unit_test_malloc, 9, 6, 2);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(dynamic_table)), (void*)container_type_of(dynamic_table));
	fprintf(stderr, "container name is \"%s\".\n", container_name(dynamic_table));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(dynamic_table)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(dynamic_table),
		container_parent(dynamic_table) ? object_name(container_parent(dynamic_table)) : "");

	assert ( dynamic_table->insert != NULL );

	int var = 4;

	dynamic_table->insert(dynamic_table, &var);

	fprintf(stderr, "-----------------\n");
	object_delete(dynamic_table);

	return EXIT_SUCCESS;
}
