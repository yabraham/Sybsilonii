#include <unit-test.h>
#include <devices/gpio.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	gpio_device_t *const gpio_device = new (__class_GPIODevice, &unit_test_malloc, "user_gpio_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "gpio_device type is \"%s\" (@%p).\n", gpio_device_name(gpio_device_type_of(gpio_device)),
		(void*)gpio_device_type_of(gpio_device));
	fprintf(stderr, "gpio_device name is \"%s\".\n", gpio_device_name(gpio_device));
	fprintf(stderr, "gpio_device refcounter is \"%lu\".\n", reference_counter_value(gpio_device_refcounter(gpio_device)));
	fprintf(stderr, "gpio_device parent is %p (\"%s\").\n", (void*)gpio_device_parent(gpio_device),
		gpio_device_parent(gpio_device) ? object_name(gpio_device_parent(gpio_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(gpio_device);

	return EXIT_SUCCESS;
}
