#include <unit-test.h>
#include <primitives/io.h>
#include <assertion.h>

//memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	unsigned char b = ~0;
	unsigned short w = ~0;
	unsigned int i = ~0;
	unsigned long l  = ~0UL;
	unsigned long long ll  = ~0ULL;

	fprintf(stderr, "-----------------\n");

	fprintf(stdout, "readb_uncached(&b)=[%lu].\n", readb_uncached(&b));
	fprintf(stdout, "readw_uncached(&w)=[%lu].\n", readw_uncached(&w));
	fprintf(stdout, "readi_uncached(&i)=[%lu].\n", readi_uncached(&i));
	fprintf(stdout, "readl_uncached(&l)=[%lu].\n", readl_uncached(&l));
	fprintf(stdout, "readll_uncached(&ll)=[%llu].\n", readll_uncached(&ll));

	assert ( readb_uncached(&b) == b );
	assert ( readw_uncached(&w) == w );
	assert ( readi_uncached(&i) == i );
	assert ( readl_uncached(&l) == l );
	assert ( readll_uncached(&ll) == ll );

	fprintf(stderr, "-----------------\n");

	writeb_uncached(&b, 0);
	writeb_uncached(&w, 0);
	writeb_uncached(&i, 0);
	writeb_uncached(&l, 0);
	writeb_uncached(&ll, 0);

	fprintf(stdout, "readb_uncached(&b)=[%lu].\n", readb_uncached(&b));
	fprintf(stdout, "readw_uncached(&w)=[%lu].\n", readw_uncached(&w));
	fprintf(stdout, "readi_uncached(&i)=[%lu].\n", readi_uncached(&i));
	fprintf(stdout, "readl_uncached(&l)=[%lu].\n", readl_uncached(&l));
	fprintf(stdout, "readll_uncached(&ll)=[%llu].\n", readll_uncached(&ll));

	assert ( readb_uncached(&b) == 0 );
	assert ( readw_uncached(&w) == 65280 );
	assert ( readi_uncached(&i) == 4294967040 );
	assert ( readl_uncached(&l) == (~0UL << 8) );
	assert ( readll_uncached(&ll) == (~0ULL << 8) );

	fprintf(stderr, "-----------------\n");

	writew_uncached(&w, 0);
	writew_uncached(&i, 0);
	writew_uncached(&l, 0);
	writew_uncached(&ll, 0);

	fprintf(stdout, "readb_uncached(&b)=[%lu].\n", readb_uncached(&b));
	fprintf(stdout, "readw_uncached(&w)=[%lu].\n", readw_uncached(&w));
	fprintf(stdout, "readi_uncached(&i)=[%lu].\n", readi_uncached(&i));
	fprintf(stdout, "readl_uncached(&l)=[%lu].\n", readl_uncached(&l));
	fprintf(stdout, "readll_uncached(&ll)=[%llu].\n", readll_uncached(&ll));

	assert ( readb_uncached(&b) == 0 );
	assert ( readw_uncached(&w) == 0 );
	assert ( readl_uncached(&l) == (~0UL << 16) );
	assert ( readll_uncached(&ll) == (~0ULL << 16) );

	fprintf(stderr, "-----------------\n");

	writei_uncached(&i, 0);
	writei_uncached(&l, 0);
	writei_uncached(&ll, 0);

	fprintf(stdout, "readb_uncached(&b)=[%lu].\n", readb_uncached(&b));
	fprintf(stdout, "readw_uncached(&w)=[%lu].\n", readw_uncached(&w));
	fprintf(stdout, "readi_uncached(&i)=[%lu].\n", readi_uncached(&i));
	fprintf(stdout, "readl_uncached(&l)=[%lu].\n", readl_uncached(&l));
	fprintf(stdout, "readll_uncached(&ll)=[%llu].\n", readll_uncached(&ll));

	assert ( readb_uncached(&b) == 0 );
	assert ( readw_uncached(&w) == 0 );
	assert ( readw_uncached(&i) == 0 );
	assert ( readl_uncached(&l) == (~0UL << 32) );
	assert ( readll_uncached(&ll) == (~0ULL << 32) );

	fprintf(stderr, "-----------------\n");

	writel_uncached(&i, 0);
	writel_uncached(&l, 0);
	writel_uncached(&ll, 0);

	fprintf(stdout, "readb_uncached(&b)=[%lu].\n", readb_uncached(&b));
	fprintf(stdout, "readw_uncached(&w)=[%lu].\n", readw_uncached(&w));
	fprintf(stdout, "readi_uncached(&i)=[%lu].\n", readi_uncached(&i));
	fprintf(stdout, "readl_uncached(&l)=[%lu].\n", readl_uncached(&l));
	fprintf(stdout, "readll_uncached(&ll)=[%llu].\n", readll_uncached(&ll));

	assert ( readb_uncached(&b) == 0 );
	assert ( readw_uncached(&w) == 0 );
	assert ( readl_uncached(&i) == 0 );
	assert ( readll_uncached(&ll) != 0 );
	assert ( readll_uncached(&ll) == (~0ULL << 32) );

	fprintf(stderr, "-----------------\n");

	writell_uncached(&ll, 0);

	fprintf(stdout, "readb_uncached(&b)=[%d].\n", readb_uncached(&b));
	fprintf(stdout, "readw_uncached(&w)=[%u].\n", readw_uncached(&w));
	fprintf(stdout, "readi_uncached(&i)=[%d].\n", readi_uncached(&i));
	fprintf(stdout, "readl_uncached(&l)=[%lu].\n", readl_uncached(&l));
	fprintf(stdout, "readll_uncached(&ll)=[%llu].\n", readll_uncached(&ll));

	assert ( readb_uncached(&b) == 0 );
	assert ( readw_uncached(&w) == 0 );
	assert ( readl_uncached(&i) == 0 );
	assert ( readll_uncached(&ll) == 0 );

	return EXIT_SUCCESS;
}
