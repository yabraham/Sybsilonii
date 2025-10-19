#include <unit-test.h>
#include <devices/memory_device.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	memory_device_t *const memory_device =
		new (__class_MemoryDevice, &unit_test_malloc, "user_memory_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "memory_device type is \"%s\" (@%p).\n", memory_device_name(memory_device_type_of(memory_device)),
		(void*)memory_device_type_of(memory_device));
	fprintf(stderr, "memory_device name is \"%s\".\n", memory_device_name(memory_device));
	fprintf(stderr, "memory_device refcounter is \"%lu\".\n", reference_counter_value(memory_device_refcounter(memory_device)));
	fprintf(stderr, "memory_device parent is %p (\"%s\").\n", (void*)memory_device_parent(memory_device),
		memory_device_parent(memory_device) ? object_name(memory_device_parent(memory_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(memory_device);

	return EXIT_SUCCESS;
}
