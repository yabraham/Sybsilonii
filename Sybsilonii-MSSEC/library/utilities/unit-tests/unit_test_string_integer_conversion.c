#include <unit-test.h>
#include <utilities/string_integer_conversion.h>

int
main(void)
{
	char str[] = "7691_1234h";
	long num = 0;

	string_parse_integer(str, 0, &num);

	fprintf(stdout, "The string is \"%s\".\n", str);
	fprintf(stdout, "The parsed integer is %ld.\n", num);

	return EXIT_SUCCESS;
}
