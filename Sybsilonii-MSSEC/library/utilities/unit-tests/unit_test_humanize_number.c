#include <unit-test.h>
#include <string.h>
#include <utilities/humanize_number.h>

extern char *strncat(char *dest, const char *src, size_t n);
extern long int lrand48(void);
extern void srand48(long int seedval);

int
main(void)
{
	long num = 15379515;
	char buffer[9];
	int len;

	srand48(71333);

	len = sizeof(buffer);//lrand48() % sizeof(buffer);

	num = Size_1KiB;

	snprintf_humanize_size_short(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The size is %lu string is \"%s\".", num, buffer);

	num = 4 * Size_1KiB;

	snprintf_humanize_size_short(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The size is %lu string is \"%s\".", num, buffer);

	num = 256 * Size_1KiB;

	snprintf_humanize_size_short(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The size is %lu string is \"%s\".", num, buffer);

	num = 512 * Size_1KiB;

	snprintf_humanize_size_short(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The size is %lu string is \"%s\".", num, buffer);

	num = 1024 * Size_1KiB;

	snprintf_humanize_size_short(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The size is %lu string is \"%s\".", num, buffer);
	snprintf_humanize_size(buffer, len, num, "B", 1024, NULL);
	fprintf(stdout, "+The size is %lu string is \"%s\".", num, buffer);

	num = 6 * Size_1KiB;

	snprintf_humanize_size_short(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The size is %lu string is \"%s\".", num, buffer);

	for ( int count = 0; count < 1; ++count ) {
		num = lrand48() % 100000;
		snprintf_humanize_size(buffer, len, num, "B", 1000, ",");
		fprintf(stdout, "The number is %lu string is \"%s\".", num, buffer);
		snprintf_humanize_size(buffer, len, num, "B", 1024, ",");
		fprintf(stdout, "The number is %lu string is \"%s\".", num, buffer);
	}

	num = 1000;
	snprintf_humanize_size(buffer, len, num, "B", 1024, NULL);
	fprintf(stdout, "The number is %lu string is \"%s\".\n", num, buffer);

	num = 1024;
	snprintf_humanize_size(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The number is %lu string is \"%s\".\n", num, buffer);

	num = 0;
	snprintf_humanize_size(buffer, len, num, "B", 1024, ",");
	fprintf(stdout, "The number is %lu string is \"%s\".\n", num, buffer);

	num = 0;
	snprintf_humanize_size(buffer, len, num, "B", 1024, NULL);
	fprintf(stdout, "The number is %lu string is \"%s\".\n", num, buffer);

	num = 0;
	snprintf_humanize_size(buffer, len, num, "B", 1000, ",");
	fprintf(stdout, "The number is %lu string is \"%s\".\n", num, buffer);

	num = 0;
	snprintf_humanize_size(buffer, len, num, "B", 1000, NULL);
	fprintf(stdout, "The number is %lu string is \"%s\".\n", num, buffer);

	return EXIT_SUCCESS;
}

char* __arch_strncat (char * restrict dest, const char * restrict src, size_t size)
	{ return strncat(dest, src, size); }

void __warning_assert__ (void) {}
