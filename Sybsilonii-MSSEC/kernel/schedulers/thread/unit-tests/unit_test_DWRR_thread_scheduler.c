#include <unit-test.h>
#include <classes/cpu.h>
#include <schedulers/DWRR_thread_scheduler.h>
#include <schedulers/scheduler_prioritized_runqueue.h>
#include <system/configuration.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .reallocate = realloc, .free = free };

status_t thread_func(void* ctx);

int
main(int argc, char ** argv)
{
	unsigned long hint_range[2] = { 1, 4 };
	unsigned long i;

	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &hint_range[0], &hint_range[1]);

	if ( hint_range[0] <= 0 )
		hint_range[0] = 1;

	if ( hint_range[1] < hint_range[0] )
		hint_range[1] = hint_range[0];

	const unsigned long limit = hint_range[1];
	const unsigned long num_cpus = limit;
	const unsigned long num = limit - hint_range[0];
	const unsigned long num_threads = num * 3 + 1;

	fprintf(stdout, "Size range is %lu..%lu.\n", hint_range[0], hint_range[1]);
	fprintf(stdout, "Limit is %lu.\n", limit);
	fprintf(stderr, "-----------------\n");

	cpu_t **const cpus = malloc(sizeof(*cpus) * num_cpus);
	scheduler_priority_runqueue_t **const runqueues = malloc(sizeof(*runqueues) * num);
	dwrr_thread_scheduler_t **const schedulers = malloc(sizeof(*schedulers) * num);
	thread_t **const threads = malloc(sizeof(*threads) * num_threads);

	if ( schedulers == NULL || runqueues == NULL || cpus == NULL || threads == NULL ) {
		free(threads);
		free(runqueues);
		free(schedulers);
		free(cpus);
		return EXIT_FAILURE;
	}

	/*
	 * create cpus
	 */

	for (i = 0; i < num_cpus; ++i ) {

		char cpu_name[32];
		snprintf(cpu_name, sizeof(cpu_name), "cpu%lu", i);

		cpus[i] = cpu_allocate(cpu_name, &unit_test_malloc, i);

		if ( cpus[i] == NULL ) {
			for ( ; i > 0; --i )
				cpu_delete(cpus[i - 1]);
			free(cpus);
			return EXIT_FAILURE;
		}
	}

	for (i = 0; i < num_cpus; ++i )
		cpu_add_to_system(cpus[i]);

	fprintf(stderr, "-----------------\n");

	/*
	 * create schedulers and runqueues
	 */

	for (i = 0; i < num; ++i ) {

		char scheduler_name[32], runqueue_name[32];

		snprintf(scheduler_name, sizeof(scheduler_name), "thread-scheduler_cpu%lu", i);
		snprintf(runqueue_name, sizeof(runqueue_name), "scheduler-runqueue_cpu%lu", i);

		runqueues[i] = priority_runqueue_allocate(runqueue_name, &unit_test_malloc);
		fprintf(stderr, "-----------------\n");

		schedulers[i] = dwrr_thread_scheduler_allocate(scheduler_name, &unit_test_malloc);
		fprintf(stderr, "-----------------\n");

		if ( schedulers[i] == NULL || runqueues[i] == NULL ) {
			for ( ; i > 0; --i ) {
				priority_runqueue_delete(runqueues[i - 1]);
				dwrr_thread_scheduler_delete(schedulers[i - 1]);
			}
			for ( i = 0; i < num_cpus; ++i )
				cpu_delete(cpus[i]);
			free(threads);
			free(runqueues);
			free(schedulers);
			free(cpus);
			return EXIT_FAILURE;
		}

		thread_scheduler_attach_runqueue(
			static_cast(thread_scheduler_t*, schedulers[i]),
			static_cast(scheduler_runqueue_t*, runqueues[i])
		);
		thread_scheduler_attach_cpu(static_cast(thread_scheduler_t*, schedulers[i]), cpus[i]);
		scheduler_runqueue_attach_cpu(static_cast(scheduler_runqueue_t*, runqueues[i]), cpus[i]);
		fprintf(stderr, "-----------------\n");
	}

	/*
	 * spawn threads
	 */
	for (i = 0; i < num_threads; ++i ) {

		tid_t tid = tid_init(1 + lrand48());
		thread_priority_t priority = lrand48() % CONFIG_THREAD_SCHEDULER_NR_PRIORITIES;

		char thread_name[32];
		snprintf(thread_name, sizeof(thread_name), "thread%u", tid_value(tid));

		fprintf(stdout, "spawning a new thread (tid %lu, priority %lu)...\n", tid, priority);
		threads[i] = system_thread_allocate(thread_name, &unit_test_malloc, thread_func, NULL, priority);

		fprintf(stderr, "-----------------\n");

		if ( threads[i] == NULL ) {
			for ( ; i > 0; --i )
				thread_delete(threads[i - 1]);
			for ( i = 0; i < limit; ++i ) {
				cpu_delete(cpus[i]);
				priority_runqueue_delete(runqueues[i]);
				dwrr_thread_scheduler_delete(schedulers[i]);
			}
			free(threads);
			free(runqueues);
			free(schedulers);
			free(cpus);
			return EXIT_FAILURE;
		}
	}

	/*
	 * populate cpus with threads
	 */
	for (i = 0; i < num_threads; ++i ) {
		/* choose a random cpu */
		unsigned long cpu_idx = 0;//lrand48() % hint_range[1];
		assert ( cpu_idx < limit );
		fprintf(stdout, "queueing thread ‘%s’ priority %lu... \n",
			thread_name(threads[i]), thread_get_priority(threads[i]));
		scheduler_runqueue_t *const runqueue = cpu_get_runqueue(cpus[cpu_idx]);
		scheduler_runqueue_enqueue_thread(runqueue, threads[i]);
//		assert ( !scheduler_runqueue_is_empty(runqueue) );
		fprintf(stderr, "-----------------\n\n");
	}

	for (i = 0; i < num; ++i ) {
		fprintf(stdout, "cpu[%d] : \"%s\" | Scheduler: \"%s\" (of Type \"%s\") | Runqueue: \"%s\".\n", i,
			cpu_name(cpus[i]), thread_scheduler_name(schedulers[i]), object_name(thread_scheduler_type_of(schedulers[i])),
			scheduler_runqueue_name(runqueues[i]));
		fprintf(stdout, "cpu[%d]::thread_scheduler=\"%s\" | cpu[%d]::scheduler_runqeueue=\"%s\".\n\n",
			i, thread_scheduler_name(cpu_get_scheduler(cpus[i])), i, scheduler_runqueue_name(cpu_get_runqueue(cpus[i])));
	}

	fprintf(stderr, "-----------------\n");

	/* choose a random cpu */
	unsigned long curr_cpu = 0;//lrand48() % hint_range[1];

	assert ( curr_cpu < limit );
	thread_scheduler_t* cpu_sched = cpu_get_scheduler(cpus[curr_cpu]);
	assert ( cpu_sched != NULL );

	fprintf(stdout, "picking next thread...\n");
	thread_handle_t thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

	thread = thread_scheduler_dispatch(cpu_sched);
	assert ( thread != invalid_thread );
	fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
		thread_name(thread), tidof(thread), thread_get_priority(thread));

	fprintf(stderr, "-----------------\n");

#if 1
	for ( unsigned long count = 1; ; ++count ) {
		fprintf(stdout, "Scheduling iteration #%lu...\n", count);
		thread = thread_scheduler_dispatch(cpu_sched);
		assert ( thread != NULL );
		fprintf(stderr, "-----------------\n");
		fprintf(stdout, "thread selected: Name=‘%s’, TID=%lu, Priority=%lu\n",
			thread_name(thread), tidof(thread), thread_get_priority(thread));
		fprintf(stderr, "-----------------\n");
	}
#endif

	for ( i = 0; i < num_threads; ++i )
		thread_delete(threads[i]);

	for ( i = 0; i < num; ++i ) {
		priority_runqueue_delete(runqueues[i]);
		dwrr_thread_scheduler_delete(schedulers[i]);
	}

	for ( i = 0; i < num_cpus; ++i ) {
		cpu_remove_from_system(cpus[i]);
		cpu_delete(cpus[i]);
	}

	free(threads);
	free(runqueues);
	free(schedulers);
	free(cpus);

	return EXIT_SUCCESS;
}

status_t thread_func(void* ctx)
{
	return 0;
}
