#include <unit-test.h>
#include <devices/hid.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	hid_device_t *const hid = new (__class_HIDDevice, &unit_test_malloc, "user_hid_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "hid type is \"%s\" (@%p).\n", hid_device_name(hid_device_type_of(hid)),
		(void*)hid_device_type_of(hid));
	fprintf(stderr, "hid name is \"%s\".\n", hid_device_name(hid));
	fprintf(stderr, "hid refcounter is \"%lu\".\n", reference_counter_value(hid_device_refcounter(hid)));
	fprintf(stderr, "hid parent is %p (\"%s\").\n", (void*)hid_device_parent(hid),
		hid_device_parent(hid) ? object_name(hid_device_parent(hid)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(hid);

	return EXIT_SUCCESS;
}
