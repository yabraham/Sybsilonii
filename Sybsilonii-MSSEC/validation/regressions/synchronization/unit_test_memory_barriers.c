#include <types.h>
#include <synchronization/memory_barriers.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	memory_barrier(memory,full);

	memory_barrier(memory,read);
	memory_barrier(memory,write);

	memory_barrier(memory,acquire);
	memory_barrier(memory,release);

	memory_barrier(data_depend,read);
	memory_barrier(data_depend,write);

	memory_barrier(ctrl_depend,read);
	memory_barrier(ctrl_depend,write);

	memory_barrier(mmio,read);
	memory_barrier(mmio,write);

	return 0;
}
