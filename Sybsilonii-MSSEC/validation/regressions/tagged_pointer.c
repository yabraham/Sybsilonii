#include <stdlib.h>
#include <stdio.h>
#include <types.h>

int
main(void)
{
	char alignas(void*) byte = 13;
	tag_pointer_type(char) tagged_byteptr = taggedptr_nullptr;

	taggedptr_initref(&tagged_byteptr, &byte);

	fprintf(stdout, "&byte=%p.\n", &byte);

	fprintf(stdout, "\nBefore tagging:\n----------------------------\n");

	fprintf(stdout, "tagged_byteptr=%p.\n", tagged_byteptr);
	fprintf(stdout, "tagged_byteptr(ptr)=%p.\n", taggedptr_get_pointer(&tagged_byteptr));
	fprintf(stdout, "tagged_byteptr(tag)=0x%lx.\n", taggedptr_get_tag(&tagged_byteptr));
	fprintf(stdout, "*tagged_byteptr=%d.\n", *(char*)taggedptr_get_pointer(&tagged_byteptr));

	fprintf(stdout, "\nAfter tagging:\n----------------------------\n");

	for ( int i = 0; i < 100; ++i ) {
		taggedptr_clear_tag(&tagged_byteptr);
		taggedptr_tag_pointer(&tagged_byteptr, i);
		fprintf(stdout, "tagged_byteptr=%p.\n", tagged_byteptr);
		fprintf(stdout, "tagged_byteptr(ptr)=%p.\n", taggedptr_get_pointer(&tagged_byteptr));
		fprintf(stdout, "tagged_byteptr(tag)=0x%lx.\n", taggedptr_get_tag(&tagged_byteptr));
		fprintf(stdout, "*tagged_byteptr=%d.\n\n", *(char*)taggedptr_get_pointer(&tagged_byteptr));
	}

	fprintf(stdout, "\nAfter tag clear:\n----------------------------\n");

	taggedptr_clear_tag(&tagged_byteptr);

	fprintf(stdout, "tagged_byteptr=%p.\n", tagged_byteptr);
	fprintf(stdout, "tagged_byteptr(ptr)=%p.\n", taggedptr_get_pointer(&tagged_byteptr));
	fprintf(stdout, "tagged_byteptr(tag)=0x%lx.\n", taggedptr_get_tag(&tagged_byteptr));
	fprintf(stdout, "*tagged_byteptr=%d.\n", *(char*)taggedptr_get_pointer(&tagged_byteptr));

	return 0;
}
