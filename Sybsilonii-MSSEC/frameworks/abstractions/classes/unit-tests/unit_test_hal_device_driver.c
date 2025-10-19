#include <unit-test.h>
#include <classes/device-driver.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	device_driver_t *const device_driver = new (__class_DeviceDriver, &unit_test_malloc, "user_device_driver", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "device_driver type is \"%s\" (@%p).\n", device_driver_name(device_driver_type_of(device_driver)),
		(void*)device_driver_type_of(device_driver));
	fprintf(stderr, "device_driver name is \"%s\".\n", device_driver_name(device_driver));
	fprintf(stderr, "device_driver refcounter is \"%lu\".\n",
		reference_counter_value(device_driver_refcounter(device_driver)));
	fprintf(stderr, "device_driver parent is %p (\"%s\").\n", (void*)device_driver_parent(device_driver),
		device_driver_parent(device_driver) ? object_name(device_driver_parent(device_driver)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(device_driver);

	return EXIT_SUCCESS;
}
