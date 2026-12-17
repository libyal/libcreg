/*
 * Library value_type functions test program
 *
 * Copyright (C) 2013-2026, Joachim Metz <joachim.metz@gmail.com>
 *
 * Refer to AUTHORS for acknowledgements.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 */

#include <common.h>
#include <file_stream.h>
#include <memory.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_libcreg.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../libcreg/libcreg_definitions.h"
#include "../libcreg/libcreg_value_type.h"

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests libcreg_value_type_copy_to_32bit
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_type_copy_to_32bit(
     void )
{
	uint8_t le_data[ 4 ]     = { 0x78, 0x56, 0x34, 0x12 };
	uint8_t be_data[ 4 ]     = { 0x12, 0x34, 0x56, 0x78 };
	libcerror_error_t *error = NULL;
	uint32_t value_32bit     = 0;
	int result               = 0;

	/* Regular cases: little-endian and big-endian
	 */
	result = libcreg_value_type_copy_to_32bit(
	          le_data,
	          4,
	          LIBCREG_ENDIAN_LITTLE,
	          &value_32bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT32( "value_32bit", value_32bit, (uint32_t) 0x12345678UL );

	value_32bit = 0;

	result = libcreg_value_type_copy_to_32bit(
	          be_data,
	          4,
	          LIBCREG_ENDIAN_BIG,
	          &value_32bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT32( "value_32bit", value_32bit, (uint32_t) 0x12345678UL );

	/* Error cases
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "NULL data", libcreg_value_type_copy_to_32bit( NULL, 4, LIBCREG_ENDIAN_LITTLE, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "NULL out", libcreg_value_type_copy_to_32bit( le_data, 4, LIBCREG_ENDIAN_LITTLE, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bad size", libcreg_value_type_copy_to_32bit( le_data, 2, LIBCREG_ENDIAN_LITTLE, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bad endian", libcreg_value_type_copy_to_32bit( le_data, 4, 0xff, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	return( 0 );
}

/* Tests libcreg_value_type_copy_to_64bit
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_type_copy_to_64bit(
     void )
{
	uint8_t le_data[ 8 ]     = { 0xef, 0xcd, 0xab, 0x89, 0x67, 0x45, 0x23, 0x01 };
	uint8_t be_data[ 8 ]     = { 0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef };
	libcerror_error_t *error = NULL;
	uint64_t value_64bit     = 0;
	int result               = 0;

	/* Regular cases
	 */
	result = libcreg_value_type_copy_to_64bit(
	          le_data,
	          8,
	          LIBCREG_ENDIAN_LITTLE,
	          &value_64bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT64( "value_64bit", value_64bit, (uint64_t) 0x0123456789abcdefULL );

	value_64bit = 0;

	result = libcreg_value_type_copy_to_64bit(
	          be_data,
	          8,
	          LIBCREG_ENDIAN_BIG,
	          &value_64bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT64( "value_64bit", value_64bit, (uint64_t) 0x0123456789abcdefULL );

	/* Error cases
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "NULL data", libcreg_value_type_copy_to_64bit( NULL, 8, LIBCREG_ENDIAN_LITTLE, &value_64bit, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "NULL out", libcreg_value_type_copy_to_64bit( le_data, 8, LIBCREG_ENDIAN_LITTLE, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bad size", libcreg_value_type_copy_to_64bit( le_data, 4, LIBCREG_ENDIAN_LITTLE, &value_64bit, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bad endian", libcreg_value_type_copy_to_64bit( le_data, 8, 0xff, &value_64bit, &error ), -1 );
	libcerror_error_free( &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	return( 0 );
}

/* Tests UTF-8 and UTF-16 string conversion functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_type_strings(
     void )
{
	uint8_t str_data[ 6 ]    = { 'H', 'e', 'l', 'l', 'o', 0 };
	uint8_t utf8_buf[ 16 ];
	uint16_t utf16_buf[ 16 ];
	libcerror_error_t *error = NULL;
	size_t size              = 0;

	/* UTF-8 size & copy (non-NULL and NULL data)
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_sz", libcreg_value_type_get_utf8_string_size( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 6 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_sz(NULL data)", libcreg_value_type_get_utf8_string_size( NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_sz(NULL out)", libcreg_value_type_get_utf8_string_size( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_sz(bad cp)", libcreg_value_type_get_utf8_string_size( str_data, 6, -1, &size, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8_cp", libcreg_value_type_copy_to_utf8_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf8_buf, 16, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "cmp", memory_compare( utf8_buf, "Hello", 6 ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_cp(NULL data)", libcreg_value_type_copy_to_utf8_string( NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, utf8_buf, 16, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_UINT8( "utf8_buf[0]", utf8_buf[ 0 ], 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_cp(NULL buf)", libcreg_value_type_copy_to_utf8_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, 16, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_cp(sz 0)", libcreg_value_type_copy_to_utf8_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf8_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_cp(sz max)", libcreg_value_type_copy_to_utf8_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf8_buf, (size_t) SSIZE_MAX + 1, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_cp(small)", libcreg_value_type_copy_to_utf8_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf8_buf, 2, &error ), -1 );
	libcerror_error_free( &error );

	/* UTF-16 size & copy (non-NULL and NULL data)
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_sz", libcreg_value_type_get_utf16_string_size( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 6 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_sz(NULL data)", libcreg_value_type_get_utf16_string_size( NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_sz(NULL out)", libcreg_value_type_get_utf16_string_size( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_sz(bad cp)", libcreg_value_type_get_utf16_string_size( str_data, 6, -1, &size, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "utf16_cp", libcreg_value_type_copy_to_utf16_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf16_buf, 16, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], (uint16_t) 'H' );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_cp(NULL data)", libcreg_value_type_copy_to_utf16_string( NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, utf16_buf, 16, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_UINT16( "utf16_buf[0]", utf16_buf[ 0 ], 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_cp(NULL buf)", libcreg_value_type_copy_to_utf16_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, 16, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_cp(sz 0)", libcreg_value_type_copy_to_utf16_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf16_buf, 0, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_cp(sz max)", libcreg_value_type_copy_to_utf16_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf16_buf, (size_t) SSIZE_MAX + 1, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_cp(small)", libcreg_value_type_copy_to_utf16_string( str_data, 6, LIBCREG_CODEPAGE_WINDOWS_1252, utf16_buf, 2, &error ), -1 );
	libcerror_error_free( &error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	return( 0 );
}

/* Tests binary data functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_type_binary_data(
     void )
{
	uint8_t bin_data[ 4 ]    = { 0xde, 0xad, 0xbe, 0xef };
	uint8_t out_buf[ 8 ];
	libcerror_error_t *error = NULL;
	size_t size              = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_value_type_get_binary_data_size(
	          bin_data,
	          4,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 4 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_type_get_binary_data_size(
	          NULL,
	          0,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_type_copy_to_binary_data(
	          bin_data,
	          4,
	          out_buf,
	          8,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          out_buf,
	          bin_data,
	          4 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_value_type_copy_to_binary_data(
	          NULL,
	          0,
	          out_buf,
	          8,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_value_type_get_binary_data_size(
	          bin_data,
	          4,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcreg_value_type_copy_to_binary_data(
	          bin_data,
	          4,
	          NULL,
	          8,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcreg_value_type_copy_to_binary_data(
	          bin_data,
	          4,
	          out_buf,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcreg_value_type_copy_to_binary_data(
	          bin_data,
	          4,
	          out_buf,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libcreg_value_type_copy_to_binary_data(
	          bin_data,
	          4,
	          out_buf,
	          2,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CREG_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libcreg_value_type_copy_to_binary_data with memcpy failing
	 */
	creg_test_memcpy_attempts_before_fail = 0;

	result = libcreg_value_type_copy_to_binary_data(
	          bin_data,
	          4,
	          out_buf,
	          8,
	          &error );

	if( creg_test_memcpy_attempts_before_fail != -1 )
	{
		creg_test_memcpy_attempts_before_fail = -1;
	}
	else
	{
		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc CREG_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] CREG_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc CREG_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] CREG_TEST_ATTRIBUTE_UNUSED )
#endif
{
	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_value_type_copy_to_32bit",
	 creg_test_value_type_copy_to_32bit );

	CREG_TEST_RUN(
	 "libcreg_value_type_copy_to_64bit",
	 creg_test_value_type_copy_to_64bit );

	CREG_TEST_RUN(
	 "libcreg_value_type_strings",
	 creg_test_value_type_strings );

	CREG_TEST_RUN(
	 "libcreg_value_type_binary_data",
	 creg_test_value_type_binary_data );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
