
 ###################################################################################################
 ##                                                                                               ##
 ##             _.: Sybsilonii- Management Software System for Embedded Computers :._             ##
 ##  ___________________________________________________________________________________________  ##
 ##                                                                                               ##
 ##  Thread Scheduler Unit Test Makefile                                                          ##
 ##                                                                                               ##
 ##  This file was typeset in ASCII (ANSI3.4-1968) character set.                                 ##
 ##  Please refer to the LICENSE file in the top-level directory for license information.         ##
 ##                                                                                               ##
 ###################################################################################################

SRCS = \
	unit_test_thread_scheduler.c				\
	unit_test_DWRR_thread_scheduler.c

BINS = ${SRCS:S/.c$//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

${O_BASE}/testing/unit_test_thread_scheduler: ${O}/unit_test_thread_scheduler.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/memory-management/memory_allocator.o \
		${O_BASE}/schedulers/thread-schedulers/objs.a \
		${O_BASE}/architectures/${ARCH}/${SUBDIR_OBJS_LIB}
	$(build-unit-test)

${O_BASE}/testing/unit_test_DWRR_thread_scheduler: ${O}/unit_test_DWRR_thread_scheduler.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/library/type-descriptors/container_type_descriptor.o \
		${O_BASE}/library/data-structures/queue.o ${O_BASE}/library/data-structures/stack.o \
		${O_BASE}/memory-management/memory_allocator.o \
		${O_BASE}/schedulers/thread-schedulers/objs.a ${O_BASE}/hal/classes/objs.a \
		${O_BASE}/architectures/${ARCH}/${SUBDIR_OBJS_LIB}
	$(build-unit-test)
