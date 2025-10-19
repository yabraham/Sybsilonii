SRCS = \
	unit_test_hal_interrupt_controller.c		\
	unit_test_hal_dma_controller.c				\
	unit_test_hal_processor_device.c				\
	unit_test_hal_dsp_processor_device.c		\
	unit_test_hal_memory_device.c					\
	unit_test_hal_storage_controller.c			\
	unit_test_hal_network_controller.c			\
	unit_test_hal_display_controller.c			\
	unit_test_hal_sound_controller.c				\
	unit_test_hal_bridge_device.c					\
	unit_test_hal_iommu.c							\
	unit_test_hal_watchdog.c						\
	unit_test_hal_terminal.c						\
	unit_test_hal_gpio.c								\
	unit_test_hal_hid.c								\
	unit_test_hal_rtc.c								\
	unit_test_hal_accessibility_device.c

BINS = ${SRCS:S/.c$//g:S/^/testing\//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../../..
.include "${BASEDIR}/makedefs/subdir.mk"

${O_BASE}/testing/unit_test_hal_iommu: ${O}/../iommu.o ${O}/unit_test_hal_iommu.o ${O}/../../classes/device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/library/type-descriptors/resource_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_interrupt_controller: ${O}/unit_test_hal_interrupt_controller.o \
		${O}/../../classes/device.o ${O}/../interrupt_controller.o  \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_dma_controller: ${O}/unit_test_hal_dma_controller.o \
		${O}/../../classes/device.o ${O}/../dma_controller.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_processor_device: ${O}/unit_test_hal_processor_device.o \
		${O}/../../classes/device.o ${O}/../processor_device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_dsp_processor_device: ${O}/unit_test_hal_dsp_processor_device.o \
		${O}/../../classes/device.o ${O}/../dsp_processor_device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_memory_device: ${O}/unit_test_hal_memory_device.o \
		${O}/../../classes/device.o ${O}/../memory_device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_bridge_device: ${O}/unit_test_hal_bridge_device.o \
		${O}/../../classes/device.o ${O}/../bridge_device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_storage_controller: ${O}/unit_test_hal_storage_controller.o \
		${O}/../../classes/device.o ${O}/../storage_controller.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_network_controller: ${O}/unit_test_hal_network_controller.o \
		${O}/../../classes/device.o ${O}/../network_controller.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_sound_controller: ${O}/unit_test_hal_sound_controller.o \
		${O}/../../classes/device.o ${O}/../sound_controller.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_display_controller: ${O}/unit_test_hal_display_controller.o \
		${O}/../../classes/device.o ${O}/../display_controller.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_terminal: ${O}/unit_test_hal_terminal.o \
		${O}/../../classes/device.o ${O}/../terminal.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_watchdog: ${O}/unit_test_hal_watchdog.o \
		${O}/../../classes/device.o ${O}/../watchdog.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_gpio: ${O}/unit_test_hal_gpio.o \
		${O}/../../classes/device.o ${O}/../gpio.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_hid: ${O}/unit_test_hal_hid.o \
		${O}/../../classes/device.o ${O}/../hid.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_rtc: ${O}/unit_test_hal_rtc.o \
		${O}/../../classes/device.o ${O}/../rtc.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}

${O_BASE}/testing/unit_test_hal_accessibility_device: ${O}/unit_test_hal_accessibility_device.o \
		${O}/../../classes/device.o ${O}/../accessibility_device.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.a ${O_BASE}/memory-management/builtin-objs-library.a
.call build-unit-test ${.OODATE},${.TARGET}
