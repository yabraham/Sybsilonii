#include <types.h>
#include <memory_allocator.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(int argc, char ** argv)
{
	try_block {

		int i = 3;

		if ( argc > 2 )
			throw_error_code(-10);

		if ( argc > 1 )
			throw_error_code(i);

	} try_enclose;

	catch_block_errors {

	case_error_code(-10):
		fprintf(stderr, "First potenial error: Caught a error code %d on line %d in function ‘%s’.\n",
			caught_error_value, caught_error_line, caught_error_function);
		error_case_end;

	case_error_code(3):
		fprintf(stderr, "Second potenial error: Caught a error code %d on line %d in function ‘%s’.\n",
			caught_error_value, caught_error_line, caught_error_function);
		error_case_end;

	case_error_unspecified():
		fprintf(stderr, "Caught a default error code %d in line %d in function ‘%s’.\n",
			caught_error_value, caught_error_line, caught_error_function);
		error_case_end;

	} catch_block_enclose;

	return EXIT_SUCCESS;
}
