#include <unit-test.h>
#include <devices/storage_controller.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	storage_controller_t *const storage_controller =
		new (__class_StorageController, &unit_test_malloc, "user_storage_controller", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "storage_controller type is \"%s\" (@%p).\n",
		storage_controller_name(storage_controller_type_of(storage_controller)),
		(void*)storage_controller_type_of(storage_controller));
	fprintf(stderr, "storage_controller name is \"%s\".\n", storage_controller_name(storage_controller));
	fprintf(stderr, "storage_controller refcounter is \"%lu\".\n",
		reference_counter_value(storage_controller_refcounter(storage_controller)));
	fprintf(stderr, "storage_controller parent is %p (\"%s\").\n",
		(void*)storage_controller_parent(storage_controller),
		storage_controller_parent(storage_controller) ? object_name(storage_controller_parent(storage_controller)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(storage_controller);

	return EXIT_SUCCESS;
}
