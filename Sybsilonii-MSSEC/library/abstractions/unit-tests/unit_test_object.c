#include <unit-test.h>
#include <runtime-type-system.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	object* objp = new(Object_Type, &unit_test_malloc, "user_object", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(obj)=%lu.\n", sizeof(*objp));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "object name is \"%s\".\n", object_name(objp));
	fprintf(stderr, "object refcounter is \"%lu\".\n", reference_counter_value(object_reference_counter(objp)));
	fprintf(stderr, "object parent is %p (\"%s\").\n", object_parent(objp),
		object_parent(objp) != NULL ? object_name(object_parent(objp)) : "");

	object_delete(objp);
	return EXIT_SUCCESS;
}
