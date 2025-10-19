#include <unit-test.h>
#include <memory-management/mmio.h>
#include <assertion.h>

int
main(int argc, char ** argv)
{
	unsigned char b = ~0;
	unsigned short w = ~0;
	unsigned int i = ~0;
	unsigned long l  = ~0UL;
	unsigned long long ll  = ~0ULL;

	fprintf(stderr, "-----------------\n");

	fprintf(stdout, "mmio_readb_uncached(&b)=[%lu].\n", mmio_readb_uncached(&b));
	fprintf(stdout, "mmio_readw_uncached(&w)=[%lu].\n", mmio_readw_uncached(&w));
	fprintf(stdout, "mmio_readi_uncached(&i)=[%lu].\n", mmio_readi_uncached(&i));
	fprintf(stdout, "mmio_readl_uncached(&l)=[%lu].\n", mmio_readl_uncached(&l));
	fprintf(stdout, "mmio_readll_uncached(&ll)=[%llu].\n", mmio_readll_uncached(&ll));

	assert ( mmio_readb_uncached(&b) == b );
	assert ( mmio_readw_uncached(&w) == w );
	assert ( mmio_readi_uncached(&i) == i );
	assert ( mmio_readl_uncached(&l) == l );
	assert ( mmio_readll_uncached(&ll) == ll );

	fprintf(stderr, "-----------------\n");

	mmio_writeb_uncached(&b, 0);
	mmio_writeb_uncached(&w, 0);
	mmio_writeb_uncached(&i, 0);
	mmio_writeb_uncached(&l, 0);
	mmio_writeb_uncached(&ll, 0);

	fprintf(stdout, "mmio_readb_uncached(&b)=[%lu].\n", mmio_readb_uncached(&b));
	fprintf(stdout, "mmio_readw_uncached(&w)=[%lu].\n", mmio_readw_uncached(&w));
	fprintf(stdout, "mmio_readi_uncached(&i)=[%lu].\n", mmio_readi_uncached(&i));
	fprintf(stdout, "mmio_readl_uncached(&l)=[%lu].\n", mmio_readl_uncached(&l));
	fprintf(stdout, "mmio_readll_uncached(&ll)=[%llu].\n", mmio_readll_uncached(&ll));

	assert ( mmio_readb_uncached(&b) == 0 );
	assert ( mmio_readw_uncached(&w) == 65280 );
	assert ( mmio_readi_uncached(&i) == 4294967040 );
	assert ( mmio_readl_uncached(&l) == (~0UL << 8) );
	assert ( mmio_readll_uncached(&ll) == (~0ULL << 8) );

	fprintf(stderr, "-----------------\n");

	mmio_writew_uncached(&w, 0);
	mmio_writew_uncached(&i, 0);
	mmio_writew_uncached(&l, 0);
	mmio_writew_uncached(&ll, 0);

	fprintf(stdout, "mmio_readb_uncached(&b)=[%lu].\n", mmio_readb_uncached(&b));
	fprintf(stdout, "mmio_readw_uncached(&w)=[%lu].\n", mmio_readw_uncached(&w));
	fprintf(stdout, "mmio_readi_uncached(&i)=[%lu].\n", mmio_readi_uncached(&i));
	fprintf(stdout, "mmio_readl_uncached(&l)=[%lu].\n", mmio_readl_uncached(&l));
	fprintf(stdout, "mmio_readll_uncached(&ll)=[%llu].\n", mmio_readll_uncached(&ll));

	assert ( mmio_readb_uncached(&b) == 0 );
	assert ( mmio_readw_uncached(&w) == 0 );
	assert ( mmio_readl_uncached(&l) == (~0UL << 16) );
	assert ( mmio_readll_uncached(&ll) == (~0ULL << 16) );

	fprintf(stderr, "-----------------\n");

	mmio_writei_uncached(&i, 0);
	mmio_writei_uncached(&l, 0);
	mmio_writei_uncached(&ll, 0);

	fprintf(stdout, "mmio_readb_uncached(&b)=[%lu].\n", mmio_readb_uncached(&b));
	fprintf(stdout, "mmio_readw_uncached(&w)=[%lu].\n", mmio_readw_uncached(&w));
	fprintf(stdout, "mmio_readi_uncached(&i)=[%lu].\n", mmio_readi_uncached(&i));
	fprintf(stdout, "mmio_readl_uncached(&l)=[%lu].\n", mmio_readl_uncached(&l));
	fprintf(stdout, "mmio_readll_uncached(&ll)=[%llu].\n", mmio_readll_uncached(&ll));

	assert ( mmio_readb_uncached(&b) == 0 );
	assert ( mmio_readw_uncached(&w) == 0 );
	assert ( mmio_readw_uncached(&i) == 0 );
	assert ( mmio_readl_uncached(&l) == (~0UL << 32) );
	assert ( mmio_readll_uncached(&ll) == (~0ULL << 32) );

	fprintf(stderr, "-----------------\n");

	mmio_writel_uncached(&i, 0);
	mmio_writel_uncached(&l, 0);
	mmio_writel_uncached(&ll, 0);

	fprintf(stdout, "mmio_readb_uncached(&b)=[%lu].\n", mmio_readb_uncached(&b));
	fprintf(stdout, "mmio_readw_uncached(&w)=[%lu].\n", mmio_readw_uncached(&w));
	fprintf(stdout, "mmio_readi_uncached(&i)=[%lu].\n", mmio_readi_uncached(&i));
	fprintf(stdout, "mmio_readl_uncached(&l)=[%lu].\n", mmio_readl_uncached(&l));
	fprintf(stdout, "mmio_readll_uncached(&ll)=[%llu].\n", mmio_readll_uncached(&ll));

	assert ( mmio_readb_uncached(&b) == 0 );
	assert ( mmio_readw_uncached(&w) == 0 );
	assert ( mmio_readl_uncached(&i) == 0 );
	assert ( mmio_readll_uncached(&ll) != 0 );
	assert ( mmio_readll_uncached(&ll) == (~0ULL << 32) );

	fprintf(stderr, "-----------------\n");

	mmio_writell_uncached(&ll, 0);

	fprintf(stdout, "mmio_readb_uncached(&b)=[%d].\n", mmio_readb_uncached(&b));
	fprintf(stdout, "mmio_readw_uncached(&w)=[%u].\n", mmio_readw_uncached(&w));
	fprintf(stdout, "mmio_readi_uncached(&i)=[%d].\n", mmio_readi_uncached(&i));
	fprintf(stdout, "mmio_readl_uncached(&l)=[%lu].\n", mmio_readl_uncached(&l));
	fprintf(stdout, "mmio_readll_uncached(&ll)=[%llu].\n", mmio_readll_uncached(&ll));

	assert ( mmio_readb_uncached(&b) == 0 );
	assert ( mmio_readw_uncached(&w) == 0 );
	assert ( mmio_readl_uncached(&i) == 0 );
	assert ( mmio_readll_uncached(&ll) == 0 );

	return EXIT_SUCCESS;
}
