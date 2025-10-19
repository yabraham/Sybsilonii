#include <unit-test.h>
#include <devices/dsp_processor_device.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	dsp_processor_device_t *const dsp_processor_device =
		new (__class_DSPProcessorDevice, &unit_test_malloc, "user_dsp_processor_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "dsp_processor_device type is \"%s\" (@%p).\n", dsp_processor_device_name(dsp_processor_device_type_of(dsp_processor_device)),
		(void*)dsp_processor_device_type_of(dsp_processor_device));
	fprintf(stderr, "dsp_processor_device name is \"%s\".\n", dsp_processor_device_name(dsp_processor_device));
	fprintf(stderr, "dsp_processor_device refcounter is \"%lu\".\n",
		reference_counter_value(dsp_processor_device_refcounter(dsp_processor_device)));
	fprintf(stderr, "dsp_processor_device parent is %p (\"%s\").\n", (void*)dsp_processor_device_parent(dsp_processor_device),
		dsp_processor_device_parent(dsp_processor_device) ? object_name(dsp_processor_device_parent(dsp_processor_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(dsp_processor_device);

	return EXIT_SUCCESS;
}
