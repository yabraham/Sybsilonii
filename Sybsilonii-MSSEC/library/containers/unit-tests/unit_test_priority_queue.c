#include <unit-test.h>
#include <assertion.h>
#include <library/containers/priority-queue.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

#define STATIC_PRIORITY_LIST_LEVELS 35

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free, .reallocate = _realloc, };

void print_priority_queue(const priority_queue_t* priority_queue);

int comparator(const void*, const void*);

typedef struct {
	unsigned long val;
	unsigned int prio;
} element_t;

void test_priority_queue(void* qp)
{
	priority_queue_t *const priority_queue = qp;

	const unsigned long n_prios = priority_queue->n_priority_levels;
	const unsigned long elements_size = 100000 + lrand48() % (1000 * n_prios);

	element_t *const elements = malloc(elements_size * sizeof(*elements));
	element_t **const ordered_elements = malloc(elements_size * sizeof(*ordered_elements));

	fprintf(stdout, "Testing priority queue with %u different priorities:\n", n_prios);

	if ( elements == NULL || ordered_elements == NULL ) {
		free(ordered_elements);
		free(elements);
		fprintf(stderr, "ERROR: Could not allocate memory (out of memory).\n");
		return;
	}

	for ( unsigned long i = 0; i < elements_size; ++i) {
		elements[i].val = lrand48();
		elements[i].prio = lrand48() % n_prios;
		ordered_elements[i] = &elements[i];
	}

	qsort(ordered_elements, elements_size, sizeof(*ordered_elements), comparator);

	fprintf(stdout, "------------------\n");

	for ( unsigned long i = 0; i < elements_size; ++i)
		fprintf(stdout, "(%lu,%lu)\n", ordered_elements[i]->prio, ordered_elements[i]->val);

	fprintf(stdout, "------------------\n");

	fprintf(stdout, "Inserting %lu elements into the priority list:\n", elements_size);

	for ( unsigned long i = 0; i < elements_size; ++i ) {
		fprintf(stdout, "(%lu) Inserting the element '%lu' with priority %lu into the priority queue...\n",
			i, elements[i].val, elements[i].prio);
		priority_queue_insert(priority_queue, elements[i].prio, &elements[i].val);
	}

	fprintf(stdout, "------------------\n");

	const unsigned long* valp;
	unsigned long idx = 0;

	while ( (valp = priority_queue_remove(priority_queue)) != NULL ) {
		fprintf(stdout, "(%lu) Removed the element '%lu' from the priority queue. <%lu>.\n", idx, *valp, ordered_elements[idx]->val);
		assert ( valp == &ordered_elements[idx]->val );
		assert ( *valp == ordered_elements[idx]->val );
		idx++;
	}

	free(ordered_elements);
	free(elements);

	return;
}

void
print_priority_queue(const priority_queue_t* priority_queue)
{
//	queue* queue = NULL;
//	for_each_in_priority_queue(priority_queue,queue) {
//	}
	fprintf(stdout, "\b \b.\n");
}

int
main(int argc, char ** argv)
{
	unsigned long level_range[2] = { 1, 16384 };

	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &level_range[0], &level_range[1]);

	if ( level_range[0] <= 0 )
		level_range[0] = 1;

	if ( level_range[1] < level_range[0] )
		level_range[1] = level_range[0];

	fprintf(stdout, "\nStatic priority queue:\n");
	fprintf(stdout, "-----------------------------------------------------------------------------\n");

	define_static_priority_queue(static_priority_queue,STATIC_PRIORITY_LIST_LEVELS);
	fprintf(stdout, "Static priority queue name: [%s].\n", priority_queue_name(&static_priority_queue));

	priority_queue_init(&static_priority_queue, &unit_test_malloc, lrand48() % 1000, PriorityQ_Resize_Chained);
	test_priority_queue(&static_priority_queue);
	priority_queue_delete(&static_priority_queue);

	fprintf(stdout, "\nDynamic priority queue:\n");
	fprintf(stdout, "-----------------------------------------------------------------------------\n");

	unsigned int n_levels = level_range[0] + lrand48() % level_range[1];

	dynamic_priority_queue_t* dynamic_priority_queue = dynamic_priority_queue_allocate("priority_queue", &unit_test_malloc,
		n_levels, n_levels * 1000, PriorityQ_Resize_Chained);

	if ( dynamic_priority_queue == NULL ) {
		fprintf(stdout, "error: queue: Out of memory\n");
		return EXIT_FAILURE;
	}

	fprintf(stdout, "Dynamic priority queue name: [%s].\n", priority_queue_name(dynamic_priority_queue));

	test_priority_queue(dynamic_priority_queue);

	priority_queue_delete(dynamic_priority_queue);

	return EXIT_SUCCESS;
}

int
comparator(const void* e1, const void* e2)
{
	assert ( e1 != NULL && e2 != NULL );
	const element_t *const*const elem1 = e1;
	const element_t *const*const elem2 = e2;
	return (*elem1)->prio > (*elem2)->prio;
}
