/*
 * Library key_navigation type test program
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
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_functions.h"
#include "creg_test_libbfio.h"
#include "creg_test_libcerror.h"
#include "creg_test_libcreg.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../libcreg/libcreg_data_block.h"
#include "../libcreg/libcreg_io_handle.h"
#include "../libcreg/libcreg_key_hierarchy_entry.h"
#include "../libcreg/libcreg_key_navigation.h"
#include "../libcreg/libcreg_libfcache.h"
#include "../libcreg/libcreg_libfdata.h"

/* Minimal valid CREG file image (204 bytes):
 * 0x00..0x1f (32): CREG file header (data_blocks_list_offset=0x78, num_data_blocks=2)
 * 0x20..0x3f (32): RGKN header (size=0x78=120 -> data_size=88, key_hierarchy_entries_data_offset=0x20)
 * 0x40..0x5b (28): Key hierarchy entry 0 (area offset 0x20)
 * 0x5c..0x77 (28): Key hierarchy entry 1 (area offset 0x3c)
 * 0x78..0xb3 (60): RGDB data block 0 (32 header + 28 entry "Software")
 * 0xb4..0xeb (56): RGDB data block 1 (32 header + 24? no 26 entry "System" -> 58 bytes -> total 238)
 */
uint8_t creg_test_key_navigation_file_data[ 238 ] = {
	/* 0x00: CREG file header
	 */
	0x43, 0x52, 0x45, 0x47, 0x01, 0x00, 0x01, 0x00, 0x78, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x20: RGKN header (size=120=0x78, key_hierarchy_entries_data_offset=0x20)
	 */
	0x52, 0x47, 0x4b, 0x4e, 0x78, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x40: KHE 0 (root, area offset 0x20)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x3c, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	/* 0x5c: KHE 1 (subkey, area offset 0x3c)
	 */
	0x00, 0x00, 0x00, 0x00, 0x11, 0x22, 0x33, 0x44, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00,
	/* 0x78: RGDB data block 0 (size=60=0x3c)
	 */
	0x52, 0x47, 0x44, 0x42, 0x3c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x3c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x1c, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1c, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65,
	/* 0xb4: RGDB data block 1 (size=58=0x3a)
	 */
	0x52, 0x47, 0x44, 0x42, 0x3a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00,
	0x3a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x1a, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x79, 0x73, 0x74, 0x65, 0x6d };

/* Non-RGKN header (32 bytes)
 */
uint8_t creg_test_key_navigation_invalid_sig[ 32 ] = {
	0x58, 0x58, 0x58, 0x58, 0x40, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* RGKN header with size < 32
 */
uint8_t creg_test_key_navigation_small_size[ 32 ] = {
	0x52, 0x47, 0x4b, 0x4e, 0x10, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Data block with size == 0
 */
uint8_t creg_test_key_navigation_zero_block[ 32 ] = {
	0x52, 0x47, 0x44, 0x42, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Valid RGDB block 0 (32 bytes) followed by non-RGDB block 1 (32 bytes)
 */
uint8_t creg_test_key_navigation_missing_second_block[ 64 ] = {
	0x52, 0x47, 0x44, 0x42, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x58, 0x58, 0x58, 0x58, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests the libcreg_key_navigation_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_initialize(
     void )
{
	libcerror_error_t *error                 = NULL;
	libcreg_io_handle_t *io_handle           = NULL;
	libcreg_key_navigation_t *key_navigation = NULL;
	int result                               = 0;

	/* Initialize test
	 */
	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular cases
	 */
	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_navigation",
	 key_navigation );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_key_navigation_free(
	          &key_navigation,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "key_navigation",
	 key_navigation );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_key_navigation_initialize(
	          NULL,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	key_navigation = (libcreg_key_navigation_t *) 0x12345678UL;

	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	key_navigation = NULL;

#if defined( HAVE_CREG_TEST_MEMORY )

	/* Test libcreg_key_navigation_initialize with malloc failing
	 */
	creg_test_malloc_attempts_before_fail = 0;

	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	if( creg_test_malloc_attempts_before_fail != -1 )
	{
		creg_test_malloc_attempts_before_fail = -1;

		if( key_navigation != NULL )
		{
			libcreg_key_navigation_free(
			 &key_navigation,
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
		 "key_navigation",
		 key_navigation );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	/* Test libcreg_key_navigation_initialize with memset failing
	 */
	creg_test_memset_attempts_before_fail = 0;

	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	if( creg_test_memset_attempts_before_fail != -1 )
	{
		creg_test_memset_attempts_before_fail = -1;

		if( key_navigation != NULL )
		{
			libcreg_key_navigation_free(
			 &key_navigation,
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
		 "key_navigation",
		 key_navigation );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Clean up
	 */
	result = libcreg_io_handle_free(
	          &io_handle,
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
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free(
		 &key_navigation,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_navigation_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_key_navigation_free(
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

/* Tests the libcreg_key_navigation_read_file_io_handle function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_read_file_io_handle(
     void )
{
	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libcreg_io_handle_t *io_handle           = NULL;
	libcreg_key_navigation_t *key_navigation = NULL;
	int result                               = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int test_number                          = 0;
#endif

	/* Initialize test
	 */
	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case (seek to 0x20 where RGKN starts)
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_file_data,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libbfio_handle_seek_offset(
	 file_io_handle,
	 0x20,
	 SEEK_SET,
	 &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	result = libcreg_key_navigation_read_file_io_handle(
	          key_navigation,
	          file_io_handle,
	          &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already-set error case
	 */
	result = libcreg_key_navigation_read_file_io_handle(
	          key_navigation,
	          file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_key_navigation_free(
	          &key_navigation,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 8;
	     test_number++ )
	{
		/* Test libcreg_key_navigation_read_file_io_handle with malloc failing
		 */
		result = libcreg_key_navigation_initialize(
		          &key_navigation,
		          io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		result = creg_test_open_file_io_handle(
		          &file_io_handle,
		          creg_test_key_navigation_file_data,
		          238,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		libbfio_handle_seek_offset(
		 file_io_handle,
		 0x20,
		 SEEK_SET,
		 &error );

		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_key_navigation_read_file_io_handle(
		          key_navigation,
		          file_io_handle,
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
		result = creg_test_close_file_io_handle(
		          &file_io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 0 );

		result = libcreg_key_navigation_free(
		          &key_navigation,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test non-RGKN signature (returns 0)
	 */
	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_invalid_sig,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_read_file_io_handle(
	          key_navigation,
	          file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test RGKN with size < 32
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_small_size,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_read_file_io_handle(
	          key_navigation,
	          file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libcreg_key_navigation_read_file_io_handle(
	          NULL,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_navigation_read_file_io_handle(
	          key_navigation,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = libcreg_key_navigation_free(
	          &key_navigation,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_io_handle_free(
	          &io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free(
		 &key_navigation,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_navigation_read_data_blocks function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_read_data_blocks(
     void )
{
	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libcreg_io_handle_t *io_handle           = NULL;
	libcreg_key_navigation_t *key_navigation = NULL;
	int result                               = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int test_number                          = 0;
#endif

	/* Initialize test
	 */
	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case (2 data blocks)
	 */
	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_file_data,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          0x78,
	          238,
	          &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test already-set error case
	 */
	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          0x78,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_navigation_free(
	          &key_navigation,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 10;
	     test_number++ )
	{
		/* Test libcreg_key_navigation_read_data_blocks with malloc failing
		 */
		result = libcreg_key_navigation_initialize(
		          &key_navigation,
		          io_handle,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_key_navigation_read_data_blocks(
		          key_navigation,
		          file_io_handle,
		          0x78,
		          238,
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
		result = libcreg_key_navigation_free(
		          &key_navigation,
		          &error );

		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test error cases: NULL key_navigation, missing io_handle, file_offset < 0
	 */
	result = libcreg_key_navigation_read_data_blocks(
	          NULL,
	          file_io_handle,
	          0x78,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          0x78,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	key_navigation->io_handle = io_handle;

	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          -1,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test truncated RGDB header inside read_data_blocks (read_header returns -1)
	 */
	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          230,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test non-RGDB at block 0 (returns 0)
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_invalid_sig,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          0,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_key_navigation_free(
	          &key_navigation,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test block with size == 0 (returns -1)
	 */
	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_zero_block,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          0,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test non-RGDB at block 1 (returns -1)
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_missing_second_block,
	          64,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          0,
	          64,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Clean up
	 */
	result = libcreg_key_navigation_free(
	          &key_navigation,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_io_handle_free(
	          &io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free(
		 &key_navigation,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_key_navigation_get_key_hierarchy_entry_at_offset function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_get_key_hierarchy_entry_at_offset(
     libcreg_key_navigation_t *key_navigation,
     libbfio_handle_t *file_io_handle )
{
	libcerror_error_t *error                           = NULL;
	libcreg_key_hierarchy_entry_t *key_hierarchy_entry = NULL;
	int result                                         = 0;

	/* Test regular cases
	 */
	result = libcreg_key_navigation_get_key_hierarchy_entry_at_offset(
	          key_navigation,
	          file_io_handle,
	          0x20,
	          &key_hierarchy_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_hierarchy_entry",
	 key_hierarchy_entry );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "key_hierarchy_entry->sub_key_offset",
	 key_hierarchy_entry->sub_key_offset,
	 (uint32_t) 0x3c );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_key_navigation_get_key_hierarchy_entry_at_offset(
	          NULL,
	          file_io_handle,
	          0x20,
	          &key_hierarchy_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_navigation_get_key_hierarchy_entry_at_offset(
	          key_navigation,
	          file_io_handle,
	          0x1000,
	          &key_hierarchy_entry,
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

/* Tests the libcreg_key_navigation_get_number_of_data_blocks function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_get_number_of_data_blocks(
     libcreg_key_navigation_t *key_navigation )
{
	libcerror_error_t *error  = NULL;
	int number_of_data_blocks = 0;
	int result                = 0;

	/* Test regular cases
	 */
	result = libcreg_key_navigation_get_number_of_data_blocks(
	          key_navigation,
	          &number_of_data_blocks,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_data_blocks",
	 number_of_data_blocks,
	 2 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_key_navigation_get_number_of_data_blocks(
	          NULL,
	          &number_of_data_blocks,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_navigation_get_number_of_data_blocks(
	          key_navigation,
	          NULL,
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

/* Tests the libcreg_key_navigation_get_data_block_at_index function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_get_data_block_at_index(
     libcreg_key_navigation_t *key_navigation,
     libbfio_handle_t *file_io_handle )
{
	libcerror_error_t *error         = NULL;
	libcreg_data_block_t *data_block = NULL;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libcreg_key_navigation_get_data_block_at_index(
	          key_navigation,
	          file_io_handle,
	          0,
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "data_block",
	 data_block );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	data_block = NULL;

	result = libcreg_key_navigation_get_data_block_at_index(
	          key_navigation,
	          file_io_handle,
	          1,
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "data_block",
	 data_block );

	/* Test error cases
	 */
	result = libcreg_key_navigation_get_data_block_at_index(
	          NULL,
	          file_io_handle,
	          0,
	          &data_block,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_key_navigation_get_data_block_at_index(
	          key_navigation,
	          file_io_handle,
	          -1,
	          &data_block,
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

/* Tests error paths of libcreg_key_navigation_read_data_block_element_data
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_navigation_read_data_block_element_data(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_io_handle_t *io_handle   = NULL;
	int result                       = 0;

	/* Initialize test
	 */
	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_file_data,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test NULL io_handle
	 */
	result = libcreg_key_navigation_read_data_block_element_data(
	          NULL,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0x78,
	          60,
	          0,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test bad header (offset 0 has "CREG", not "RGDB")
	 */
	result = libcreg_key_navigation_read_data_block_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0,
	          60,
	          0,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test mismatched data_range_size
	 */
	result = libcreg_key_navigation_read_data_block_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0x78,
	          99,
	          0,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test NULL list_element when setting element value
	 */
	result = libcreg_key_navigation_read_data_block_element_data(
	          io_handle,
	          file_io_handle,
	          NULL,
	          NULL,
	          0,
	          0x78,
	          60,
	          0,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Clean up
	 */
	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_io_handle_free(
	          &io_handle,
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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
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

	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libcreg_io_handle_t *io_handle           = NULL;
	libcreg_key_navigation_t *key_navigation = NULL;
	int result                               = 0;

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_key_navigation_initialize",
	 creg_test_key_navigation_initialize );

	CREG_TEST_RUN(
	 "libcreg_key_navigation_free",
	 creg_test_key_navigation_free );

	CREG_TEST_RUN(
	 "libcreg_key_navigation_read_file_io_handle",
	 creg_test_key_navigation_read_file_io_handle );

	CREG_TEST_RUN(
	 "libcreg_key_navigation_read_data_blocks",
	 creg_test_key_navigation_read_data_blocks );

#if !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 )

	/* Initialize test
	 */
	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_key_navigation_initialize(
	          &key_navigation,
	          io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_key_navigation_file_data,
	          238,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	libbfio_handle_seek_offset(
	 file_io_handle,
	 0x20,
	 SEEK_SET,
	 &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	result = libcreg_key_navigation_read_file_io_handle(
	          key_navigation,
	          file_io_handle,
	          &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 1 );
#endif
	result = libcreg_key_navigation_read_data_blocks(
	          key_navigation,
	          file_io_handle,
	          0x78,
	          238,
	          &error );

#if defined( HAVE_DEBUG_OUTPUT )
	libcreg_notify_set_verbose(
	 0 );
#endif
	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_navigation_get_key_hierarchy_entry_at_offset",
	 creg_test_key_navigation_get_key_hierarchy_entry_at_offset,
	 key_navigation,
	 file_io_handle );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_navigation_get_number_of_data_blocks",
	 creg_test_key_navigation_get_number_of_data_blocks,
	 key_navigation );

	CREG_TEST_RUN_WITH_ARGS(
	 "libcreg_key_navigation_get_data_block_at_index",
	 creg_test_key_navigation_get_data_block_at_index,
	 key_navigation,
	 file_io_handle );

	/* Clean up
	 */
	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_key_navigation_free(
	          &key_navigation,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_io_handle_free(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	CREG_TEST_RUN(
	 "libcreg_key_navigation_read_data_block_element_data",
	 creg_test_key_navigation_read_data_block_element_data );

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
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
		 NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free(
		 &key_navigation,
		 NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
#endif /* !defined( __BORLANDC__ ) || ( __BORLANDC__ >= 0x0560 ) */

	return( EXIT_FAILURE );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */
}
