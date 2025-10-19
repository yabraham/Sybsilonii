SRCS = \
	unit_test_hal_machine.c				\
	unit_test_hal_memory.c				\
	unit_test_hal_cpu.c					\
	unit_test_hal_bus.c					\
	unit_test_hal_device.c				\
	unit_test_hal_pseudo_device.c		\
	unit_test_hal_device_driver.c		\
	unit_test_hal_interrupt.c			\
	unit_test_hal_process.c				\
	unit_test_hal_thread_allocs.c		\
	unit_test_hal_thread.c

BINS = ${SRCS:S/.c$//g:S/^/testing\//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

${O_BASE}/testing/unit_test_hal_machine: ${O}/unit_test_hal_machine.o ${O}/../device.o ${O}/../machine.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o  \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_cpu: ${O}/unit_test_hal_cpu.o ${O}/../device.o ${O}/../cpu.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/library/type-descriptors/container_type_descriptor.o \
		${O_BASE}/schedulers/thread-schedulers/objs.a \
		${O_BASE}/library/data-structures/objs.a \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_memory: ${O}/unit_test_hal_memory.o ${O}/../device.o ${O}/../memory.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_device: ${O}/unit_test_hal_device.o ${O}/../device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_pseudo_device: ${O}/unit_test_hal_pseudo_device.o ${O}/../pseudo-device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_device_driver: ${O}/../device.o ${O}/unit_test_hal_device_driver.o ${O}/../device-driver.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_bus: ${O}/../bus.o ${O}/unit_test_hal_bus.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_interrupt: ${O}/../interrupt.o ${O}/unit_test_hal_interrupt.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/library/type-descriptors/resource_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_process: ${O}/unit_test_hal_process.o ${O}/../process.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/memory-management/memory_allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_thread_allocs: ${O}/unit_test_hal_thread_allocs.o ${O}/../thread.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/memory-management/memory_allocator.o \
		${O_BASE}/schedulers/thread-schedulers/objs.a \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_thread: ${O}/unit_test_hal_thread.o ${O}/../thread.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/memory-management/memory_allocator.o \
		${O_BASE}/schedulers/thread-schedulers/objs.a \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a \
		${O_BASE}/architectures/${ARCH}/hal/machine/objs.a
.call build-unit-test ${.OODATE},${.TARGET}
