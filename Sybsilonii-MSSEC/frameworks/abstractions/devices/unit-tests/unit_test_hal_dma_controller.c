#include <unit-test.h>
#include <devices/dma_controller.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	dma_controller_t *const dma_controller =
		new (__class_DMAController, &unit_test_malloc, "user_dma_controller", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "dma_controller type is \"%s\" (@%p).\n", dma_controller_name(dma_controller_type_of(dma_controller)),
		(void*)dma_controller_type_of(dma_controller));
	fprintf(stderr, "dma_controller name is \"%s\".\n", dma_controller_name(dma_controller));
	fprintf(stderr, "dma_controller refcounter is \"%lu\".\n",
		reference_counter_value(dma_controller_refcounter(dma_controller)));
	fprintf(stderr, "dma_controller parent is %p (\"%s\").\n", (void*)dma_controller_parent(dma_controller),
		dma_controller_parent(dma_controller) ? object_name(dma_controller_parent(dma_controller)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(dma_controller);

	return EXIT_SUCCESS;
}
