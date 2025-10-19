#define SYSTEM_VECTOR_PRIMITIVES_WIDTH 128
#include <unit-test.h>
#include <library/bitmap.h>

memory_allocator_t unit_test_malloc = { .name = "stdlib-malloc", .allocate = _malloc, .free = _free, };

void print_bitmap(const bitmap_t* bitmap, const char* varname);
void print_bitmap_reversed(const bitmap_t* bitmap, const char* varname);

void test_bitmap(bitmap_t* bitmap, bitmap_t* similar_bitmap, bitmap_t* long_bitmap)
{
	fprintf(stdout, "bitmaps after initialization:\n");

	print_bitmap(bitmap, "bitmap");
	print_bitmap(similar_bitmap, "similar_bitmap");
	print_bitmap(long_bitmap, "long_bitmap");

	print_bitmap_reversed(bitmap, "reversed bitmap");
	print_bitmap_reversed(similar_bitmap, "reversed similar_bitmap");
	print_bitmap_reversed(long_bitmap, "reversed long_bitmap");

	fprintf(stdout, "\nbitmaps set all bits:\n");

	bitmap_set_all_bits(bitmap);
	bitmap_set_all_bits(long_bitmap);

	print_bitmap(bitmap, "bitmap");
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_fullyset(bitmap) );
	assert ( bitmap_test_fullyset(long_bitmap) );

	assert ( !bitmap_test_cleared(bitmap) );
	assert ( !bitmap_test_cleared(long_bitmap) );

	assert ( bitmap_test_nr_bits_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( !bitmap_test_nr_bits_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( bitmap_test_bit_range_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( bitmap_test_bit_range_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( !bitmap_test_bit_range_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	for ( unsigned long i = 0; i < bitmap_numofbits(bitmap); ++i ) {
		assert ( bitmap_test_bit_set(bitmap, i) == true );
		assert ( bitmap_test_bit_cleared(bitmap, i) == false );
		assert ( bitmap_test_nr_bits_set(bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_cleared(bitmap, i, 1) );
		assert ( bitmap_test_bit_range_set(bitmap, i, i + 1) );
		assert ( !bitmap_test_bit_range_cleared(bitmap, i, i + 1) );
	}

	for ( unsigned long i = 0; i < bitmap_numofbits(long_bitmap); ++i ) {
		assert ( bitmap_test_bit_set(long_bitmap, i) == true );
		assert ( bitmap_test_bit_cleared(long_bitmap, i) == false );
		assert ( bitmap_test_nr_bits_set(long_bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, i, 1) );
		assert ( bitmap_test_bit_range_set(long_bitmap, i, i + 1) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, i, i + 1) );
	}

	fprintf(stdout, "\nbitmaps clear all bits:\n");

	bitmap_clear_all_bits(bitmap);
	bitmap_clear_all_bits(long_bitmap);

	print_bitmap(bitmap, "bitmap");
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_cleared(bitmap) );
	assert ( bitmap_test_cleared(long_bitmap) );

	assert ( !bitmap_test_fullyset(bitmap) );
	assert ( !bitmap_test_fullyset(long_bitmap) );

	assert ( bitmap_test_nr_bits_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( !bitmap_test_nr_bits_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( bitmap_test_bit_range_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( !bitmap_test_bit_range_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	for ( unsigned long i = 0; i < bitmap_numofbits(bitmap); ++i ) {
		assert ( bitmap_test_bit_set(bitmap, i) == false );
		assert ( bitmap_test_bit_cleared(bitmap, i) == true );
		assert ( bitmap_test_nr_bits_cleared(bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_set(bitmap, i, 1) );
		assert ( bitmap_test_bit_range_cleared(bitmap, i,  i + 1) );
		assert ( !bitmap_test_bit_range_set(bitmap, i, i + 1) );
	}

	for ( unsigned long i = 0; i < bitmap_numofbits(long_bitmap); ++i ) {
		assert ( bitmap_test_bit_set(long_bitmap, i) == false );
		assert ( bitmap_test_bit_cleared(long_bitmap, i) == true );
		assert ( bitmap_test_nr_bits_cleared(long_bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_set(long_bitmap, i, 1) );
		assert ( bitmap_test_bit_range_cleared(long_bitmap, i, i + 1) );
		assert ( !bitmap_test_bit_range_set(long_bitmap, i, i + 1) );
	}

	fprintf(stdout, "\nbitmaps similarity:\n");

	bitmap_set_all_bits(bitmap);
	bitmap_clear_all_bits(similar_bitmap);
	bitmap_clear_all_bits(long_bitmap);

	print_bitmap(bitmap, "bitmap");
	print_bitmap(similar_bitmap, "similar_bitmap");
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( !bitmap_test_equal(bitmap, long_bitmap) );
	assert ( !bitmap_test_equal(bitmap, similar_bitmap) );
	assert ( !bitmap_test_similar(bitmap, similar_bitmap) );

	fprintf(stdout, "\nbitmaps equality:\n");

	bitmap_set_all_bits(similar_bitmap);

	print_bitmap(bitmap, "bitmap");
	print_bitmap(similar_bitmap, "similar_bitmap");
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_equal(bitmap, similar_bitmap) );

	fprintf(stdout, "\nbitmap set:\n");

	bitmap_set_all_bits(bitmap);
	bitmap_set_all_bits(similar_bitmap);
	bitmap_set_all_bits(long_bitmap);

	print_bitmap(bitmap, "bitmap");
	print_bitmap(similar_bitmap, "similar_bitmap");
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( !bitmap_test_equal(bitmap, long_bitmap) );
	assert ( bitmap_test_similar(bitmap, long_bitmap) );
	assert ( bitmap_test_similar(bitmap, similar_bitmap) );

	assert ( bitmap_test_fullyset(bitmap) );
	assert ( !bitmap_test_cleared(bitmap) );

	fprintf(stdout, "\nbitmap clear:\n");

	bitmap_clear_all_bits(bitmap);
	bitmap_clear_all_bits(similar_bitmap);
	bitmap_clear_all_bits(long_bitmap);

	print_bitmap(bitmap, "bitmap");
	print_bitmap(similar_bitmap, "similar_bitmap");
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( !bitmap_test_equal(bitmap, long_bitmap) );
	assert ( bitmap_test_similar(bitmap, long_bitmap) );
	assert ( bitmap_test_similar(bitmap, similar_bitmap) );

	assert ( !bitmap_test_fullyset(bitmap) );
	assert ( bitmap_test_cleared(bitmap) );

	assert ( !bitmap_test_fullyset(long_bitmap) );
	assert ( bitmap_test_cleared(long_bitmap) );

	assert ( !bitmap_test_fullyset(similar_bitmap) );
	assert ( bitmap_test_cleared(similar_bitmap) );

	assert ( !bitmap_test_nr_bits_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( bitmap_test_nr_bits_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );

	assert ( !bitmap_test_nr_bits_set(similar_bitmap, 0, bitmap_numofbits(similar_bitmap) - 1) );
	assert ( bitmap_test_nr_bits_cleared(similar_bitmap, 0, bitmap_numofbits(similar_bitmap) - 1) );

	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );
	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( !bitmap_test_bit_range_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( bitmap_test_bit_range_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );

	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );
	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	fprintf(stdout, "\nbitmap bit-set:\n");

	for ( size_t i = 0; i < bitmap_numofbits(bitmap); ++i ) {
		bitmap_set_bit(bitmap, i);
		print_bitmap((bitmap_t*)bitmap, "bitmap");
		assert ( bitmap_test_nr_bits_set(bitmap, i, 1) );
		assert ( bitmap_test_nr_bits_set(bitmap, 0, i) );
		assert ( !bitmap_test_nr_bits_cleared(bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_cleared(bitmap, 0, i + 1) );
		assert ( bitmap_test_bit_range_set(bitmap, i, i) );
		assert ( bitmap_test_bit_range_set(bitmap, 0, i) );
		assert ( !bitmap_test_bit_range_cleared(bitmap, i, i + 1) );
		assert ( !bitmap_test_bit_range_cleared(bitmap, 0, i) );
	}

	for ( size_t i = 0; i < bitmap_numofbits(long_bitmap); ++i ) {
		bitmap_set_bit(long_bitmap, i);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_set(long_bitmap, i, 1) );
		assert ( bitmap_test_nr_bits_set(long_bitmap, 0, i) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, i + 1) );
		assert ( bitmap_test_bit_range_set(long_bitmap, i, i) );
		assert ( bitmap_test_bit_range_set(long_bitmap, 0, i) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, i, i + 1) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, i) );
	}

	bitmap_set_all_bits(bitmap);
	bitmap_set_all_bits(long_bitmap);

	assert ( bitmap_test_nr_bits_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( !bitmap_test_nr_bits_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	assert ( bitmap_test_bit_range_set(bitmap, 0, bitmap_numofbits(bitmap) - 1) );
	assert ( !bitmap_test_bit_range_cleared(bitmap, 0, bitmap_numofbits(bitmap) - 1) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	fprintf(stdout, "\nbitmap bit-clear:\n");

	for ( size_t i = 0; i < bitmap_numofbits(bitmap); ++i ) {
		bitmap_clear_bit(bitmap, i);
		print_bitmap(bitmap, "bitmap");
		assert ( bitmap_test_nr_bits_cleared(bitmap, i, 1) );
		assert ( bitmap_test_nr_bits_cleared(bitmap, 0, i) );
		assert ( bitmap_test_bit_range_cleared(bitmap, 0, i) );
		assert ( !bitmap_test_nr_bits_set(bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_set(bitmap, 0, i + 1) );
		assert ( !bitmap_test_bit_range_set(bitmap, 0, i + 1) );
	}

	for ( size_t i = 0; i < bitmap_numofbits(long_bitmap); ++i ) {
		bitmap_clear_bit(long_bitmap, i);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_cleared(long_bitmap, i, 1) );
		assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, i) );
		assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, i) );
		assert ( !bitmap_test_nr_bits_set(long_bitmap, i, 1) );
		assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, i + 1) );
		assert ( !bitmap_test_bit_range_set(long_bitmap, 0, i + 1) );
	}

	/* _______________________________________________________________
	 * bit range-set */

	bitmap_clear_all_bits(long_bitmap);

	fprintf(stdout, "\nbitmap range-set:\n");

	fprintf(stdout, " bitmap_set_nr_bits(bitmap, 60,7):\n   before:\n");

	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");

	bitmap_set_nr_bits(long_bitmap, 60, 7);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_bit_cleared(long_bitmap, 59) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 59) == false );
	assert ( bitmap_test_bit_set(long_bitmap, 60) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 61) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 62) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 63) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 64) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 65) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 66) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 67) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 67) == true );

	assert ( bitmap_test_nr_bits_set(long_bitmap, 60, 7) );
	assert ( bitmap_test_bit_range_set(long_bitmap, 60, 66) );

	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 60, 7) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 60, 66) );

	fprintf(stdout, " bitmap_set_nr_bits(bitmap, [60..20],[7..87]):\n   before:\n");

	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");

	for ( int i = 1; i <= 40; ++i ) {
		bitmap_set_nr_bits(long_bitmap, 60 - i, 7 + i * 2);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_set(long_bitmap, 60 - i, 7 + i * 2) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 60 - i, 7 + i * 2) );
	}

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,62):\n   before:\n");

	bitmap_clear_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 62);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_bit_set(long_bitmap, 0) == true );
	assert ( bitmap_test_bit_cleared(long_bitmap, 0) == false );
	assert ( bitmap_test_bit_set(long_bitmap, 61) == true );
	assert ( bitmap_test_bit_cleared(long_bitmap, 61) == false );
	assert ( bitmap_test_bit_set(long_bitmap, 62) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 62) == true );

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 62) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 62) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 61) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 61) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,63):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 63);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 63) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 63) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 62) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 62) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,64):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 64);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 64) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 64) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 63) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 63) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,65):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 65);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 65) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 65) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 64) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 64) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,66):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 66);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 66) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 66) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 65) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 65) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,127):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 127);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 127) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 127) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 126) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 126) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,128):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 128);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 128) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 128) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 127) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 127) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,129):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 129);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 129) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 129) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 128) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 128) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,130):\n   before:\n");

	bitmap_set_nr_bits(long_bitmap, 0, 130);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_set(long_bitmap, 0, 130) );
	assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, 130) );

	assert ( bitmap_test_bit_range_set(long_bitmap, 0, 129) );
	assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, 129) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 0,1-192):\n   before:\n");

	bitmap_clear_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");
	for ( int i = 1; i <= 192; ++i ) {
		bitmap_set_nr_bits(long_bitmap, 0, i);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_set(long_bitmap, 0, i ) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 0, i) );
		assert ( bitmap_test_bit_range_set(long_bitmap, 0, i - 1 ) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, 0, i - 1 ) );
	}

	bitmap_clear_all_bits(long_bitmap);

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap)) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, bitmap_numofbits(long_bitmap)) );

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, bitmap_numofbits(long_bitmap) - 1) );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 1-192,1):\n   before:\n");

	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");
	for ( int i = 0; i < 192; ++i ) {
		bitmap_clear_all_bits(long_bitmap);
		bitmap_set_nr_bits(long_bitmap, i, 1);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_set(long_bitmap, i, 1 ) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, i, 1) );
		assert ( bitmap_test_bit_range_set(long_bitmap, i, i ) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, i, i ) );
	}

	assert ( bitmap_test_bit_set(long_bitmap, 0) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 0) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 191) == true );
	assert ( bitmap_test_bit_cleared(long_bitmap, 191) == false );

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 64,1-129):\n   before:\n");

	bitmap_clear_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");
	for ( int i = 1; i < 129; ++i ) {
		bitmap_clear_all_bits(long_bitmap);
		bitmap_set_nr_bits(long_bitmap, 64, i);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_set(long_bitmap, 64, i ) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 64, i) );
		assert ( bitmap_test_bit_range_set(long_bitmap, 64, 64 + i  - 1) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, 64, 64 + i - 1) );
	}

	fprintf(stdout, "\n bitmap_set_nr_bits(bitmap, 32,1-161):\n   before:\n");

	bitmap_clear_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");
	for ( int i = 1; i < 161; ++i ) {
		bitmap_clear_all_bits(long_bitmap);
		bitmap_set_nr_bits(long_bitmap, 32, i);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_set(long_bitmap, 32, i ) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 32, i) );
		assert ( bitmap_test_bit_range_set(long_bitmap, 32, 32 + i  - 1) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, 32, 32 + i - 1) );
	}

	fprintf(stdout, "\nbitmap_set_nr_bits(bitmap, 1,1-192):\n   before:\n");

	bitmap_clear_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");
	for ( int i = 1; i <= 192; ++i ) {
		bitmap_clear_all_bits(long_bitmap);
		bitmap_set_nr_bits(long_bitmap, 1, i);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_set(long_bitmap, 1, i ) );
		assert ( !bitmap_test_nr_bits_cleared(long_bitmap, 1, i) );
		assert ( bitmap_test_bit_range_set(long_bitmap, 1, 1 + i  - 1) );
		assert ( !bitmap_test_bit_range_cleared(long_bitmap, 1, 1 + i - 1) );
	}

	/* _______________________________________________________________
	 * bit range-clear */

	fprintf(stdout, "\nbitmap range-clear:\n");

	bitmap_set_all_bits(long_bitmap);

	fprintf(stdout, " bitmap_clear_nr_bits(bitmap, 60,7):\n   before:\n");

	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");

	bitmap_clear_nr_bits(long_bitmap, 60, 7);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_bit_set(long_bitmap, 59) == true );
	assert ( bitmap_test_bit_cleared(long_bitmap, 59) == false );
	assert ( bitmap_test_bit_set(long_bitmap, 60) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 60) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 61) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 61) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 62) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 62) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 63) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 63) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 64) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 64) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 65) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 65) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 66) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 66) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 67) == true );
	assert ( bitmap_test_bit_cleared(long_bitmap, 67) == false );

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 60, 7) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 60, 7 ) );
	assert ( bitmap_test_bit_range_cleared(long_bitmap, 60, 66) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 60, 66) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, [60..20],[7..47]):\n   before:\n");

	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");

	for ( int i = 1; i <= 40; ++i ) {
		bitmap_clear_nr_bits(long_bitmap, 60 - i, 7 + i * 2);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_cleared(long_bitmap, 60 - i, 7 + i * 2) );
		assert ( !bitmap_test_nr_bits_set(long_bitmap, 60 - i, 7 + i * 2) );
	}

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,62):\n   before:\n");

	bitmap_set_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 62);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 62) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 62) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 61) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 61) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,63):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 63);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 63) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 63) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 62) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 62) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,64):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 64);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 64) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 64) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 63) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 63) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,65):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 65);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 65) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 65) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 64) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 64) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,66):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 66);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 66) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 66) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 65) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 65) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,127):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 127);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 127) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 127) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 126) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 126) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,128):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 128);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 128) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 128) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 127) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 127) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,129):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 129);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 129) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 129) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 128) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 128) );

	fprintf(stdout, "\n bitmap_clear_nr_bits(bitmap, 0,130):\n   before:\n");

	bitmap_clear_nr_bits(long_bitmap, 0, 130);
	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, 130) );
	assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, 130) );

	assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, 129) );
	assert ( !bitmap_test_bit_range_set(long_bitmap, 0, 129) );

	fprintf(stdout, "\nbitmap_clear_nr_bits(bitmap, 0,1-192):\n   before:\n");

	bitmap_set_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "long_bitmap");

	fprintf(stdout, "   after:\n");
	for ( int i = 1; i <= 192; ++i ) {
		bitmap_set_all_bits(long_bitmap);
		bitmap_clear_nr_bits(long_bitmap, 0, i);
		print_bitmap(long_bitmap, "long_bitmap");
		assert ( bitmap_test_nr_bits_cleared(long_bitmap, 0, i) );
		assert ( !bitmap_test_nr_bits_set(long_bitmap, 0, i) );
		assert ( bitmap_test_bit_range_cleared(long_bitmap, 0, i - 1) );
		assert ( !bitmap_test_bit_range_set(long_bitmap, 0, i - 1) );
	}

	print_bitmap(long_bitmap, "long_bitmap");

	assert ( bitmap_test_bit_set(long_bitmap, 0) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 0) == true );
	assert ( bitmap_test_bit_set(long_bitmap, 191) == false );
	assert ( bitmap_test_bit_cleared(long_bitmap, 191) == true );

	/* _______________________________________________________________
	 * inversion */

	fprintf(stdout, "\nbitmap invert (bitmap2 = ~bitmap1):\n");
	fprintf(stdout, "   before:\n");

	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");

	bitmap_invert(bitmap, similar_bitmap);

	fprintf(stdout, "   after:\n");
	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");

	/* _______________________________________________________________
	 * AND */

	fprintf(stdout, "\nbitmap AND (results_bitmap = bitmap1 & bitmap2):\n");
	fprintf(stdout, "   before:\n");

	bitmap_set_bit(bitmap, 15);
	bitmap_set_bit(bitmap, 34);
	bitmap_set_bit(bitmap, 70);
	bitmap_set_bit(bitmap, 72);

	assert ( bitmap_test_bit_set(bitmap, 15) == true );
	assert ( bitmap_test_bit_cleared(bitmap, 15) == false );
	assert ( bitmap_test_bit_set(bitmap, 34) == true );
	assert ( bitmap_test_bit_cleared(bitmap, 34) == false );
	assert ( bitmap_test_bit_set(bitmap, 70) == true );
	assert ( bitmap_test_bit_cleared(bitmap, 70) == false );
	assert ( bitmap_test_bit_set(bitmap, 72) == true );
	assert ( bitmap_test_bit_cleared(bitmap, 72) == false );

	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");
	print_bitmap(long_bitmap, "results_bitmap");

	bitmap_and(bitmap, similar_bitmap, long_bitmap);

	fprintf(stdout, "   after:\n");
	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");
	print_bitmap(long_bitmap, "results_bitmap");

	/* _______________________________________________________________
	 * OR */

	fprintf(stdout, "\nbitmap OR (bitmap1 |= bitmap2):\n");
	fprintf(stdout, "   before:\n");

	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");

	bitmap_or(bitmap, similar_bitmap, bitmap);

	fprintf(stdout, "   after:\n");
	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");

	/* _______________________________________________________________
	 * XOR */

	fprintf(stdout, "\nbitmap XOR: (bitmap1 ^= bitmap2)\n");
	fprintf(stdout, "   before:\n");

	bitmap_set_all_bits(similar_bitmap);

	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");

	bitmap_xor(bitmap, similar_bitmap, bitmap);

	fprintf(stdout, "   after:\n");
	print_bitmap(bitmap, "bitmap1");
	print_bitmap(similar_bitmap, "bitmap2");

	/* _______________________________________________________________
	 * Bit search */

	fprintf(stdout, "\nbitmap bits search:\n");

	bitmap_clear_all_bits(long_bitmap);
	assert ( bitmap_ffs(long_bitmap) == bitmap_numofbits(long_bitmap) );

	bitmap_set_bit(long_bitmap, 0);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 0 );
	assert ( bitmap_ffz(long_bitmap) == 1 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 1);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 1 );
	assert ( bitmap_fls(long_bitmap) == 1 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 31);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 31 );
	assert ( bitmap_fls(long_bitmap) == 31 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 32);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 32 );
	assert ( bitmap_fls(long_bitmap) == 32 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 33);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 33 );
	assert ( bitmap_fls(long_bitmap) == 33 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 63);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 63 );
	assert ( bitmap_fls(long_bitmap) == 63 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 64);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 64 );
	assert ( bitmap_fls(long_bitmap) == 64 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 65);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 65 );
	assert ( bitmap_fls(long_bitmap) == 65 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 100);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 100 );
	assert ( bitmap_fls(long_bitmap) == 100 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_set_all_bits(long_bitmap);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == bitmap_numofbits(long_bitmap) );
	assert ( bitmap_flz(long_bitmap) == bitmap_numofbits(long_bitmap) );

	bitmap_clear_bit(long_bitmap, 0);

	assert ( bitmap_ffs(long_bitmap) == 1 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 0 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 1);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 1 );
	assert ( bitmap_flz(long_bitmap) == 1 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 2);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 2 );
	assert ( bitmap_flz(long_bitmap) == 2 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 31);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 31 );
	assert ( bitmap_flz(long_bitmap) == 31 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 32);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 32 );
	assert ( bitmap_flz(long_bitmap) == 32 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 33);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 33 );
	assert ( bitmap_flz(long_bitmap) == 33 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 63);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 63 );
	assert ( bitmap_flz(long_bitmap) == 63 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 64);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 64 );
	assert ( bitmap_flz(long_bitmap) == 64 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 65);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 65 );
	assert ( bitmap_flz(long_bitmap) == 65 );

	bitmap_clear_bit(long_bitmap, 7);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 7 );
	assert ( bitmap_flz(long_bitmap) == 65 );

	bitmap_clear_bit(long_bitmap, 3);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 3 );
	assert ( bitmap_flz(long_bitmap) == 65 );

	bitmap_clear_bit(long_bitmap, 1);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 0 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 1 );
	assert ( bitmap_flz(long_bitmap) == 65 );

	bitmap_clear_bit(long_bitmap, 0);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 2 );
	assert ( bitmap_fls(long_bitmap) == 191 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 65 );

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 3);
	bitmap_set_bit(long_bitmap, 81);

	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs(long_bitmap) == 3 );
	assert ( bitmap_fls(long_bitmap) == 81 );
	assert ( bitmap_ffz(long_bitmap) == 0 );
	assert ( bitmap_flz(long_bitmap) == 191 );

	bitmap_invert(long_bitmap, long_bitmap);
	print_bitmap(long_bitmap, "bitmap");

	/* _______________________________________________________________
	 * Bit search from/up_to offset */

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 3);
	bitmap_set_bit(long_bitmap, 31);
	bitmap_set_bit(long_bitmap, 81);
	bitmap_set_bit(long_bitmap, 100);
	bitmap_set_bit(long_bitmap, 130);
	bitmap_set_bit(long_bitmap, 180);
	bitmap_set_bit(long_bitmap, 190);

	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs_from_bit(long_bitmap, 0) == 3 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 1) == 3 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 2) == 3 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 3) == 3 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 4) == 31 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 30) == 31 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 31) == 31 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 32) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 33) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 61) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 62) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 63) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 64) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 79) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 80) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 81) == 81 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 82) == 100 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 83) == 100 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 90) == 100 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 99) == 100 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 100) == 100 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 101) == 130 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 102) == 130 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 103) == 130 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 128) == 130 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 129) == 130 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 130) == 130 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 131) == 180 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 180) == 180 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 181) == 190 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 189) == 190 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 190) == 190 );
	assert ( bitmap_ffs_from_bit(long_bitmap, 191) == bitmap_numofbits(long_bitmap) );
	assert ( bitmap_ffs_from_bit(long_bitmap, 192) == bitmap_numofbits(long_bitmap) );

	assert ( bitmap_fls_up_to_bit(long_bitmap, 0) == bitmap_numofbits(long_bitmap) );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 1) == bitmap_numofbits(long_bitmap) );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 2) == bitmap_numofbits(long_bitmap) );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 3) == 3 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 4) == 3 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 5) == 3 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 30) == 3 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 31) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 32) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 33) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 62) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 63) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 64) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 79) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 80) == 31 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 81) == 81 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 82) == 81 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 99) == 81 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 100) == 100 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 101) == 100 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 102) == 100 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 128) == 100 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 129) == 100 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 130) == 130 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 131) == 130 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 132) == 130 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 179) == 130 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 180) == 180 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 181) == 180 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 182) == 180 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 189) == 180 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 190) == 190 );
	assert ( bitmap_fls_up_to_bit(long_bitmap, 191) == 190 );

	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffz_from_bit(long_bitmap, 0) == 0 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 1) == 1 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 2) == 2 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 3) == 4 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 4) == 4 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 5) == 5 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 6) == 6 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 30) == 30 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 31) == 32 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 32) == 32 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 60) == 60 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 61) == 61 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 62) == 62 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 63) == 63 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 64) == 64 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 80) == 80 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 81) == 82 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 82) == 82 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 99) == 99 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 100) == 101 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 101) == 101 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 128) == 128 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 129) == 129 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 130) == 131 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 131) == 131 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 179) == 179 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 180) == 181 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 181) == 181 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 189) == 189 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 190) == 191 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 191) == 191 );

	print_bitmap(long_bitmap, "bitmap");
	assert ( bitmap_flz_up_to_bit(long_bitmap, 0) == 0 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 1) == 1 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 2) == 2 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 3) == 2 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 4) == 4 );

	assert ( bitmap_flz_up_to_bit(long_bitmap, 5) == 5 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 6) == 6 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 30) == 30 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 31) == 30 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 32) == 32 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 60) == 60 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 61) == 61 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 62) == 62 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 63) == 63 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 64) == 64 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 80) == 80 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 81) == 80 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 82) == 82 );

	assert ( bitmap_flz_up_to_bit(long_bitmap, 99) == 99 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 100) == 99 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 101) == 101 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 128) == 128 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 129) == 129 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 130) == 129 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 131) == 131 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 179) == 179 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 180) == 179 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 181) == 181 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 189) == 189 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 190) == 189 );
	assert ( bitmap_flz_up_to_bit(long_bitmap, 191) == 191 );

	bitmap_set_all_bits(long_bitmap);
	bitmap_clear_bit(long_bitmap, 1);

	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffz_from_bit(long_bitmap, 0) == 1 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 1) == 1 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 2) == bitmap_numofbits(long_bitmap) );

	bitmap_clear_bit(long_bitmap, 31);

	assert ( bitmap_ffz_from_bit(long_bitmap, 0) == 1 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 1) == 1 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 2) == 31 );

	bitmap_clear_bit(long_bitmap, 66);
	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffz_from_bit(long_bitmap, 0) == 1 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 1) == 1 );
	assert ( bitmap_ffz_from_bit(long_bitmap, 31) == 31 );
//	assert ( bitmap_ffz_from_bit(long_bitmap, 32) == 66 );
//	assert ( bitmap_ffz_from_bit(long_bitmap, 40) == 66 );

	/* _______________________________________________________________
	 * Bit search in range */

	bitmap_clear_all_bits(long_bitmap);
	bitmap_set_bit(long_bitmap, 3);
	bitmap_set_bit(long_bitmap, 31);
	bitmap_set_bit(long_bitmap, 81);
	bitmap_set_bit(long_bitmap, 100);
	bitmap_set_bit(long_bitmap, 130);
	bitmap_set_bit(long_bitmap, 180);
	bitmap_set_bit(long_bitmap, 190);

	print_bitmap(long_bitmap, "bitmap");

	assert ( bitmap_ffs_in_range(long_bitmap, 0, 0) == 0 );
	assert ( bitmap_ffs_in_range(long_bitmap, 0, 191) == 3 );
	assert ( bitmap_ffs_in_range(long_bitmap, 10, 185) == 31 );
	assert ( bitmap_ffs_in_range(long_bitmap, 40, 155) == 81 );
	assert ( bitmap_ffs_in_range(long_bitmap, 90, 125) == 100 );
	assert ( bitmap_ffs_in_range(long_bitmap, 95, 120) == 100 );
	assert ( bitmap_ffs_in_range(long_bitmap, 100, 100) == 100 );

	assert ( bitmap_ffs_in_range(long_bitmap, 0, 1) == 0 );
	assert ( bitmap_ffs_in_range(long_bitmap, 0, 2) == 0 );
	assert ( bitmap_ffs_in_range(long_bitmap, 0, 3) == 3 );
	assert ( bitmap_ffs_in_range(long_bitmap, 0, 4) == 3 );

	assert ( bitmap_ffs_in_range(long_bitmap, 1, 1) == 0 );
	assert ( bitmap_ffs_in_range(long_bitmap, 1, 2) == 0 );
	assert ( bitmap_ffs_in_range(long_bitmap, 1, 3) == 3 );
	assert ( bitmap_ffs_in_range(long_bitmap, 1, 4) == 3 );

	assert ( bitmap_ffs_in_range(long_bitmap, 2, 2) == 0 );
	assert ( bitmap_ffs_in_range(long_bitmap, 2, 3) == 3 );
	assert ( bitmap_ffs_in_range(long_bitmap, 2, 4) == 3 );

	assert ( bitmap_ffs_in_range(long_bitmap, 3, 3) == 3 );
	assert ( bitmap_ffs_in_range(long_bitmap, 3, 4) == 3 );
	assert ( bitmap_ffs_in_range(long_bitmap, 2, 4) == 3 );

	assert ( bitmap_ffs_in_range(long_bitmap, 10, 15) == 0 );
	assert ( bitmap_ffs_in_range(long_bitmap, 10, 38) == 31 );
	assert ( bitmap_ffs_in_range(long_bitmap, 13, 33) == 31 );
	assert ( bitmap_ffs_in_range(long_bitmap, 30, 31) == 31 );
	assert ( bitmap_ffs_in_range(long_bitmap, 31, 31) == 31 );
	assert ( bitmap_ffs_in_range(long_bitmap, 31, 32) == 31 );
	assert ( bitmap_ffs_in_range(long_bitmap, 32, 33) == 0 );

	assert ( bitmap_ffs_in_range(long_bitmap, 1, 191) == 3 );
	assert ( bitmap_ffs_in_range(long_bitmap, 10, 191) == 31 );
	assert ( bitmap_ffs_in_range(long_bitmap, 32, 191) == 81 );
	assert ( bitmap_ffs_in_range(long_bitmap, 82, 191) == 100 );
	assert ( bitmap_ffs_in_range(long_bitmap, 101, 191) == 130 );
	assert ( bitmap_ffs_in_range(long_bitmap, 131, 192) == 180 );
	assert ( bitmap_ffs_in_range(long_bitmap, 181, 193) == 190 );

	bitmap_set_bit(long_bitmap, 3);
	bitmap_set_bit(long_bitmap, 31);
	bitmap_set_bit(long_bitmap, 81);
	bitmap_set_bit(long_bitmap, 100);
	bitmap_set_bit(long_bitmap, 130);
	bitmap_set_bit(long_bitmap, 180);
	bitmap_set_bit(long_bitmap, 190);

	assert ( bitmap_fls_in_range(long_bitmap, 1, 191) == 190 );
	assert ( bitmap_fls_in_range(long_bitmap, 1, 190) == 190 );
	assert ( bitmap_fls_in_range(long_bitmap, 10, 181) == 180 );
	assert ( bitmap_fls_in_range(long_bitmap, 10, 180) == 180 );
	assert ( bitmap_fls_in_range(long_bitmap, 32, 131) == 130 );
	assert ( bitmap_fls_in_range(long_bitmap, 32, 130) == 130 );
	assert ( bitmap_fls_in_range(long_bitmap, 99, 121) == 100 );
	assert ( bitmap_fls_in_range(long_bitmap, 100, 120) == 100 );
	assert ( bitmap_fls_in_range(long_bitmap, 3, 3) == 3 );
	assert ( bitmap_fls_in_range(long_bitmap, 31, 31) == 31 );
	assert ( bitmap_fls_in_range(long_bitmap, 100, 100) == 100 );
	assert ( bitmap_fls_in_range(long_bitmap, 130, 130) == 130 );
	assert ( bitmap_fls_in_range(long_bitmap, 180, 180) == 180 );
	assert ( bitmap_fls_in_range(long_bitmap, 190, 190) == 190 );

	bitmap_clear_all_bits(bitmap);
	bitmap_clear_all_bits(long_bitmap);

	assert ( bitmap_ffs(bitmap) == bitmap_numofbits(bitmap) );
	assert ( bitmap_ffs(long_bitmap) == bitmap_numofbits(long_bitmap) );
	assert ( bitmap_fls(bitmap) == bitmap_numofbits(bitmap) );
	assert ( bitmap_fls(long_bitmap) == bitmap_numofbits(long_bitmap) );

	bitmap_set_all_bits(bitmap);
	bitmap_set_all_bits(long_bitmap);

	assert ( bitmap_ffz(bitmap) == bitmap_numofbits(bitmap) );
	assert ( bitmap_ffz(long_bitmap) == bitmap_numofbits(long_bitmap) );
	assert ( bitmap_flz(bitmap) == bitmap_numofbits(bitmap) );
	assert ( bitmap_flz(long_bitmap) == bitmap_numofbits(long_bitmap) );
}

void
print_bitmap(const bitmap_t* bitmap, const char* varname)
{
	fprintf(stdout, "%20s (%lu bits | size %u bytes): 0x", varname, bitmap->bitlen, bitmap_sizeof(bitmap));
	for_each_long_in_bitmap(bitmap, chunk) {
		fprintf(stdout, "%.*lx_", sizeof(long) * 2, chunk);
	}
	fprintf(stdout, "\b \b.\n");
}

void
print_bitmap_reversed(const bitmap_t* bitmap, const char* varname)
{
	fprintf(stdout, "%20s (%lu bits | size %u bytes): 0x", varname, bitmap->bitlen, bitmap_sizeof(bitmap));
	for_each_long_in_bitmap_reverse(bitmap, chunk) {
		fprintf(stdout, "%.*lx_", sizeof(long) * 2, chunk);
	}
	fprintf(stdout, "\b \b.\n");
}

int
main(int argc, char ** argv)
{
	define_static_bitmap(bitmap, 80);
	define_static_bitmap(similar_bitmap, 80);
	define_static_bitmap(long_bitmap, 180);

	test_bitmap((bitmap_t*)&bitmap, (bitmap_t*)&similar_bitmap, (bitmap_t*)&long_bitmap);

	declare_static_bitmap(static_bitmap, 80);
	declare_static_bitmap(similar_static_bitmap, 80);
	declare_static_bitmap(long_static_bitmap, 180);

	static_bitmap_init(&static_bitmap);
	static_bitmap_init(&similar_static_bitmap);
	static_bitmap_init(&long_static_bitmap);

	test_bitmap((bitmap_t*)&static_bitmap, (bitmap_t*)&similar_static_bitmap, (bitmap_t*)&long_static_bitmap);

	dynamic_bitmap_t* dynamic_bitmap = dynamic_bitmap_allocate(&unit_test_malloc, 80);
	dynamic_bitmap_t* dynamic_similar_bitmap = dynamic_bitmap_allocate(&unit_test_malloc, 80);
	dynamic_bitmap_t* dynamic_long_bitmap = dynamic_bitmap_allocate(&unit_test_malloc, 180);

	test_bitmap((bitmap_t*)dynamic_bitmap, (bitmap_t*)dynamic_similar_bitmap, (bitmap_t*)dynamic_long_bitmap);

	return EXIT_SUCCESS;
}

