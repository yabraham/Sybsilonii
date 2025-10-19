SRCS = \
	layout.lds

SUBDIRS = \
	i2c								\
	spi								\
	pci								\
	sata								\
	ata								\
	usb								\
	1w									\
	fsi								\
	agp								\
	bluetooth						\
	eisa								\
	isa								\
	microchannel					\
	sdhci								\
	nfc								\
	nubus								\
	parallel-port					\
	pcmcia							\
	rapidio							\
	sbus								\
	scsi								\
	thunderbolt						\
	zigbee							\
	clocks							\
	memory							\
	processors						\
	interrupt-controllers		\
	dsp								\
	iommu								\
	hardware-monitoring			\
	realtime-clock					\
	dma								\
	asic								\
	soc								\
	fpga								\
	gpio								\
	graphics							\
	hid								\
	hw-rng							\
	cryptography					\
	uart								\
	sound								\
	terminal							\
	display							\
	accessibility

BASEDIR = ${.CURDIR}/..
.include "${BASEDIR}/makedefs/subdir.mk"

.PHONY: sysroot
sysroot:
	${Q}mkdir -p ${DRIVERLAND_SYSROOT}/include/devices/
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR} -fmakedefs/Makefile.driver sysroot-headers
	${Q}${.MAKE} ${.CMDLINEFLAGS} -C ${BASEDIR} -fmakedefs/Makefile.driver sysroot-libraries
