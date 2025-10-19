#include <unit-test.h>
#include <process.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	process_t *const processp = new(__class_Process, &unit_test_malloc, "user_process", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(process)=%lu.\n", sizeof(*processp));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "process type is \"%s\" (@%p).\n", process_name(process_type_of(processp)), (void*)process_type_of(processp));
	fprintf(stderr, "process name is \"%s\".\n", process_name(processp));
	fprintf(stderr, "process refcounter is \"%lu\".\n", reference_counter_value(process_refcounter(processp)));
	fprintf(stderr, "process parent is %p (\"%s\").\n", (void*)process_parent(processp),
		process_parent(processp) ? object_name(process_parent(processp)) : "");

	object_delete(processp);
	return EXIT_SUCCESS;
}
