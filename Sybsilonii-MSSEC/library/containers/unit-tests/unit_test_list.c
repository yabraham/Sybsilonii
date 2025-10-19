#include <unit-test.h>
#include <assertion.h>
#include <library/containers/list.h>
#include <library/checksum/crc32.h>
#include <library/checksum/crc64.h>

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
		fprintf(stdout, "-> Allocating a new list (size=%lu)...\n\n", size);
		list* List = list_allocate("user_list", &unit_test_malloc);

		if ( List == NULL ) {
			fprintf(stdout, "error: list: Out of memory\n");
			return EXIT_FAILURE;
		}

		assert ( list_is_empty(List) );
		assert ( list_size(List) == 0 );

		fprintf(stdout, "(%3lu/%3lu) Inserting %lu elements into the list...\n", size, size_range[1], size);

		unsigned long *const pn = malloc(size * sizeof(long));

		for ( j = 0; j < size; ++j ) {

			pn[j] = lrand48();

			fprintf(stdout, "(%3lu/%3lu) appending <%lu> into the \"%s\" list... ", j, size, pn[j], list_name(List));
			if ( list_append(List, &pn[j]) == NULL ) {
				fprintf(stdout, "Failed!\n");
				continue;
			}
			fprintf(stdout, "OK.\n");
		}

		fprintf(stdout, "The list is%s empty.\n", list_is_empty(List) ? "" : " not");
		fprintf(stdout, "The list has %lu elements.\n", list_size(List));

		if ( !list_is_empty(List) ) {
			fprintf(stdout, "The list head is %lu.\n", *(unsigned long*)list_head(List)->e);
			fprintf(stdout, "The list tail is %lu.\n", *(unsigned long*)list_tail(List)->e);
		}

		list_link* iter, *tmp;

		unsigned long count = 0;

		for_each_list_link_forward (List, iter) {
			assert ( iter != NULL );
			assert ( iter->e != NULL );
			fprintf(stderr, "(%3lu) traversing forward -> element is <%lu>.\n", count + 1, *(unsigned long*)iter->e);
			assert ( iter->e == &pn[count] );
			count++;
		}

		assert ( count == j );

		for_each_list_link_backward (List, iter) {
			assert ( iter != NULL );
			assert ( iter->e != NULL );
			fprintf(stderr, "(%3lu) traversing backward -> element is <%lu>.\n", count, *(unsigned long*)iter->e);
			count--;
			assert ( iter->e == &pn[count] );
		}

		assert ( count == 0 );

		for_each_list_link_forward_mutable (List, iter, tmp) {
			assert ( iter != NULL );
			assert ( iter->e != NULL );
			fprintf(stderr, "(%3lu) removing the element %lu... ", count + 1, *(unsigned long*)iter->e);
			assert ( iter->e == &pn[count] );
			count++;
			const list_link_t *const linkp = list_link_remove(iter);
			assert ( linkp != NULL );
			fprintf(stderr, "<%lu> OK.\n", *(unsigned long*)linkp->e);
			assert ( iter->e == linkp->e );
		}

		assert ( list_is_empty(List) );
		assert ( list_size(List) == 0 );
		assert ( count == j );

		fprintf(stdout, "Deleting the list \"%s\" and releasing resources...\n", list_name(List));

		list_delete(List);
		free(pn);
	}

	return EXIT_SUCCESS;
}
