#include <unit-test.h>
#include <classes/bus.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	bus_t *const bus = new(__class_Bus, &unit_test_malloc, "user_bus", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "bus type is \"%s\" (@%p).\n", bus_name(bus_type_of(bus)), (void*)bus_type_of(bus));
	fprintf(stderr, "bus name is \"%s\".\n", bus_name(bus));
	fprintf(stderr, "bus refcounter is \"%lu\".\n", reference_counter_value(bus_refcounter(bus)));
	fprintf(stderr, "bus parent is %p (\"%s\").\n", (void*)bus_parent(bus), bus_parent(bus) ? object_name(bus_parent(bus)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(bus);

	return EXIT_SUCCESS;
}
