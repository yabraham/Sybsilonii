#include <unit-test.h>
#include <library/containers/stack.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	container *const stack = new(Stack_Container_Type, &unit_test_malloc, "user_stack_container", NULL, NULL, &unit_test_malloc, 1, Stack_Resize_Chained);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "container type is \"%s\" (@%p).\n", container_name(container_type_of(stack)), (void*)container_type_of(stack));
	fprintf(stderr, "container name is \"%s\".\n", container_name(stack));
	fprintf(stderr, "container refcounter is \"%lu\".\n", reference_counter_value(container_refcounter(stack)));
	fprintf(stderr, "container parent is %p (\"%s\").\n", (void*)container_parent(stack),
		container_parent(stack) ? object_name(container_parent(stack)) : "");

	assert ( stack->insert != NULL );

	int var = 13;
	stack->insert(stack, &var);

	fprintf(stderr, "-----------------\n");
	object_delete(stack);

	return EXIT_SUCCESS;
}
