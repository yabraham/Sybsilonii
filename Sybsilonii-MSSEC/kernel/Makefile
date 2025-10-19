SRCS = \
	timestamp.c										\
	context-switch.c								\
	namespace.c										\
	version.c										\
	address_space.c								\
	config.c											\
	init.c											\
	start.c											\
	symbols.c:KERNEL_SYMBOLS					\
	debugging.c										\
	system.c											\
	exported.c										\
	cpu.c												\
	interrupt.c										\
	timer.c											\
	thread.c											\
	scheduling.c									\
	syscall.c										\
	status.c											\
	logger.c											\
	layout.lds										\
	final.lds

SUBDIRS = \
	system													\
	memory-management										\
	module													\
	schedulers												\
	syscalls													\
	debugging												\
	driver													\
	symbols:KERNEL_SYMBOLS								\
	multiprocessing:SYSTEM_MULTIPROCESSOR			\
	power-management										\
	linker													\
	main

BASEDIR = ${.CURDIR}/..
.include "${BASEDIR}/makedefs/subdir.mk"
