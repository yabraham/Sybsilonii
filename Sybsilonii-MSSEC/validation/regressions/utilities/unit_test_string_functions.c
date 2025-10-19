#include <types.h>
#include <utilities/ctype.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	char src[] = "Source";
	char trgt[80] = "";

	size_t src_len = strnlen(src, sizeof(src));
	size_t trgt_len = strnlen(trgt, sizeof(trgt));

	fprintf(stdout, "Source string is \"%s\".\n", src);
	fprintf(stdout, "Target string is \"%s\".\n", trgt);

	fprintf(stdout, "Length of source string is %lu.\n", src_len);
	fprintf(stdout, "Length of target string is %lu.\n", trgt_len);

	assert ( src_len == 6 );
	assert ( trgt_len == 0 );

	strncpy(trgt, src, sizeof(trgt));

	fprintf(stdout, "Source string is \"%s\".\n", src);
	fprintf(stdout, "Target string is \"%s\".\n", trgt);

	src_len = strnlen(src, sizeof(src));
	trgt_len = strnlen(trgt, sizeof(trgt));

	assert ( src_len == strnlen(src, sizeof(src)) );
	assert ( trgt_len == strnlen(trgt, sizeof(trgt)) );
	assert ( src_len == trgt_len );

	fprintf(stdout, "Length of source string is %lu.\n", src_len);
	fprintf(stdout, "Length of target string is %lu.\n", trgt_len);

	assert ( strncmp(src, trgt, sizeof(src)) == 0 );

	snprintf(src, sizeof(src), "It was once though that %s and %s could not be friends.", "dogs", "cats");
	snprintf(trgt, sizeof(trgt), "My first name is %s and my last name is %s.", "Yaniv", "Abraham-Rabinovitch");

	assert ( strncmp(src, "It was", sizeof(src)) == 0 );

	fprintf(stdout, "Source string is \"%s\".\n", src);
	fprintf(stdout, "Target string is \"%s\".\n", trgt);

	src[0] = tolower(src[0]);
	src[1] = toupper(src[1]);

	assert ( src[0] == 'i' );
	assert ( src[1] == 'T' );

	fprintf(stdout, "Source string is \"%s\".\n", src);

	return EXIT_SUCCESS;
}
