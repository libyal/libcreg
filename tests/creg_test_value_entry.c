/*
 * Library value_entry type test program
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

#include "../libcreg/libcreg_value_entry.h"

/* Named value entry: type=REG_SZ (1), name="StrVal" (6), data="Hello\0" (6)
 */
uint8_t creg_test_value_entry_data1[ 24 ] = {
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
	0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00 };

/* Default (unnamed) value entry with empty data: type=REG_NONE (0), name_size=0, data_size=0
 */
uint8_t creg_test_value_entry_data2[ 12 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests the libcreg_value_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_entry_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libcreg_value_entry_t *value_entry = NULL;
	int result                         = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 1;
	int number_of_memset_fail_tests    = 1;
	int test_number                    = 0;
#endif

	/* Test regular cases
	 */
	result = libcreg_value_entry_initialize(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "value_entry",
	 value_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_entry_free(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "value_entry",
	 value_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_value_entry_initialize(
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

	value_entry = (libcreg_value_entry_t *) 0x12345678UL;

	result = libcreg_value_entry_initialize(
	          &value_entry,
	          &error );

	value_entry = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libcreg_value_entry_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_value_entry_initialize(
		          &value_entry,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( value_entry != NULL )
			{
				libcreg_value_entry_free(
				 &value_entry,
				 NULL );
			}
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "value_entry",
			 value_entry );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	for( test_number = 0;
	     test_number < number_of_memset_fail_tests;
	     test_number++ )
	{
		/* Test libcreg_value_entry_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = libcreg_value_entry_initialize(
		          &value_entry,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( value_entry != NULL )
			{
				libcreg_value_entry_free(
				 &value_entry,
				 NULL );
			}
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "value_entry",
			 value_entry );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value_entry != NULL )
	{
		libcreg_value_entry_free(
		 &value_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_value_entry_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_value_entry_free(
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcreg_value_entry_read_data function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_entry_read_data(
     void )
{
	uint8_t bad_name_size_data[ 24 ] = {
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x64, 0x00, 0x00, 0x00,
		'T', 'e', 's', 't', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	uint8_t bad_data_size_data[ 24 ] = {
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x64, 0x00,
		'T', 'e', 's', 't', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

	libcerror_error_t *error           = NULL;
	libcreg_value_entry_t *value_entry = NULL;
	int result                         = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests    = 2;
	int test_number                    = 0;

#if defined( OPTIMIZATION_DISABLED )
	int number_of_memcpy_fail_tests    = 2;
#endif
#endif

	/* Initialize test
	 */
	result = libcreg_value_entry_initialize(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "value_entry",
	 value_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (named value with data)
	 */
	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data1,
	          24,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "value_entry->type",
	 value_entry->type,
	 (uint32_t) LIBCREG_VALUE_TYPE_STRING );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "value_entry->name_size",
	 value_entry->name_size,
	 (uint16_t) 6 );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "value_entry->data_size",
	 value_entry->data_size,
	 (uint16_t) 6 );

	result = libcreg_value_entry_free(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "value_entry",
	 value_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases (unnamed value with empty data)
	 */
	result = libcreg_value_entry_initialize(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data2,
	          12,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_IS_NULL(
	 "value_entry->name",
	 value_entry->name );

	CREG_TEST_ASSERT_IS_NULL(
	 "value_entry->data",
	 value_entry->data );

	/* Test error cases
	 */
	result = libcreg_value_entry_read_data(
	          NULL,
	          creg_test_value_entry_data1,
	          24,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_read_data(
	          value_entry,
	          NULL,
	          24,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data1,
	          4,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data1,
	          (size_t) SSIZE_MAX + 1,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	/* Test name_size exceeding remaining data size
	 */
	result = libcreg_value_entry_read_data(
	          value_entry,
	          bad_name_size_data,
	          24,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	/* Test data_size exceeding remaining data size (after valid name allocation)
	 */
	result = libcreg_value_entry_read_data(
	          value_entry,
	          bad_data_size_data,
	          24,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	/* Test data size smaller than total entry size
	 */
	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data1,
	          16,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

#if defined( HAVE_DEBUG_OUTPUT )
	/* Test regular case with verbose output enabled
	 */
	libcreg_notify_set_verbose(
	 1 );

	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data1,
	          24,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_entry_free(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_value_entry_initialize(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test verbose print error with invalid codepage
	 */
	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data1,
	          24,
	          -1,
	          &error );

	libcreg_notify_set_verbose(
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < number_of_malloc_fail_tests;
	     test_number++ )
	{
		/* Test libcreg_value_entry_read_data with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_value_entry_read_data(
		          value_entry,
		          creg_test_value_entry_data1,
		          24,
		          LIBCREG_CODEPAGE_WINDOWS_1252,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;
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
	}
#if defined( OPTIMIZATION_DISABLED )

	for( test_number = 0;
	     test_number < number_of_memcpy_fail_tests;
	     test_number++ )
	{
		/* Test libcreg_value_entry_read_data with memcpy failing
		 */
		creg_test_memcpy_attempts_before_fail = test_number;

		result = libcreg_value_entry_read_data(
		          value_entry,
		          creg_test_value_entry_data1,
		          24,
		          LIBCREG_CODEPAGE_WINDOWS_1252,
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
	}
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libcreg_value_entry_free(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "value_entry",
	 value_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value_entry != NULL )
	{
		libcreg_value_entry_free(
		 &value_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_value_entry_get_data_size function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_entry_get_data_size(
     libcreg_value_entry_t *value_entry )
{
	libcerror_error_t *error = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_value_entry_get_data_size(
	          value_entry,
	          &data_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 6 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_value_entry_get_data_size(
	          NULL,
	          &data_size,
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

	result = libcreg_value_entry_get_data_size(
	          value_entry,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcreg_value_entry_get_data function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_entry_get_data(
     libcreg_value_entry_t *value_entry )
{
	libcerror_error_t *error = NULL;
	uint8_t *data            = NULL;
	size_t data_size         = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_value_entry_get_data(
	          value_entry,
	          &data,
	          &data_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "data",
	 data );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "data_size",
	 data_size,
	 (size_t) 6 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          data,
	          "Hello",
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libcreg_value_entry_get_data(
	          NULL,
	          &data,
	          &data_size,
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

	result = libcreg_value_entry_get_data(
	          value_entry,
	          NULL,
	          &data_size,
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

	result = libcreg_value_entry_get_data(
	          value_entry,
	          &data,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libcreg_value_entry_compare_name_with_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_entry_compare_name_with_utf8_string(
     libcreg_value_entry_t *value_entry )
{
	uint8_t invalid_utf8[ 2 ]          = { 0xff, 0xff };
	libcerror_error_t *error           = NULL;
	libcreg_value_entry_t *empty_entry = NULL;
	int result                         = 0;

	/* Test matching name (case-insensitive)
	 */
	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0,
	          (uint8_t *) "strval",
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test non-matching name
	 */
	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0,
	          (uint8_t *) "OtherV",
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test prefix (shorter string)
	 */
	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0,
	          (uint8_t *) "Str",
	          3,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test hash mismatch and match
	 */
	value_entry->name_hash = 0x12345678UL;

	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0x87654321UL,
	          (uint8_t *) "StrVal",
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0x12345678UL,
	          (uint8_t *) "StrVal",
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value_entry->name_hash = 0;

	/* Test error cases
	 */
	result = libcreg_value_entry_compare_name_with_utf8_string(
	          NULL,
	          0,
	          (uint8_t *) "StrVal",
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_initialize(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_value_entry_compare_name_with_utf8_string(
	          empty_entry,
	          0,
	          (uint8_t *) "StrVal",
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_free(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0,
	          NULL,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0,
	          (uint8_t *) "StrVal",
	          (size_t) SSIZE_MAX + 1,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	/* Test invalid codepage and invalid UTF-8
	 */
	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0,
	          (uint8_t *) "StrVal",
	          6,
	          -1,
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

	result = libcreg_value_entry_compare_name_with_utf8_string(
	          value_entry,
	          0,
	          invalid_utf8,
	          2,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_entry != NULL )
	{
		libcreg_value_entry_free(
		 &empty_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_value_entry_compare_name_with_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_entry_compare_name_with_utf16_string(
     libcreg_value_entry_t *value_entry )
{
	uint16_t utf16_match[ 6 ]          = { 's', 't', 'r', 'v', 'a', 'l' };
	uint16_t utf16_mismatch[ 6 ]       = { 'O', 't', 'h', 'e', 'r', 'V' };
	uint16_t utf16_short[ 3 ]          = { 'S', 't', 'r' };
	uint16_t invalid_utf16[ 1 ]        = { 0xd800 };
	libcerror_error_t *error           = NULL;
	libcreg_value_entry_t *empty_entry = NULL;
	int result                         = 0;

	/* Test matching name (case-insensitive)
	 */
	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0,
	          utf16_match,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test non-matching name
	 */
	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0,
	          utf16_mismatch,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test shorter string
	 */
	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0,
	          utf16_short,
	          3,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test hash mismatch and match
	 */
	value_entry->name_hash = 0x12345678UL;

	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0x87654321UL,
	          utf16_match,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0x12345678UL,
	          utf16_match,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	value_entry->name_hash = 0;

	/* Test error cases
	 */
	result = libcreg_value_entry_compare_name_with_utf16_string(
	          NULL,
	          0,
	          utf16_match,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_initialize(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_value_entry_compare_name_with_utf16_string(
	          empty_entry,
	          0,
	          utf16_match,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_free(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0,
	          NULL,
	          6,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0,
	          utf16_match,
	          (size_t) SSIZE_MAX + 1,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0,
	          utf16_match,
	          6,
	          -1,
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

	result = libcreg_value_entry_compare_name_with_utf16_string(
	          value_entry,
	          0,
	          invalid_utf16,
	          1,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_entry != NULL )
	{
		libcreg_value_entry_free(
		 &empty_entry,
		 NULL );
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
#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	libcerror_error_t *error           = NULL;
	libcreg_value_entry_t *value_entry = NULL;
	int result                         = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_value_entry_initialize",
	 creg_test_value_entry_initialize );

	CREG_TEST_RUN(
	 "libcreg_value_entry_free",
	 creg_test_value_entry_free );

	CREG_TEST_RUN(
	 "libcreg_value_entry_read_data",
	 creg_test_value_entry_read_data );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize test
	 */
	result = libcreg_value_entry_initialize(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "value_entry",
	 value_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_entry_read_data(
	          value_entry,
	          creg_test_value_entry_data1,
	          24,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_value_entry_get_data_size",
	 creg_test_value_entry_get_data_size,
	 value_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_value_entry_get_data",
	 creg_test_value_entry_get_data,
	 value_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_value_entry_compare_name_with_utf8_string",
	 creg_test_value_entry_compare_name_with_utf8_string,
	 value_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_value_entry_compare_name_with_utf16_string",
	 creg_test_value_entry_compare_name_with_utf16_string,
	 value_entry );

	/* Clean up
	 */
	result = libcreg_value_entry_free(
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "value_entry",
	 value_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

on_error:
#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( value_entry != NULL )
	{
		libcreg_value_entry_free(
		 &value_entry,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */
}
