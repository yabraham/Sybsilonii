#include <unit-test.h>
#include <classes/machine.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	machine_t *const machine = new (__class_Machine, &unit_test_malloc, "user_machine", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "machine type is \"%s\" (@%p).\n", machine_name(machine_type_of(machine)), (void*)machine_type_of(machine));
	fprintf(stderr, "machine name is \"%s\".\n", machine_name(machine));
	fprintf(stderr, "machine refcounter is \"%lu\".\n", reference_counter_value(machine_refcounter(machine)));
	fprintf(stderr, "machine parent is %p (\"%s\").\n", (void*)machine_parent(machine),
		machine_parent(machine) ? object_name(machine_parent(machine)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(machine);

	return EXIT_SUCCESS;
}
