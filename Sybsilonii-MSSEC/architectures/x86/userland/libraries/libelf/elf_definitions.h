#ifdef __x86_64__
#	define LIBELF_EI_CLASS		ELFCLASS64
#	define LIBELF_EH_MACHINE	EM_X86_64
#	define Elf_Note				Elf64_Nhdr
#elif defined __i386__
#	define LIBELF_EI_CLASS		ELFCLASS32
#	define LIBELF_EH_MACHINE	EM_I386
#	define Elf_Note				Elf32_Nhdr
#else
#	error The x86 architecture is neither __x86_64__ nor __i386__.
#endif

#define LIBELF_EI_DATA		ELFDATA2LSB
