#include <unit-test.h>
#include <assertion.h>
#include <library/containers/Bplus-tree.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free, .reallocate = _realloc };

void
test_bplus_tree_insert(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long *pinvalidkeys,
	unsigned long size);
void
test_bplus_tree_search(Bplus_tree_t *const Tree, unsigned long *const pn, const unsigned long *pkeys, unsigned long *pinvalidkeys,
	unsigned long size);
void
test_bplus_tree_remove(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long *pinvalidkeys,
	unsigned long size);

void
test_bplus_tree(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long *pinvalidkeys,
	unsigned long size);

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

	unsigned long i = 0, j = 0;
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
	unsigned long *const pinvalidkeys = malloc(size * sizeof(long));

	for ( j = 0; j < size; ++j ) {
		pn[j] = j + 1; //lrand48();
		pkeys[j] = j + 1;
		pinvalidkeys[j] = size + j + 1;
		assert ( pkeys[j] != pinvalidkeys[j] );
	}

	for ( i = 0; i < size; ++i )
		for ( j = 0; j < size; ++j )
			assert ( pkeys[i] != pinvalidkeys[j] );

	fprintf(stderr, "OK\n");

	test_bplus_tree(Tree, pn, pkeys, pinvalidkeys, size);

	for ( j = 0; j < size; ++j ) {
		pn[j] = lrand48();
		pkeys[j] = size - j;
		pinvalidkeys[j] = size + j + 1;
		assert ( pkeys[j] != pinvalidkeys[j] );
	}

	for ( i = 0; i < size; ++i )
		for ( j = 0; j < size; ++j )
			assert ( pkeys[i] != pinvalidkeys[j] );

	test_bplus_tree(Tree, pn, pkeys, pinvalidkeys, size);

	for ( j = 0; j < size; ++j ) {
		pn[j] = j + 1;
		pkeys[j] = j + 1;
		pinvalidkeys[j] = size + j + 2;
		assert ( pkeys[j] != pinvalidkeys[j] );
	}

	for ( i = 0; i < size; ++i )
		for ( j = 0; j < size; ++j )
			assert ( pkeys[i] != pinvalidkeys[j] );

	assert ( Bplus_tree_is_empty(Tree) );
	assert ( Bplus_tree_size(Tree) == 0 );

	fprintf(stdout, "Deleting the tree \"%s\" and releasing resources...\n", Bplus_tree_name(Tree));

	Bplus_tree_delete(Tree);

	free(pn);
	free(pkeys);
	free(pinvalidkeys);

	return EXIT_SUCCESS;
}

void
test_bplus_tree(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long *pinvalidkeys,
	unsigned long size)
{
	test_bplus_tree_insert(Tree, pn, pkeys, pinvalidkeys, size);
	assert ( Bplus_tree_size(Tree) == size );
	test_bplus_tree_search(Tree, pn, pkeys, pinvalidkeys, size);
	assert ( Bplus_tree_size(Tree) == size );
	test_bplus_tree_remove(Tree, pn, pkeys, pinvalidkeys, size);
	assert ( Bplus_tree_is_empty(Tree) );
	assert ( Bplus_tree_size(Tree) == 0 );
}

void
test_bplus_tree_insert(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long *pinvalidkeys,
	unsigned long size)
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
test_bplus_tree_search(Bplus_tree_t *const Tree, unsigned long *const pn, const unsigned long *const pkeys, unsigned long *pinvalidkeys,
	unsigned long size)
{
	size_t j;

	fprintf(stderr, "_____________________________________________________\n");
	fprintf(stdout, "Searching the tree for %lu elements...\n", size);

	for ( j = 0; j < size; ++j ) {
		fprintf(stderr, "(%3lu/%3lu) searching the \"%s\" tree for the key <%lu>... ",
			j + 1, size, Bplus_tree_name(Tree), pkeys[j]);
		const unsigned long* p = Bplus_tree_search(Tree, &pkeys[j]);
		assert ( p != NULL );
		assert ( p == &pn[j] );
		assert ( *p == pn[j] );
		const unsigned long* p2 = Bplus_tree_search(Tree, &pkeys[j]);
		const unsigned long* p3 = Bplus_tree_search(Tree, &pkeys[j]);
		assert ( p2 == p );
		assert ( p3 == p );
		fprintf(stderr, "Found! <%lu>\n", *p);
	}

	fprintf(stderr, "_____________________________________________________\n");
	fprintf(stderr, "Searching the \"%s\" tree for invalid keys... \n", Bplus_tree_name(Tree));

	for ( j = 0; j < size; ++j ) {
		fprintf(stderr, "(%3lu/%3lu) searching the \"%s\" tree for the invalid key <%lu>... ",
			j + 1, size, Bplus_tree_name(Tree), pinvalidkeys[j]);
		assert ( Bplus_tree_search(Tree, &pinvalidkeys[j]) == NULL );
		fprintf(stderr, "Not found (Good!)\n");
	}
	fprintf(stderr, "OK.\n");
}

void
test_bplus_tree_remove(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long* pkeys, unsigned long *pinvalidkeys,
	unsigned long size)
{
	size_t j;

	fprintf(stderr, "_____________________________________________________\n");
	fprintf(stdout, "Removing %lu elements from the tree...\n", size);

	for ( j = 0; j < size; ++j ) {
		fprintf(stderr, "(%3lu/%3lu) removing the element associated with key <%lu>... ",
			j + 1, size, pkeys[j]);
		assert ( Bplus_tree_remove(Tree, &pkeys[j]) == &pn[j] );
		fprintf(stderr, "OK.\n");
	}

	fprintf(stderr, "_____________________________________________________\n");
	fprintf(stdout, "Searching the tree for the %lu removed elements...\n", size);

	for ( j = 0; j < size; ++j ) {
		fprintf(stderr, "(%3lu/%3lu) searching the \"%s\" tree for the key <%lu>... ",
			j + 1, size, Bplus_tree_name(Tree), pkeys[j]);
		assert ( Bplus_tree_search(Tree, &pkeys[j]) == NULL );
		fprintf(stderr, "Not found (Good!)\n");
	}

	fprintf(stdout, "The tree is%s empty.\n", Bplus_tree_is_empty(Tree) ? "" : " not");
	fprintf(stdout, "The tree has %lu elements.\n", Bplus_tree_size(Tree));
}

static int
compare(const Bplus_tree_key_t *const key1, const Bplus_tree_key_t *const key2)
{
	assert ( key1 != NULL ); assert ( key2 != NULL );
	return *(unsigned long*)key1 - *(unsigned long*)key2;
}
