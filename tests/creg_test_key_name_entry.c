/*
 * Library key_name_entry type test program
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

#include "../libcreg/libcreg_key_name_entry.h"
#include "../libcreg/libcreg_value_entry.h"

/* Key name entry "Software" with 1 value ("StrVal" -> "Hello\0") and 4 trailing bytes:
 * size=56 (0x38), index=0, used_size=52 (0x34), name_size=8, number_of_values=1
 */
uint8_t creg_test_key_name_entry_data1[ 56 ] = {
	0x38, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x34, 0x00, 0x00, 0x00, 0x08, 0x00, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
	0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00,
	0x00, 0x00, 0x00, 0x00 };

/* Unused key name entry (index == 0xffff): size=20
 */
uint8_t creg_test_key_name_entry_unused_data[ 20 ] = {
	0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

/* Key name entry with used_size > data_size (clamped) and 0 values
 */
uint8_t creg_test_key_name_entry_clamped_data[ 28 ] = {
	0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65 };

/* Invalid key name entry: size < 20
 */
uint8_t creg_test_key_name_entry_error_size_small[ 20 ] = {
	0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

/* Invalid key name entry: used_size < 20
 */
uint8_t creg_test_key_name_entry_error_used_size[ 20 ] = {
	0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

/* Invalid key name entry: name_size exceeds entry size
 */
uint8_t creg_test_key_name_entry_error_name_size[ 20 ] = {
	0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

/* Invalid key name entry: number_of_values=1 but no value data
 */
uint8_t creg_test_key_name_entry_error_values[ 28 ] = {
	0x1c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x01, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65 };

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests the libcreg_key_name_entry_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_initialize(
     void )
{
	libcerror_error_t *error                 = NULL;
	libcreg_key_name_entry_t *key_name_entry = NULL;
	int result                               = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 2;
	int number_of_memset_fail_tests          = 1;
	int test_number                          = 0;
#endif

	/* Test regular cases
	 */
	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_name_entry",
	 key_name_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_name_entry",
	 key_name_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_key_name_entry_initialize(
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

	key_name_entry = (libcreg_key_name_entry_t *) 0x12345678UL;

	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	key_name_entry = NULL;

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
		/* Test libcreg_key_name_entry_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_key_name_entry_initialize(
		          &key_name_entry,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( key_name_entry != NULL )
			{
				libcreg_key_name_entry_free(
				 &key_name_entry,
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
			 "key_name_entry",
			 key_name_entry );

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
		/* Test libcreg_key_name_entry_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = libcreg_key_name_entry_initialize(
		          &key_name_entry,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( key_name_entry != NULL )
			{
				libcreg_key_name_entry_free(
				 &key_name_entry,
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
			 "key_name_entry",
			 key_name_entry );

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
	if( key_name_entry != NULL )
	{
		libcreg_key_name_entry_free(
		 &key_name_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_name_entry_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_key_name_entry_free(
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

/* Tests the libcreg_key_name_entry_read_data function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_read_data(
     void )
{
	uint8_t bad_val_kne[ 28 ] = {
		0x1c, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x04, 0x00, 0x01, 0x00,
		0x00, 0x00, 0x00, 0x00, 'T', 'e', 's', 't', 0x01, 0x00, 0x00, 0x00 };

	libcerror_error_t *error                 = NULL;
	libcreg_key_name_entry_t *key_name_entry = NULL;
	int result                               = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests          = 4;
	int test_number                          = 0;
#endif

	/* Test regular case with value and trailing data
	 */
	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
	          56,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test unused entry (index == 0xffff -> returns 0)
	 */
	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_unused_data,
	          20,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test used_size > data_size clamping
	 */
	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_clamped_data,
	          28,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test error cases
	 */
	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_read_data(
	          NULL,
	          creg_test_key_name_entry_data1,
	          56,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          NULL,
	          56,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
	          0,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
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

	/* Test truncated value data after valid name (triggers on_error name cleanup)
	 */
	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          bad_val_kne,
	          28,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_error_size_small,
	          20,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_error_used_size,
	          20,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_error_name_size,
	          20,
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

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_error_values,
	          28,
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
	/* Test regular, unused, and verbose error cases with verbose output enabled
	 */
	libcreg_notify_set_verbose(
	 1 );

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
	          56,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_unused_data,
	          20,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
	          56,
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
		/* Test libcreg_key_name_entry_read_data with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_key_name_entry_read_data(
		          key_name_entry,
		          creg_test_key_name_entry_data1,
		          56,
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

	/* Test libcreg_key_name_entry_read_data with memcpy failing
	 */
	creg_test_memcpy_attempts_before_fail = 0;

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
	          56,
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
#endif /* defined( OPTIMIZATION_DISABLED ) */
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_name_entry",
	 key_name_entry );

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
	if( key_name_entry != NULL )
	{
		libcreg_key_name_entry_free(
		 &key_name_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_name_entry_read_values function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_read_values(
     void )
{
	uint8_t value_data[ 24 ] = {
		0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
		0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00 };

	libcerror_error_t *error                 = NULL;
	libcreg_key_name_entry_t *key_name_entry = NULL;
	int result                               = 0;

	/* Initialize test
	 */
	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libcreg_key_name_entry_read_values(
	          key_name_entry,
	          0,
	          0,
	          NULL,
	          0,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_read_values(
	          key_name_entry,
	          1,
	          0x100,
	          value_data,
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

	/* Test error cases
	 */
	result = libcreg_key_name_entry_read_values(
	          NULL,
	          1,
	          0,
	          value_data,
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

	result = libcreg_key_name_entry_read_values(
	          key_name_entry,
	          1,
	          0,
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

	result = libcreg_key_name_entry_read_values(
	          key_name_entry,
	          1,
	          0,
	          value_data,
	          0,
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

	result = libcreg_key_name_entry_read_values(
	          key_name_entry,
	          1,
	          0,
	          value_data,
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

	result = libcreg_key_name_entry_read_values(
	          key_name_entry,
	          2,
	          0,
	          value_data,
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

	/* Clean up
	 */
	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( key_name_entry != NULL )
	{
		libcreg_key_name_entry_free(
		 &key_name_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_name_entry_get_name_size and get_name functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_get_name(
     libcreg_key_name_entry_t *key_name_entry )
{
	uint8_t name[ 16 ];

	libcerror_error_t *error              = NULL;
	libcreg_key_name_entry_t *empty_entry = NULL;
	size_t name_size                      = 0;
	int result                            = 0;

	/* Test regular cases (named entry)
	 */
	result = libcreg_key_name_entry_get_name_size(
	          key_name_entry,
	          &name_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 8 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_get_name(
	          key_name_entry,
	          name,
	          16,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          name,
	          "Software",
	          8 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

#if defined( HAVE_CREG_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test libcreg_key_name_entry_get_name with memcpy failing
	 */
	creg_test_memcpy_attempts_before_fail = 0;

	result = libcreg_key_name_entry_get_name(
	          key_name_entry,
	          name,
	          16,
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

	/* Test regular cases (unnamed entry)
	 */
	result = libcreg_key_name_entry_initialize(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_get_name_size(
	          empty_entry,
	          &name_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "name_size",
	 name_size,
	 (size_t) 0 );

	result = libcreg_key_name_entry_get_name(
	          empty_entry,
	          name,
	          1,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "name[ 0 ]",
	 name[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = libcreg_key_name_entry_get_name_size(
	          NULL,
	          &name_size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_name_size(
	          key_name_entry,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_name(
	          NULL,
	          name,
	          16,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_name(
	          key_name_entry,
	          NULL,
	          16,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_name(
	          key_name_entry,
	          name,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_name(
	          key_name_entry,
	          name,
	          4,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_name(
	          empty_entry,
	          name,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_free(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( empty_entry != NULL )
	{
		libcreg_key_name_entry_free(
		 &empty_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the UTF-8 and UTF-16 name retrieval functions
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_get_utf_name(
     libcreg_key_name_entry_t *key_name_entry )
{
	uint8_t utf8_name[ 16 ];
	uint16_t utf16_name[ 16 ];

	libcerror_error_t *error = NULL;
	size_t string_size       = 0;
	int result               = 0;

	/* Test UTF-8 name size and name
	 */
	result = libcreg_key_name_entry_get_utf8_name_size(
	          key_name_entry,
	          &string_size,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 9 );

	result = libcreg_key_name_entry_get_utf8_name(
	          key_name_entry,
	          utf8_name,
	          16,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          utf8_name,
	          "Software",
	          9 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test UTF-8 error cases
	 */
	result = libcreg_key_name_entry_get_utf8_name_size(
	          NULL,
	          &string_size,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_utf8_name_size(
	          key_name_entry,
	          NULL,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_utf8_name(
	          NULL,
	          utf8_name,
	          16,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_utf8_name(
	          key_name_entry,
	          utf8_name,
	          2,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-16 name size and name
	 */
	result = libcreg_key_name_entry_get_utf16_name_size(
	          key_name_entry,
	          &string_size,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "string_size",
	 string_size,
	 (size_t) 9 );

	result = libcreg_key_name_entry_get_utf16_name(
	          key_name_entry,
	          utf16_name,
	          16,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_name[ 0 ]",
	 utf16_name[ 0 ],
	 (uint16_t) 'S' );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_name[ 8 ]",
	 utf16_name[ 8 ],
	 (uint16_t) 0 );

	/* Test UTF-16 error cases
	 */
	result = libcreg_key_name_entry_get_utf16_name_size(
	          NULL,
	          &string_size,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_utf16_name_size(
	          key_name_entry,
	          NULL,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_utf16_name(
	          NULL,
	          utf16_name,
	          16,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_get_utf16_name(
	          key_name_entry,
	          utf16_name,
	          2,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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

/* Tests the libcreg_key_name_entry_get_number_of_entries function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_get_number_of_entries(
     libcreg_key_name_entry_t *key_name_entry )
{
	libcerror_error_t *error = NULL;
	int number_of_entries    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	result = libcreg_key_name_entry_get_number_of_entries(
	          key_name_entry,
	          &number_of_entries,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_entries",
	 number_of_entries,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_key_name_entry_get_number_of_entries(
	          NULL,
	          &number_of_entries,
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

	result = libcreg_key_name_entry_get_number_of_entries(
	          key_name_entry,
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

/* Tests the libcreg_key_name_entry_get_entry_by_index function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_get_entry_by_index(
     libcreg_key_name_entry_t *key_name_entry )
{
	libcerror_error_t *error           = NULL;
	libcreg_value_entry_t *value_entry = NULL;
	int result                         = 0;

	/* Test regular cases (entry is owned by key_name_entry->entries_array)
	 */
	result = libcreg_key_name_entry_get_entry_by_index(
	          key_name_entry,
	          0,
	          &value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "value_entry",
	 value_entry );

	value_entry = NULL;

	/* Test error cases
	 */
	result = libcreg_key_name_entry_get_entry_by_index(
	          NULL,
	          0,
	          &value_entry,
	          &error );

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

	result = libcreg_key_name_entry_get_entry_by_index(
	          key_name_entry,
	          -1,
	          &value_entry,
	          &error );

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

	result = libcreg_key_name_entry_get_entry_by_index(
	          key_name_entry,
	          0,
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

/* Tests the libcreg_key_name_entry_compare_name_with_utf8_string function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_compare_name_with_utf8_string(
     libcreg_key_name_entry_t *key_name_entry )
{
	uint8_t invalid_utf8[ 2 ]             = { 0xff, 0xff };
	libcerror_error_t *error              = NULL;
	libcreg_key_name_entry_t *empty_entry = NULL;
	int result                            = 0;

	/* Test case-insensitive match
	 */
	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0,
	          (uint8_t *) "SOFTWARE",
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test mismatch and prefix
	 */
	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0,
	          (uint8_t *) "Hardware",
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0,
	          (uint8_t *) "Soft",
	          4,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test hash mismatch and match
	 */
	key_name_entry->name_hash = 0x11223344UL;

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0x55667788UL,
	          (uint8_t *) "Software",
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0x11223344UL,
	          (uint8_t *) "Software",
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	key_name_entry->name_hash = 0;

	/* Test error cases
	 */
	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          NULL,
	          0,
	          (uint8_t *) "Software",
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_initialize(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          empty_entry,
	          0,
	          (uint8_t *) "Software",
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_free(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0,
	          NULL,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0,
	          (uint8_t *) "Software",
	          (size_t) SSIZE_MAX + 1,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0,
	          (uint8_t *) "Software",
	          8,
	          -1,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_compare_name_with_utf8_string(
	          key_name_entry,
	          0,
	          invalid_utf8,
	          2,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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
		libcreg_key_name_entry_free(
		 &empty_entry,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_name_entry_compare_name_with_utf16_string function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_name_entry_compare_name_with_utf16_string(
     libcreg_key_name_entry_t *key_name_entry )
{
	uint16_t utf16_match[ 8 ]             = { 'S', 'O', 'F', 'T', 'W', 'A', 'R', 'E' };
	uint16_t utf16_mismatch[ 8 ]          = { 'H', 'a', 'r', 'd', 'w', 'a', 'r', 'e' };
	uint16_t utf16_short[ 4 ]             = { 'S', 'o', 'f', 't' };
	uint16_t invalid_utf16[ 1 ]           = { 0xd800 };
	libcerror_error_t *error              = NULL;
	libcreg_key_name_entry_t *empty_entry = NULL;
	int result                            = 0;

	/* Test case-insensitive match
	 */
	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0,
	          utf16_match,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test mismatch and prefix
	 */
	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0,
	          utf16_mismatch,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0,
	          utf16_short,
	          4,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test hash mismatch and match
	 */
	key_name_entry->name_hash = 0x11223344UL;

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0x55667788UL,
	          utf16_match,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0x11223344UL,
	          utf16_match,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	key_name_entry->name_hash = 0;

	/* Test error cases
	 */
	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          NULL,
	          0,
	          utf16_match,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_initialize(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          empty_entry,
	          0,
	          utf16_match,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_free(
	          &empty_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0,
	          NULL,
	          8,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0,
	          utf16_match,
	          (size_t) SSIZE_MAX + 1,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0,
	          utf16_match,
	          8,
	          -1,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_name_entry_compare_name_with_utf16_string(
	          key_name_entry,
	          0,
	          invalid_utf16,
	          1,
	          LIBCREG_CODEPAGE_WINDOWS_1252,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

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
		libcreg_key_name_entry_free(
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

	libcerror_error_t *error                 = NULL;
	libcreg_key_name_entry_t *key_name_entry = NULL;
	int result                               = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_key_name_entry_initialize",
	 creg_test_key_name_entry_initialize );

	CREG_TEST_RUN(
	 "libcreg_key_name_entry_free",
	 creg_test_key_name_entry_free );

	CREG_TEST_RUN(
	 "libcreg_key_name_entry_read_data",
	 creg_test_key_name_entry_read_data );

	CREG_TEST_RUN(
	 "libcreg_key_name_entry_read_values",
	 creg_test_key_name_entry_read_values );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize test
	 */
	result = libcreg_key_name_entry_initialize(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_name_entry",
	 key_name_entry );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_name_entry_read_data(
	          key_name_entry,
	          creg_test_key_name_entry_data1,
	          56,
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
	 "libcreg_key_name_entry_get_name",
	 creg_test_key_name_entry_get_name,
	 key_name_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_name_entry_get_utf_name",
	 creg_test_key_name_entry_get_utf_name,
	 key_name_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_name_entry_get_number_of_entries",
	 creg_test_key_name_entry_get_number_of_entries,
	 key_name_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_name_entry_get_entry_by_index",
	 creg_test_key_name_entry_get_entry_by_index,
	 key_name_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_name_entry_compare_name_with_utf8_string",
	 creg_test_key_name_entry_compare_name_with_utf8_string,
	 key_name_entry );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_name_entry_compare_name_with_utf16_string",
	 creg_test_key_name_entry_compare_name_with_utf16_string,
	 key_name_entry );

	/* Clean up
	 */
	result = libcreg_key_name_entry_free(
	          &key_name_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_name_entry",
	 key_name_entry );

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
	if( key_name_entry != NULL )
	{
		libcreg_key_name_entry_free(
		 &key_name_entry,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */
}
