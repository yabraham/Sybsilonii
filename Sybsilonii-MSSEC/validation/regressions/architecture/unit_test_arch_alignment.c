#include <types.h>
#include <vectorization/vector_types.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	fprintf(stdout, "alignment of char is %d bytes.\n", _Alignof(char));
	fprintf(stdout, "alignment of short is %d bytes.\n", _Alignof(short));
	fprintf(stdout, "alignment of int is %d bytes.\n", _Alignof(int));
	fprintf(stdout, "alignment of long is %d bytes.\n", _Alignof(long));
	fprintf(stdout, "alignment of long long is %d bytes.\n", _Alignof(long long));
	fprintf(stdout, "alignment of void* is %d bytes.\n", _Alignof(void*));
	return 0;
}
