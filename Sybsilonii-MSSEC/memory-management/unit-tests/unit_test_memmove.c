#include <string.h>
#include <assert.h>

int
main(void)
{
	int a[] = { 1, 5, 9 };
	memmove(&a[1], &a[0], 0);
	assert ( a[1] == 5 );
	memmove(&a[2], &a[1], 0);
	assert ( a[2] == 9 );
	memmove(&a[0], &a[2], 0);
	assert ( a[0] == 1 );
	assert ( a[0] == 1 && a[1] == 5 && a[2] == 9 );
	return EXIT_SUCCESS;
}
