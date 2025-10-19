#include <unit-test.h>
#include <devices/bridge_device.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	bridge_device_t *const bridge_device =
		new (__class_BridgeDevice, &unit_test_malloc, "user_bridge_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "bridge_device type is \"%s\" (@%p).\n", bridge_device_name(bridge_device_type_of(bridge_device)),
		(void*)bridge_device_type_of(bridge_device));
	fprintf(stderr, "bridge_device name is \"%s\".\n", bridge_device_name(bridge_device));
	fprintf(stderr, "bridge_device refcounter is \"%lu\".\n", reference_counter_value(bridge_device_refcounter(bridge_device)));
	fprintf(stderr, "bridge_device parent is %p (\"%s\").\n", (void*)bridge_device_parent(bridge_device),
		bridge_device_parent(bridge_device) ? object_name(bridge_device_parent(bridge_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(bridge_device);

	return EXIT_SUCCESS;
}
