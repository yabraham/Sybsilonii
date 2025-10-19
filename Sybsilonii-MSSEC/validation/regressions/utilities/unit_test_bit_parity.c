#include <types.h>
#include <utilities/bitsop_parity.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	unsigned char ub = 0x13;
	unsigned short us = 0x8319;
	unsigned int ui = 0x1;
	unsigned long ul = 0x1;
	unsigned long long ull = 0x1LLU;

	unsigned char vcount1sub = bitparity(ub);
	unsigned char vcount1sus = bitparity(us);
	unsigned char vcount1sui = bitparity(ui);
	unsigned char vcount1sul = bitparity(ul);
	unsigned char vcount1sull = bitparity(ull);

	fprintf(stdout, "bitparity(0x%x)=%u.\n", ub, vcount1sub);
	fprintf(stdout, "bitparity(0x%x)=%u.\n", us, vcount1sus);
	fprintf(stdout, "bitparity(0x%x)=%u.\n", ui, vcount1sui);
	fprintf(stdout, "bitparity(0x%lx)=%u.\n", ul, vcount1sul);
	fprintf(stdout, "bitparity(0x%llx)=%u.\n", ull, vcount1sull);

	return 0;
}
