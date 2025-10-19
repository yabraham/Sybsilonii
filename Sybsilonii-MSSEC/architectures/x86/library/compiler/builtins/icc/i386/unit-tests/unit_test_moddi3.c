#include <unit-test.h>
#include <assertion.h>

int
main(int argc, char ** argv)
{
	unsigned long long num = 10000000;
	unsigned long long divisor = 1

	unsigned long long i;

	for ( i = 0; i < num; ++i ) {
		unsigned long mod = num % divisor;
	}

	fprintf(stderr, "OK.\n");

	return EXIT_SUCCESS;
}
