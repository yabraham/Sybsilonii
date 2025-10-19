#include <unit-test.h>
#include <devices/terminal.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	terminal_device_t *const terminal_device =
		new (__class_TerminalDevice, &unit_test_malloc, "user_terminal_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "terminal_device type is \"%s\" (@%p).\n", terminal_device_name(terminal_device_type_of(terminal_device)),
		(void*)terminal_device_type_of(terminal_device));
	fprintf(stderr, "terminal_device name is \"%s\".\n", terminal_device_name(terminal_device));
	fprintf(stderr, "terminal_device refcounter is \"%lu\".\n", reference_counter_value(terminal_device_refcounter(terminal_device)));
	fprintf(stderr, "terminal_device parent is %p (\"%s\").\n", (void*)terminal_device_parent(terminal_device),
		terminal_device_parent(terminal_device) ? object_name(terminal_device_parent(terminal_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(terminal_device);

	return EXIT_SUCCESS;
}
