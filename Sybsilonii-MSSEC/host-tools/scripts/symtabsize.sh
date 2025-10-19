#! /bin/sh

########################################################################################################
## symtabsize - Extract and compute the symbol table size from a relocatable kernel image.            ##
## Written by Abraham Yaniv <yaniv_abraham@yahoo.com>                                                 ##
########################################################################################################

SCRIPT_NAME="`basename $0`"
BASEDIR="`dirname $0`/.."

if test $# -le 3
then
			echo "Usage: ${SCRIPT_NAME} <host-tools-path> <kernel.o> <kernel.o.strtab.bin> <kernel.o.symsdir.bin>"
			exit 1
fi

host_tools_path=$1
kernel_o=$2
kernel_strtab=$3
kernel_dirtab=$4

size=${host_tools_path}/binutils/size/size
stat=stat
grep=grep
awk=awk

if ! $size --version > /dev/null 2>&1
then
	echo "$0: ERROR: Could not execute the given 'size' utility $size."
	exit 100
fi

symtab_size=`$size -A $kernel_o | $grep '^.symtab' | $awk '{ print $2; }'`
strtab_size=`$stat $kernel_strtab | $awk '/[Ss]ize/ { print (or(($2 - 1), ('$PAGE_SIZE' - 1)) + 1 + '$PAGE_SIZE'); }'`
symbol_size=`$size -A $kernel_o | $grep '^symbol' | $awk '{ print $2; }'`
symdirent_size=`$size -A $kernel_o | $grep '^symdirent' | $awk '{ print $2; }'`
nr_symbols=$(($symtab_size / $symbol_size))
symdir_size=$(($symdirent_size * $nr_symbols))

if test "$symtab_size" = "" -o "$symdirent_size" = "" -o "$strtab_size" = "" -o "$symbol_size" = ""
then
	exit 100
fi

if test "$symdirent_size" == "0"
then
	exit 100
fi

echo "#define __KERNEL_SYMBOL_SIZE $symbol_size"
echo "#define __KERNEL_SYMDIRENT_SIZE $symdirent_size"
echo "#define __KERNEL_NR_SYMBOLS $nr_symbols"
echo "#define __KERNEL_SYMTAB_SIZE $symtab_size"
echo "#define __KERNEL_STRTAB_SIZE $strtab_size"
echo "#define __KERNEL_SYMDIR_SIZE $symdir_size"

exit 0
