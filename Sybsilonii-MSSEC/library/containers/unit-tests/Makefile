SRCS = \
	unit_test_list.c											\
	unit_test_list_container.c								\
	unit_test_list_allocs.c									\
	unit_test_list_pop.c										\
	unit_test_list_remove_backward.c						\
	unit_test_queue_allocs.c								\
	unit_test_queue_chained.c								\
	unit_test_queue_container.c							\
	unit_test_queue_fibonacci.c							\
	unit_test_queue_for_each.c								\
	unit_test_queue_uniform.c								\
	unit_test_stack_container.c							\
	unit_test_stack_Seq_allocs.c							\
	unit_test_stack_Seq_chained.c							\
	unit_test_stack_Seq_fibonacci.c						\
	unit_test_stack_Seq_for_each.c						\
	unit_test_stack_Seq_uniform.c							\
	unit_test_stack_SMP_allocs.c							\
	unit_test_stack_SMP_chained.c							\
	unit_test_ring_buffer_container.c					\
	unit_test_ring_buffer_nonoverwrite.c				\
	unit_test_ring_buffer_overwrite.c					\
	unit_test_deque_allocs.c								\
	unit_test_deque_chained.c								\
	unit_test_deque_container.c							\
	unit_test_deque_fibonacci.c							\
	unit_test_deque_uniform.c								\
	unit_test_dynamic_table.c								\
	unit_test_dynamic_table_container.c					\
	unit_test_priority_queue_allocs.c					\
	unit_test_priority_queue.c								\
	unit_test_priority_queue_container.c				\
	unit_test_unrolled_list_allocs.c						\
	unit_test_unrolled_list.c								\
	unit_test_unrolled_list_pop.c							\
	unit_test_unrolled_list_remove_backward.c			\
	unit_test_Bplus_tree.c									\
	unit_test_Bplus_tree_range.c							\
	unit_test_Bplus_tree_traverse.c						\
	unit_test_AVL_BSTree.c

BINS = ${SRCS:S/.c$//g}

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_Bplus_tree: ${O}/unit_test_Bplus_tree.o ${O}/../Bplus-tree.o \
		${O_BASE}/library/type-descriptors/associative_container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_Bplus_tree_range: ${O}/unit_test_Bplus_tree_range.o ${O}/../Bplus-tree.o \
		${O_BASE}/library/type-descriptors/associative_container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_Bplus_tree_traverse: ${O}/unit_test_Bplus_tree_traverse.o ${O}/../Bplus-tree.o \
		${O_BASE}/library/type-descriptors/associative_container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_AVL_BSTree: ${O}/unit_test_AVL_BSTree.o ${O}/../AVL-BSTree.o ${O}/../stack.o ${O}/../queue.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/associative_container_type_descriptor.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_ring_buffer_container: ${O}/unit_test_ring_buffer_container.o ${O}/../ring_buffer.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_ring_buffer_nonoverwrite: ${O}/unit_test_ring_buffer_nonoverwrite.o ${O}/../ring_buffer.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_ring_buffer_overwrite: ${O}/unit_test_ring_buffer_overwrite.o ${O}/../ring_buffer.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_container: ${O}/unit_test_container.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_deque_allocs: ${O}/unit_test_deque_allocs.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_deque_chained: ${O}/unit_test_deque_chained.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_deque_container: ${O}/unit_test_deque_container.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_deque_fibonacci: ${O}/unit_test_deque_fibonacci.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_deque_uniform: ${O}/unit_test_deque_uniform.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_dynamic_table: ${O}/unit_test_dynamic_table.o ${O}/../dynamic_table.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_dynamic_table_container: ${O}/unit_test_dynamic_table_container.o ${O}/../dynamic_table.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o  \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_list_allocs: ${O}/unit_test_list_allocs.o ${O}/../list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_list_container: ${O}/unit_test_list_container.o ${O}/../list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_list: ${O}/unit_test_list.o ${O}/../list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_list_pop: ${O}/unit_test_list_pop.o ${O}/../list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_list_remove_backward: ${O}/unit_test_list_remove_backward.o ${O}/../list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_object: ${O}/unit_test_object.o \
		${O_BASE}/library/type-descriptors/object_type_descriptor.o ${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_associative_container: ${O}/unit_test_associative_container.o \
		${O_BASE}/library/type-descriptors/associative_container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_queue_allocs:  ${O}/unit_test_queue_allocs.o ${O}/../queue.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_queue_chained: ${O}/unit_test_queue_chained.o ${O}/../queue.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_queue_container: ${O}/unit_test_queue_container.o ${O}/../queue.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_queue_fibonacci: ${O}/unit_test_queue_fibonacci.o ${O}/../queue.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_queue_for_each: ${O}/unit_test_queue_for_each.o ${O}/../queue.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_queue_uniform: ${O}/unit_test_queue_uniform.o ${O}/../queue.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_stack_container: ${O}/unit_test_stack_container.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_stack_Seq_allocs: ${O}/unit_test_stack_Seq_allocs.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_stack_Seq_chained: ${O}/unit_test_stack_Seq_chained.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_stack_Seq_fibonacci: ${O}/unit_test_stack_Seq_fibonacci.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_stack_Seq_for_each: ${O}/unit_test_stack_Seq_for_each.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_stack_Seq_uniform: ${O}/unit_test_stack_Seq_uniform.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_stack_SMP_allocs: ${O}/unit_test_stack_SMP_allocs.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo -lpthread
.call build-unit-test ${O_BASE}/testing

unit_test_stack_SMP_chained: ${O}/unit_test_stack_SMP_chained.o ${O}/../stack.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo -lpthread
.call build-unit-test ${O_BASE}/testing

unit_test_priority_queue_allocs: ${O}/unit_test_priority_queue_allocs.o ${O}/../priority-queue.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_priority_queue: ${O}/unit_test_priority_queue.o ${O}/../priority-queue.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_priority_queue_container: ${O}/unit_test_priority_queue_container.o ${O}/../priority-queue.o ${O}/../deque.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/memory-management/memory-allocator.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_unrolled_list_allocs: ${O}/unit_test_unrolled_list_allocs.o ${O}/../unrolled_list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_unrolled_list: ${O}/unit_test_unrolled_list.o ${O}/../unrolled_list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_unrolled_list_pop: ${O}/unit_test_unrolled_list_pop.o ${O}/../unrolled_list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing

unit_test_unrolled_list_remove_backward: ${O}/unit_test_unrolled_list_remove_backward.o ${O}/../unrolled_list.o \
		${O_BASE}/library/type-descriptors/container_type_descriptor.o ${O_BASE}/library/type-descriptors/object_type_descriptor.o \
		${O_BASE}/architectures/${ARCH}/builtin-objs-library.lo ${O_BASE}/memory-management/builtin-objs-library.lo
.call build-unit-test ${O_BASE}/testing
