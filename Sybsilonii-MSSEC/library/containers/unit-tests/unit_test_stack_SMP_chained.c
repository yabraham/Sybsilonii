#include <unit-test.h>
#include <assertion.h>
#include <library/containers/stack.h>
#include <pthread.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

stack* Shared_Stack;

static void* pusher_thread(void* p);
static void* popper_thread(void* p);

typedef struct {
	pthread_t thread;
	unsigned long tid;
	stack* stack;
} thread_cb_t;

static unsigned long hint_range[2] = { 1, 16384 };
static unsigned long n_threads_hint_range[2] = { 1, 1 };

int
main(int argc, char ** argv)
{
	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &hint_range[0], &hint_range[1]);

	if ( argc > 2 )
		sscanf(argv[2], "%lu..%lu", &n_threads_hint_range[0], &n_threads_hint_range[1]);

	if ( hint_range[0] <= 0 )
		hint_range[0] = 1;

	if ( hint_range[1] < hint_range[0] )
		hint_range[1] = hint_range[0];

	if ( n_threads_hint_range[0] <= 0 )
		n_threads_hint_range[0] = 1;

	if ( n_threads_hint_range[1] <= n_threads_hint_range[0] )
		n_threads_hint_range[1] = n_threads_hint_range[0] + 1;

	fprintf(stdout, "Size range is [%lu..%lu].\n", hint_range[0], hint_range[1]);
	fprintf(stdout, "Range for the numer of threads is [%lu..%lu].\n", n_threads_hint_range[0], n_threads_hint_range[1]);

	unsigned long hint = 1;

	fprintf(stdout, "__________________________________________________________________\n");
	fprintf(stdout, "-> Allocating shared stack...\n\n");

	Shared_Stack = stack_allocate("shared_stack", &unit_test_malloc, hint, Stack_Resize_Chained);

	if ( Shared_Stack == NULL ) {
		fprintf(stdout, "error: stack: Out of memory\n");
		return EXIT_FAILURE;
	}

	assert ( stack_is_empty(Shared_Stack) );
	assert ( stack_pop(Shared_Stack) == NULL );
	assert ( stack_top(Shared_Stack) == NULL );
	assert ( stack_size(Shared_Stack) == 0 );

//	fprintf(stdout, "The stack has %lu free slot(s).\n", stack_num_of_free_slots(Shared_Stack));
//	assert ( stack_num_of_free_slots(Shared_Stack) == hint );

	unsigned int n_pusher_threads = n_threads_hint_range[0] + lrand48() % (n_threads_hint_range[1] - n_threads_hint_range[0]);
	unsigned int n_popper_threads = n_threads_hint_range[0] + lrand48() % (n_threads_hint_range[1] - n_threads_hint_range[0]);

	thread_cb_t *pusher_threads = malloc(sizeof(*pusher_threads) * n_pusher_threads);
	thread_cb_t *popper_threads = malloc(sizeof(*popper_threads) * n_popper_threads);

	assert ( pusher_threads != NULL );
	assert ( popper_threads != NULL );

	pthread_attr_t attr;
	assert ( pthread_attr_init(&attr) == 0 );

	unsigned long tid;
	unsigned long n = n_pusher_threads <= n_popper_threads ? n_pusher_threads : n_popper_threads;

	fprintf(stdout, "__________________________________________________________________\n");
	fprintf(stdout, "-> Spawning %lu + %lu pusher and popper threads respectively...\n",
		n_pusher_threads, n_popper_threads);

	for ( tid = 0; tid < n_pusher_threads; ++tid ) {
		pusher_threads[tid].tid = tid + 1;
		pusher_threads[tid].stack = Shared_Stack;
	}

	for ( tid = 0; tid < n_popper_threads; ++tid ) {
		popper_threads[tid].tid = n_pusher_threads + tid + 1;
		popper_threads[tid].stack = Shared_Stack;
	}

	for ( tid = 0; tid < n; ++tid ) {
		assert ( pthread_create(&popper_threads[tid].thread, &attr, popper_thread, &popper_threads[tid]) == 0 );
		assert ( pthread_create(&pusher_threads[tid].thread, &attr, pusher_thread, &pusher_threads[tid]) == 0 );
	}

	n = n_pusher_threads >= n_popper_threads ? n_pusher_threads : n_popper_threads;

	if ( n_pusher_threads > n_popper_threads ) {
		for ( ; tid < n; ++tid ) {
			pusher_threads[tid].tid = tid + 1;
			pusher_threads[tid].stack = Shared_Stack;
			assert ( pthread_create(&pusher_threads[tid].thread, &attr, pusher_thread, &pusher_threads[tid]) == 0 );
		}
	} else {
		for ( ; tid < n; ++tid ) {
			popper_threads[tid].tid = n_pusher_threads + tid + 1;
			popper_threads[tid].stack = Shared_Stack;
			assert ( pthread_create(&popper_threads[tid].thread, &attr, popper_thread, &popper_threads[tid]) == 0 );
		}
	}

	fprintf(stdout, "Waiting for all %u threads to finish...\n", n_pusher_threads + n_popper_threads);

	for ( unsigned long tid = 0; tid < n_pusher_threads; ++tid )
		pthread_join(pusher_threads[tid].thread, NULL);
	for ( unsigned long tid = 0; tid < n_popper_threads; ++tid )
		pthread_join(popper_threads[tid].thread, NULL);

	assert ( pthread_attr_destroy(&attr) == 0 );

	free(pusher_threads);
	free(popper_threads);

	fprintf(stdout, "Deleting the stack \"%s\" and releasing resources...\n", stack_name(Shared_Stack));
	stack_delete(Shared_Stack);

	return EXIT_SUCCESS;
}

static void*
pusher_thread(void* p)
{
	unsigned long i, j;
	unsigned long hint;

	assert ( p != NULL);

	const thread_cb_t *const thread = p;
	stack *const Stack = thread->stack;

	assert ( Stack != NULL);

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		const unsigned long l = 1 + lrand48() % (hint + 1);

		for ( i = 1; i <= l; ++i ) {

			unsigned long l1 = i;// lrand48() % (i + 1);
			unsigned long n_added = 0;

			fprintf(stdout, "(+) PUSHER(%lu) : Inserting %lu elements into the stack @ %p...\n", thread->tid, l1, Stack);

			unsigned long *const pn = malloc(l1 * sizeof(long));

			for ( j = 0; j < l1; ++j ) {

				pn[j] = lrand48();

				fprintf(stdout, "PUSHER(%lu) : (%lu) pushing <%lu> into the \"%s\" stack... \n",
					thread->tid, j, pn[j], stack_name(Stack));
				if ( stack_push(Stack, &pn[j]) == NULL ) {
					fprintf(stdout, "PUSHER(%lu) : Failed to push <%lu> to the \"%s\" stack!\n",
						thread->tid, pn[j], stack_name(Stack));
					continue;
				}
				fprintf(stdout, "PUSHER(%lu) : Successfully pushed <%lu> into the \"%s\" stack - OK.\n",
					thread->tid, pn[j], stack_name(Stack));
//				fprintf(stdout, "PUSHER(%lu) : The stack has %lu free slot(s).\n", thread->tid, stack_num_of_free_slots(Stack));

				n_added++;
				assert ( n_added > 0 );

//				assert ( stack_top(Stack) == &pn[j] );
			}

			fprintf(stdout, "PUSHER(%lu) : The stack is%s empty.\n", thread->tid, stack_is_empty(Stack) ? "" : " not");
			fprintf(stdout, "PUSHER(%lu) : The stack has %lu elements.\n", thread->tid, stack_size(Stack));
//			fprintf(stdout, "PUSHER(%lu) : The stack has %lu free slot(s).\n", thread->tid, stack_num_of_free_slots(Stack));

			if ( !stack_is_empty(Stack) ) {
				fprintf(stdout, "PUSHER(%lu) : The stack top is %lu.\n", thread->tid, *(unsigned long*)stack_top(Stack));
//				assert ( stack_top(Stack) == &pn[l1 - 1] );
			}

			fprintf(stdout, "PUSHER(%lu) : The stack is%s empty.\n", thread->tid, stack_is_empty(Stack) ? "" : " not");
			if ( !stack_is_empty(Stack) )
				fprintf(stdout, "PUSHER(%lu) : The stack top is %lu.\n", thread->tid, *(unsigned long*)stack_top(Stack));
//			fprintf(stdout, "PUSHER(%lu) : The stack has %lu free slot(s).\n",thread->tid, stack_num_of_free_slots(Stack));

			free(pn);
		}
	}

	return NULL;
}

static void*
popper_thread(void* p)
{
	unsigned long i;
	unsigned long hint;

	assert ( p != NULL);

	const thread_cb_t *const thread = p;
	stack *const Stack = thread->stack;

	assert ( Stack != NULL);

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		const unsigned long l = 1 + lrand48() % (hint + 1);

		for ( i = 1; i <= l; ++i ) {

			unsigned long l1 = i;// lrand48() % (i + 1);
			unsigned long n_removed = 0;

			unsigned long* pn = NULL;

			fprintf(stdout, "(-) POPPER(%lu) : Popping %lu elements from the stack @ %p...\n", thread->tid, l1, Stack);


			fprintf(stdout, "POPPER(%lu) : (%lu) popping from the \"%s\" stack... \n",
				thread->tid, i, stack_name(Stack));
			if ( (pn = stack_pop(Stack)) == NULL ) {
#if 0
				if ( !stack_is_empty(Stack) ) {
					fprintf(stdout, "POPPER(%lu) : Failed to pop from the \"%s\" stack!\n",
						thread->tid, stack_name(Stack));
					assert ( stack_is_empty(Stack) );
				}
#endif
				continue;
			}
			fprintf(stdout, "POPPER(%lu) : Successfully popped <%lu> from the \"%s\" stack - OK.\n",
				thread->tid, *pn, stack_name(Stack));
//			fprintf(stdout, "POPPER(%lu) : The stack has %lu free slot(s).\n", thread->tid, stack_num_of_free_slots(Stack));

			n_removed++;
			assert ( n_removed > 0 );

//				assert ( stack_top(Stack) == &pn[j] );

			fprintf(stdout, "POPPER(%lu) : The stack is%s empty.\n", thread->tid, stack_is_empty(Stack) ? "" : " not");
			fprintf(stdout, "POPPER(%lu) : The stack has %lu elements.\n", thread->tid, stack_size(Stack));
//			fprintf(stdout, "POPPER(%lu) : The stack has %lu free slot(s).\n", thread->tid, stack_num_of_free_slots(Stack));

			if ( !stack_is_empty(Stack) ) {
				fprintf(stdout, "POPPER(%lu) : The stack top is %lu.\n", thread->tid, *(unsigned long*)stack_top(Stack));
				//assert ( stack_top(Stack) == &pn[l1 - 1] );
			}
		}
	}

	return NULL;
}
