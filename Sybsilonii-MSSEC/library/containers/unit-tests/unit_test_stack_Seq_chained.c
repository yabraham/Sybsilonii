#include <unit-test.h>
#include <assertion.h>
#include <library/containers/stack.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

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

	unsigned long i, j;
	unsigned long hint;

	for ( hint = hint_range[0]; hint <= hint_range[1]; ++hint ) {

		fprintf(stdout, "__________________________________________________________________\n");
		fprintf(stdout, "-> Allocating a new stack (hint=%lu)...\n\n", hint);
		stack* Stack = stack_allocate("user_stack", &unit_test_malloc, hint, Stack_Resize_Chained);

		if ( Stack == NULL ) {
			fprintf(stdout, "error: stack: Out of memory\n");
			return EXIT_FAILURE;
		}

		assert ( stack_is_empty(Stack) );
		assert ( stack_pop(Stack) == NULL );
		assert ( stack_top(Stack) == NULL );
		assert ( stack_size(Stack) == 0 );

//		fprintf(stdout, "The stack has %lu free slot(s).\n", stack_num_of_free_slots(Stack));
//		assert ( stack_num_of_free_slots(Stack) == hint );

		const unsigned long l = (1 + lrand48() % (hint + 1)) * 5;

		for ( i = 0; i < l; ++i ) {

			unsigned long l1 = lrand48() % (i + 1);
			unsigned long n_added = 0;

			fprintf(stdout, "Inserting %lu elements into the stack...\n", l1);

			unsigned long *const pn = malloc(l1 * sizeof(long));

			for ( j = 0; j < l1; ++j ) {

				pn[j] = lrand48();

				fprintf(stdout, "(%lu) pushing <%lu> into the \"%s\" stack... ", j, pn[j], stack_name(Stack));
				if ( stack_push(Stack, &pn[j]) == NULL ) {
					fprintf(stdout, "Failed!\n");
					continue;
				}
				fprintf(stdout, "OK.\n");
//				fprintf(stdout, "The stack has %lu free slot(s).\n", stack_num_of_free_slots(Stack));

				n_added++;
				assert ( n_added > 0 );

				assert ( stack_top(Stack) == &pn[j] );
			}

			fprintf(stdout, "The stack is%s empty.\n", stack_is_empty(Stack) ? "" : " not");
			fprintf(stdout, "The stack has %lu elements.\n", stack_size(Stack));
//			fprintf(stdout, "The stack has %lu free slot(s).\n", stack_num_of_free_slots(Stack));

			if ( !stack_is_empty(Stack) ) {
				fprintf(stdout, "The stack top is %lu.\n", *(unsigned long*)stack_top(Stack));
				assert ( stack_top(Stack) == &pn[l1 - 1] );
			}

			unsigned long l2 = lrand48() % (i + 1);
			const unsigned long* valp = NULL;

			fprintf(stdout, "Popping %lu elements from the stack...\n", l2);

			for ( j = 0; j < l2; ++j ) {
				fprintf(stdout, "(%lu) popping from the \"%s\" stack...", j, stack_name(Stack));
				if ( (valp = stack_pop(Stack)) == NULL ) {
					fprintf(stdout, "nothing to pop.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[l1 - j - 1]);
				assert ( valp == &pn[l1 - j - 1] );
//				fprintf(stdout, "The stack has %lu free slot(s).\n", stack_num_of_free_slots(Stack));
				assert ( n_added > 0 );
				n_added--;
			}

			fprintf(stdout, "The stack is%s empty.\n", stack_is_empty(Stack) ? "" : " not");
			if ( !stack_is_empty(Stack) )
				fprintf(stdout, "The stack top is %lu.\n", *(unsigned long*)stack_top(Stack));
//			fprintf(stdout, "The stack has %lu free slot(s).\n", stack_num_of_free_slots(Stack));

			unsigned long diffl = l2 > l1 ? l2 - l1 : l1 - l2;

			for ( j = 0; j < diffl; ++j ) {
				fprintf(stdout, "popping from the \"%s\" stack...", stack_name(Stack));
				if ( (valp = stack_pop(Stack)) == NULL ) {
					fprintf(stdout, "nothing to pop.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[diffl - j - 1]);
				assert ( valp == &pn[diffl - j - 1] );
//				fprintf(stdout, "The stack has %lu free slot(s).\n", stack_num_of_free_slots(Stack));
				assert ( n_added > 0 );
				n_added--;
			}

			assert ( stack_is_empty(Stack) );
			assert ( stack_top(Stack) == NULL );
			assert ( stack_pop(Stack) == NULL );
//			assert ( stack_num_of_free_slots(Stack) == hint );

			free(pn);
		}

		fprintf(stdout, "Deleting the stack \"%s\" and releasing resources...\n", stack_name(Stack));
		stack_delete(Stack);
	}

	return EXIT_SUCCESS;
}
