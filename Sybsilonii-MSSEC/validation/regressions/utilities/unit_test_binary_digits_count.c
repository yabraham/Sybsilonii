#include <types.h>
#include <utilities/binary_digits_count.h>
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

	unsigned char vcount1sub = count_one_digits(ub);
	unsigned char vcount1sus = count_one_digits(us);
	unsigned char vcount1sui = count_one_digits(ui);
	unsigned char vcount1sul = count_one_digits(ul);
	unsigned char vcount1sull = count_one_digits(ull);

	fprintf(stdout, "count_one_digits(0x%x)=%u.\n", ub, vcount1sub);
	fprintf(stdout, "count_one_digits(0x%x)=%u.\n", us, vcount1sus);
	fprintf(stdout, "count_one_digits(0x%x)=%u.\n", ui, vcount1sui);
	fprintf(stdout, "count_one_digits(0x%lx)=%u.\n", ul, vcount1sul);
	fprintf(stdout, "count_one_digits(0x%llx)=%u.\n", ull, vcount1sull);

	unsigned char vcount0sub = count_zero_digits(ub);
	unsigned char vcount0sus = count_zero_digits(us);
	unsigned char vcount0sui = count_zero_digits(ui);
	unsigned char vcount0sul = count_zero_digits(ul);
	unsigned char vcount0sull = count_zero_digits(ull);

	fprintf(stdout, "count_zero_digits(0x%x)=%u.\n", ub, vcount0sub);
	fprintf(stdout, "count_zero_digits(0x%x)=%u.\n", us, vcount0sus);
	fprintf(stdout, "count_zero_digits(0x%x)=%u.\n", ui, vcount0sui);
	fprintf(stdout, "count_zero_digits(0x%lx)=%u.\n", ul, vcount0sul);
	fprintf(stdout, "count_zero_digits(0x%llx)=%u.\n", ull, vcount0sull);

	return 0;
}
