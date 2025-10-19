#include <unit-test.h>
#include <devices/watchdog.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	watchdog_device_t *const watchdog =
		new (__class_WatchdogDevice, &unit_test_malloc, "user_watchdog", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "watchdog type is \"%s\" (@%p).\n", watchdog_device_name(watchdog_device_type_of(watchdog)),
		(void*)watchdog_device_type_of(watchdog));
	fprintf(stderr, "watchdog name is \"%s\".\n", watchdog_device_name(watchdog));
	fprintf(stderr, "watchdog refcounter is \"%lu\".\n", reference_counter_value(watchdog_device_refcounter(watchdog)));
	fprintf(stderr, "watchdog parent is %p (\"%s\").\n", (void*)watchdog_device_parent(watchdog),
		watchdog_device_parent(watchdog) ? object_name(watchdog_device_parent(watchdog)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(watchdog);

	return EXIT_SUCCESS;
}
