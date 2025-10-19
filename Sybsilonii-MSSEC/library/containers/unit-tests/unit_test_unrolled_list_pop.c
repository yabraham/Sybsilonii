#include <unit-test.h>
#include <assertion.h>
//#undef assert
//#define assert(expr)
#include <library/containers/unrolled_list.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free };

int
main(int argc, char ** argv)
{
	unsigned long size_range[2] = { 1, 16384 };

	srand48(1333);

	if ( argc > 1 )
		sscanf(argv[1], "%lu..%lu", &size_range[0], &size_range[1]);

	if ( size_range[0] <= 0 )
		size_range[0] = 1;

	if ( size_range[1] < size_range[0] )
		size_range[1] = size_range[0];

	fprintf(stdout, "Size range is %lu..%lu.\n", size_range[0], size_range[1]);

	unsigned long j;
	unsigned long size;

	for ( size = size_range[0]; size <= size_range[1]; ++size ) {

		fprintf(stdout, "__________________________________________________________________\n");
		fprintf(stdout, "-> Allocating a new unrolled_list (size=%lu)...\n\n", size);
		unrolled_list* List = unrolled_list_allocate("user_unrolled_list", &unit_test_malloc);

		if ( List == NULL ) {
			fprintf(stdout, "error: unrolled_list: Out of memory\n");
			return EXIT_FAILURE;
		}

		fprintf(stdout, "The link size of unrolled list is %lu.\n", unrolled_list_link_size(List));

		assert ( unrolled_list_is_empty(List) );
		assert ( unrolled_list_size(List) == 0 );

		fprintf(stdout, "(%3lu/%3lu) Inserting %lu elements into the unrolled_list...\n", size, size_range[1], size);

		unsigned long *const pn = malloc(size * sizeof(long));

		for ( j = 0; j < size; ++j ) {

			pn[j] = lrand48();

			fprintf(stdout, "(%3lu/%3lu) pushing <%lu> into the \"%s\" unrolled_list... ", j, size, pn[j], unrolled_list_name(List));
			if ( unrolled_list_push(List, &pn[j]) == NULL ) {
				fprintf(stdout, "Failed!\n");
				continue;
			}
			fprintf(stdout, "OK.\n");
		}

		fprintf(stdout, "The unrolled_list is%s empty.\n", unrolled_list_is_empty(List) ? "" : " not");
		fprintf(stdout, "The unrolled_list has %lu elements.\n", unrolled_list_size(List));

		if ( !unrolled_list_is_empty(List) ) {
			fprintf(stdout, "The unrolled_list head is %lu.\n", *(unsigned long*)unrolled_list_head_e(unrolled_list_head(List)));
			fprintf(stdout, "The unrolled_list tail is %lu.\n", *(unsigned long*)unrolled_list_tail_e(unrolled_list_tail(List)));
		}

		unrolled_list_link* iter;

		unsigned long count = 0;

		for_each_unrolled_list_link_forward (List, iter) {
			assert ( iter != NULL );
			unsigned long index;
			const void* iter_e;
			for_each_unrolled_link_element_forward (iter, iter_e, index) {
				assert ( iter_e != NULL );
				fprintf(stderr, "(%3lu) traversing forward -> element is <%lu>.\n", count + 1, *(unsigned long*)iter_e);
				assert ( iter_e == &pn[count++] );
			}
		}

		assert ( count == j );

		for_each_unrolled_list_link_backward (List, iter) {
			assert ( iter != NULL );
			unsigned long index;
			const void* iter_e;
			for_each_unrolled_link_element_backward (iter, iter_e, index) {
				assert ( iter_e != NULL );
				fprintf(stderr, "(%3lu) traversing backward -> element is <%lu>.\n", count, *(unsigned long*)iter_e);
				assert ( iter_e == &pn[--count] );
			}
		}

		assert ( count == 0 );

		if ( !unrolled_list_is_empty(List) ) {
			fprintf(stdout, "The unrolled_list head is %lu.\n", *(unsigned long*)unrolled_list_head_e(unrolled_list_head(List)));
			fprintf(stdout, "The unrolled_list tail is %lu.\n", *(unsigned long*)unrolled_list_tail_e(unrolled_list_tail(List)));
		}

		while ( !unrolled_list_is_empty(List) ) {

			fprintf(stderr, "(%3lu) popping the element %lu... ", count + 1, pn[j - count - 1]);

			const unrolled_list_link_t *const linkp = unrolled_list_pop(List);
			assert ( linkp != NULL && linkp->size > 0 );

			fprintf(stderr, "<%lu>-<%lu> OK.\n", *(unsigned long*)unrolled_list_head_e(linkp), *(unsigned long*)unrolled_list_tail_e(linkp));

			if ( linkp->size == 1 )
				assert ( unrolled_list_head_e(linkp) == unrolled_list_tail_e(linkp) );

			assert ( unrolled_list_head_e(linkp) == &pn[j - count - linkp->size] );
			assert ( unrolled_list_tail_e(linkp) == &pn[j - count - 1] );

			const void* iter_e;
			unsigned long index;
			for_each_unrolled_link_element_backward (linkp, iter_e, index) {
		//		assert ( iter_e != NULL );
				if ( iter_e != NULL ) exit(1);
				count++;
			}
		}

		assert ( unrolled_list_is_empty(List) );
		assert ( unrolled_list_size(List) == 0 );
		assert ( count == j );

		fprintf(stdout, "Deleting the unrolled_list \"%s\" and releasing resources...\n", unrolled_list_name(List));

		unrolled_list_delete(List);
		free((void*)pn);
	}

	return EXIT_SUCCESS;
}
