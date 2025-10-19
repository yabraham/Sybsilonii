#include <types.h>
#include <error-handling/error.h>
#include <error-handling/error_stack.h>
#include <assertion.h>
#include <unit-test.h>

status_t func_all_good(void);
status_t func_allocate_error(void);
status_t func_permission_denied(void);
status_t func_invalid_arguments(int argc, char ** argv);

status_t func_errors_stack(void);

int
main(int argc, char ** argv)
{
	status_t error;

	error = func_allocate_error();
	assert ( error != SUCCESS );
	if ( error )
		fprintf(stdout, "Error code %d occurred in function ‘%s’: \"%s\".\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));

	error = func_permission_denied();
	assert ( error != SUCCESS );
	if ( error != 0 )
		fprintf(stdout, "Error code %d occurred in function ‘%s’: \"%s\".\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));

	error = func_invalid_arguments(argc, argv);
	assert ( error != SUCCESS );
	if ( error != SUCCESS )
		fprintf(stdout, "Error code %d occurred in function ‘%s’: \"%s\" (%s).\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error),
			error_parameters_description_of(error));

	fprintf(stdout, "-------------------------------------\n");
	fprintf(stdout, "Checking error codes with a switch:\n");
	fprintf(stdout, "-------------------------------------\n");

	error = func_invalid_arguments(0, argv);

	switch ( error_code_of(error) ) {

	case Status_Code_OK:
		fprintf(stdout, "OK: All is good! %d ‘%s’: \"%s\").\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));
		break;

	case Status_ERROR_Invalid_Argument:
		fprintf(stdout, "Invalid argument: Error code %d occurred in function ‘%s’: \"%s\").\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));
		break;

	default:
		fprintf(stdout, "Unknown error occurred.\n");
		break;

	}

	error = func_allocate_error();

	switch ( error_code_of(error) ) {

	case Status_Code_OK:
		fprintf(stdout, "OK: All is good! %d ‘%s’: \"%s\").\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));
		break;

	case Status_ERROR_Invalid_Argument:
		fprintf(stdout, "Invalid argument: Error code %d occurred in function ‘%s’: \"%s\").\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));
		break;

	case Status_ERROR_Out_Of_Memory:
		fprintf(stdout, "Out of memory: Error code %d occurred in function ‘%s’: \"%s\").\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));
		break;

	default:
		fprintf(stdout, "Unknown error occurred.\n");
		break;

	}



	error = func_all_good();

	switch ( error_code_of(error) ) {

	case Status_Code_OK:
		fprintf(stdout, "OK: All is good! %d ‘%s’: \"%s\").\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));
		break;

	case Status_ERROR_Invalid_Argument:
		fprintf(stdout, "Invalid argument: Error code %d occurred in function ‘%s’: \"%s\").\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));
		break;

	default:
		fprintf(stdout, "Unknown error occurred.\n");
		break;

	}

	fprintf(stdout, "-------------------------------------\n");

	error = func_invalid_arguments(argc, NULL);
	assert ( error != SUCCESS );
	if ( error != SUCCESS )
		fprintf(stdout, "Error code %d occurred in function ‘%s’: \"%s\".\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));

	error = func_invalid_arguments(0, NULL);
	assert ( error != SUCCESS );
	if ( error != SUCCESS )
		fprintf(stdout, "Error code %d occurred in function ‘%s’: \"%s\".\n",
			error_code_of(error), error_function_name_of(error), error_description_of(error));

	error = func_errors_stack();
	assert ( error != SUCCESS );
	if ( error != SUCCESS ) {
		const function_error_information_t* status;
		fprintf(stdout, "originating function for the error stack - ‘%s’.\n", error_stack_function_name_of(error));
		fprintf(stdout, "the top error on the error stack - `%S'.\n",
			error_description_of(error_stack_top((function_error_stack_t*)error)));
		for_each_error_in_stack(error, status) {
			fprintf(stdout, "Error code %d occurred in function ‘%s’: \"%s\".\n",
				error_code_of(status), error_function_name_of(status), error_description_of(status));
		}
		error_stack_delete(error);
	}

	return 0;
}

status_t
func_all_good(void)
{
	return SUCCESS;
}

status_t
func_allocate_error(void)
{
	define_function_error(Status_ERROR_Out_Of_Memory, "Could not allocate memory for the new system thread");
	return function_error_reference(Status_ERROR_Out_Of_Memory);
}

status_t
func_permission_denied(void)
{
	define_function_error(Status_ERROR_PermissionDenied, "Do no have the proper permissions");
	return function_error_reference(Status_ERROR_PermissionDenied);
}

status_t
func_invalid_arguments(int argc, char ** argv)
{
	define_function_error_params(Status_ERROR_Invalid_Argument, "The wrong values given for an argument", "argc,argv");

	if ( argc <= 0 ) {
		define_function_error(Status_ERROR_Invalid_Argument, "The wrong value was given for argc (<= 0)");
		return function_error_reference(Status_ERROR_Invalid_Argument);
	}
	if ( argv == NULL ) {
		define_function_error(Status_ERROR_Invalid_Argument, "The wrong value was given for argv (== NULL)");
		return function_error_reference(Status_ERROR_Invalid_Argument);
	}

	return function_error_reference(Status_ERROR_Invalid_Argument);
}

status_t
func_errors_stack(void)
{
	define_function_error_stack;

	define_function_error_params(Status_ERROR_Invalid_Argument, "The wrong values given for an argument", "argc,argv");
	define_function_error(Status_ERROR_PermissionDenied, "Do no have the proper permissions");
	define_function_error(Status_ERROR_Out_Of_Memory, "Could not allocate memory for the new system thread");

	function_error_stack_push(Status_ERROR_PermissionDenied);
	function_error_stack_push(Status_ERROR_Invalid_Argument);
	function_error_stack_push(Status_ERROR_Out_Of_Memory);

	return function_error_stack_reference;
}

