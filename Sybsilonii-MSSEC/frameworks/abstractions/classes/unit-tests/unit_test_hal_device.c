#include <unit-test.h>
#include <classes/device.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	device_t *const device = new (__class_Device, &unit_test_malloc, "user_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "device type is \"%s\" (@%p).\n", device_name(device_type_of(device)), (void*)device_type_of(device));
	fprintf(stderr, "device name is \"%s\".\n", device_name(device));
	fprintf(stderr, "device refcounter is \"%lu\".\n", reference_counter_value(device_refcounter(device)));
	fprintf(stderr, "device parent is %p (\"%s\").\n", (void*)device_parent(device),
		device_parent(device) ? object_name(device_parent(device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(device);

	return EXIT_SUCCESS;
}
