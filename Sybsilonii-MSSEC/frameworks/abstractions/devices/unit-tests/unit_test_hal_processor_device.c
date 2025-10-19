#include <unit-test.h>
#include <devices/processor_device.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	processor_device_t *const processor_device =
		new (__class_ProcessorDevice, &unit_test_malloc, "user_processor_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "processor_device type is \"%s\" (@%p).\n", processor_device_name(processor_device_type_of(processor_device)),
		(void*)processor_device_type_of(processor_device));
	fprintf(stderr, "processor_device name is \"%s\".\n", processor_device_name(processor_device));
	fprintf(stderr, "processor_device refcounter is \"%lu\".\n", reference_counter_value(processor_device_refcounter(processor_device)));
	fprintf(stderr, "processor_device parent is %p (\"%s\").\n", (void*)processor_device_parent(processor_device),
		processor_device_parent(processor_device) ? object_name(processor_device_parent(processor_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(processor_device);

	return EXIT_SUCCESS;
}
