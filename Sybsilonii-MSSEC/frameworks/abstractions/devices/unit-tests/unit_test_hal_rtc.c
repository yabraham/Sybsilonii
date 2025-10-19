#include <unit-test.h>
#include <devices/rtc.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	rtc_device_t *const rtc_device = new (__class_RTCDevice, &unit_test_malloc, "user_rtc_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "rtc_device type is \"%s\" (@%p).\n", rtc_device_name(rtc_device_type_of(rtc_device)),
		(void*)rtc_device_type_of(rtc_device));
	fprintf(stderr, "rtc_device name is \"%s\".\n", rtc_device_name(rtc_device));
	fprintf(stderr, "rtc_device refcounter is \"%lu\".\n", reference_counter_value(rtc_device_refcounter(rtc_device)));
	fprintf(stderr, "rtc_device parent is %p (\"%s\").\n", (void*)rtc_device_parent(rtc_device),
		rtc_device_parent(rtc_device) ? object_name(rtc_device_parent(rtc_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(rtc_device);

	return EXIT_SUCCESS;
}
