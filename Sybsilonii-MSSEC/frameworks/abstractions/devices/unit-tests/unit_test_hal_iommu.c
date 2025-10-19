#include <unit-test.h>
#include <devices/iommu.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = malloc, .free = free };

int
main(int argc, char ** argv)
{
	fprintf(stderr, "-----------------\n");

	iommu_device_t *const iommu_device = new (__class_IOMMUDevice, &unit_test_malloc, "user_iommu_device", NULL, NULL);

	fprintf(stderr, "-----------------\n");
	fprintf(stderr, "iommu_device type is \"%s\" (@%p).\n",
		iommu_device_name(iommu_device_type_of(iommu_device)),
		(void*)iommu_device_type_of(iommu_device));
	fprintf(stderr, "iommu_device name is \"%s\".\n", iommu_device_name(iommu_device));
	fprintf(stderr, "iommu_device refcounter is \"%lu\".\n",
		reference_counter_value(iommu_device_refcounter(iommu_device)));
	fprintf(stderr, "iommu_device parent is %p (\"%s\").\n",
		(void*)iommu_device_parent(iommu_device),
		iommu_device_parent(iommu_device) ? object_name(iommu_device_parent(iommu_device)) : "");

	fprintf(stderr, "-----------------\n");
	object_delete(iommu_device);

	return EXIT_SUCCESS;
}
