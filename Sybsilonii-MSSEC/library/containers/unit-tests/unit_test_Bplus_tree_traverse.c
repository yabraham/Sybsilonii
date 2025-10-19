#include <unit-test.h>
#include <assertion.h>
#include <library/containers/Bplus-tree.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free, .reallocate = _realloc };

void test_bplus_tree_insert(Bplus_tree_t *const Tree, unsigned long *const pn, unsigned long *pkeys, unsigned long size);
void test_bplus_tree_search(Bplus_tree_t *const Tree, unsigned long *const pn, const unsigned long *pkeys, unsigned long size);
void test_bplus_tree_print_leaves(Bplus_tree_t *const Tree);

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

#if 0
	size_t curr_i = 0;
	for ( i = 0; (curr_i + i) < size; ++i, curr_i += i ) {
		size_t rm_size = lrand48() % (i + 1);
		test_bplus_tree_insert(Tree, pn + curr_i, pkeys + curr_i, pinvalidkeys + curr_i, i + 1);
		fprintf(stderr, "Number of entries in %s is %lu.\n", Bplus_tree_name(Tree), Bplus_tree_size(Tree));
		test_bplus_tree_print_leaves(Tree);
		test_bplus_tree_search(Tree, pn + curr_i, pkeys + curr_i, pinvalidkeys + curr_i, i + 1);
		fprintf(stderr, "Number of entries in %s before removal is %lu.\n", Bplus_tree_name(Tree), Bplus_tree_size(Tree));
		test_bplus_tree_remove(Tree, pn + curr_i, pkeys + curr_i, pinvalidkeys + curr_i, rm_size);
		fprintf(stderr, "Number of entries in %s after removal is %lu.\n", Bplus_tree_name(Tree), Bplus_tree_size(Tree));
		fprintf(stderr, "\n==============================================================================\n\n");
		test_bplus_tree_print_leaves(Tree);
	}
#endif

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
	test_bplus_tree_print_leaves(Tree);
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
test_bplus_tree_print_leaves(Bplus_tree_t *const Tree)
{
	fprintf(stderr, "\n==============================================================================\n");
	fprintf(stderr, "Printing the %lu elements of %s inorder.\n", Bplus_tree_size(Tree), Bplus_tree_name(Tree));

	Bplus_tree_element_t E;
	const Bplus_tree_leaf_t* leaf_iter;
	const unsigned long* e, *prev_e = NULL;
	size_t index;

	fprintf(stderr, "HEAD: ");

	for_each_Bplus_tree_element_inorder(Tree, leaf_iter, &E, e, index) {
		fprintf(stderr, "%lu, ", *(unsigned long*)e);
		if ( prev_e != NULL ) {
			assert ( prev_e <= e );
		}
		prev_e = e;
	}

	fprintf(stderr, "TAIL\n");

	fprintf(stderr, "\n==============================================================================\n");
	fprintf(stderr, "Printing the elements of %s in preorder.\n", Bplus_tree_name(Tree));

	fprintf(stderr, "TAIL: ");

	prev_e = NULL;

	for_each_Bplus_tree_element_preorder(Tree, leaf_iter, &E, e, index) {
		fprintf(stderr, "%lu, ", *(unsigned long*)e);
		if ( prev_e != NULL ) {
			assert ( prev_e >= e );
		}
		prev_e = e;
	}

	fprintf(stderr, "HEAD\n");
}

static int
compare(const Bplus_tree_key_t *const key1, const Bplus_tree_key_t *const key2)
{
	assert ( key1 != NULL ); assert ( key2 != NULL );
	return *(unsigned long*)key1 - *(unsigned long*)key2;
}
