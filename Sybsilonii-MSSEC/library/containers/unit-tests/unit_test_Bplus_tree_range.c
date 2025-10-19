#include <unit-test.h>
#include <assertion.h>
#include <library/containers/Bplus-tree.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free, .reallocate = _realloc };

void test_bplus_tree_insert(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long size);
void test_bplus_tree_search(Bplus_tree_t *const Tree, unsigned long *const pn, const unsigned long *pkeys, unsigned long size);

void test_bplus_tree(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long size);

static int compare(const Bplus_tree_key_t *const e1, const Bplus_tree_key_t *const e2);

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

	unsigned long j = 0;
	const unsigned long size = size_range[1];

	fprintf(stdout, "-> Allocating a new B+tree...\n\n");
	Bplus_tree_t* Tree = Bplus_tree_allocate("user_B+tree", &unit_test_malloc, compare);

	if ( Tree == NULL ) {
		fprintf(stdout, "error: tree: Out of memory\n");
		return EXIT_FAILURE;
	}

	assert ( Bplus_tree_size(Tree) == 0 );
	assert ( Bplus_tree_is_empty(Tree) );

	fprintf(stderr, "Initializing... Just a second... ");

	unsigned long *const pn = malloc(size * sizeof(long));
	unsigned long *const pkeys = malloc(size * sizeof(long));

	for ( j = 0; j < size; ++j ) {
		pn[j] = j + 1; //lrand48();
		pkeys[j] = j + 1;
	}

	fprintf(stderr, "OK\n");

	test_bplus_tree(Tree, pn, pkeys, size);

	fprintf(stdout, "Deleting the tree \"%s\" and releasing resources...\n", Bplus_tree_name(Tree));

	Bplus_tree_delete(Tree);

	assert ( Bplus_tree_is_empty(Tree) );
	assert ( Bplus_tree_size(Tree) == 0 );

	free(pn);
	free(pkeys);

	return EXIT_SUCCESS;
}

void
test_bplus_tree(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long size)
{
	test_bplus_tree_insert(Tree, pn, pkeys, size);
	assert ( Bplus_tree_size(Tree) == size );
	test_bplus_tree_search(Tree, pn, pkeys, size);
	assert ( Bplus_tree_size(Tree) == size );
}

void
test_bplus_tree_insert(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long size)
{
	unsigned long j;

	fprintf(stderr, "_____________________________________________________\n");
	fprintf(stdout, "Inserting %lu elements into the tree...\n", size);

	for ( j = 0; j < size; ++j ) {
		fprintf(stderr, "(%3lu/%3lu) inserting <%lu,%lu> into the \"%s\" tree... ",
			j + 1, size, pn[j], pkeys[j], Bplus_tree_name(Tree));
		if ( Bplus_tree_insert(Tree, &pkeys[j], &pn[j]) == NULL ) {
			fprintf(stdout, "Failed!\n");
			break;
		}
		fprintf(stderr, "OK (size of tree is %lu).\n", Bplus_tree_size(Tree));
	}

	fprintf(stdout, "The tree is%s empty.\n", Bplus_tree_is_empty(Tree) ? "" : " not");
	fprintf(stdout, "The tree has %lu elements.\n", Bplus_tree_size(Tree));
#ifdef CONFIG_CONTAINERS_COLLECT_STATISTICS
	fprintf(stdout, "The tree has %lu nodes and %lu leaves.\n", Bplus_tree_n_nodes(Tree), Bplus_tree_n_leaves(Tree));
#endif

	assert ( !Bplus_tree_is_empty(Tree) );
}

void
test_bplus_tree_search(Bplus_tree_t *const Tree, unsigned long *const pn, const unsigned long *const pkeys, unsigned long size)
{
	fprintf(stderr, "_____________________________________________________\n");
	fprintf(stderr, "Searching the \"%s\" tree for range of keys... ", Bplus_tree_name(Tree));

	unsigned long **const E = malloc(size * sizeof(*E));

	fprintf(stderr, "[%lu,%lu]\n", pkeys[0], pkeys[size - 1]);

	for ( unsigned long j = 0; j < size; ++j ) {

		unsigned long l_key = pkeys[j];
		unsigned long h_key = pkeys[size - 1 - j];

		fprintf(stderr, "(%3lu/%3lu) searching the \"%s\" tree for the key range <%lu>-<%lu>... ",
			j + 1, size, Bplus_tree_name(Tree), l_key, h_key);

		size_t n = Bplus_tree_search_range(Tree, &l_key, &h_key, (const void**)E, size);

		fprintf(stderr, "Total: %lu (l_key: %lu, h_key: %lu)\n", n, l_key, h_key);

		assert ( Bplus_tree_search(Tree, &l_key) != NULL );
		assert ( Bplus_tree_search(Tree, &h_key) != NULL );

		if ( l_key > h_key ) {
			assert ( E[0] == Bplus_tree_head_e(Tree) );
			assert ( E[n - 1] == Bplus_tree_tail_e(Tree) );
			assert ( *E[0] == *(unsigned long*)Bplus_tree_head_e(Tree) );
			assert ( *E[n - 1] == *(unsigned long*)Bplus_tree_tail_e(Tree) );
		} else {
			const unsigned long *pl = Bplus_tree_search(Tree, &l_key);
			const unsigned long *ph = Bplus_tree_search(Tree, &h_key);
			assert ( E[0] == pl );
			assert ( E[n - 1] == ph );
			assert ( *E[0] == *pl );
			assert ( *E[n - 1] == *ph );
		}

		for ( size_t i = 0; i < n - 1; ++i )
			assert ( *E[i] <= *E[i + 1] );
	}

	free(E);
}

static int
compare(const Bplus_tree_key_t *const key1, const Bplus_tree_key_t *const key2)
{
	assert ( key1 != NULL ); assert ( key2 != NULL );
	return *(unsigned long*)key1 - *(unsigned long*)key2;
}
