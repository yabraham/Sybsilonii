#include <unit-test.h>
#include <classes/interrupt.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	interrupt_t *const interrupt = new(__class_Interrupt, &unit_test_malloc, "user_interrupt", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(interrupt_t)=%lu.\n", sizeof(interrupt_t));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "interrupt type is \"%s\" (@%p).\n", interrupt_name(interrupt_type_of(interrupt)),
		(void*)interrupt_type_of(interrupt));
	fprintf(stderr, "interrupt name is \"%s\".\n", interrupt_name(interrupt));
	fprintf(stderr, "interrupt refcounter is \"%lu\".\n", reference_counter_value(interrupt_refcounter(interrupt)));
	fprintf(stderr, "interrupt parent is %p (\"%s\").\n", (void*)interrupt_parent(interrupt),
		interrupt_parent(interrupt) ? object_name(interrupt_parent(interrupt)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(interrupt);

	return EXIT_SUCCESS;
}
