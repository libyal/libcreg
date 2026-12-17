/*
 * Library key type test program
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

#include "creg_test_functions.h"
#include "creg_test_libbfio.h"
#include "creg_test_libcerror.h"
#include "creg_test_libcreg.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../libcreg/libcreg_definitions.h"
#include "../libcreg/libcreg_io_handle.h"
#include "../libcreg/libcreg_key.h"
#include "../libcreg/libcreg_key_navigation.h"

#if !defined( LIBCREG_HAVE_BFIO )

LIBCREG_EXTERN \
int libcreg_file_open_file_io_handle(
     libcreg_file_t *file,
     libbfio_handle_t *file_io_handle,
     int access_flags,
     libcreg_error_t **error );

#endif /* !defined( LIBCREG_HAVE_BFIO ) */

/* Complete synthetic CREG file image (351 bytes):
 * 0x00..0x1f (32): CREG header (minor=1, major=1, data_blocks_list_offset=0xb0, num_data_blocks=1)
 * 0x20..0x3f (32): RGKN header (size=0xb0, key_hierarchy_entries_data_offset=0x20)
 * 0x40..0x5b (28): Root key (area 0x20): sub=0x3c, db=0xffff (no key_name_entry)
 * 0x5c..0x77 (28): "Software" (area 0x3c): parent=0x20, sub=0x74, next=0x58, entry=0, db=0
 * 0x78..0x93 (28): "System"   (area 0x58): parent=0x20, sub=0xffffffff, next=0xffffffff, entry=1, db=0
 * 0x94..0xaf (28): "Child"    (area 0x74): parent=0x3c, sub=0xffffffff, next=0xffffffff, entry=2, db=0
 * 0xb0..0x15e (175): RGDB data block 0:
 *   header (32)
 *   entry 0 "Software" (28 + 16 default val + 24 "StrVal" = 68 bytes)
 *   entry 1 "System" (26 bytes)
 *   entry 2 "Child" (25 bytes)
 *   entry 3 unused (20 bytes, index=0xffff) -> total block size = 32+68+26+25+20 = 171 (0xab), file = 176+171 = 347
 */
uint8_t creg_test_key_file_data[ 347 ] = {
	/* 0x00: CREG file header
	 */
	0x43, 0x52, 0x45, 0x47, 0x01, 0x00, 0x01, 0x00, 0xb0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x20: RGKN header
	 */
	0x52, 0x47, 0x4b, 0x4e, 0xb0, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x40: Root (area 0x20)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff,
	0x3c, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
	/* 0x5c: Software (area 0x3c)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
	0x74, 0x00, 0x00, 0x00, 0x58, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* 0x78: System (area 0x58)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x20, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00,
	/* 0x94: Child (area 0x74)
	 */
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3c, 0x00, 0x00, 0x00,
	0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x02, 0x00, 0x00, 0x00,
	/* 0xb0: RGDB header (size=171=0xab)
	 */
	0x52, 0x47, 0x44, 0x42, 0xab, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0xab, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	/* Key name entry 0: "Software", 2 values (default "Def\0", "StrVal" -> "Hello\0"), size=68=0x44
	 */
	0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x08, 0x00, 0x02, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65,
	/* Value 0: default (name_size=0, data="Def\0")
	 */
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x44, 0x65, 0x66, 0x00,
	/* Value 1: "StrVal" -> "Hello\0"
	 */
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
	0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00,
	/* Key name entry 1: "System", 0 values, size=26=0x1a
	 */
	0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x79, 0x73, 0x74, 0x65, 0x6d,
	/* Key name entry 2: "Child", 0 values, size=25=0x19
	 */
	0x19, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x43, 0x68, 0x69, 0x6c, 0x64,
	/* Key name entry 3: unused (index=0xffff), size=20=0x14
	 */
	0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

/* Tests the libcreg_key_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_key_free(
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

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests the libcreg_key_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_initialize(
     void )
{
	libcerror_error_t *error = NULL;
	libcreg_key_t *key       = NULL;
	int result               = 0;

#if defined( HAVE_CREG_TEST_MEMORY )
	int test_number          = 0;
#endif

	/* Test error cases
	 */
	result = libcreg_key_initialize(
	          NULL,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	key = (libcreg_key_t *) 0x12345678UL;

	result = libcreg_key_initialize(
	          &key,
	          NULL,
	          NULL,
	          NULL,
	          0,
	          &error );

	key = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test key_item_read failure (NULL key_navigation)
	 */
	result = libcreg_key_initialize(
	          &key,
	          NULL,
	          NULL,
	          NULL,
	          0x20,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

#if defined( HAVE_CREG_TEST_MEMORY )

	for( test_number = 0;
	     test_number < 3;
	     test_number++ )
	{
		/* Test libcreg_key_initialize with malloc failing
		 */
		creg_test_malloc_attempts_before_fail = test_number;

		result = libcreg_key_initialize(
		          &key,
		          NULL,
		          NULL,
		          NULL,
		          0x20,
		          &error );

		if( creg_test_malloc_attempts_before_fail != -1 )
		{
			creg_test_malloc_attempts_before_fail = -1;

			if( error != NULL )
			{
				libcerror_error_free(
				 &error );
			}
		}
		else
		{
			CREG_TEST_ASSERT_EQUAL_INT(
			 "result",
			 result,
			 -1 );

			CREG_TEST_ASSERT_IS_NULL(
			 "key",
			 key );

			CREG_TEST_ASSERT_IS_NOT_NULL(
			 "error",
			 error );

			libcerror_error_free(
			 &error );
		}
	}
	/* Test libcreg_key_initialize with memset failing
	 */
	creg_test_memset_attempts_before_fail = 0;

	result = libcreg_key_initialize(
	          &key,
	          NULL,
	          NULL,
	          NULL,
	          0x20,
	          &error );

	if( creg_test_memset_attempts_before_fail != -1 )
	{
		creg_test_memset_attempts_before_fail = -1;

		if( error != NULL )
		{
			libcerror_error_free(
			 &error );
		}
	}
	else
	{
		CREG_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 -1 );

		CREG_TEST_ASSERT_IS_NULL(
		 "key",
		 key );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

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

/* Tests all libcreg_key_* public API functions using an in-memory CREG image
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_functions(
     void )
{
	uint8_t name_buf[ 32 ];
	uint16_t utf16_buf[ 32 ];
	uint16_t utf16_software[ 8 ]  = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e' };
	uint16_t utf16_path[ 14 ]     = { 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', '\\', 'C', 'h', 'i', 'l', 'd' };
	uint16_t utf16_strval[ 6 ]    = { 'S', 't', 'r', 'V', 'a', 'l' };
	uint16_t utf16_missing[ 4 ]   = { 'N', 'o', 'p', 'e' };

	libbfio_handle_t *file_io_handle     = NULL;
	libcerror_error_t *error             = NULL;
	libcreg_file_t *file                 = NULL;
	libcreg_key_t *root_key              = NULL;
	libcreg_key_t *sub_key               = NULL;
	libcreg_key_t *child_key             = NULL;
	libcreg_value_t *value               = NULL;
	off64_t offset                       = 0;
	size_t size                          = 0;
	int count                            = 0;
	int result                           = 0;

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
	libcreg_internal_key_t *internal_key = NULL;
	libcreg_io_handle_t *saved_io        = NULL;
	libcreg_key_item_t *saved_item       = NULL;
#if defined( HAVE_LIBCREG_MULTI_THREAD_SUPPORT )
	libcthreads_read_write_lock_t *saved_lock = NULL;
#endif
#endif

	/* Open in-memory CREG file
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "open_bfio", creg_test_open_file_io_handle( &file_io_handle, creg_test_key_file_data, 347, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "file_init", libcreg_file_initialize( &file, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "file_open", libcreg_file_open_file_io_handle( file, file_io_handle, LIBCREG_OPEN_READ, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "get_root", libcreg_file_get_root_key( file, &root_key, &error ), 1 );

	/* --- Root key (no key_name_entry) ---
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "root is_corrupted", libcreg_key_is_corrupted( root_key, &error ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "root get_offset", libcreg_key_get_offset( root_key, &offset, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT64( "root offset", offset, (int64_t) ( 0x20 + 0xb0 + 4 ) );
	CREG_TEST_ASSERT_EQUAL_INT( "root get_name_size", libcreg_key_get_name_size( root_key, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "root name_size", size, (size_t) 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "root get_name", libcreg_key_get_name( root_key, name_buf, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root get_utf8_name_size", libcreg_key_get_utf8_name_size( root_key, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "root utf8_size", size, (size_t) 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "root get_utf8_name", libcreg_key_get_utf8_name( root_key, name_buf, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root get_utf16_name_size", libcreg_key_get_utf16_name_size( root_key, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "root utf16_size", size, (size_t) 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "root get_utf16_name", libcreg_key_get_utf16_name( root_key, utf16_buf, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root num_values", libcreg_key_get_number_of_values( root_key, &count, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root count", count, 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "root num_sub_keys", libcreg_key_get_number_of_sub_keys( root_key, &count, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "root sub_keys", count, 2 );

	/* --- Sub key by index (0 -> Software) ---
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "get_sub_key_by_index", libcreg_key_get_sub_key_by_index( root_key, 0, &sub_key, &error ), 1 );
	CREG_TEST_ASSERT_IS_NOT_NULL( "sub_key", sub_key );

	/* Name getters on named key ("Software")
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "sub name_size", libcreg_key_get_name_size( sub_key, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 8 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub name", libcreg_key_get_name( sub_key, name_buf, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "cmp", memory_compare( name_buf, "Software", 8 ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub utf8_size", libcreg_key_get_utf8_name_size( sub_key, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 9 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub utf8", libcreg_key_get_utf8_name( sub_key, name_buf, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "cmp", memory_compare( name_buf, "Software", 9 ), 0 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub utf16_size", libcreg_key_get_utf16_name_size( sub_key, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 9 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub utf16", libcreg_key_get_utf16_name( sub_key, utf16_buf, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_UINT16( "utf16[0]", utf16_buf[ 0 ], (uint16_t) 'S' );

	/* Values on "Software" (2 values: default and "StrVal")
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "num_values", libcreg_key_get_number_of_values( sub_key, &count, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "count", count, 2 );

	CREG_TEST_ASSERT_EQUAL_INT( "val_by_idx", libcreg_key_get_value_by_index( sub_key, 1, &value, &error ), 1 );
	CREG_TEST_ASSERT_IS_NOT_NULL( "value", value );
	CREG_TEST_ASSERT_EQUAL_INT( "val_free", libcreg_value_free( &value, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "val_by_utf8(default)", libcreg_key_get_value_by_utf8_name( sub_key, NULL, 0, &value, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_free", libcreg_value_free( &value, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "val_by_utf8(StrVal)", libcreg_key_get_value_by_utf8_name( sub_key, (uint8_t *) "strval", 6, &value, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_free", libcreg_value_free( &value, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "val_by_utf8(missing)", libcreg_key_get_value_by_utf8_name( sub_key, (uint8_t *) "Nope", 4, &value, &error ), 0 );
	CREG_TEST_ASSERT_IS_NULL( "value", value );

	CREG_TEST_ASSERT_EQUAL_INT( "val_by_utf16(default)", libcreg_key_get_value_by_utf16_name( sub_key, NULL, 0, &value, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_free", libcreg_value_free( &value, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "val_by_utf16(StrVal)", libcreg_key_get_value_by_utf16_name( sub_key, utf16_strval, 6, &value, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "val_free", libcreg_value_free( &value, &error ), 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "val_by_utf16(missing)", libcreg_key_get_value_by_utf16_name( sub_key, utf16_missing, 4, &value, &error ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "free sub_key", libcreg_key_free( &sub_key, &error ), 1 );

	/* --- Sub key by UTF-8 / UTF-16 name and path ---
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_name", libcreg_key_get_sub_key_by_utf8_name( root_key, (uint8_t *) "Software", 8, &sub_key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "free", libcreg_key_free( &sub_key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_name(miss)", libcreg_key_get_sub_key_by_utf8_name( root_key, (uint8_t *) "Nope", 4, &sub_key, &error ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_path", libcreg_key_get_sub_key_by_utf8_path( root_key, (uint8_t *) "Software\\Child", 14, &child_key, &error ), 1 );
	CREG_TEST_ASSERT_IS_NOT_NULL( "child_key", child_key );
	CREG_TEST_ASSERT_EQUAL_INT( "free", libcreg_key_free( &child_key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_path(miss)", libcreg_key_get_sub_key_by_utf8_path( root_key, (uint8_t *) "Software\\Nope", 13, &child_key, &error ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_name", libcreg_key_get_sub_key_by_utf16_name( root_key, utf16_software, 8, &sub_key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "free", libcreg_key_free( &sub_key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_name(miss)", libcreg_key_get_sub_key_by_utf16_name( root_key, utf16_missing, 4, &sub_key, &error ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_path", libcreg_key_get_sub_key_by_utf16_path( root_key, utf16_path, 14, &child_key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "free", libcreg_key_free( &child_key, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_path(miss)", libcreg_key_get_sub_key_by_utf16_path( root_key, utf16_missing, 4, &child_key, &error ), 0 );

	/* --- Error cases (NULL key, NULL outputs, invalid args) ---
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(NULL)", libcreg_key_is_corrupted( NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_offset(NULL)", libcreg_key_get_offset( NULL, &offset, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_offset(NULL off)", libcreg_key_get_offset( root_key, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_name_size(NULL)", libcreg_key_get_name_size( NULL, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_name_size(NULL sz)", libcreg_key_get_name_size( root_key, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_name(NULL)", libcreg_key_get_name( NULL, name_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_name(NULL buf)", libcreg_key_get_name( root_key, NULL, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name_size(NULL)", libcreg_key_get_utf8_name_size( NULL, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name_size(NULL sz)", libcreg_key_get_utf8_name_size( root_key, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name(NULL)", libcreg_key_get_utf8_name( NULL, name_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name(NULL buf)", libcreg_key_get_utf8_name( root_key, NULL, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name_size(NULL)", libcreg_key_get_utf16_name_size( NULL, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name_size(NULL sz)", libcreg_key_get_utf16_name_size( root_key, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name(NULL)", libcreg_key_get_utf16_name( NULL, utf16_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name(NULL buf)", libcreg_key_get_utf16_name( root_key, NULL, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "num_values(NULL)", libcreg_key_get_number_of_values( NULL, &count, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "num_values(NULL cnt)", libcreg_key_get_number_of_values( root_key, NULL, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(NULL)", libcreg_key_get_value_by_index( NULL, 0, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(NULL out)", libcreg_key_get_value_by_index( root_key, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	value = (libcreg_value_t *) 0x12345678UL;
	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(already set)", libcreg_key_get_value_by_index( root_key, 0, &value, &error ), -1 );
	value = NULL;
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(-1)", libcreg_key_get_value_by_index( root_key, -1, &value, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(NULL)", libcreg_key_get_value_by_utf8_name( NULL, (uint8_t *) "a", 1, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(NULL out)", libcreg_key_get_value_by_utf8_name( root_key, (uint8_t *) "a", 1, NULL, &error ), -1 );
	libcerror_error_free( &error );
	value = (libcreg_value_t *) 0x12345678UL;
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(already set)", libcreg_key_get_value_by_utf8_name( root_key, (uint8_t *) "a", 1, &value, &error ), -1 );
	value = NULL;
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(bad len)", libcreg_key_get_value_by_utf8_name( root_key, NULL, 1, &value, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(NULL)", libcreg_key_get_value_by_utf16_name( NULL, utf16_strval, 6, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(NULL out)", libcreg_key_get_value_by_utf16_name( root_key, utf16_strval, 6, NULL, &error ), -1 );
	libcerror_error_free( &error );
	value = (libcreg_value_t *) 0x12345678UL;
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(already set)", libcreg_key_get_value_by_utf16_name( root_key, utf16_strval, 6, &value, &error ), -1 );
	value = NULL;
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(bad len)", libcreg_key_get_value_by_utf16_name( root_key, NULL, 1, &value, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "num_sub(NULL)", libcreg_key_get_number_of_sub_keys( NULL, &count, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "num_sub(NULL cnt)", libcreg_key_get_number_of_sub_keys( root_key, NULL, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_idx(NULL)", libcreg_key_get_sub_key_by_index( NULL, 0, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_idx(NULL out)", libcreg_key_get_sub_key_by_index( root_key, 0, NULL, &error ), -1 );
	libcerror_error_free( &error );
	sub_key = (libcreg_key_t *) 0x12345678UL;
	CREG_TEST_ASSERT_EQUAL_INT( "sub_idx(already set)", libcreg_key_get_sub_key_by_index( root_key, 0, &sub_key, &error ), -1 );
	sub_key = NULL;
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_idx(-1)", libcreg_key_get_sub_key_by_index( root_key, -1, &sub_key, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_name(NULL)", libcreg_key_get_sub_key_by_utf8_name( NULL, (uint8_t *) "Software", 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_name(NULL str)", libcreg_key_get_sub_key_by_utf8_name( root_key, NULL, 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_name(NULL out)", libcreg_key_get_sub_key_by_utf8_name( root_key, (uint8_t *) "Software", 8, NULL, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_path(NULL)", libcreg_key_get_sub_key_by_utf8_path( NULL, (uint8_t *) "Software", 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_path(NULL str)", libcreg_key_get_sub_key_by_utf8_path( root_key, NULL, 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_name(NULL)", libcreg_key_get_sub_key_by_utf16_name( NULL, utf16_software, 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_name(NULL str)", libcreg_key_get_sub_key_by_utf16_name( root_key, NULL, 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_name(NULL out)", libcreg_key_get_sub_key_by_utf16_name( root_key, utf16_software, 8, NULL, &error ), -1 );
	libcerror_error_free( &error );

	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_path(NULL)", libcreg_key_get_sub_key_by_utf16_path( NULL, utf16_path, 14, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_path(NULL str)", libcreg_key_get_sub_key_by_utf16_path( root_key, NULL, 14, &sub_key, &error ), -1 );
	libcerror_error_free( &error );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
	/* Test missing internal io_handle / key_item error paths
	 */
	internal_key = (libcreg_internal_key_t *) root_key;
	saved_io     = internal_key->io_handle;
	saved_item   = internal_key->key_item;

	internal_key->io_handle = NULL;
	CREG_TEST_ASSERT_EQUAL_INT( "offset(no io)", libcreg_key_get_offset( root_key, &offset, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_sz(no io)", libcreg_key_get_utf8_name_size( root_key, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(no io)", libcreg_key_get_utf8_name( root_key, name_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_sz(no io)", libcreg_key_get_utf16_name_size( root_key, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(no io)", libcreg_key_get_utf16_name( root_key, utf16_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(no io)", libcreg_key_get_value_by_utf8_name( root_key, (uint8_t *) "a", 1, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(no io)", libcreg_key_get_value_by_utf16_name( root_key, utf16_strval, 6, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_name(no io)", libcreg_key_get_sub_key_by_utf8_name( root_key, (uint8_t *) "Software", 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_path(no io)", libcreg_key_get_sub_key_by_utf8_path( root_key, (uint8_t *) "Software", 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_name(no io)", libcreg_key_get_sub_key_by_utf16_name( root_key, utf16_software, 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_path(no io)", libcreg_key_get_sub_key_by_utf16_path( root_key, utf16_path, 14, &sub_key, &error ), -1 );
	libcerror_error_free( &error );

	internal_key->io_handle = saved_io;
	internal_key->key_item  = NULL;
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(no item)", libcreg_key_is_corrupted( root_key, &error ), -1 );
	libcerror_error_free( &error );
	internal_key->key_item  = saved_item;

#if defined( HAVE_LIBCREG_MULTI_THREAD_SUPPORT )
	/* Test read/write lock grab failure paths across libcreg_key functions
	 */
	saved_lock                    = internal_key->read_write_lock;
	internal_key->read_write_lock = NULL;

	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(lock)", libcreg_key_is_corrupted( root_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "offset(lock)", libcreg_key_get_offset( root_key, &offset, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "name_sz(lock)", libcreg_key_get_name_size( root_key, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "name(lock)", libcreg_key_get_name( root_key, name_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_sz(lock)", libcreg_key_get_utf8_name_size( root_key, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(lock)", libcreg_key_get_utf8_name( root_key, name_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_sz(lock)", libcreg_key_get_utf16_name_size( root_key, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(lock)", libcreg_key_get_utf16_name( root_key, utf16_buf, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "num_vals(lock)", libcreg_key_get_number_of_values( root_key, &count, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_idx(lock)", libcreg_key_get_value_by_index( root_key, 0, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf8(lock)", libcreg_key_get_value_by_utf8_name( root_key, (uint8_t *) "a", 1, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "val_utf16(lock)", libcreg_key_get_value_by_utf16_name( root_key, utf16_strval, 6, &value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "num_sub(lock)", libcreg_key_get_number_of_sub_keys( root_key, &count, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_idx(lock)", libcreg_key_get_sub_key_by_index( root_key, 0, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8(lock)", libcreg_key_get_sub_key_by_utf8_name( root_key, (uint8_t *) "Software", 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf8_p(lock)", libcreg_key_get_sub_key_by_utf8_path( root_key, (uint8_t *) "Software", 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16(lock)", libcreg_key_get_sub_key_by_utf16_name( root_key, utf16_software, 8, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "sub_utf16_p(lock)", libcreg_key_get_sub_key_by_utf16_path( root_key, utf16_path, 14, &sub_key, &error ), -1 );
	libcerror_error_free( &error );

	internal_key->read_write_lock = saved_lock;
#endif /* defined( HAVE_LIBCREG_MULTI_THREAD_SUPPORT ) */

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test sub_key and value initialization malloc failures inside libcreg_key getters
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "get_sub_key_by_index", libcreg_key_get_sub_key_by_index( root_key, 0, &sub_key, &error ), 1 );

	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_get_value_by_index(
	     sub_key,
	     0,
	     &value,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	if( value != NULL )
	{
		libcreg_value_free(
		 &value,
		 NULL );
	}
	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_get_value_by_utf8_name(
	     sub_key,
	     (uint8_t *) "StrVal",
	     6,
	     &value,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	if( value != NULL )
	{
		libcreg_value_free(
		 &value,
		 NULL );
	}
	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_get_value_by_utf16_name(
	     sub_key,
	     utf16_strval,
	     6,
	     &value,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	if( value != NULL )
	{
		libcreg_value_free(
		 &value,
		 NULL );
	}
	libcreg_key_free(
	 &sub_key,
	 NULL );

	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_get_sub_key_by_index(
	     root_key,
	     0,
	     &sub_key,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	if( sub_key != NULL )
	{
		libcreg_key_free(
		 &sub_key,
		 NULL );
	}
	creg_test_malloc_attempts_before_fail = 12;

	if( libcreg_key_get_sub_key_by_utf8_name(
	     root_key,
	     (uint8_t *) "Software",
	     8,
	     &sub_key,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	if( sub_key != NULL )
	{
		libcreg_key_free(
		 &sub_key,
		 NULL );
	}
	creg_test_malloc_attempts_before_fail = 12;

	if( libcreg_key_get_sub_key_by_utf16_name(
	     root_key,
	     utf16_software,
	     8,
	     &sub_key,
	     &error ) == -1 )
	{
		libcerror_error_free(
		 &error );
	}
	creg_test_malloc_attempts_before_fail = -1;

	if( sub_key != NULL )
	{
		libcreg_key_free(
		 &sub_key,
		 NULL );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	/* Clean up
	 */
	result = libcreg_key_free( &root_key, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "free root_key", result, 1 );
	result = libcreg_file_close( file, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "file_close", result, 0 );
	result = libcreg_file_free( &file, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "file_free", result, 1 );
	result = creg_test_close_file_io_handle( &file_io_handle, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "close_bfio", result, 0 );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( value != NULL )
	{
		libcreg_value_free( &value, NULL );
	}
	if( child_key != NULL )
	{
		libcreg_key_free( &child_key, NULL );
	}
	if( sub_key != NULL )
	{
		libcreg_key_free( &sub_key, NULL );
	}
	if( root_key != NULL )
	{
		libcreg_key_free( &root_key, NULL );
	}
	if( file != NULL )
	{
		libcreg_file_free( &file, NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free( &file_io_handle, NULL );
	}
	return( 0 );
}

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
	 "libcreg_key_initialize",
	 creg_test_key_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	CREG_TEST_RUN(
	 "libcreg_key_free",
	 creg_test_key_free );

	CREG_TEST_RUN(
	 "libcreg_key_functions",
	 creg_test_key_functions );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
