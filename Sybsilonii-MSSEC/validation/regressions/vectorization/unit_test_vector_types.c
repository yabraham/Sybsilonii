#include <types.h>
#include <vectorization/vector_types.h>
#include <utilities/function_macros.h>
#include <unit-test.h>

int
main(void)
{
	fprintf(stdout, "Basic variants:\n");
	fprintf(stdout, "--------------------------------------------\n");

	assert ( sizeof(basic_vector_typename(uchar,4)) == (2 * sizeof(basic_vector_typename(uchar,2))) );
	assert ( sizeof(basic_vector_typename(uchar,8)) == (2 * sizeof(basic_vector_typename(uchar,4))) );
	assert ( sizeof(basic_vector_typename(uchar,16)) == (2 * sizeof(basic_vector_typename(uchar,8))) );
	assert ( sizeof(basic_vector_typename(uchar,32)) == (2 * sizeof(basic_vector_typename(uchar,16))) );
	assert ( sizeof(basic_vector_typename(uchar,64)) == (2 * sizeof(basic_vector_typename(uchar,32))) );

	assert ( sizeof(basic_vector_typename(ushort,4)) == (2 * sizeof(basic_vector_typename(ushort,2))) );
	assert ( sizeof(basic_vector_typename(ushort,8)) == (2 * sizeof(basic_vector_typename(ushort,4))) );
	assert ( sizeof(basic_vector_typename(ushort,16)) == (2 * sizeof(basic_vector_typename(ushort,8))) );
	assert ( sizeof(basic_vector_typename(ushort,32)) == (2 * sizeof(basic_vector_typename(ushort,16))) );
	assert ( sizeof(basic_vector_typename(ushort,64)) == (2 * sizeof(basic_vector_typename(ushort,32))) );

	assert ( sizeof(basic_vector_typename(uint,4)) == (2 * sizeof(basic_vector_typename(uint,2))) );
	assert ( sizeof(basic_vector_typename(uint,8)) == (2 * sizeof(basic_vector_typename(uint,4))) );
	assert ( sizeof(basic_vector_typename(uint,16)) == (2 * sizeof(basic_vector_typename(uint,8))) );
	assert ( sizeof(basic_vector_typename(uint,32)) == (2 * sizeof(basic_vector_typename(uint,16))) );
	assert ( sizeof(basic_vector_typename(uint,64)) == (2 * sizeof(basic_vector_typename(uint,32))) );

	assert ( sizeof(basic_vector_typename(ulong,4)) == (2 * sizeof(basic_vector_typename(ulong,2))) );
	assert ( sizeof(basic_vector_typename(ulong,8)) == (2 * sizeof(basic_vector_typename(ulong,4))) );
	assert ( sizeof(basic_vector_typename(ulong,16)) == (2 * sizeof(basic_vector_typename(ulong,8))) );
	assert ( sizeof(basic_vector_typename(ulong,32)) == (2 * sizeof(basic_vector_typename(ulong,16))) );
	assert ( sizeof(basic_vector_typename(ulong,64)) == (2 * sizeof(basic_vector_typename(ulong,32))) );

	assert ( sizeof(basic_vector_typename(ulonglong,4)) == (2 * sizeof(basic_vector_typename(ulonglong,2))) );
	assert ( sizeof(basic_vector_typename(ulonglong,8)) == (2 * sizeof(basic_vector_typename(ulonglong,4))) );
	assert ( sizeof(basic_vector_typename(ulonglong,16)) == (2 * sizeof(basic_vector_typename(ulonglong,8))) );
	assert ( sizeof(basic_vector_typename(ulonglong,32)) == (2 * sizeof(basic_vector_typename(ulonglong,16))) );
	assert ( sizeof(basic_vector_typename(ulonglong,64)) == (2 * sizeof(basic_vector_typename(ulonglong,32))) );

	assert ( sizeof(basic_vector_typename(uint8,4)) == (2 * sizeof(basic_vector_typename(uint8,2))) );
	assert ( sizeof(basic_vector_typename(uint8,8)) == (2 * sizeof(basic_vector_typename(uint8,4))) );
	assert ( sizeof(basic_vector_typename(uint8,16)) == (2 * sizeof(basic_vector_typename(uint8,8))) );
	assert ( sizeof(basic_vector_typename(uint8,32)) == (2 * sizeof(basic_vector_typename(uint8,16))) );
	assert ( sizeof(basic_vector_typename(uint8,64)) == (2 * sizeof(basic_vector_typename(uint8,32))) );

	assert ( sizeof(basic_vector_typename(uint16,4)) == (2 * sizeof(basic_vector_typename(uint16,2))) );
	assert ( sizeof(basic_vector_typename(uint16,8)) == (2 * sizeof(basic_vector_typename(uint16,4))) );
	assert ( sizeof(basic_vector_typename(uint16,16)) == (2 * sizeof(basic_vector_typename(uint16,8))) );
	assert ( sizeof(basic_vector_typename(uint16,32)) == (2 * sizeof(basic_vector_typename(uint16,16))) );
	assert ( sizeof(basic_vector_typename(uint16,64)) == (2 * sizeof(basic_vector_typename(uint16,32))) );

	assert ( sizeof(basic_vector_typename(uint32,4)) == (2 * sizeof(basic_vector_typename(uint32,2))) );
	assert ( sizeof(basic_vector_typename(uint32,8)) == (2 * sizeof(basic_vector_typename(uint32,4))) );
	assert ( sizeof(basic_vector_typename(uint32,16)) == (2 * sizeof(basic_vector_typename(uint32,8))) );
	assert ( sizeof(basic_vector_typename(uint32,32)) == (2 * sizeof(basic_vector_typename(uint32,16))) );
	assert ( sizeof(basic_vector_typename(uint32,64)) == (2 * sizeof(basic_vector_typename(uint32,32))) );

	assert ( sizeof(basic_vector_typename(uint64,4)) == (2 * sizeof(basic_vector_typename(uint64,2))) );
	assert ( sizeof(basic_vector_typename(uint64,8)) == (2 * sizeof(basic_vector_typename(uint64,4))) );
	assert ( sizeof(basic_vector_typename(uint64,16)) == (2 * sizeof(basic_vector_typename(uint64,8))) );
	assert ( sizeof(basic_vector_typename(uint64,32)) == (2 * sizeof(basic_vector_typename(uint64,16))) );
	assert ( sizeof(basic_vector_typename(uint64,64)) == (2 * sizeof(basic_vector_typename(uint64,32))) );

	assert ( sizeof(basic_vector_typename(char,4)) == (2 * sizeof(basic_vector_typename(char,2))) );
	assert ( sizeof(basic_vector_typename(char,8)) == (2 * sizeof(basic_vector_typename(char,4))) );
	assert ( sizeof(basic_vector_typename(char,16)) == (2 * sizeof(basic_vector_typename(char,8))) );
	assert ( sizeof(basic_vector_typename(char,32)) == (2 * sizeof(basic_vector_typename(char,16))) );
	assert ( sizeof(basic_vector_typename(char,64)) == (2 * sizeof(basic_vector_typename(char,32))) );

	assert ( sizeof(basic_vector_typename(short,4)) == (2 * sizeof(basic_vector_typename(short,2))) );
	assert ( sizeof(basic_vector_typename(short,8)) == (2 * sizeof(basic_vector_typename(short,4))) );
	assert ( sizeof(basic_vector_typename(short,16)) == (2 * sizeof(basic_vector_typename(short,8))) );
	assert ( sizeof(basic_vector_typename(short,32)) == (2 * sizeof(basic_vector_typename(short,16))) );
	assert ( sizeof(basic_vector_typename(short,64)) == (2 * sizeof(basic_vector_typename(short,32))) );

	assert ( sizeof(basic_vector_typename(int,4)) == (2 * sizeof(basic_vector_typename(int,2))) );
	assert ( sizeof(basic_vector_typename(int,8)) == (2 * sizeof(basic_vector_typename(int,4))) );
	assert ( sizeof(basic_vector_typename(int,16)) == (2 * sizeof(basic_vector_typename(int,8))) );
	assert ( sizeof(basic_vector_typename(int,32)) == (2 * sizeof(basic_vector_typename(int,16))) );
	assert ( sizeof(basic_vector_typename(int,64)) == (2 * sizeof(basic_vector_typename(int,32))) );

	assert ( sizeof(basic_vector_typename(long,4)) == (2 * sizeof(basic_vector_typename(long,2))) );
	assert ( sizeof(basic_vector_typename(long,8)) == (2 * sizeof(basic_vector_typename(long,4))) );
	assert ( sizeof(basic_vector_typename(long,16)) == (2 * sizeof(basic_vector_typename(long,8))) );
	assert ( sizeof(basic_vector_typename(long,32)) == (2 * sizeof(basic_vector_typename(long,16))) );
	assert ( sizeof(basic_vector_typename(long,64)) == (2 * sizeof(basic_vector_typename(long,32))) );

	assert ( sizeof(basic_vector_typename(longlong,4)) == (2 * sizeof(basic_vector_typename(longlong,2))) );
	assert ( sizeof(basic_vector_typename(longlong,8)) == (2 * sizeof(basic_vector_typename(longlong,4))) );
	assert ( sizeof(basic_vector_typename(longlong,16)) == (2 * sizeof(basic_vector_typename(longlong,8))) );
	assert ( sizeof(basic_vector_typename(longlong,32)) == (2 * sizeof(basic_vector_typename(longlong,16))) );
	assert ( sizeof(basic_vector_typename(longlong,64)) == (2 * sizeof(basic_vector_typename(longlong,32))) );

	assert ( sizeof(basic_vector_typename(int8,4)) == (2 * sizeof(basic_vector_typename(int8,2))) );
	assert ( sizeof(basic_vector_typename(int8,8)) == (2 * sizeof(basic_vector_typename(int8,4))) );
	assert ( sizeof(basic_vector_typename(int8,16)) == (2 * sizeof(basic_vector_typename(int8,8))) );
	assert ( sizeof(basic_vector_typename(int8,32)) == (2 * sizeof(basic_vector_typename(int8,16))) );
	assert ( sizeof(basic_vector_typename(int8,64)) == (2 * sizeof(basic_vector_typename(int8,32))) );

	assert ( sizeof(basic_vector_typename(int16,4)) == (2 * sizeof(basic_vector_typename(int16,2))) );
	assert ( sizeof(basic_vector_typename(int16,8)) == (2 * sizeof(basic_vector_typename(int16,4))) );
	assert ( sizeof(basic_vector_typename(int16,16)) == (2 * sizeof(basic_vector_typename(int16,8))) );
	assert ( sizeof(basic_vector_typename(int16,32)) == (2 * sizeof(basic_vector_typename(int16,16))) );
	assert ( sizeof(basic_vector_typename(int16,64)) == (2 * sizeof(basic_vector_typename(int16,32))) );

	assert ( sizeof(basic_vector_typename(int32,4)) == (2 * sizeof(basic_vector_typename(int32,2))) );
	assert ( sizeof(basic_vector_typename(int32,8)) == (2 * sizeof(basic_vector_typename(int32,4))) );
	assert ( sizeof(basic_vector_typename(int32,16)) == (2 * sizeof(basic_vector_typename(int32,8))) );
	assert ( sizeof(basic_vector_typename(int32,32)) == (2 * sizeof(basic_vector_typename(int32,16))) );
	assert ( sizeof(basic_vector_typename(int32,64)) == (2 * sizeof(basic_vector_typename(int32,32))) );

	assert ( sizeof(basic_vector_typename(int64,4)) == (2 * sizeof(basic_vector_typename(int64,2))) );
	assert ( sizeof(basic_vector_typename(int64,8)) == (2 * sizeof(basic_vector_typename(int64,4))) );
	assert ( sizeof(basic_vector_typename(int64,16)) == (2 * sizeof(basic_vector_typename(int64,8))) );
	assert ( sizeof(basic_vector_typename(int64,32)) == (2 * sizeof(basic_vector_typename(int64,16))) );
	assert ( sizeof(basic_vector_typename(int64,64)) == (2 * sizeof(basic_vector_typename(int64,32))) );

	assert ( alignof(basic_vector_typename(uchar,4)) == (alignof(basic_vector_typename(uchar,2))) );
	assert ( alignof(basic_vector_typename(uchar,8)) == (alignof(basic_vector_typename(uchar,4))) );
	assert ( alignof(basic_vector_typename(uchar,16)) == (alignof(basic_vector_typename(uchar,8))) );
	assert ( alignof(basic_vector_typename(uchar,32)) == (alignof(basic_vector_typename(uchar,16))) );
	assert ( alignof(basic_vector_typename(uchar,64)) == (alignof(basic_vector_typename(uchar,32))) );

	assert ( alignof(basic_vector_typename(ushort,4)) == (alignof(basic_vector_typename(ushort,2))) );
	assert ( alignof(basic_vector_typename(ushort,8)) == (alignof(basic_vector_typename(ushort,4))) );
	assert ( alignof(basic_vector_typename(ushort,16)) == (alignof(basic_vector_typename(ushort,8))) );
	assert ( alignof(basic_vector_typename(ushort,32)) == (alignof(basic_vector_typename(ushort,16))) );
	assert ( alignof(basic_vector_typename(ushort,64)) == (alignof(basic_vector_typename(ushort,32))) );

	assert ( alignof(basic_vector_typename(uint,4)) == (alignof(basic_vector_typename(uint,2))) );
	assert ( alignof(basic_vector_typename(uint,8)) == (alignof(basic_vector_typename(uint,4))) );
	assert ( alignof(basic_vector_typename(uint,16)) == (alignof(basic_vector_typename(uint,8))) );
	assert ( alignof(basic_vector_typename(uint,32)) == (alignof(basic_vector_typename(uint,16))) );
	assert ( alignof(basic_vector_typename(uint,64)) == (alignof(basic_vector_typename(uint,32))) );

	assert ( alignof(basic_vector_typename(ulong,4)) == (alignof(basic_vector_typename(ulong,2))) );
	assert ( alignof(basic_vector_typename(ulong,8)) == (alignof(basic_vector_typename(ulong,4))) );
	assert ( alignof(basic_vector_typename(ulong,16)) == (alignof(basic_vector_typename(ulong,8))) );
	assert ( alignof(basic_vector_typename(ulong,32)) == (alignof(basic_vector_typename(ulong,16))) );
	assert ( alignof(basic_vector_typename(ulong,64)) == (alignof(basic_vector_typename(ulong,32))) );

	assert ( alignof(basic_vector_typename(ulonglong,4)) == (alignof(basic_vector_typename(ulonglong,2))) );
	assert ( alignof(basic_vector_typename(ulonglong,8)) == (alignof(basic_vector_typename(ulonglong,4))) );
	assert ( alignof(basic_vector_typename(ulonglong,16)) == (alignof(basic_vector_typename(ulonglong,8))) );
	assert ( alignof(basic_vector_typename(ulonglong,32)) == (alignof(basic_vector_typename(ulonglong,16))) );
	assert ( alignof(basic_vector_typename(ulonglong,64)) == (alignof(basic_vector_typename(ulonglong,32))) );

	assert ( alignof(basic_vector_typename(uint8,4)) == (alignof(basic_vector_typename(uint8,2))) );
	assert ( alignof(basic_vector_typename(uint8,8)) == (alignof(basic_vector_typename(uint8,4))) );
	assert ( alignof(basic_vector_typename(uint8,16)) == (alignof(basic_vector_typename(uint8,8))) );
	assert ( alignof(basic_vector_typename(uint8,32)) == (alignof(basic_vector_typename(uint8,16))) );
	assert ( alignof(basic_vector_typename(uint8,64)) == (alignof(basic_vector_typename(uint8,32))) );

	assert ( alignof(basic_vector_typename(uint16,4)) == (alignof(basic_vector_typename(uint16,2))) );
	assert ( alignof(basic_vector_typename(uint16,8)) == (alignof(basic_vector_typename(uint16,4))) );
	assert ( alignof(basic_vector_typename(uint16,16)) == (alignof(basic_vector_typename(uint16,8))) );
	assert ( alignof(basic_vector_typename(uint16,32)) == (alignof(basic_vector_typename(uint16,16))) );
	assert ( alignof(basic_vector_typename(uint16,64)) == (alignof(basic_vector_typename(uint16,32))) );

	assert ( alignof(basic_vector_typename(uint32,4)) == (alignof(basic_vector_typename(uint32,2))) );
	assert ( alignof(basic_vector_typename(uint32,8)) == (alignof(basic_vector_typename(uint32,4))) );
	assert ( alignof(basic_vector_typename(uint32,16)) == (alignof(basic_vector_typename(uint32,8))) );
	assert ( alignof(basic_vector_typename(uint32,32)) == (alignof(basic_vector_typename(uint32,16))) );
	assert ( alignof(basic_vector_typename(uint32,64)) == (alignof(basic_vector_typename(uint32,32))) );

	assert ( alignof(basic_vector_typename(uint64,4)) == (alignof(basic_vector_typename(uint64,2))) );
	assert ( alignof(basic_vector_typename(uint64,8)) == (alignof(basic_vector_typename(uint64,4))) );
	assert ( alignof(basic_vector_typename(uint64,16)) == (alignof(basic_vector_typename(uint64,8))) );
	assert ( alignof(basic_vector_typename(uint64,32)) == (alignof(basic_vector_typename(uint64,16))) );
	assert ( alignof(basic_vector_typename(uint64,64)) == (alignof(basic_vector_typename(uint64,32))) );

	assert ( alignof(basic_vector_typename(char,4)) == (alignof(basic_vector_typename(char,2))) );
	assert ( alignof(basic_vector_typename(char,8)) == (alignof(basic_vector_typename(char,4))) );
	assert ( alignof(basic_vector_typename(char,16)) == (alignof(basic_vector_typename(char,8))) );
	assert ( alignof(basic_vector_typename(char,32)) == (alignof(basic_vector_typename(char,16))) );
	assert ( alignof(basic_vector_typename(char,64)) == (alignof(basic_vector_typename(char,32))) );

	assert ( alignof(basic_vector_typename(short,4)) == (alignof(basic_vector_typename(short,2))) );
	assert ( alignof(basic_vector_typename(short,8)) == (alignof(basic_vector_typename(short,4))) );
	assert ( alignof(basic_vector_typename(short,16)) == (alignof(basic_vector_typename(short,8))) );
	assert ( alignof(basic_vector_typename(short,32)) == (alignof(basic_vector_typename(short,16))) );
	assert ( alignof(basic_vector_typename(short,64)) == (alignof(basic_vector_typename(short,32))) );

	assert ( alignof(basic_vector_typename(int,4)) == (alignof(basic_vector_typename(int,2))) );
	assert ( alignof(basic_vector_typename(int,8)) == (alignof(basic_vector_typename(int,4))) );
	assert ( alignof(basic_vector_typename(int,16)) == (alignof(basic_vector_typename(int,8))) );
	assert ( alignof(basic_vector_typename(int,32)) == (alignof(basic_vector_typename(int,16))) );
	assert ( alignof(basic_vector_typename(int,64)) == (alignof(basic_vector_typename(int,32))) );

	assert ( alignof(basic_vector_typename(long,4)) == (alignof(basic_vector_typename(long,2))) );
	assert ( alignof(basic_vector_typename(long,8)) == (alignof(basic_vector_typename(long,4))) );
	assert ( alignof(basic_vector_typename(long,16)) == (alignof(basic_vector_typename(long,8))) );
	assert ( alignof(basic_vector_typename(long,32)) == (alignof(basic_vector_typename(long,16))) );
	assert ( alignof(basic_vector_typename(long,64)) == (alignof(basic_vector_typename(long,32))) );

	assert ( alignof(basic_vector_typename(longlong,4)) == (alignof(basic_vector_typename(longlong,2))) );
	assert ( alignof(basic_vector_typename(longlong,8)) == (alignof(basic_vector_typename(longlong,4))) );
	assert ( alignof(basic_vector_typename(longlong,16)) == (alignof(basic_vector_typename(longlong,8))) );
	assert ( alignof(basic_vector_typename(longlong,32)) == (alignof(basic_vector_typename(longlong,16))) );
	assert ( alignof(basic_vector_typename(longlong,64)) == (alignof(basic_vector_typename(longlong,32))) );

	assert ( alignof(basic_vector_typename(int8,4)) == (alignof(basic_vector_typename(int8,2))) );
	assert ( alignof(basic_vector_typename(int8,8)) == (alignof(basic_vector_typename(int8,4))) );
	assert ( alignof(basic_vector_typename(int8,16)) == (alignof(basic_vector_typename(int8,8))) );
	assert ( alignof(basic_vector_typename(int8,32)) == (alignof(basic_vector_typename(int8,16))) );
	assert ( alignof(basic_vector_typename(int8,64)) == (alignof(basic_vector_typename(int8,32))) );

	assert ( alignof(basic_vector_typename(int16,4)) == (alignof(basic_vector_typename(int16,2))) );
	assert ( alignof(basic_vector_typename(int16,8)) == (alignof(basic_vector_typename(int16,4))) );
	assert ( alignof(basic_vector_typename(int16,16)) == (alignof(basic_vector_typename(int16,8))) );
	assert ( alignof(basic_vector_typename(int16,32)) == (alignof(basic_vector_typename(int16,16))) );
	assert ( alignof(basic_vector_typename(int16,64)) == (alignof(basic_vector_typename(int16,32))) );

	assert ( alignof(basic_vector_typename(int32,4)) == (alignof(basic_vector_typename(int32,2))) );
	assert ( alignof(basic_vector_typename(int32,8)) == (alignof(basic_vector_typename(int32,4))) );
	assert ( alignof(basic_vector_typename(int32,16)) == (alignof(basic_vector_typename(int32,8))) );
	assert ( alignof(basic_vector_typename(int32,32)) == (alignof(basic_vector_typename(int32,16))) );
	assert ( alignof(basic_vector_typename(int32,64)) == (alignof(basic_vector_typename(int32,32))) );

	assert ( alignof(basic_vector_typename(int64,4)) == (alignof(basic_vector_typename(int64,2))) );
	assert ( alignof(basic_vector_typename(int64,8)) == (alignof(basic_vector_typename(int64,4))) );
	assert ( alignof(basic_vector_typename(int64,16)) == (alignof(basic_vector_typename(int64,8))) );
	assert ( alignof(basic_vector_typename(int64,32)) == (alignof(basic_vector_typename(int64,16))) );
	assert ( alignof(basic_vector_typename(int64,64)) == (alignof(basic_vector_typename(int64,32))) );

	fprintf(stdout, "Vector unsigned variants:\n");
	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(uchar,2)) is %lu bytes | alignof(vec_uchar_l2_t) is %lu bytes.\n",
		sizeof(vector_typename(uchar,2)), alignof(vector_typename(uchar,2)));
	fprintf(stdout, "sizeof(vector_typename(uchar,4)) is %lu bytes | alignof(vector_typename(uchar,4)) is %lu bytes.\n",
		sizeof(vector_typename(uchar,4)), alignof(vector_typename(uchar,4)));
	fprintf(stdout, "sizeof(vector_typename(uchar,8)) is %lu bytes | alignof(vector_typename(uchar,8)) is %lu bytes.\n",
		sizeof(vector_typename(uchar,8)), alignof(vector_typename(uchar,8)));
	fprintf(stdout, "sizeof(vector_typename(uchar,16)) is %lu bytes | alignof(vector_typename(uchar,16)) is %lu bytes.\n",
		sizeof(vector_typename(uchar,16)), alignof(vector_typename(uchar,16)));
	fprintf(stdout, "sizeof(vector_typename(uchar,32)) is %lu bytes | alignof(vector_typename(uchar,32)) is %lu bytes.\n",
		sizeof(vector_typename(uchar,32)), alignof(vector_typename(uchar,32)));
	fprintf(stdout, "sizeof(vector_typename(uchar,64)) is %lu bytes | alignof(vector_typename(uchar,64)) is %lu bytes.\n",
		sizeof(vector_typename(uchar,64)), alignof(vector_typename(uchar,64)));

/*
	assert ( alignof(vector_typename(uchar,2)) == sizeof(vector_typename(uchar,2)) );
	assert ( alignof(vector_typename(uchar,4)) == sizeof(vector_typename(uchar,4)) );
	assert ( alignof(vector_typename(uchar,8)) == sizeof(vector_typename(uchar,8)) );
	assert ( alignof(vector_typename(uchar,16)) == sizeof(vector_typename(uchar,16)) );
	assert ( alignof(vector_typename(uchar,32)) == sizeof(vector_typename(uchar,32)) );
	assert ( alignof(vector_typename(uchar,64)) == sizeof(vector_typename(uchar,64)) );
*/

	assert ( alignof(vector_typename(uchar,4)) >= (2 * alignof(vector_typename(uchar,2))) );
	assert ( alignof(vector_typename(uchar,8)) >= (2 * alignof(vector_typename(uchar,4))) );
	assert ( alignof(vector_typename(uchar,16)) >= (2 * alignof(vector_typename(uchar,8))) );
	assert ( alignof(vector_typename(uchar,32)) >= (2 * alignof(vector_typename(uchar,16))) );
	assert ( alignof(vector_typename(uchar,64)) >= (2 * alignof(vector_typename(uchar,32))) );

	assert ( sizeof(vector_typename(uchar,4)) == (2 * sizeof(vector_typename(uchar,2))) );
	assert ( sizeof(vector_typename(uchar,8)) == (2 * sizeof(vector_typename(uchar,4))) );
	assert ( sizeof(vector_typename(uchar,16)) == (2 * sizeof(vector_typename(uchar,8))) );
	assert ( sizeof(vector_typename(uchar,32)) == (2 * sizeof(vector_typename(uchar,16))) );
	assert ( sizeof(vector_typename(uchar,64)) == (2 * sizeof(vector_typename(uchar,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(ushort,2)) is %lu bytes | alignof(vector_typename(ushort,2)) is %lu bytes.\n",
		sizeof(vector_typename(ushort,2)), alignof(vector_typename(ushort,2)));
	fprintf(stdout, "sizeof(vector_typename(ushort,4)) is %lu bytes | alignof(vector_typename(ushort,4)) is %lu bytes.\n",
		sizeof(vector_typename(ushort,4)), alignof(vector_typename(ushort,4)));
	fprintf(stdout, "sizeof(vector_typename(ushort,8)) is %lu bytes | alignof(vector_typename(ushort,8)) is %lu bytes.\n",
		sizeof(vector_typename(ushort,8)), alignof(vector_typename(ushort,8)));
	fprintf(stdout, "sizeof(vector_typename(ushort,16)) is %lu bytes | alignof(vector_typename(ushort,16)) is %lu bytes.\n",
		sizeof(vector_typename(ushort,16)), alignof(vector_typename(ushort,16)));
	fprintf(stdout, "sizeof(vector_typename(ushort,32)) is %lu bytes | alignof(vector_typename(ushort,32)) is %lu bytes.\n",
		sizeof(vector_typename(ushort,32)), alignof(vector_typename(ushort,32)));
	fprintf(stdout, "sizeof(vector_typename(ushort,64)) is %lu bytes | alignof(vector_typename(ushort,64)) is %lu bytes.\n",
		sizeof(vector_typename(ushort,64)), alignof(vector_typename(ushort,64)));

/*
	assert ( alignof(vector_typename(ushort,2)) == sizeof(vector_typename(ushort,2)) );
	assert ( alignof(vector_typename(ushort,4)) == sizeof(vector_typename(ushort,4)) );
	assert ( alignof(vector_typename(ushort,8)) == sizeof(vector_typename(ushort,8)) );
	assert ( alignof(vector_typename(ushort,16)) == sizeof(vector_typename(ushort,16)) );
	assert ( alignof(vector_typename(ushort,32)) == sizeof(vector_typename(ushort,32)) );
	assert ( alignof(vector_typename(ushort,64)) == sizeof(vector_typename(ushort,64)) );

	assert ( alignof(vector_typename(ushort,4)) == (2 * alignof(vector_typename(ushort,2))) );
	assert ( alignof(vector_typename(ushort,8)) == (2 * alignof(vector_typename(ushort,4))) );
	assert ( alignof(vector_typename(ushort,16)) == (2 * alignof(vector_typename(ushort,8))) );
	assert ( alignof(vector_typename(ushort,32)) == (2 * alignof(vector_typename(ushort,16))) );
	assert ( alignof(vector_typename(ushort,64)) == (2 * alignof(vector_typename(ushort,32))) );
*/
	assert ( sizeof(vector_typename(ushort,4)) == (2 * sizeof(vector_typename(ushort,2))) );
	assert ( sizeof(vector_typename(ushort,8)) == (2 * sizeof(vector_typename(ushort,4))) );
	assert ( sizeof(vector_typename(ushort,16)) == (2 * sizeof(vector_typename(ushort,8))) );
	assert ( sizeof(vector_typename(ushort,32)) == (2 * sizeof(vector_typename(ushort,16))) );
	assert ( sizeof(vector_typename(ushort,64)) == (2 * sizeof(vector_typename(ushort,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(uint,2)) is %lu bytes | alignof(vector_typename(uint,2)) is %lu bytes.\n",
		sizeof(vector_typename(uint,2)), alignof(vector_typename(uint,2)));
	fprintf(stdout, "sizeof(vector_typename(uint,4)) is %lu bytes | alignof(vector_typename(uint,4)) is %lu bytes.\n",
		sizeof(vector_typename(uint,4)), alignof(vector_typename(uint,4)));
	fprintf(stdout, "sizeof(vector_typename(uint,8)) is %lu bytes | alignof(vector_typename(uint,8)) is %lu bytes.\n",
		sizeof(vector_typename(uint,8)), alignof(vector_typename(uint,8)));
	fprintf(stdout, "sizeof(vector_typename(uint,16)) is %lu bytes | alignof(vector_typename(uint,16)) is %lu bytes.\n",
		sizeof(vector_typename(uint,16)), alignof(vector_typename(uint,16)));
	fprintf(stdout, "sizeof(vector_typename(uint,32)) is %lu bytes | alignof(vector_typename(uint,32)) is %lu bytes.\n",
		sizeof(vector_typename(uint,32)), alignof(vector_typename(uint,32)));
	fprintf(stdout, "sizeof(vector_typename(uint,64)) is %lu bytes | alignof(vector_typename(uint,64)) is %lu bytes.\n",
		sizeof(vector_typename(uint,64)), alignof(vector_typename(uint,64)));
/*
	assert ( alignof(vector_typename(uint,2)) == sizeof(vector_typename(uint,2)) );
	assert ( alignof(vector_typename(uint,4)) == sizeof(vector_typename(uint,4)) );
	assert ( alignof(vector_typename(uint,8)) == sizeof(vector_typename(uint,8)) );
	assert ( alignof(vector_typename(uint,16)) == sizeof(vector_typename(uint,16)) );
	assert ( alignof(vector_typename(uint,32)) == sizeof(vector_typename(uint,32)) );
	assert ( alignof(vector_typename(uint,64)) == sizeof(vector_typename(uint,64)) );

	assert ( alignof(vector_typename(uint,4)) == (2 * alignof(vector_typename(uint,2))) );
	assert ( alignof(vector_typename(uint,8)) == (2 * alignof(vector_typename(uint,4))) );
	assert ( alignof(vector_typename(uint,16)) == (2 * alignof(vector_typename(uint,8))) );
	assert ( alignof(vector_typename(uint,32)) == (2 * alignof(vector_typename(uint,16))) );
	assert ( alignof(vector_typename(uint,64)) == (2 * alignof(vector_typename(uint,32))) );
*/
	assert ( sizeof(vector_typename(uint,4)) == (2 * sizeof(vector_typename(uint,2))) );
	assert ( sizeof(vector_typename(uint,8)) == (2 * sizeof(vector_typename(uint,4))) );
	assert ( sizeof(vector_typename(uint,16)) == (2 * sizeof(vector_typename(uint,8))) );
	assert ( sizeof(vector_typename(uint,32)) == (2 * sizeof(vector_typename(uint,16))) );
	assert ( sizeof(vector_typename(uint,64)) == (2 * sizeof(vector_typename(uint,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(ulong,2)) is %lu bytes | alignof(vector_typename(ulong,2)) is %lu bytes.\n",
		sizeof(vector_typename(ulong,2)), alignof(vector_typename(ulong,2)));
	fprintf(stdout, "sizeof(vector_typename(ulong,4)) is %lu bytes | alignof(vector_typename(ulong,4)) is %lu bytes.\n",
		sizeof(vector_typename(ulong,4)), alignof(vector_typename(ulong,4)));
	fprintf(stdout, "sizeof(vector_typename(ulong,8)) is %lu bytes | alignof(vector_typename(ulong,8)) is %lu bytes.\n",
		sizeof(vector_typename(ulong,8)), alignof(vector_typename(ulong,8)));
	fprintf(stdout, "sizeof(vector_typename(ulong,16)) is %lu bytes | alignof(vector_typename(ulong,16)) is %lu bytes.\n",
		sizeof(vector_typename(ulong,16)), alignof(vector_typename(ulong,16)));
	fprintf(stdout, "sizeof(vector_typename(ulong,32)) is %lu bytes | alignof(vector_typename(ulong,32)) is %lu bytes.\n",
		sizeof(vector_typename(ulong,32)), alignof(vector_typename(ulong,32)));
	fprintf(stdout, "sizeof(vector_typename(ulong,64)) is %lu bytes | alignof(vector_typename(ulong,64)) is %lu bytes.\n",
		sizeof(vector_typename(ulong,64)), alignof(vector_typename(ulong,64)));
/*
	assert ( alignof(vector_typename(ulong,2)) == sizeof(vector_typename(ulong,2)) );
	assert ( alignof(vector_typename(ulong,4)) == sizeof(vector_typename(ulong,4)) );
	assert ( alignof(vector_typename(ulong,8)) == sizeof(vector_typename(ulong,8)) );
	assert ( alignof(vector_typename(ulong,16)) == sizeof(vector_typename(ulong,16)) );
	assert ( alignof(vector_typename(ulong,32)) == sizeof(vector_typename(ulong,32)) );
	assert ( alignof(vector_typename(ulong,64)) == sizeof(vector_typename(ulong,64)) );

	assert ( alignof(vector_typename(ulong,4)) == (2 * alignof(vector_typename(ulong,2))) );
	assert ( alignof(vector_typename(ulong,8)) == (2 * alignof(vector_typename(ulong,4))) );
	assert ( alignof(vector_typename(ulong,16)) == (2 * alignof(vector_typename(ulong,8))) );
	assert ( alignof(vector_typename(ulong,32)) == (2 * alignof(vector_typename(ulong,16))) );
	assert ( alignof(vector_typename(ulong,64)) == (2 * alignof(vector_typename(ulong,32))) );
*/
	assert ( sizeof(vector_typename(ulong,4)) == (2 * sizeof(vector_typename(ulong,2))) );
	assert ( sizeof(vector_typename(ulong,8)) == (2 * sizeof(vector_typename(ulong,4))) );
	assert ( sizeof(vector_typename(ulong,16)) == (2 * sizeof(vector_typename(ulong,8))) );
	assert ( sizeof(vector_typename(ulong,32)) == (2 * sizeof(vector_typename(ulong,16))) );
	assert ( sizeof(vector_typename(ulong,64)) == (2 * sizeof(vector_typename(ulong,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(ulonglong,2)) is %lu bytes | alignof(vector_typename(ulonglong,2)) is %lu bytes.\n",
		sizeof(vector_typename(ulonglong,2)), alignof(vector_typename(ulonglong,2)));
	fprintf(stdout, "sizeof(vector_typename(ulonglong,4)) is %lu bytes | alignof(vector_typename(ulonglong,4)) is %lu bytes.\n",
		sizeof(vector_typename(ulonglong,4)), alignof(vector_typename(ulonglong,4)));
	fprintf(stdout, "sizeof(vector_typename(ulonglong,8)) is %lu bytes | alignof(vector_typename(ulonglong,8)) is %lu bytes.\n",
		sizeof(vector_typename(ulonglong,8)), alignof(vector_typename(ulonglong,8)));
	fprintf(stdout, "sizeof(vector_typename(ulonglong,16)) is %lu bytes | alignof(vector_typename(ulonglong,16)) is %lu bytes.\n",
		sizeof(vector_typename(ulonglong,16)), alignof(vector_typename(ulonglong,16)));
	fprintf(stdout, "sizeof(vector_typename(ulonglong,32)) is %lu bytes | alignof(vector_typename(ulonglong,32)) is %lu bytes.\n",
		sizeof(vector_typename(ulonglong,32)), alignof(vector_typename(ulonglong,32)));
	fprintf(stdout, "sizeof(vector_typename(ulonglong,64)) is %lu bytes | alignof(vector_typename(ulonglong,64)) is %lu bytes.\n",
		sizeof(vector_typename(ulonglong,64)), alignof(vector_typename(ulonglong,64)));
/*
	assert ( alignof(vector_typename(ulonglong,2)) == sizeof(vector_typename(ulonglong,2)) );
	assert ( alignof(vector_typename(ulonglong,4)) == sizeof(vector_typename(ulonglong,4)) );
	assert ( alignof(vector_typename(ulonglong,8)) == sizeof(vector_typename(ulonglong,8)) );
	assert ( alignof(vector_typename(ulonglong,16)) == sizeof(vector_typename(ulonglong,16)) );
	assert ( alignof(vector_typename(ulonglong,32)) == sizeof(vector_typename(ulonglong,32)) );
	assert ( alignof(vector_typename(ulonglong,64)) == sizeof(vector_typename(ulonglong,64)) );

	assert ( alignof(vector_typename(ulonglong,4)) == (2 * alignof(vector_typename(ulonglong,2))) );
	assert ( alignof(vector_typename(ulonglong,8)) == (2 * alignof(vector_typename(ulonglong,4))) );
	assert ( alignof(vector_typename(ulonglong,16)) == (2 * alignof(vector_typename(ulonglong,8))) );
	assert ( alignof(vector_typename(ulonglong,32)) == (2 * alignof(vector_typename(ulonglong,16))) );
	assert ( alignof(vector_typename(ulonglong,64)) == (2 * alignof(vector_typename(ulonglong,32))) );
*/
	assert ( sizeof(vector_typename(ulonglong,4)) == (2 * sizeof(vector_typename(ulonglong,2))) );
	assert ( sizeof(vector_typename(ulonglong,8)) == (2 * sizeof(vector_typename(ulonglong,4))) );
	assert ( sizeof(vector_typename(ulonglong,16)) == (2 * sizeof(vector_typename(ulonglong,8))) );
	assert ( sizeof(vector_typename(ulonglong,32)) == (2 * sizeof(vector_typename(ulonglong,16))) );
	assert ( sizeof(vector_typename(ulonglong,64)) == (2 * sizeof(vector_typename(ulonglong,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(uint8,2)) is %lu bytes | alignof(vector_typename(uint8,2)) is %lu bytes.\n",
		sizeof(vector_typename(uint8,2)), alignof(vector_typename(uint8,2)));
	fprintf(stdout, "sizeof(vector_typename(uint8,4)) is %lu bytes | alignof(vector_typename(uint8,4)) is %lu bytes.\n",
		sizeof(vector_typename(uint8,4)), alignof(vector_typename(uint8,4)));
	fprintf(stdout, "sizeof(vector_typename(uint8,8)) is %lu bytes | alignof(vector_typename(uint8,8)) is %lu bytes.\n",
		sizeof(vector_typename(uint8,8)), alignof(vector_typename(uint8,8)));
	fprintf(stdout, "sizeof(vector_typename(uint8,16)) is %lu bytes | alignof(vector_typename(uint8,16)) is %lu bytes.\n",
		sizeof(vector_typename(uint8,16)), alignof(vector_typename(uint8,16)));
	fprintf(stdout, "sizeof(vector_typename(uint8,32)) is %lu bytes | alignof(vector_typename(uint8,32)) is %lu bytes.\n",
		sizeof(vector_typename(uint8,32)), alignof(vector_typename(uint8,32)));
	fprintf(stdout, "sizeof(vector_typename(uint8,64)) is %lu bytes | alignof(vector_typename(uint8,64)) is %lu bytes.\n",
		sizeof(vector_typename(uint8,64)), alignof(vector_typename(uint8,64)));
/*
	assert ( alignof(vector_typename(uint8,2)) == sizeof(vector_typename(uint8,2)) );
	assert ( alignof(vector_typename(uint8,4)) == sizeof(vector_typename(uint8,4)) );
	assert ( alignof(vector_typename(uint8,8)) == sizeof(vector_typename(uint8,8)) );
	assert ( alignof(vector_typename(uint8,16)) == sizeof(vector_typename(uint8,16)) );
	assert ( alignof(vector_typename(uint8,32)) == sizeof(vector_typename(uint8,32)) );
	assert ( alignof(vector_typename(uint8,64)) == sizeof(vector_typename(uint8,64)) );

	assert ( alignof(vector_typename(uint8,4)) == (2 * alignof(vector_typename(uint8,2))) );
	assert ( alignof(vector_typename(uint8,8)) == (2 * alignof(vector_typename(uint8,4))) );
	assert ( alignof(vector_typename(uint8,16)) == (2 * alignof(vector_typename(uint8,8))) );
	assert ( alignof(vector_typename(uint8,32)) == (2 * alignof(vector_typename(uint8,16))) );
	assert ( alignof(vector_typename(uint8,64)) == (2 * alignof(vector_typename(uint8,32))) );
*/
	assert ( sizeof(vector_typename(uint8,4)) == (2 * sizeof(vector_typename(uint8,2))) );
	assert ( sizeof(vector_typename(uint8,8)) == (2 * sizeof(vector_typename(uint8,4))) );
	assert ( sizeof(vector_typename(uint8,16)) == (2 * sizeof(vector_typename(uint8,8))) );
	assert ( sizeof(vector_typename(uint8,32)) == (2 * sizeof(vector_typename(uint8,16))) );
	assert ( sizeof(vector_typename(uint8,64)) == (2 * sizeof(vector_typename(uint8,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(uint16,2)) is %lu bytes | alignof(vector_typename(uint16,2)) is %lu bytes.\n",
		sizeof(vector_typename(uint16,2)), alignof(vector_typename(uint16,2)));
	fprintf(stdout, "sizeof(vector_typename(uint16,4)) is %lu bytes | alignof(vector_typename(uint16,4)) is %lu bytes.\n",
		sizeof(vector_typename(uint16,4)), alignof(vector_typename(uint16,4)));
	fprintf(stdout, "sizeof(vector_typename(uint16,8)) is %lu bytes | alignof(vector_typename(uint16,8)) is %lu bytes.\n",
		sizeof(vector_typename(uint16,8)), alignof(vector_typename(uint16,8)));
	fprintf(stdout, "sizeof(vector_typename(uint16,16)) is %lu bytes | alignof(vector_typename(uint16,16)) is %lu bytes.\n",
		sizeof(vector_typename(uint16,16)), alignof(vector_typename(uint16,16)));
	fprintf(stdout, "sizeof(vector_typename(uint16,32)) is %lu bytes | alignof(vector_typename(uint16,32)) is %lu bytes.\n",
		sizeof(vector_typename(uint16,32)), alignof(vector_typename(uint16,32)));
	fprintf(stdout, "sizeof(vector_typename(uint16,64)) is %lu bytes | alignof(vector_typename(uint16,64)) is %lu bytes.\n",
		sizeof(vector_typename(uint16,64)), alignof(vector_typename(uint16,64)));
/*
	assert ( alignof(vector_typename(uint16,2)) == sizeof(vector_typename(uint16,2)) );
	assert ( alignof(vector_typename(uint16,4)) == sizeof(vector_typename(uint16,4)) );
	assert ( alignof(vector_typename(uint16,8)) == sizeof(vector_typename(uint16,8)) );
	assert ( alignof(vector_typename(uint16,16)) == sizeof(vector_typename(uint16,16)) );
	assert ( alignof(vector_typename(uint16,32)) == sizeof(vector_typename(uint16,32)) );
	assert ( alignof(vector_typename(uint16,64)) == sizeof(vector_typename(uint16,64)) );

	assert ( alignof(vector_typename(uint16,4)) == (2 * alignof(vector_typename(uint16,2))) );
	assert ( alignof(vector_typename(uint16,8)) == (2 * alignof(vector_typename(uint16,4))) );
	assert ( alignof(vector_typename(uint16,16)) == (2 * alignof(vector_typename(uint16,8))) );
	assert ( alignof(vector_typename(uint16,32)) == (2 * alignof(vector_typename(uint16,16))) );
	assert ( alignof(vector_typename(uint16,64)) == (2 * alignof(vector_typename(uint16,32))) );
*/
	assert ( sizeof(vector_typename(uint16,4)) == (2 * sizeof(vector_typename(uint16,2))) );
	assert ( sizeof(vector_typename(uint16,8)) == (2 * sizeof(vector_typename(uint16,4))) );
	assert ( sizeof(vector_typename(uint16,16)) == (2 * sizeof(vector_typename(uint16,8))) );
	assert ( sizeof(vector_typename(uint16,32)) == (2 * sizeof(vector_typename(uint16,16))) );
	assert ( sizeof(vector_typename(uint16,64)) == (2 * sizeof(vector_typename(uint16,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(uint32,2)) is %lu bytes | alignof(vector_typename(uint32,2)) is %lu bytes.\n",
		sizeof(vector_typename(uint32,2)), alignof(vector_typename(uint32,2)));
	fprintf(stdout, "sizeof(vector_typename(uint32,4)) is %lu bytes | alignof(vector_typename(uint32,4)) is %lu bytes.\n",
		sizeof(vector_typename(uint32,4)), alignof(vector_typename(uint32,4)));
	fprintf(stdout, "sizeof(vector_typename(uint32,8)) is %lu bytes | alignof(vector_typename(uint32,8)) is %lu bytes.\n",
		sizeof(vector_typename(uint32,8)), alignof(vector_typename(uint32,8)));
	fprintf(stdout, "sizeof(vector_typename(uint32,16)) is %lu bytes | alignof(vector_typename(uint32,16)) is %lu bytes.\n",
		sizeof(vector_typename(uint32,16)), alignof(vector_typename(uint32,16)));
	fprintf(stdout, "sizeof(vector_typename(uint32,32)) is %lu bytes | alignof(vector_typename(uint32,32)) is %lu bytes.\n",
		sizeof(vector_typename(uint32,32)), alignof(vector_typename(uint32,32)));
	fprintf(stdout, "sizeof(vector_typename(uint32,64)) is %lu bytes | alignof(vector_typename(uint32,64)) is %lu bytes.\n",
		sizeof(vector_typename(uint32,64)), alignof(vector_typename(uint32,64)));
/*
	assert ( alignof(vector_typename(uint32,2)) == sizeof(vector_typename(uint32,2)) );
	assert ( alignof(vector_typename(uint32,4)) == sizeof(vector_typename(uint32,4)) );
	assert ( alignof(vector_typename(uint32,8)) == sizeof(vector_typename(uint32,8)) );
	assert ( alignof(vector_typename(uint32,16)) == sizeof(vector_typename(uint32,16)) );
	assert ( alignof(vector_typename(uint32,32)) == sizeof(vector_typename(uint32,32)) );
	assert ( alignof(vector_typename(uint32,64)) == sizeof(vector_typename(uint32,64)) );

	assert ( alignof(vector_typename(uint32,4)) == (2 * alignof(vector_typename(uint32,2))) );
	assert ( alignof(vector_typename(uint32,8)) == (2 * alignof(vector_typename(uint32,4))) );
	assert ( alignof(vector_typename(uint32,16)) == (2 * alignof(vector_typename(uint32,8))) );
	assert ( alignof(vector_typename(uint32,32)) == (2 * alignof(vector_typename(uint32,16))) );
	assert ( alignof(vector_typename(uint32,64)) == (2 * alignof(vector_typename(uint32,32))) );
*/
	assert ( sizeof(vector_typename(uint32,4)) == (2 * sizeof(vector_typename(uint32,2))) );
	assert ( sizeof(vector_typename(uint32,8)) == (2 * sizeof(vector_typename(uint32,4))) );
	assert ( sizeof(vector_typename(uint32,16)) == (2 * sizeof(vector_typename(uint32,8))) );
	assert ( sizeof(vector_typename(uint32,32)) == (2 * sizeof(vector_typename(uint32,16))) );
	assert ( sizeof(vector_typename(uint32,64)) == (2 * sizeof(vector_typename(uint32,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(uint64,2)) is %lu bytes | alignof(vector_typename(uint64,2)) is %lu bytes.\n",
		sizeof(vector_typename(uint64,2)), alignof(vector_typename(uint64,2)));
	fprintf(stdout, "sizeof(vector_typename(uint64,4)) is %lu bytes | alignof(vector_typename(uint64,4)) is %lu bytes.\n",
		sizeof(vector_typename(uint64,4)), alignof(vector_typename(uint64,4)));
	fprintf(stdout, "sizeof(vector_typename(uint64,8)) is %lu bytes | alignof(vector_typename(uint64,8)) is %lu bytes.\n",
		sizeof(vector_typename(uint64,8)), alignof(vector_typename(uint64,8)));
	fprintf(stdout, "sizeof(vector_typename(uint64,16)) is %lu bytes | alignof(vector_typename(uint64,16)) is %lu bytes.\n",
		sizeof(vector_typename(uint64,16)), alignof(vector_typename(uint64,16)));
	fprintf(stdout, "sizeof(vector_typename(uint64,32)) is %lu bytes | alignof(vector_typename(uint64,32)) is %lu bytes.\n",
		sizeof(vector_typename(uint64,32)), alignof(vector_typename(uint64,32)));
	fprintf(stdout, "sizeof(vector_typename(uint64,64)) is %lu bytes | alignof(vector_typename(uint64,64)) is %lu bytes.\n",
		sizeof(vector_typename(uint64,64)), alignof(vector_typename(uint64,64)));
/*
	assert ( alignof(vector_typename(uint64,2)) == sizeof(vector_typename(uint64,2)) );
	assert ( alignof(vector_typename(uint64,4)) == sizeof(vector_typename(uint64,4)) );
	assert ( alignof(vector_typename(uint64,8)) == sizeof(vector_typename(uint64,8)) );
	assert ( alignof(vector_typename(uint64,16)) == sizeof(vector_typename(uint64,16)) );
	assert ( alignof(vector_typename(uint64,32)) == sizeof(vector_typename(uint64,32)) );
	assert ( alignof(vector_typename(uint64,64)) == sizeof(vector_typename(uint64,64)) );

	assert ( alignof(vector_typename(uint64,4)) == (2 * alignof(vector_typename(uint64,2))) );
	assert ( alignof(vector_typename(uint64,8)) == (2 * alignof(vector_typename(uint64,4))) );
	assert ( alignof(vector_typename(uint64,16)) == (2 * alignof(vector_typename(uint64,8))) );
	assert ( alignof(vector_typename(uint64,32)) == (2 * alignof(vector_typename(uint64,16))) );
	assert ( alignof(vector_typename(uint64,64)) == (2 * alignof(vector_typename(uint64,32))) );
*/
	assert ( sizeof(vector_typename(uint64,4)) == (2 * sizeof(vector_typename(uint64,2))) );
	assert ( sizeof(vector_typename(uint64,8)) == (2 * sizeof(vector_typename(uint64,4))) );
	assert ( sizeof(vector_typename(uint64,16)) == (2 * sizeof(vector_typename(uint64,8))) );
	assert ( sizeof(vector_typename(uint64,32)) == (2 * sizeof(vector_typename(uint64,16))) );
	assert ( sizeof(vector_typename(uint64,64)) == (2 * sizeof(vector_typename(uint64,32))) );

	fprintf(stdout, "--------------------------------------------\n");
	fprintf(stdout, "Vector signed variants:\n");
	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(char,2)) is %lu bytes | alignof(vector_typename(char,2)) is %lu bytes.\n",
		sizeof(vector_typename(char,2)), alignof(vector_typename(char,2)));
	fprintf(stdout, "sizeof(vector_typename(char,4)) is %lu bytes | alignof(vector_typename(char,4)) is %lu bytes.\n",
		sizeof(vector_typename(char,4)), alignof(vector_typename(char,4)));
	fprintf(stdout, "sizeof(vector_typename(char,8)) is %lu bytes | alignof(vector_typename(char,8)) is %lu bytes.\n",
		sizeof(vector_typename(char,8)), alignof(vector_typename(char,8)));
	fprintf(stdout, "sizeof(vector_typename(char,16)) is %lu bytes | alignof(vector_typename(char,16)) is %lu bytes.\n",
		sizeof(vector_typename(char,16)), alignof(vector_typename(char,16)));
	fprintf(stdout, "sizeof(vector_typename(char,32)) is %lu bytes | alignof(vector_typename(char,32)) is %lu bytes.\n",
		sizeof(vector_typename(char,32)), alignof(vector_typename(char,32)));
	fprintf(stdout, "sizeof(vector_typename(char,64)) is %lu bytes | alignof(vector_typename(char,64)) is %lu bytes.\n",
		sizeof(vector_typename(char,64)), alignof(vector_typename(char,64)));
/*
	assert ( alignof(vector_typename(char,2)) == sizeof(vector_typename(char,2)) );
	assert ( alignof(vector_typename(char,4)) == sizeof(vector_typename(char,4)) );
	assert ( alignof(vector_typename(char,8)) == sizeof(vector_typename(char,8)) );
	assert ( alignof(vector_typename(char,16)) == sizeof(vector_typename(char,16)) );
	assert ( alignof(vector_typename(char,32)) == sizeof(vector_typename(char,32)) );
	assert ( alignof(vector_typename(char,64)) == sizeof(vector_typename(char,64)) );

	assert ( alignof(vector_typename(char,4)) == (2 * alignof(vector_typename(char,2))) );
	assert ( alignof(vector_typename(char,8)) == (2 * alignof(vector_typename(char,4))) );
	assert ( alignof(vector_typename(char,16)) == (2 * alignof(vector_typename(char,8))) );
	assert ( alignof(vector_typename(char,32)) == (2 * alignof(vector_typename(char,16))) );
	assert ( alignof(vector_typename(char,64)) == (2 * alignof(vector_typename(char,32))) );
*/
	assert ( sizeof(vector_typename(char,4)) == (2 * sizeof(vector_typename(char,2))) );
	assert ( sizeof(vector_typename(char,8)) == (2 * sizeof(vector_typename(char,4))) );
	assert ( sizeof(vector_typename(char,16)) == (2 * sizeof(vector_typename(char,8))) );
	assert ( sizeof(vector_typename(char,32)) == (2 * sizeof(vector_typename(char,16))) );
	assert ( sizeof(vector_typename(char,64)) == (2 * sizeof(vector_typename(char,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(short,2)) is %lu bytes | alignof(vector_typename(short,2)) is %lu bytes.\n",
		sizeof(vector_typename(short,2)), alignof(vector_typename(short,2)));
	fprintf(stdout, "sizeof(vector_typename(short,4)) is %lu bytes | alignof(vector_typename(short,4)) is %lu bytes.\n",
		sizeof(vector_typename(short,4)), alignof(vector_typename(short,4)));
	fprintf(stdout, "sizeof(vector_typename(short,8)) is %lu bytes | alignof(vector_typename(short,8)) is %lu bytes.\n",
		sizeof(vector_typename(short,8)), alignof(vector_typename(short,8)));
	fprintf(stdout, "sizeof(vector_typename(short,16)) is %lu bytes | alignof(vector_typename(short,16)) is %lu bytes.\n",
		sizeof(vector_typename(short,16)), alignof(vector_typename(short,16)));
	fprintf(stdout, "sizeof(vector_typename(short,32)) is %lu bytes | alignof(vector_typename(short,32)) is %lu bytes.\n",
		sizeof(vector_typename(short,32)), alignof(vector_typename(short,32)));
	fprintf(stdout, "sizeof(vector_typename(short,64)) is %lu bytes | alignof(vector_typename(short,64)) is %lu bytes.\n",
		sizeof(vector_typename(short,64)), alignof(vector_typename(short,64)));
/*
	assert ( alignof(vector_typename(short,2)) == sizeof(vector_typename(short,2)) );
	assert ( alignof(vector_typename(short,4)) == sizeof(vector_typename(short,4)) );
	assert ( alignof(vector_typename(short,8)) == sizeof(vector_typename(short,8)) );
	assert ( alignof(vector_typename(short,16)) == sizeof(vector_typename(short,16)) );
	assert ( alignof(vector_typename(short,32)) == sizeof(vector_typename(short,32)) );
	assert ( alignof(vector_typename(short,64)) == sizeof(vector_typename(short,64)) );

	assert ( alignof(vector_typename(short,4)) == (2 * alignof(vector_typename(short,2))) );
	assert ( alignof(vector_typename(short,8)) == (2 * alignof(vector_typename(short,4))) );
	assert ( alignof(vector_typename(short,16)) == (2 * alignof(vector_typename(short,8))) );
	assert ( alignof(vector_typename(short,32)) == (2 * alignof(vector_typename(short,16))) );
	assert ( alignof(vector_typename(short,64)) == (2 * alignof(vector_typename(short,32))) );
*/
	assert ( sizeof(vector_typename(short,4)) == (2 * sizeof(vector_typename(short,2))) );
	assert ( sizeof(vector_typename(short,8)) == (2 * sizeof(vector_typename(short,4))) );
	assert ( sizeof(vector_typename(short,16)) == (2 * sizeof(vector_typename(short,8))) );
	assert ( sizeof(vector_typename(short,32)) == (2 * sizeof(vector_typename(short,16))) );
	assert ( sizeof(vector_typename(short,64)) == (2 * sizeof(vector_typename(short,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(int,2)) is %lu bytes | alignof(vector_typename(int,2)) is %lu bytes.\n",
		sizeof(vector_typename(int,2)), alignof(vector_typename(int,2)));
	fprintf(stdout, "sizeof(vector_typename(int,4)) is %lu bytes | alignof(vector_typename(int,4)) is %lu bytes.\n",
		sizeof(vector_typename(int,4)), alignof(vector_typename(int,4)));
	fprintf(stdout, "sizeof(vector_typename(int,8)) is %lu bytes | alignof(vector_typename(int,8)) is %lu bytes.\n",
		sizeof(vector_typename(int,8)), alignof(vector_typename(int,8)));
	fprintf(stdout, "sizeof(vector_typename(int,16)) is %lu bytes | alignof(vector_typename(int,16)) is %lu bytes.\n",
		sizeof(vector_typename(int,16)), alignof(vector_typename(int,16)));
	fprintf(stdout, "sizeof(vector_typename(int,32)) is %lu bytes | alignof(vector_typename(int,32)) is %lu bytes.\n",
		sizeof(vector_typename(int,32)), alignof(vector_typename(int,32)));
	fprintf(stdout, "sizeof(vector_typename(int,64)) is %lu bytes | alignof(vector_typename(int,64)) is %lu bytes.\n",
		sizeof(vector_typename(int,64)), alignof(vector_typename(int,64)));
/*
	assert ( alignof(vector_typename(int,2)) == sizeof(vector_typename(int,2)) );
	assert ( alignof(vector_typename(int,4)) == sizeof(vector_typename(int,4)) );
	assert ( alignof(vector_typename(int,8)) == sizeof(vector_typename(int,8)) );
	assert ( alignof(vector_typename(int,16)) == sizeof(vector_typename(int,16)) );
	assert ( alignof(vector_typename(int,32)) == sizeof(vector_typename(int,32)) );
	assert ( alignof(vector_typename(int,64)) == sizeof(vector_typename(int,64)) );

	assert ( alignof(vector_typename(int,4)) == (2 * alignof(vector_typename(int,2))) );
	assert ( alignof(vector_typename(int,8)) == (2 * alignof(vector_typename(int,4))) );
	assert ( alignof(vector_typename(int,16)) == (2 * alignof(vector_typename(int,8))) );
	assert ( alignof(vector_typename(int,32)) == (2 * alignof(vector_typename(int,16))) );
	assert ( alignof(vector_typename(int,64)) == (2 * alignof(vector_typename(int,32))) );
*/
	assert ( sizeof(vector_typename(int,4)) == (2 * sizeof(vector_typename(int,2))) );
	assert ( sizeof(vector_typename(int,8)) == (2 * sizeof(vector_typename(int,4))) );
	assert ( sizeof(vector_typename(int,16)) == (2 * sizeof(vector_typename(int,8))) );
	assert ( sizeof(vector_typename(int,32)) == (2 * sizeof(vector_typename(int,16))) );
	assert ( sizeof(vector_typename(int,64)) == (2 * sizeof(vector_typename(int,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(long,2)) is %lu bytes | alignof(vector_typename(long,2)) is %lu bytes.\n",
		sizeof(vector_typename(long,2)), alignof(vector_typename(long,2)));
	fprintf(stdout, "sizeof(vector_typename(long,4)) is %lu bytes | alignof(vector_typename(long,4)) is %lu bytes.\n",
		sizeof(vector_typename(long,4)), alignof(vector_typename(long,4)));
	fprintf(stdout, "sizeof(vector_typename(long,8)) is %lu bytes | alignof(vector_typename(long,8)) is %lu bytes.\n",
		sizeof(vector_typename(long,8)), alignof(vector_typename(long,8)));
	fprintf(stdout, "sizeof(vector_typename(long,16)) is %lu bytes | alignof(vector_typename(long,16)) is %lu bytes.\n",
		sizeof(vector_typename(long,16)), alignof(vector_typename(long,16)));
	fprintf(stdout, "sizeof(vector_typename(long,32)) is %lu bytes | alignof(vector_typename(long,32)) is %lu bytes.\n",
		sizeof(vector_typename(long,32)), alignof(vector_typename(long,32)));
	fprintf(stdout, "sizeof(vector_typename(long,64)) is %lu bytes | alignof(vector_typename(long,64)) is %lu bytes.\n",
		sizeof(vector_typename(long,64)), alignof(vector_typename(long,64)));
/*
	assert ( alignof(vector_typename(long,2)) == sizeof(vector_typename(long,2)) );
	assert ( alignof(vector_typename(long,4)) == sizeof(vector_typename(long,4)) );
	assert ( alignof(vector_typename(long,8)) == sizeof(vector_typename(long,8)) );
	assert ( alignof(vector_typename(long,16)) == sizeof(vector_typename(long,16)) );
	assert ( alignof(vector_typename(long,32)) == sizeof(vector_typename(long,32)) );
	assert ( alignof(vector_typename(long,64)) == sizeof(vector_typename(long,64)) );

	assert ( alignof(vector_typename(long,4)) == (2 * alignof(vector_typename(long,2))) );
	assert ( alignof(vector_typename(long,8)) == (2 * alignof(vector_typename(long,4))) );
	assert ( alignof(vector_typename(long,16)) == (2 * alignof(vector_typename(long,8))) );
	assert ( alignof(vector_typename(long,32)) == (2 * alignof(vector_typename(long,16))) );
	assert ( alignof(vector_typename(long,64)) == (2 * alignof(vector_typename(long,32))) );
*/
	assert ( sizeof(vector_typename(long,4)) == (2 * sizeof(vector_typename(long,2))) );
	assert ( sizeof(vector_typename(long,8)) == (2 * sizeof(vector_typename(long,4))) );
	assert ( sizeof(vector_typename(long,16)) == (2 * sizeof(vector_typename(long,8))) );
	assert ( sizeof(vector_typename(long,32)) == (2 * sizeof(vector_typename(long,16))) );
	assert ( sizeof(vector_typename(long,64)) == (2 * sizeof(vector_typename(long,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(longlong,2)) is %lu bytes | alignof(vector_typename(longlong,2)) is %lu bytes.\n",
		sizeof(vector_typename(longlong,2)), alignof(vector_typename(longlong,2)));
	fprintf(stdout, "sizeof(vector_typename(longlong,4)) is %lu bytes | alignof(vector_typename(longlong,4)) is %lu bytes.\n",
		sizeof(vector_typename(longlong,4)), alignof(vector_typename(longlong,4)));
	fprintf(stdout, "sizeof(vector_typename(longlong,8)) is %lu bytes | alignof(vector_typename(longlong,8)) is %lu bytes.\n",
		sizeof(vector_typename(longlong,8)), alignof(vector_typename(longlong,8)));
	fprintf(stdout, "sizeof(vector_typename(longlong,16)) is %lu bytes | alignof(vector_typename(longlong,16)) is %lu bytes.\n",
		sizeof(vector_typename(longlong,16)), alignof(vector_typename(longlong,16)));
	fprintf(stdout, "sizeof(vector_typename(longlong,32)) is %lu bytes | alignof(vector_typename(longlong,32)) is %lu bytes.\n",
		sizeof(vector_typename(longlong,32)), alignof(vector_typename(longlong,32)));
	fprintf(stdout, "sizeof(vector_typename(longlong,64)) is %lu bytes | alignof(vector_typename(longlong,64)) is %lu bytes.\n",
		sizeof(vector_typename(longlong,64)), alignof(vector_typename(longlong,64)));
/*
	assert ( alignof(vector_typename(longlong,2)) == sizeof(vector_typename(longlong,2)) );
	assert ( alignof(vector_typename(longlong,4)) == sizeof(vector_typename(longlong,4)) );
	assert ( alignof(vector_typename(longlong,8)) == sizeof(vector_typename(longlong,8)) );
	assert ( alignof(vector_typename(longlong,16)) == sizeof(vector_typename(longlong,16)) );
	assert ( alignof(vector_typename(longlong,32)) == sizeof(vector_typename(longlong,32)) );
	assert ( alignof(vector_typename(longlong,64)) == sizeof(vector_typename(longlong,64)) );

	assert ( alignof(vector_typename(longlong,4)) == (2 * alignof(vector_typename(longlong,2))) );
	assert ( alignof(vector_typename(longlong,8)) == (2 * alignof(vector_typename(longlong,4))) );
	assert ( alignof(vector_typename(longlong,16)) == (2 * alignof(vector_typename(longlong,8))) );
	assert ( alignof(vector_typename(longlong,32)) == (2 * alignof(vector_typename(longlong,16))) );
	assert ( alignof(vector_typename(longlong,64)) == (2 * alignof(vector_typename(longlong,32))) );
*/
	assert ( sizeof(vector_typename(longlong,4)) == (2 * sizeof(vector_typename(longlong,2))) );
	assert ( sizeof(vector_typename(longlong,8)) == (2 * sizeof(vector_typename(longlong,4))) );
	assert ( sizeof(vector_typename(longlong,16)) == (2 * sizeof(vector_typename(longlong,8))) );
	assert ( sizeof(vector_typename(longlong,32)) == (2 * sizeof(vector_typename(longlong,16))) );
	assert ( sizeof(vector_typename(longlong,64)) == (2 * sizeof(vector_typename(longlong,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(int8,2)) is %lu bytes | alignof(vector_typename(int8,2)) is %lu bytes.\n",
		sizeof(vector_typename(int8,2)), alignof(vector_typename(int8,2)));
	fprintf(stdout, "sizeof(vector_typename(int8,4)) is %lu bytes | alignof(vector_typename(int8,4)) is %lu bytes.\n",
		sizeof(vector_typename(int8,4)), alignof(vector_typename(int8,4)));
	fprintf(stdout, "sizeof(vector_typename(int8,8)) is %lu bytes | alignof(vector_typename(int8,8)) is %lu bytes.\n",
		sizeof(vector_typename(int8,8)), alignof(vector_typename(int8,8)));
	fprintf(stdout, "sizeof(vector_typename(int8,16)) is %lu bytes | alignof(vector_typename(int8,16)) is %lu bytes.\n",
		sizeof(vector_typename(int8,16)), alignof(vector_typename(int8,16)));
	fprintf(stdout, "sizeof(vector_typename(int8,32)) is %lu bytes | alignof(vector_typename(int8,32)) is %lu bytes.\n",
		sizeof(vector_typename(int8,32)), alignof(vector_typename(int8,32)));
	fprintf(stdout, "sizeof(vector_typename(int8,64)) is %lu bytes | alignof(vector_typename(int8,64)) is %lu bytes.\n",
		sizeof(vector_typename(int8,64)), alignof(vector_typename(int8,64)));
/*
	assert ( alignof(vector_typename(int8,2)) == sizeof(vector_typename(int8,2)) );
	assert ( alignof(vector_typename(int8,4)) == sizeof(vector_typename(int8,4)) );
	assert ( alignof(vector_typename(int8,8)) == sizeof(vector_typename(int8,8)) );
	assert ( alignof(vector_typename(int8,16)) == sizeof(vector_typename(int8,16)) );
	assert ( alignof(vector_typename(int8,32)) == sizeof(vector_typename(int8,32)) );
	assert ( alignof(vector_typename(int8,64)) == sizeof(vector_typename(int8,64)) );

	assert ( alignof(vector_typename(int8,4)) == (2 * alignof(vector_typename(int8,2))) );
	assert ( alignof(vector_typename(int8,8)) == (2 * alignof(vector_typename(int8,4))) );
	assert ( alignof(vector_typename(int8,16)) == (2 * alignof(vector_typename(int8,8))) );
	assert ( alignof(vector_typename(int8,32)) == (2 * alignof(vector_typename(int8,16))) );
	assert ( alignof(vector_typename(int8,64)) == (2 * alignof(vector_typename(int8,32))) );
*/
	assert ( sizeof(vector_typename(int8,4)) == (2 * sizeof(vector_typename(int8,2))) );
	assert ( sizeof(vector_typename(int8,8)) == (2 * sizeof(vector_typename(int8,4))) );
	assert ( sizeof(vector_typename(int8,16)) == (2 * sizeof(vector_typename(int8,8))) );
	assert ( sizeof(vector_typename(int8,32)) == (2 * sizeof(vector_typename(int8,16))) );
	assert ( sizeof(vector_typename(int8,64)) == (2 * sizeof(vector_typename(int8,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(int16,2)) is %lu bytes | alignof(vector_typename(int16,2)) is %lu bytes.\n",
		sizeof(vector_typename(int16,2)), alignof(vector_typename(int16,2)));
	fprintf(stdout, "sizeof(vector_typename(int16,4)) is %lu bytes | alignof(vector_typename(int16,4)) is %lu bytes.\n",
		sizeof(vector_typename(int16,4)), alignof(vector_typename(int16,4)));
	fprintf(stdout, "sizeof(vector_typename(int16,8)) is %lu bytes | alignof(vector_typename(int16,8)) is %lu bytes.\n",
		sizeof(vector_typename(int16,8)), alignof(vector_typename(int16,8)));
	fprintf(stdout, "sizeof(vector_typename(int16,16)) is %lu bytes | alignof(vector_typename(int16,16)) is %lu bytes.\n",
		sizeof(vector_typename(int16,16)), alignof(vector_typename(int16,16)));
	fprintf(stdout, "sizeof(vector_typename(int16,32)) is %lu bytes | alignof(vector_typename(int16,32)) is %lu bytes.\n",
		sizeof(vector_typename(int16,32)), alignof(vector_typename(int16,32)));
	fprintf(stdout, "sizeof(vector_typename(int16,64)) is %lu bytes | alignof(vector_typename(int16,64)) is %lu bytes.\n",
		sizeof(vector_typename(int16,64)), alignof(vector_typename(int16,64)));
/*
	assert ( alignof(vector_typename(int16,2)) == sizeof(vector_typename(int16,2)) );
	assert ( alignof(vector_typename(int16,4)) == sizeof(vector_typename(int16,4)) );
	assert ( alignof(vector_typename(int16,8)) == sizeof(vector_typename(int16,8)) );
	assert ( alignof(vector_typename(int16,16)) == sizeof(vector_typename(int16,16)) );
	assert ( alignof(vector_typename(int16,32)) == sizeof(vector_typename(int16,32)) );
	assert ( alignof(vector_typename(int16,64)) == sizeof(vector_typename(int16,64)) );

	assert ( alignof(vector_typename(int16,4)) == (2 * alignof(vector_typename(int16,2))) );
	assert ( alignof(vector_typename(int16,8)) == (2 * alignof(vector_typename(int16,4))) );
	assert ( alignof(vector_typename(int16,16)) == (2 * alignof(vector_typename(int16,8))) );
	assert ( alignof(vector_typename(int16,32)) == (2 * alignof(vector_typename(int16,16))) );
	assert ( alignof(vector_typename(int16,64)) == (2 * alignof(vector_typename(int16,32))) );
*/
	assert ( sizeof(vector_typename(int16,4)) == (2 * sizeof(vector_typename(int16,2))) );
	assert ( sizeof(vector_typename(int16,8)) == (2 * sizeof(vector_typename(int16,4))) );
	assert ( sizeof(vector_typename(int16,16)) == (2 * sizeof(vector_typename(int16,8))) );
	assert ( sizeof(vector_typename(int16,32)) == (2 * sizeof(vector_typename(int16,16))) );
	assert ( sizeof(vector_typename(int16,64)) == (2 * sizeof(vector_typename(int16,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(int32,2)) is %lu bytes | alignof(vector_typename(int32,2)) is %lu bytes.\n",
		sizeof(vector_typename(int32,2)), alignof(vector_typename(int32,2)));
	fprintf(stdout, "sizeof(vector_typename(int32,4)) is %lu bytes | alignof(vector_typename(int32,4)) is %lu bytes.\n",
		sizeof(vector_typename(int32,4)), alignof(vector_typename(int32,4)));
	fprintf(stdout, "sizeof(vector_typename(int32,8)) is %lu bytes | alignof(vector_typename(int32,8)) is %lu bytes.\n",
		sizeof(vector_typename(int32,8)), alignof(vector_typename(int32,8)));
	fprintf(stdout, "sizeof(vector_typename(int32,16)) is %lu bytes | alignof(vector_typename(int32,16)) is %lu bytes.\n",
		sizeof(vector_typename(int32,16)), alignof(vector_typename(int32,16)));
	fprintf(stdout, "sizeof(vector_typename(int32,32)) is %lu bytes | alignof(vector_typename(int32,32)) is %lu bytes.\n",
		sizeof(vector_typename(int32,32)), alignof(vector_typename(int32,32)));
	fprintf(stdout, "sizeof(vector_typename(int32,64)) is %lu bytes | alignof(vector_typename(int32,64)) is %lu bytes.\n",
		sizeof(vector_typename(int32,64)), alignof(vector_typename(int32,64)));
/*
	assert ( alignof(vector_typename(int32,2)) == sizeof(vector_typename(int32,2)) );
	assert ( alignof(vector_typename(int32,4)) == sizeof(vector_typename(int32,4)) );
	assert ( alignof(vector_typename(int32,8)) == sizeof(vector_typename(int32,8)) );
	assert ( alignof(vector_typename(int32,16)) == sizeof(vector_typename(int32,16)) );
	assert ( alignof(vector_typename(int32,32)) == sizeof(vector_typename(int32,32)) );
	assert ( alignof(vector_typename(int32,64)) == sizeof(vector_typename(int32,64)) );

	assert ( alignof(vector_typename(int32,4)) == (2 * alignof(vector_typename(int32,2))) );
	assert ( alignof(vector_typename(int32,8)) == (2 * alignof(vector_typename(int32,4))) );
	assert ( alignof(vector_typename(int32,16)) == (2 * alignof(vector_typename(int32,8))) );
	assert ( alignof(vector_typename(int32,32)) == (2 * alignof(vector_typename(int32,16))) );
	assert ( alignof(vector_typename(int32,64)) == (2 * alignof(vector_typename(int32,32))) );
*/
	assert ( sizeof(vector_typename(int32,4)) == (2 * sizeof(vector_typename(int32,2))) );
	assert ( sizeof(vector_typename(int32,8)) == (2 * sizeof(vector_typename(int32,4))) );
	assert ( sizeof(vector_typename(int32,16)) == (2 * sizeof(vector_typename(int32,8))) );
	assert ( sizeof(vector_typename(int32,32)) == (2 * sizeof(vector_typename(int32,16))) );
	assert ( sizeof(vector_typename(int32,64)) == (2 * sizeof(vector_typename(int32,32))) );

	fprintf(stdout, "--------------------------------------------\n");

	fprintf(stdout, "sizeof(vector_typename(int64,2)) is %lu bytes | alignof(vector_typename(int64,2)) is %lu bytes.\n",
		sizeof(vector_typename(int64,2)), alignof(vector_typename(int64,2)));
	fprintf(stdout, "sizeof(vector_typename(int64,4)) is %lu bytes | alignof(vector_typename(int64,4)) is %lu bytes.\n",
		sizeof(vector_typename(int64,4)), alignof(vector_typename(int64,4)));
	fprintf(stdout, "sizeof(vector_typename(int64,8)) is %lu bytes | alignof(vector_typename(int64,8)) is %lu bytes.\n",
		sizeof(vector_typename(int64,8)), alignof(vector_typename(int64,8)));
	fprintf(stdout, "sizeof(vector_typename(int64,16)) is %lu bytes | alignof(vector_typename(int64,16)) is %lu bytes.\n",
		sizeof(vector_typename(int64,16)), alignof(vector_typename(int64,16)));
	fprintf(stdout, "sizeof(vector_typename(int64,32)) is %lu bytes | alignof(vector_typename(int64,32)) is %lu bytes.\n",
		sizeof(vector_typename(int64,32)), alignof(vector_typename(int64,32)));
	fprintf(stdout, "sizeof(vector_typename(int64,64)) is %lu bytes | alignof(vector_typename(int64,64)) is %lu bytes.\n",
		sizeof(vector_typename(int64,64)), alignof(vector_typename(int64,64)));
/*
	assert ( alignof(vector_typename(int64,2)) == sizeof(vector_typename(int64,2)) );
	assert ( alignof(vector_typename(int64,4)) == sizeof(vector_typename(int64,4)) );
	assert ( alignof(vector_typename(int64,8)) == sizeof(vector_typename(int64,8)) );
	assert ( alignof(vector_typename(int64,16)) == sizeof(vector_typename(int64,16)) );
	assert ( alignof(vector_typename(int64,32)) == sizeof(vector_typename(int64,32)) );
	assert ( alignof(vector_typename(int64,64)) == sizeof(vector_typename(int64,64)) );

	assert ( alignof(vector_typename(int64,4)) == (2 * alignof(vector_typename(int64,2))) );
	assert ( alignof(vector_typename(int64,8)) == (2 * alignof(vector_typename(int64,4))) );
	assert ( alignof(vector_typename(int64,16)) == (2 * alignof(vector_typename(int64,8))) );
	assert ( alignof(vector_typename(int64,32)) == (2 * alignof(vector_typename(int64,16))) );
	assert ( alignof(vector_typename(int64,64)) == (2 * alignof(vector_typename(int64,32))) );
*/
	assert ( sizeof(vector_typename(int64,4)) == (2 * sizeof(vector_typename(int64,2))) );
	assert ( sizeof(vector_typename(int64,8)) == (2 * sizeof(vector_typename(int64,4))) );
	assert ( sizeof(vector_typename(int64,16)) == (2 * sizeof(vector_typename(int64,8))) );
	assert ( sizeof(vector_typename(int64,32)) == (2 * sizeof(vector_typename(int64,16))) );
	assert ( sizeof(vector_typename(int64,64)) == (2 * sizeof(vector_typename(int64,32))) );

	return 0;
}
