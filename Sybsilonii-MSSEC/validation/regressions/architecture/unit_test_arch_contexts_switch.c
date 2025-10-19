#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <machine.h>

extern long int lrand48(void);
extern void srand48(long int seedval);

kernel_execution_context_t kctx_main;
kernel_execution_context_t kctx_func1;
kernel_execution_context_t kctx_func2;

driver_execution_context_t drvctx_main;
driver_execution_context_t drvctx_func1;
driver_execution_context_t drvctx_func2;

userland_execution_context_t appctx_main;
userland_execution_context_t appctx_func1;
userland_execution_context_t appctx_func2;

void func1(void);
void func2(void);

int
main(int argc, char ** argv)
{
	srand48(309709);

	fprintf(stdout, "%s() entered.\n", __func__);

	save_kernel_context(&kctx_main);
	save_driver_context(&drvctx_main);
	save_userland_context(&appctx_main);

	fprintf(stdout, "in %s().\n", __func__);

	func1();

	/* should not reach this point! */
	assert(0);
	fprintf(stdout, "%s() exit.\n", __func__);

	fprintf(stdout, "\n%s: Completed successfully.\n", argv[0]);

	return EXIT_SUCCESS;
}

void func1(void)
{
	fprintf(stdout, "%s() entered.\n", __func__);
	func2();
	save_kernel_context(&kctx_func1);
	save_driver_context(&drvctx_func1);
	save_userland_context(&appctx_func1);
	/* should not reach this point! */
	assert(0);
	fprintf(stdout, "%s() exit.\n", __func__);
}

void func2(void)
{
	fprintf(stdout, "%s() entered.\n", __func__);

	save_kernel_context(&kctx_func2);
	save_driver_context(&drvctx_func2);
	save_userland_context(&appctx_func2);

	fprintf(stdout, "%s() restoring kernel context...\n", __func__);
	restore_kernel_context(&kctx_main);
//	restore_driver_context(&drvctx_main);
//	restore_userland_context(&appctx_main);

	/* should not reach this point! */
	assert(0);
	fprintf(stdout, "%s() exit.\n", __func__);
}
