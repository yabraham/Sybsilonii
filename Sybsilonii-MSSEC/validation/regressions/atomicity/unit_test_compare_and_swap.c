#include <stdlib.h>
#include <stdio.h>
#include <types.h>
#include <atomics/atomic_types.h>
#include <atomics/atomic_primitives.h>
#include <unit-test.h>

int
main(void)
{
	extern long int lrand48(void);
	extern void srand48(long int seedval);

	srand48(909909);

	fprintf(stdout, "_________________________________________________________\n");

	unsigned char b = lrand48() % 255;
	unsigned char b_expected = b;
	unsigned char b_desired = 10;
#if 0
	unsigned short s = lrand48() % 16000;
	unsigned short s_expected = 20;

	unsigned long l = lrand48();
	unsigned long l_expected = 15;
#endif

	fprintf(stdout, "The value in memory is %d, expected %d, desired %d.\n",
		b, b_expected, b_desired, b);

	atomic_compare_exchange(&b, &b_expected, &b_desired);

	fprintf(stdout, "The updated value in memory is %d.\n", b);

	return 0;
}
