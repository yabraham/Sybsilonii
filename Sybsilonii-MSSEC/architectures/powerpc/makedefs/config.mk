ifeq ($(ARCH_ISA),powerpc64)
export ARCH_SUFFIX := _64bit
PRETTY_ARCH=PowerPC 64bit
else
export ARCH_SUFFIX := _32bit
PRETTY_ARCH=PowerPC 32bit
endif
