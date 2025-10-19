#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <errno.h>
//#include <string.h>
#include <library/checksum/crc32.h>

extern char *strerror(int errnum);

int
main(int argc, const char** argv)
{
	if ( argc <= 1 ) {
		fprintf(stderr, "usage: %s <filepath>\n", argv[0]);
		return 100;
	}

	int fd = open(argv[1], O_RDONLY);
	if ( fd < 0 ) {
		fprintf(stderr, "ERROR: Could not open %s (%s).\n", argv[1], strerror(errno));
		return 10;
	}

	struct stat input_stat;
	fstat(fd, &input_stat);

	if ( !(input_stat.st_mode & S_IFREG) ) {
		fprintf(stderr, "ERROR: Could not open non-regular file %s.\n", argv[1]);
		return 20;
	}

	const unsigned long file_size = input_stat.st_size;
	void *const mapped_file = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);

	if ( mapped_file == NULL ) {
		fprintf(stderr, "ERROR: Could not read from %s (%s).\n", argv[1], strerror(errno));
		return 30;
	}

	uint32_t crc32sum = crc32 (0, mapped_file, file_size);

	munmap(mapped_file, file_size);
	close(fd);

	fprintf(stdout, "%lX\n", (unsigned long)crc32sum);

	return EXIT_SUCCESS;
}
