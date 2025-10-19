#include <unit-test.h>
#include <classes/cpu.h>
#include <types/cpumask.h>
#include <schedulers/DWRR_thread-scheduler.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

static inline void print_cpumask (const void* cpumask, const char* varname);

int
main(int argc, char ** argv)
{
	srand48(13733);

	int cpu_index = 0;

	char scheduler_name[32], runqueue_name[32];
	snprintf(scheduler_name, sizeof(scheduler_name), "thread-scheduler_cpu%u.", cpu_index);
	snprintf(runqueue_name, sizeof(runqueue_name), "scheduler-runqueue_cpu%u.", cpu_index);

	cpu_t *const cpu = new (__class_CPU, &unit_test_malloc, "user_cpu", NULL, NULL, cpu_index);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "cpu type is \"%s\" (@%p).\n", cpu_name(cpu_type_of(cpu)),
		(void*)cpu_type_of(cpu));
	fprintf(stderr, "cpu name is \"%s\".\n", cpu_name(cpu));
	fprintf(stderr, "cpu refcounter is \"%lu\".\n", reference_counter_value(cpu_refcounter(cpu)));
	fprintf(stderr, "cpu parent is %p (\"%s\").\n", (void*)cpu_parent(cpu),
		cpu_parent(cpu) ? object_name(cpu_parent(cpu)) : "");

	fprintf(stderr, "-----------------\n");

	const size_t limit = 10;
	cpu_t* cpus_table[limit];
	fixed_cpumask_t cpu_mask;

	static_cpumask_init(&cpu_mask);
	cpumask_clear_all_idxs(&cpu_mask);
	for ( int i = 0; i < limit; ++i )
		cpus_table[i] = NULL;

	for ( int i = 0; i < limit; ++i ) {
		char name[32];
		unsigned int idx = lrand48() % limit;
		snprintf(name, sizeof(name), "cpu_%u", idx);
		cpus_table[idx] = cpu_allocate(name, &unit_test_malloc, idx);
		assert ( cpus_table[idx] != NULL );
		cpumask_set_idx(&cpu_mask, idx);
	}

	print_cpumask(&cpu_mask, "cpu_mask");

	unsigned long cpu_idx;

	fprintf(stderr, "-----------------\n");

	for_each_cpu_index_in_mask (cpu_idx, cpu_mask)
		fprintf(stdout, "cpu_idx=%lu.\n", cpu_idx);

	fprintf(stderr, "-----------------\n");

	cpu_t* cpu_iter;
	for_each_cpu_in_table (cpu_iter, cpus_table, cpu_idx, cpu_mask) {
		if ( cpu_iter != NULL )
			fprintf(stdout, "(%lu) : cpu : name=‘%s’, idx=%lu.\n", cpu_idx, cpu_name(cpu_iter), cpu_get_index(cpu_iter));
	}

	fprintf(stderr, "-----------------\n");

	for ( int i = 0; i < limit; ++i )
		cpu_delete(cpus_table[i]);

	fprintf(stderr, "-----------------\n");

	cpumask_clear_all_idxs(&cpu_mask);
	for ( int i = 0; i < CONFIG_SYSTEM_NR_CPUS; ++i ) {
		char name[32];
		snprintf(name, sizeof(name), "cpu_%u", i);
		cpu_t *const cpu = cpu_allocate(name, &unit_test_malloc, i);
		cpu_add_to_system(cpu);
		cpumask_set_idx(&cpu_mask, i);
	}

	fprintf(stderr, "-----------------\n");

	for_each_cpu_in_mask (cpu_iter, cpu_idx, cpu_mask) {
		assert ( cpu_iter != NULL );
		fprintf(stdout, "(%lu) : cpu : name=‘%s’, idx=%lu.\n", cpu_idx, cpu_name(cpu_iter), cpu_get_index(cpu_iter));
	}

	fprintf(stderr, "-----------------\n");

	print_cpumask(System_Global_Online_CPUs_Mask, "System_Global_Online_CPUs_Mask");
	print_cpumask(System_Global_Offline_CPUs_Mask, "System_Global_Offline_CPUs_Mask");
	print_cpumask(System_Global_Suspended_CPUs_Mask, "System_Global_Suspended_CPUs_Mask");

	fprintf(stderr, "-----------------\n");

	for_each_cpu_in_system (cpu_iter, cpu_idx) {
		assert ( cpu_iter != NULL );
		fprintf(stdout, "(%lu) : cpu : name=‘%s’, idx=%lu.\n", cpu_idx, cpu_name(cpu_iter), cpu_get_index(cpu_iter));
	}

	fprintf(stderr, "-----------------\n");

	for_each_online_cpu (cpu_iter, cpu_idx) {
		assert ( cpu_iter != NULL );
		fprintf(stdout, "(%lu) : cpu : name=‘%s’, idx=%lu.\n", cpu_idx, cpu_name(cpu_iter), cpu_get_index(cpu_iter));
	}

	fprintf(stderr, "-----------------\n");

	for_each_offline_cpu (cpu_iter, cpu_idx) {
		assert ( cpu_iter != NULL );
		fprintf(stdout, "(%lu) : cpu : name=‘%s’, idx=%lu.\n", cpu_idx, cpu_name(cpu_iter), cpu_get_index(cpu_iter));
	}

	fprintf(stderr, "-----------------\n");

	for_each_suspended_cpu (cpu_iter, cpu_idx) {
		assert ( cpu_iter != NULL );
		fprintf(stdout, "(%lu) : cpu : name=‘%s’, idx=%lu.\n", cpu_idx, cpu_name(cpu_iter), cpu_get_index(cpu_iter));
	}

	return 0;

	cpu_delete(cpu);

	return EXIT_SUCCESS;
}

static inline void
print_cpumask (const void* _cpumask, const char* varname)
{
	const cpumask_t cpu_mask = static_cast(cpumask_t, _cpumask);

	char buffer[256];
	snprintf(buffer, sizeof(buffer), "%20s (%lu bits | size %lu bytes): 0x",
		varname, cpu_mask->bitlen, cpumask_sizeof(cpu_mask));

	for_each_long_in_bitmap(cpu_mask, chunk) {
		char tmp[32];
		snprintf(tmp, sizeof(tmp), "%.*lx_", sizeof(long) * 2, chunk);
		strncat(buffer, tmp, sizeof(buffer));
	}
	buffer[strnlen(buffer, sizeof(buffer)) - 1] = '\0';

	fprintf(stdout, "%s.\n", buffer);
}
