/*
 * Library io_handle type test program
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

#include "../libcreg/libcreg_io_handle.h"
#include "../libcreg/libcreg_key_hierarchy_entry.h"
#include "../libcreg/libcreg_libfcache.h"
#include "../libcreg/libcreg_libfdata.h"

/* Valid CREG file header (32 bytes): minor=1, major=1, data_blocks_list_offset=0xb0, num_data_blocks=1
 */
uint8_t creg_test_io_handle_file_header_data[ 32 ] = {
	0x43, 0x52, 0x45, 0x47, 0x01, 0x00, 0x01, 0x00, 0xb0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* Invalid signature file header (32 bytes)
 */
uint8_t creg_test_io_handle_invalid_header_data[ 32 ] = {
	0x58, 0x58, 0x58, 0x58, 0x01, 0x00, 0x01, 0x00, 0xb0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* 64 bytes padding + 28 bytes key hierarchy entry at offset 0x40
 */
uint8_t creg_test_io_handle_khe_buffer[ 92 ] = {
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x78, 0x56, 0x34, 0x12, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x3c, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests the libcreg_io_handle_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_io_handle_initialize(
     void )
{
	libcerror_error_t *error        = NULL;
	libcreg_io_handle_t *io_handle  = NULL;
	int result                      = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int number_of_malloc_fail_tests = 1;
	int number_of_memset_fail_tests = 1;
	int test_number                 = 0;
#endif

	/* Test regular cases
	 */
	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_io_handle_free(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libcreg_io_handle_initialize(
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

	io_handle = (libcreg_io_handle_t *) 0x12345678UL;

	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	io_handle = NULL;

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
		/* Test libcreg_io_handle_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_io_handle_initialize(
		          &io_handle,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libcreg_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
		/* Test libcreg_io_handle_initialize with memset failing
		 */
		creg_test_memset_attempts_before_fail = test_number;

		result = libcreg_io_handle_initialize(
		          &io_handle,
		          &error );

		if( creg_test_memset_attempts_before_fail != -1 )
		{
			creg_test_memset_attempts_before_fail = -1;

			if( io_handle != NULL )
			{
				libcreg_io_handle_free(
				 &io_handle,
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
			 "io_handle",
			 io_handle );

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
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_io_handle_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_io_handle_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_io_handle_free(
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

/* Tests the libcreg_io_handle_clear function
 * Returns 1 if successful or 0 if not
 */
int creg_test_io_handle_clear(
     void )
{
	libcerror_error_t *error       = NULL;
	libcreg_io_handle_t *io_handle = NULL;
	int result                     = 0;

	/* Initialize test
	 */
	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "io_handle",
	 io_handle );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test regular cases
	 */
	result = libcreg_io_handle_clear(
	          io_handle,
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
	result = libcreg_io_handle_clear(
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

#if defined( HAVE_CREG_TEST_MEMORY )

	/* Test libcreg_io_handle_clear with memset failing
	 */
	creg_test_memset_attempts_before_fail = 0;

	result = libcreg_io_handle_clear(
	          io_handle,
	          &error );

	if( creg_test_memset_attempts_before_fail != -1 )
	{
		creg_test_memset_attempts_before_fail = -1;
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

	CREG_TEST_ASSERT_IS_NULL(
	 "io_handle",
	 io_handle );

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
	if( io_handle != NULL )
	{
		libcreg_io_handle_free(
		 &io_handle,
		 NULL );
	}
	return( 0 );
}

/* Tests the libcreg_io_handle_read_file_header function
 * Returns 1 if successful or 0 if not
 */
int creg_test_io_handle_read_file_header(
     void )
{
	libbfio_handle_t *file_io_handle = NULL;
	libcerror_error_t *error         = NULL;
	libcreg_io_handle_t *io_handle   = NULL;
	uint16_t number_of_data_blocks   = 0;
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
	          creg_test_io_handle_file_header_data,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case
	 */
	result = libcreg_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
	          &number_of_data_blocks,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "io_handle->minor_version",
	 io_handle->minor_version,
	 (uint16_t) 1 );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "io_handle->major_version",
	 io_handle->major_version,
	 (uint16_t) 1 );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "io_handle->data_blocks_list_offset",
	 io_handle->data_blocks_list_offset,
	 (uint32_t) 0xb0 );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "number_of_data_blocks",
	 number_of_data_blocks,
	 (uint16_t) 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

#if defined( HAVE_DEBUG_OUTPUT )
	/* Test regular case with verbose output enabled
	 */
	libcreg_notify_set_verbose(
	 1 );

	result = libcreg_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
	          &number_of_data_blocks,
	          &error );

	libcreg_notify_set_verbose(
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

	/* Test error cases
	 */
	result = libcreg_io_handle_read_file_header(
	          NULL,
	          file_io_handle,
	          &number_of_data_blocks,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_io_handle_read_file_header(
	          io_handle,
	          NULL,
	          &number_of_data_blocks,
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

	/* Test invalid signature
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_io_handle_invalid_header_data,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
	          &number_of_data_blocks,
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

	/* Test truncated file header
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_io_handle_file_header_data,
	          8,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libcreg_io_handle_read_file_header(
	          io_handle,
	          file_io_handle,
	          &number_of_data_blocks,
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

/* Tests the libcreg_io_handle_read_key_hierarchy_entry function
 * Returns 1 if successful or 0 if not
 */
int creg_test_io_handle_read_key_hierarchy_entry(
     void )
{
	libbfio_handle_t *file_io_handle                   = NULL;
	libcerror_error_t *error                           = NULL;
	libcreg_key_hierarchy_entry_t *key_hierarchy_entry = NULL;
	libfcache_cache_t *cache                           = NULL;
	libfdata_area_t *area                              = NULL;
	int entry_index                                    = 0;
	int result                                         = 0;

	/* Initialize test
	 */
	result = creg_test_open_file_io_handle(
	          &file_io_handle,
	          creg_test_io_handle_khe_buffer,
	          92,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_area_initialize(
	          &area,
	          28,
	          NULL,
	          NULL,
	          NULL,
	          (int (*)(intptr_t *, intptr_t *, libfdata_area_t *, libfdata_cache_t *, off64_t, int, off64_t, size64_t, uint32_t, uint8_t, libcerror_error_t **)) &libcreg_io_handle_read_key_hierarchy_entry,
	          NULL,
	          LIBFDATA_DATA_HANDLE_FLAG_NON_MANAGED,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_area_append_segment(
	          area,
	          &entry_index,
	          0,
	          0x20,
	          0x3c,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfcache_cache_initialize(
	          &cache,
	          16,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test regular case via libfdata_area callback
	 */
	result = libfdata_area_get_element_value_at_offset(
	          area,
	          (intptr_t *) file_io_handle,
	          (libfdata_cache_t *) cache,
	          0x20,
	          (intptr_t **) &key_hierarchy_entry,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "key_hierarchy_entry",
	 key_hierarchy_entry );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "key_hierarchy_entry->name_hash",
	 key_hierarchy_entry->name_hash,
	 (uint32_t) 0x12345678UL );

#if defined( HAVE_DEBUG_OUTPUT )
	/* Test regular case with verbose output enabled
	 */
	libcreg_notify_set_verbose(
	 1 );

	result = libcreg_io_handle_read_key_hierarchy_entry(
	          NULL,
	          file_io_handle,
	          area,
	          (libfdata_cache_t *) cache,
	          0x20,
	          0,
	          0x40,
	          28,
	          0,
	          0,
	          &error );

	libcreg_notify_set_verbose(
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test libcreg_io_handle_read_key_hierarchy_entry with malloc failing
	 */
	creg_test_malloc_attempts_before_fail = 0;

	result = libcreg_io_handle_read_key_hierarchy_entry(
	          NULL,
	          file_io_handle,
	          area,
	          (libfdata_cache_t *) cache,
	          0x20,
	          0,
	          0x40,
	          28,
	          0,
	          0,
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
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	/* Test set_element_value_at_offset failure with NULL cache
	 */
	result = libcreg_io_handle_read_key_hierarchy_entry(
	          NULL,
	          file_io_handle,
	          area,
	          NULL,
	          0x20,
	          0,
	          0x40,
	          28,
	          0,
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

	/* Test direct error cases
	 */
	result = libcreg_io_handle_read_key_hierarchy_entry(
	          NULL,
	          file_io_handle,
	          area,
	          (libfdata_cache_t *) cache,
	          0x20,
	          0,
	          0x40,
	          (size64_t) SSIZE_MAX + 1,
	          0,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_io_handle_read_key_hierarchy_entry(
	          NULL,
	          file_io_handle,
	          area,
	          (libfdata_cache_t *) cache,
	          0x20,
	          0,
	          0x40,
	          16,
	          0,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_io_handle_read_key_hierarchy_entry(
	          NULL,
	          NULL,
	          area,
	          (libfdata_cache_t *) cache,
	          0x20,
	          0,
	          0x40,
	          28,
	          0,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_io_handle_read_key_hierarchy_entry(
	          NULL,
	          file_io_handle,
	          NULL,
	          (libfdata_cache_t *) cache,
	          0x20,
	          0,
	          0x40,
	          28,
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
	result = libfcache_cache_free(
	          &cache,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = libfdata_area_free(
	          &area,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_close_file_io_handle(
	          &file_io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	if( cache != NULL )
	{
		libfcache_cache_free(
		 &cache,
		 NULL );
	}
	if( area != NULL )
	{
		libfdata_area_free(
		 &area,
		 NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free(
		 &file_io_handle,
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
	CREG_TEST_UNREFERENCED_PARAMETER( argc )
	CREG_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_io_handle_initialize",
	 creg_test_io_handle_initialize );

	CREG_TEST_RUN(
	 "libcreg_io_handle_free",
	 creg_test_io_handle_free );

	CREG_TEST_RUN(
	 "libcreg_io_handle_clear",
	 creg_test_io_handle_clear );

	CREG_TEST_RUN(
	 "libcreg_io_handle_read_file_header",
	 creg_test_io_handle_read_file_header );

	CREG_TEST_RUN(
	 "libcreg_io_handle_read_key_hierarchy_entry",
	 creg_test_io_handle_read_key_hierarchy_entry );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
