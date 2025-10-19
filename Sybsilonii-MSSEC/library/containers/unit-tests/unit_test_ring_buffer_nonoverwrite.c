#include <unit-test.h>
#include <assertion.h>
#include <library/containers/ring_buffer.h>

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

	unsigned long i, j;
	unsigned long len = 10000000UL;

	fprintf(stderr, "Allocating and deleting %lu ring_buffers in great succession... ", len);
	for ( i = 0; i < len; ++i ) {
		unsigned long size = 1 + lrand48() % (i + 1);
		ring_buffer* ring_buffer = ring_buffer_allocate("ring_buffer", &unit_test_malloc, size, false);
		ring_buffer_delete(ring_buffer);
	}
	fprintf(stderr, "OK.\n");

	unsigned long size;

	for ( size = size_range[0]; size <= size_range[1]; ++size ) {

		fprintf(stdout, "__________________________________________________________________\n");
		fprintf(stdout, "-> Allocating a new ring_buffer (size=%lu)...\n\n", size);
		ring_buffer* Ring_Buffer = ring_buffer_allocate("user_ring_buffer", &unit_test_malloc, size, false);

		if ( Ring_Buffer == NULL ) {
			fprintf(stdout, "error: ring_buffer: Out of memory\n");
			return EXIT_FAILURE;
		}

		assert ( ring_buffer_remove(Ring_Buffer) == NULL );
		assert ( ring_buffer_head(Ring_Buffer) == NULL );
		assert ( ring_buffer_tail(Ring_Buffer) == NULL );
		assert ( ring_buffer_size(Ring_Buffer) == 0 );

		const unsigned long l = (1 + lrand48() % (size + 1)) * 5;

		for ( i = 0; i < l; ++i ) {

			unsigned long l1 = lrand48() % (i + 1);
			unsigned long n_added = 0;

			fprintf(stdout, "Inserting %lu elements into the ring_buffer...\n", l1);

			unsigned long *const pn = malloc(l1 * sizeof(long));

			for ( j = 0; j < l1; ++j ) {

				pn[j] = lrand48();

				fprintf(stdout, "(%lu) inserting <%lu> into the \"%s\" ring_buffer... ", j, pn[j], ring_buffer_name(Ring_Buffer));
				if ( ring_buffer_insert(Ring_Buffer, &pn[j]) == NULL ) {
					fprintf(stdout, "Failed!\n");
					continue;
				}
				fprintf(stdout, "OK.\n");

				n_added++;
				assert ( n_added > 0 );

//				assert ( ring_buffer_head(Ring_Buffer) == &pn[0] );
			}

			fprintf(stdout, "The ring_buffer is%s empty.\n", ring_buffer_is_empty(Ring_Buffer) ? "" : " not");
			fprintf(stdout, "The ring_buffer has %lu elements.\n", ring_buffer_size(Ring_Buffer));

			if ( !ring_buffer_is_empty(Ring_Buffer) ) {
				fprintf(stdout, "The ring_buffer head is %lu.\n", *(unsigned long*)ring_buffer_head(Ring_Buffer));
//				assert ( ring_buffer_head(Ring_Buffer) == &pn[0] );
			}

			unsigned long l2 = lrand48() % (i + 1);
			const unsigned long* valp = NULL;


			fprintf(stdout, "Removing %lu elements from the ring_buffer...\n", l2);

			for ( j = 0; j < l2; ++j ) {
				fprintf(stdout, "(%lu) removing from the \"%s\" ring_buffer...", j, ring_buffer_name(Ring_Buffer));
				if ( (valp = ring_buffer_remove(Ring_Buffer)) == NULL ) {
					fprintf(stdout, "nothing to remove.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[j]);
//				assert ( valp == &pn[j] );
				assert ( n_added > 0 );
				n_added--;
			}

			fprintf(stdout, "The ring_buffer is%s empty.\n", ring_buffer_is_empty(Ring_Buffer) ? "" : " not");
			if ( !ring_buffer_is_empty(Ring_Buffer) )
				fprintf(stdout, "The ring_buffer head is %lu.\n", *(unsigned long*)ring_buffer_head(Ring_Buffer));

			unsigned long diffl = l2 > l1 ? l2 - l1 : l1 - l2;

			for ( j = 0; j < diffl; ++j ) {
				fprintf(stdout, "removing from the \"%s\" ring_buffer...", ring_buffer_name(Ring_Buffer));
				if ( (valp = ring_buffer_remove(Ring_Buffer)) == NULL ) {
					fprintf(stdout, "nothing to remove.\n");
					continue;
				}
				fprintf(stdout, "<%lu> [%lu]\n", *valp, pn[l2 + j]);
//				assert ( valp == &pn[l2 + j] );
				assert ( n_added > 0 );
				n_added--;
			}

			assert ( ring_buffer_is_empty(Ring_Buffer) );
			assert ( ring_buffer_remove(Ring_Buffer) == NULL );
			assert ( ring_buffer_head(Ring_Buffer) == NULL );
			assert ( ring_buffer_tail(Ring_Buffer) == NULL );
			assert ( ring_buffer_size(Ring_Buffer) == 0 );

			free(pn);
		}

		fprintf(stdout, "Deleting the ring_buffer \"%s\" and releasing resources...\n", ring_buffer_name(Ring_Buffer));
		ring_buffer_delete(Ring_Buffer);
	}

	return EXIT_SUCCESS;
}
