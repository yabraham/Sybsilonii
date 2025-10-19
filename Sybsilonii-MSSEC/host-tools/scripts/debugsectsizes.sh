#! /bin/sh

########################################################################################################
## debugsecsizes - Extract and compute the DWARF debug sections from a relocatable kernel image.      ##
## Written by Abraham Yaniv <yaniv_abraham@yahoo.com>                                                 ##
########################################################################################################

SCRIPT_NAME="`basename $0`"
BASEDIR="`dirname $0`/.."

if test $# -le 1
then
			echo "Usage: ${SCRIPT_NAME} <host-tools-path> <kernel.o>"
			exit 1
fi

host_tools_path=$1
kernel_o=$2

readelf=${host_tools_path}/binutils/readelf/readelf
egrep=egrep
sed=sed
awk=awk

if ! $readelf --version > /dev/null 2>&1
then
	echo "$0: ERROR: Could not execute the given 'readelf' utility $readelf."
	exit 100
fi

eval $(${host_tools_path}/binutils/readelf/readelf -We ${kernel_o} | $egrep '[[:space:]]+.debug_' | $awk '{ print $2 "=" $6; }' | $sed 's/^\./_/')

test "${_debug_frame}" != "" &&		echo "#define __KERNEL_DWARF_DEBUG_FRAME_SECTION_SIZE		0x${_debug_frame}"
test "${_debug_info}" != "" &&		echo "#define __KERNEL_DWARF_DEBUG_INFO_SECTION_SIZE		0x${_debug_info}"
test "${_debug_line}" != "" &&		echo "#define __KERNEL_DWARF_DEBUG_LINE_SECTION_SIZE		0x${_debug_line}"
test "${_debug_loc}" != "" &&			echo "#define __KERNEL_DWARF_DEBUG_LOC_SECTION_SIZE		0x${_debug_loc}"
test "${_debug_ranges}" != "" &&		echo "#define __KERNEL_DWARF_DEBUG_RANGES_SECTION_SIZE	0x${_debug_ranges}"
test "${_debug_abbrev}" != "" &&		echo "#define __KERNEL_DWARF_DEBUG_ABBREV_SECTION_SIZE	0x${_debug_abbrev}"
test "${_debug_aranges}" != "" &&	echo "#define __KERNEL_DWARF_DEBUG_ARANGES_SECTION_SIZE	0x${_debug_aranges}"
test "${_debug_str}" != "" &&			echo "#define __KERNEL_DWARF_DEBUG_STR_SECTION_SIZE		0x${_debug_str}"

exit 0
