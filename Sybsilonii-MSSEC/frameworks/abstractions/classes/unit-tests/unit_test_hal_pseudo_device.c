#include <unit-test.h>
#include <classes/pseudodevice.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	pseudo_device_t *const pseudo_device = new (__class_Pseudodevice, &unit_test_malloc, "user_pseudo_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "pseudo_device type is \"%s\" (@%p).\n", pseudo_device_name(pseudo_device_type_of(pseudo_device)),
		(void*)pseudo_device_type_of(pseudo_device));
	fprintf(stderr, "pseudo_device name is \"%s\".\n", pseudo_device_name(pseudo_device));
	fprintf(stderr, "pseudo_device refcounter is \"%lu\".\n", reference_counter_value(pseudo_device_refcounter(pseudo_device)));
	fprintf(stderr, "pseudo_device parent is %p (\"%s\").\n", (void*)pseudo_device_parent(pseudo_device),
		pseudo_device_parent(pseudo_device) ? object_name(pseudo_device_parent(pseudo_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(pseudo_device);

	return EXIT_SUCCESS;
}
