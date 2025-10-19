#ifdef __x86_64__
#	include "x86_64/pthread_tls."h
#elif defined __i386__
#	include "i386/pthread_tls."h
#else
#	error Neither __x86_64__ nor __i386__ was defined for libpthread on x86 architecture.
#endif
