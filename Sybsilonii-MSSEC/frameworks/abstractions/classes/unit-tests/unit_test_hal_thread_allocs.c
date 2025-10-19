#include <unit-test.h>
#include <classes/thread.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

static status_t systhread_func(void* p) { return 0; }
static status_t drvthread_func(void* p) { return 0; }
static status_t appthread_func(void* p) { return 0; }

int
main(int argc, char ** argv)
{
	unsigned long hint_range[2] = { 1, 16384 };

	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &hint_range[0], &hint_range[1]);

	if ( hint_range[0] <= 0 )
		hint_range[0] = 1;

	if ( hint_range[1] < hint_range[0] )
		hint_range[1] = hint_range[0];

	fprintf(stdout, "Size range is %lu..%lu.\n", hint_range[0], hint_range[1]);

	fprintf(stderr, "-----------------\n");

	thread_t *const threadp = new(__class_Thread, &unit_test_malloc, "thread-class", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(thread)=%lu.\n", sizeof(*threadp));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "thread type is \"%s\" (@%p).\n", thread_name(thread_type_of(threadp)), (void*)thread_type_of(threadp));
	fprintf(stderr, "thread name is \"%s\".\n", thread_name(threadp));
	fprintf(stderr, "thread refcounter is \"%lu\".\n", reference_counter_value(thread_refcounter(threadp)));
	fprintf(stderr, "thread parent is %p (\"%s\").\n", (void*)thread_parent(threadp), thread_parent(threadp) ? object_name(thread_parent(threadp)) : "");
	object_delete(threadp);

	system_thread_t *const sys_thread = new(System_Thread_Obj, &unit_test_malloc, "system-thread", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "sizeof(system_thread_t)=%lu.\n", sizeof(system_thread_t));
	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "thread type is \"%s\" (@%p).\n", thread_name(thread_type_of(sys_thread)), (void*)thread_type_of(sys_thread));
	fprintf(stderr, "thread name is \"%s\".\n", thread_name(sys_thread));
	fprintf(stderr, "thread refcounter is \"%lu\".\n", reference_counter_value(thread_refcounter(sys_thread)));
	fprintf(stderr, "thread parent is %p (\"%s\").\n", (void*)thread_parent(sys_thread), thread_parent(sys_thread) ? object_name(thread_parent(sys_thread)) : "");
	object_delete(sys_thread);

	unsigned long i;
	unsigned long len = 1000000UL;

	fprintf(stderr, "\n___________________________________________________________________________\n"
		"Allocating and deleting %lu system threads in great succession... \n", len);
	for ( i = 0; i < len; ++i ) {
		fprintf(stderr, "[%lu] : ", i);
		system_thread_t* sys_thread = system_thread_allocate("system-thread", &unit_test_malloc, systhread_func, NULL, i % 128);
		driver_thread_t* drv_thread = driver_thread_allocate("driver-thread", &unit_test_malloc, drvthread_func, NULL, i % 128);
		userland_thread_t* app_thread = userland_thread_allocate("app-thread", &unit_test_malloc, appthread_func, NULL, i % 128);
		if ( sys_thread == NULL || drv_thread == NULL || app_thread == NULL ) {
			object_delete(app_thread);
			object_delete(drv_thread);
			object_delete(sys_thread);
			fprintf(stdout, "error: thread: Out of memory\n");
			return EXIT_FAILURE;
		}
		object_delete(app_thread);
		object_delete(drv_thread);
		object_delete(sys_thread);
	}
	return EXIT_SUCCESS;
}
