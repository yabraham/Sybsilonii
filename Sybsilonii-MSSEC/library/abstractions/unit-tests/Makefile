SRCS = \
	unit_test_object.c							\
	unit_test_resource.c							\
	unit_test_container.c						\
	unit_test_associative_container.c

BINS = ${SRCS:S/.c$//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_object: ${O}/unit_test_object.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/${SUBDIR_OBJS_LIB}
.call build-unit-test ${O_BASE}/testing

unit_test_resource: ${O}/unit_test_resource.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/library/type-descriptors/resource_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/${SUBDIR_OBJS_LIB}
.call build-unit-test ${O_BASE}/testing

unit_test_container: ${O}/unit_test_container.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/${SUBDIR_OBJS_LIB}
.call build-unit-test ${O_BASE}/testing

unit_test_associative_container: ${O}/unit_test_associative_container.o \
		${O_BASE}/library/type-descriptors/associative_container_type_descriptor.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/${SUBDIR_OBJS_LIB}
.call build-unit-test ${O_BASE}/testing
