#ifdef __x86_64__
#	include "x86_64/atomic.h"
#elif defined __i386__
#	include "i386/atomic.h"
#else
#	error Neither __x86_64__ nor __i386__ is defined for atomic instructions.
#endif
