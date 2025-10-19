#include <unit-test.h>
#include <devices/interrupt_controller.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	interrupt_controller_t *const interrupt_controller =
		new (__class_InterruptController, &unit_test_malloc, "user_interrupt_controller", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "interrupt_controller type is \"%s\" (@%p).\n",
		interrupt_controller_name(interrupt_controller_type_of(interrupt_controller)),
		(void*)interrupt_controller_type_of(interrupt_controller));
	fprintf(stderr, "interrupt_controller name is \"%s\".\n", interrupt_controller_name(interrupt_controller));
	fprintf(stderr, "interrupt_controller refcounter is \"%lu\".\n",
		reference_counter_value(interrupt_controller_refcounter(interrupt_controller)));
	fprintf(stderr, "interrupt_controller parent is %p (\"%s\").\n", (void*)interrupt_controller_parent(interrupt_controller),
		interrupt_controller_parent(interrupt_controller) ? object_name(interrupt_controller_parent(interrupt_controller)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(interrupt_controller);

	return EXIT_SUCCESS;
}
