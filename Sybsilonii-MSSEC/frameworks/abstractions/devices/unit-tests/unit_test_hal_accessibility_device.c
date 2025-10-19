#include <unit-test.h>
#include <devices/accessibility_device.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	accessibility_device_t *const accessibility_device =
		new (__class_AccessibilityDevice, &unit_test_malloc, "user_accessilibity_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "accessibility_device type is \"%s\" (@%p).\n", accessibility_device_name(accessibility_device_type_of(accessibility_device)),
		(void*)accessibility_device_type_of(accessibility_device));
	fprintf(stderr, "accessibility_device name is \"%s\".\n", accessibility_device_name(accessibility_device));
	fprintf(stderr, "accessibility_device refcounter is \"%lu\".\n",
		reference_counter_value(accessibility_device_refcounter(accessibility_device)));
	fprintf(stderr, "accessibility_device parent is %p (\"%s\").\n", (void*)accessibility_device_parent(accessibility_device),
		accessibility_device_parent(accessibility_device) ? object_name(accessibility_device_parent(accessibility_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(accessibility_device);

	return EXIT_SUCCESS;
}
