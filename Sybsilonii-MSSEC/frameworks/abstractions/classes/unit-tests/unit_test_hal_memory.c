#include <unit-test.h>
#include <classes/memory.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	memory_t *const memory = new (__class_Memory, &unit_test_malloc, "user_memory", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "memory type is \"%s\" (@%p).\n", memory_name(memory_type_of(memory)), (void*)memory_type_of(memory));
	fprintf(stderr, "memory name is \"%s\".\n", memory_name(memory));
	fprintf(stderr, "memory refcounter is \"%lu\".\n", reference_counter_value(memory_refcounter(memory)));
	fprintf(stderr, "memory parent is %p (\"%s\").\n", (void*)memory_parent(memory),
		memory_parent(memory) ? object_name(memory_parent(memory)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(memory);

	return EXIT_SUCCESS;
}
