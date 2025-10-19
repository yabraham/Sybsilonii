#include <unit-test.h>
#include <schedulers/thread_scheduler.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	thread_scheduler_t *const scheduler = new(ThreadSchedulerClass, &unit_test_malloc,
		"thread_scheduler", NULL, NULL, &unit_test_malloc);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(thread_scheduler_t)=%lu.\n", sizeof(thread_scheduler_t));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "thread scheduler type is \"%s\" (@%p).\n", object_typename_of(scheduler), (void*)object_type_of(scheduler));
	fprintf(stderr, "thread scheduler name is \"%s\".\n", object_name(scheduler));
	fprintf(stderr, "thread scheduler refcounter is \"%lu\".\n", reference_counter_value(object_reference_counter(scheduler)));
	fprintf(stderr, "thread scheduler parent is %p (\"%s\").\n", object_parent(scheduler),
		object_parent(scheduler) ? object_name(object_parent(scheduler)) : "");

	thread_scheduler_delete(scheduler);
	return EXIT_SUCCESS;
}
