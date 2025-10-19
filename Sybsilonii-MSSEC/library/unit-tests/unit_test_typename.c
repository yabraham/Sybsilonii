#include <types.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	unsigned long i = 0;
	volatile const unsigned long * x=&i;
	fprintf(stdout, "%s\n", typename(x));
	return *x;
}
