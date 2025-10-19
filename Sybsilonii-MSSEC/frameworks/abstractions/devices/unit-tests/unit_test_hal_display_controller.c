#include <unit-test.h>
#include <devices/display_controller.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	display_controller_t *const display_controller =
		new (__class_DisplayController, &unit_test_malloc, "user_display_controller", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "display_controller type is \"%s\" (@%p).\n",
		display_controller_name(display_controller_type_of(display_controller)),
		(void*)display_controller_type_of(display_controller));
	fprintf(stderr, "display_controller name is \"%s\".\n", display_controller_name(display_controller));
	fprintf(stderr, "display_controller refcounter is \"%lu\".\n",
		reference_counter_value(display_controller_refcounter(display_controller)));
	fprintf(stderr, "display_controller parent is %p (\"%s\").\n",
		(void*)display_controller_parent(display_controller),
		display_controller_parent(display_controller) ? object_name(display_controller_parent(display_controller)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(display_controller);

	return EXIT_SUCCESS;
}
