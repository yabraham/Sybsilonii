#include <types.h>
#include <memory_allocator.h>
#include <unit-test.h>
#include <utilities/function_macros.h>

void* malloc_align(size_t size, unsigned int align)
{
	if ( align <= 0 )
		return NULL;

	assert ( !__check_for_addition_overflow(size, sizeof(char*)) );
	assert ( !__check_for_addition_overflow(size + sizeof(char*), align) );

	char *const ptr = malloc(size + sizeof(char*) + align - 1);
	if ( ptr == NULL )
		return NULL;

	char *p = (char*) ((unsigned long)((char*)ptr + sizeof(char*) + align - 1) & (~(align - 1)));
	*((char**)p - 1) = ptr;

	return p;
}

void free_align(void* p)
{
	if ( p == NULL ) return;
	free(*((char**)p - 1));
}

int
main(void)
{
	unsigned int size = 10;
	unsigned int align = 256;
	short int *pv = malloc_align(size, align);
	fprintf(stdout, "pv aligned at %u bytes boundary and of size %u is @ %p.\n", align, size, (void*)pv);
	free_align(pv);
	return 0;
}
