SRCS = \
	unit_test_vector_types.c								\
	unit_test_vector_primitives.c							\
	unit_test_basic_vector_processing.c					\
	unit_test_vector_primitives_load_store.c			\
	unit_test_vector_primitives_add_sub.c				\
	unit_test_vector_primitives_mul_div.c				\
	unit_test_vector_primitives_and_or_not_xor.c		\
	unit_test_vector_primitives_shift.c					\
	unit_test_vector_primitives_max_min.c				\
	unit_test_vector_primitives_clz_ctz.c				\
	unit_test_vector_primitives_doz.c					\
#	unit_test_vector_primitives_compare.c

BINS = $(addprefix testing/,$(SRCS:%.c=%))

UNIT_TEST=1
BASEDIR = ${.CURDIR}/../..
.include "${BASEDIR}/makedefs/subdir.mk"

unit_test_vector_types: ${O}/unit_test_vector_types.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives: ${O}/unit_test_vector_primitives.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_basic_vector_processing: ${O}/unit_test_basic_vector_processing.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_load_store: ${O}/unit_test_vector_primitives_load_store.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_compare: ${O}/unit_test_vector_primitives_compare.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_add_sub: ${O}/unit_test_vector_primitives_add_sub.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_and_or_not_xor: ${O}/unit_test_vector_primitives_and_or_not_xor.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_shift: ${O}/unit_test_vector_primitives_shift.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_max_min: ${O}/unit_test_vector_primitives_max_min.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_clz_ctz: ${O}/unit_test_vector_primitives_clz_ctz.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_doz: ${O}/unit_test_vector_primitives_doz.o
	$(call build-unit-test,${O_BASE}/testing/)

unit_test_vector_primitives_mul_div: ${O}/unit_test_vector_primitives_mul_div.o
	$(call build-unit-test,${O_BASE}/testing/)
