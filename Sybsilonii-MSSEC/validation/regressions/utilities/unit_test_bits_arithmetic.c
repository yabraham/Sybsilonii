#include <utilities/bits_n_bytes_arithmetics.h>
#include <unit-test.h>

int
main(void)
{
	unsigned char ub = 0x1;
	unsigned short us = 0x8;
	unsigned int ui = 0x1;
	unsigned long ul = 0x1;
	unsigned long long ull = 0x1LLU;

	fprintf(stdout, "bitrev of 0x%x is 0x%x.\n", ub, bitrev(ub));
	fprintf(stdout, "bitrev of 0x%x is 0x%x.\n", us, bitrev(us));
	fprintf(stdout, "bitrev of 0x%x is 0x%x.\n", ui, bitrev(ui));
	fprintf(stdout, "bitrev of 0x%lx is 0x%lx.\n", ul, bitrev(ul));
	fprintf(stdout, "bitrev of 0x%llx is 0x%llx.\n", ull, bitrev(ull));

	unsigned char vdozub = doz(ub, 200);
	unsigned short vdozus = doz(us, 400);
	unsigned int vdozui = doz(ui, 400);
	unsigned long vdozul = doz(ul, 400);
	unsigned long long vdozull = doz(ull, 400);

	fprintf(stdout, "doz(%u,%u)=%u.\n", ub, 200, vdozub);
	fprintf(stdout, "doz(%u,%u)=%u.\n", us, 400, vdozus);
	fprintf(stdout, "doz(%u,%u)=%u.\n", ui, 400, vdozui);
	fprintf(stdout, "doz(%lu,%lu)=%lu.\n", ul, 400, vdozul);
	fprintf(stdout, "doz(%llu,%llu)=%llu.\n", ull, 400, vdozull);

	unsigned char vmaxub = max(ub, 200);
	unsigned short vmaxus = max(us, 400);
	unsigned int vmaxui = max(ui, 400);
	unsigned long vmaxul = max(ul, 400);
	unsigned long long vmaxull = max(ull, 400);

	fprintf(stdout, "max(%u,%u)=%u.\n", ub, 200, vmaxub);
	fprintf(stdout, "max(%u,%u)=%u.\n", us, 400, vmaxus);
	fprintf(stdout, "max(%u,%u)=%u.\n", ui, 400, vmaxui);
	fprintf(stdout, "max(%ul,%u)=%lu.\n", ul, 400, vmaxul);
	fprintf(stdout, "max(%ull,%llu)=%llu.\n", ull, 400, vmaxull);

	unsigned char vminub = min(ub, 200);
	unsigned short vminus = min(us, 400);
	unsigned int vminui = min(ui, 400);
	unsigned long vminul = min(ul, 400);
	unsigned long long vminull = min(ull, 400);

	fprintf(stdout, "min(%u,%u)=%u.\n", ub, 200, vminub);
	fprintf(stdout, "min(%u,%u)=%u.\n", us, 400, vminus);
	fprintf(stdout, "min(%u,%u)=%u.\n", ui, 400, vminui);
	fprintf(stdout, "min(%lu,%lu)=%lu.\n", ul, 400, vminul);
	fprintf(stdout, "min(%llu,%llu)=%llu.\n", ull, 400, vminull);

	unsigned char rub = round_up_macro(ub, 400);
	unsigned short rus = round_up_macro(us, 400);
	unsigned int rui = round_up_macro(ui, 400);
	unsigned long rul = round_up_macro(ul, 400);
	unsigned long long rull = round_up_macro(ull, 400);

	fprintf(stdout, "round_up_macro(rub=%u,%u)=%u.\n", ub, 400, rub);
	fprintf(stdout, "round_up_macro(rus=%u,%u)=%u.\n", us, 400, rus);
	fprintf(stdout, "round_up_macro(rui=%u,%u)=%u.\n", ui, 400, rui);
	fprintf(stdout, "round_up_macro(rul=%lu,%lu)=%lu.\n", ul, 400, rul);
	fprintf(stdout, "round_up_macro(rull=%llu,%llu)=%llu.\n", ull, 400, rull);

	rub = round_down_macro(ub, 400);
	rus = round_down_macro(us, 400);
	rui = round_down_macro(ui, 400);
	rul = round_down_macro(ul, 400);
	rull = round_down_macro(ull, 400);

	fprintf(stdout, "round_down_macro(rub=%u,%u)=%u.\n", ub, 400, rub);
	fprintf(stdout, "round_down_macro(rus=%u,%u)=%u.\n", us, 400, rus);
	fprintf(stdout, "round_down_macro(rui=%u,%u)=%u.\n", ui, 400, rui);
	fprintf(stdout, "round_down_macro(rul=%lu,%lu)=%lu.\n", ul, 400, rul);
	fprintf(stdout, "round_down_macro(rull=%llu,%llu)=%llu.\n", ull, 400, rull);

	rub = round_up(ub, 400);
	rus = round_up(us, 400);
	rui = round_up(ui, 400);
	rul = round_up(ul, 400);
	rull = round_up(ull, 400);

	fprintf(stdout, "round_up(rub=%u,%u)=%u.\n", ub, 400, rub);
	fprintf(stdout, "round_up(rus=%u,%u)=%u.\n", us, 400, rus);
	fprintf(stdout, "round_up(rui=%u,%u)=%u.\n", ui, 400, rui);
	fprintf(stdout, "round_up(rul=%lu,%lu)=%lu.\n", ul, 400, rul);
	fprintf(stdout, "round_up(rull=%llu,%llu)=%llu.\n", ull, 400, rull);

	rub = round_down(ub, 400);
	rus = round_down(us, 400);
	rui = round_down(ui, 400);
	rul = round_down(ul, 400);
	rull = round_down(ull, 400);

	fprintf(stdout, "round_down(rub=%u,%u)=%u.\n", ub, 400, rub);
	fprintf(stdout, "round_down(rus=%u,%u)=%u.\n", us, 400, rus);
	fprintf(stdout, "round_down(rui=%u,%u)=%u.\n", ui, 400, rui);
	fprintf(stdout, "round_down(rul=%lu,%lu)=%lu.\n", ul, 400, rul);
	fprintf(stdout, "round_down(rull=%llu,%llu)=%llu.\n", ull, 400, rull);

	return 0;
}
