#include <unit-test.h>
#include <classes/thread.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

static status_t thread_func(void* ctx);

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

	fprintf(stdout, "\nCreating system thread:\n");
	fprintf(stdout, "-------------------------------------------------------------------\n");
	system_thread_t* sys_thread = system_thread_allocate("system-thread", &unit_test_malloc, thread_func, NULL, 1);

	fprintf(stdout, "\nCreating driver thread:\n");
	fprintf(stdout, "-------------------------------------------------------------------\n");
	driver_thread_t* drv_thread = driver_thread_allocate("driver-thread", &unit_test_malloc, thread_func, NULL, 1);

	fprintf(stdout, "\nCreating userland thread:\n");
	fprintf(stdout, "-------------------------------------------------------------------\n");
	userland_thread_t* app_thread = userland_thread_allocate("application-thread", &unit_test_malloc, thread_func, NULL, 1);

	fprintf(stdout, "\nStarting the application thread:\n");
	fprintf(stdout, "-------------------------------------------------------------------\n");
	thread_execute(sys_thread);

	return 0;

	fprintf(stdout, "\nDeleting application thread:\n");
	fprintf(stdout, "-------------------------------------------------------------------\n");
	object_delete(app_thread);
	fprintf(stdout, "\nDeleting driver thread:\n");
	fprintf(stdout, "-------------------------------------------------------------------\n");
	object_delete(drv_thread);
	fprintf(stdout, "\nDeleting system thread:\n");
	fprintf(stdout, "-------------------------------------------------------------------\n");
	object_delete(sys_thread);

	return EXIT_SUCCESS;
}

static status_t
thread_func(void* ctx)
{
	return 0;
}
