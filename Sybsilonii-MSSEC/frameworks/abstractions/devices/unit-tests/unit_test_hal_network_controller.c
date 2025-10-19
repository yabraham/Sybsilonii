#include <unit-test.h>
#include <devices/network_controller.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	network_controller_t *const network_controller =
		new (__class_NetworkController, &unit_test_malloc, "user_network_controller", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "network_controller type is \"%s\" (@%p).\n",
		network_controller_name(network_controller_type_of(network_controller)),
		(void*)network_controller_type_of(network_controller));
	fprintf(stderr, "network_controller name is \"%s\".\n", network_controller_name(network_controller));
	fprintf(stderr, "network_controller refcounter is \"%lu\".\n",
		reference_counter_value(network_controller_refcounter(network_controller)));
	fprintf(stderr, "network_controller parent is %p (\"%s\").\n",
		(void*)network_controller_parent(network_controller),
		network_controller_parent(network_controller) ? object_name(network_controller_parent(network_controller)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(network_controller);

	return EXIT_SUCCESS;
}
