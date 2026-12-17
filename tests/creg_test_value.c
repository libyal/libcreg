/*
 * Library value type test program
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
#include "../libcreg/libcreg_io_handle.h"
#include "../libcreg/libcreg_value.h"
#include "../libcreg/libcreg_value_entry.h"

/* String value entry: type=REG_SZ (1), name="StrVal" (6), data="Hello\0" (6)
 */
uint8_t creg_test_value_string_data[ 24 ] = {
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
	0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00 };

/* Default unnamed string value with empty data: type=REG_SZ (1), name_size=0, data_size=0
 */
uint8_t creg_test_value_default_data[ 12 ] = {
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };

/* 32-bit LE integer: type=4, name="DwLE" (4), data=0x12345678
 */
uint8_t creg_test_value_32bit_le_data[ 20 ] = {
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x04, 0x00,
	0x44, 0x77, 0x4c, 0x45, 0x78, 0x56, 0x34, 0x12 };

/* 32-bit BE integer with extra trailing bytes (6 bytes -> triggers corrupted flag & truncation to 4)
 */
uint8_t creg_test_value_32bit_be_over_data[ 22 ] = {
	0x05, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x06, 0x00,
	0x44, 0x77, 0x42, 0x45, 0x12, 0x34, 0x56, 0x78, 0xaa, 0xbb };

/* 32-bit LE integer with too few bytes (2 bytes -> corrupted & fails)
 */
uint8_t creg_test_value_32bit_short_data[ 18 ] = {
	0x04, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x02, 0x00,
	0x44, 0x77, 0x53, 0x68, 0x78, 0x56 };

/* 64-bit LE integer: type=11, name="QwLE" (4), data=0x0123456789abcdef
 */
uint8_t creg_test_value_64bit_le_data[ 24 ] = {
	0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x08, 0x00,
	0x51, 0x77, 0x4c, 0x45, 0xef, 0xcd, 0xab, 0x89, 0x67, 0x45, 0x23, 0x01 };

/* 64-bit LE integer with 10 bytes (triggers corrupted flag & truncation to 8)
 */
uint8_t creg_test_value_64bit_over_data[ 26 ] = {
	0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x0a, 0x00,
	0x51, 0x77, 0x4f, 0x76, 0xef, 0xcd, 0xab, 0x89, 0x67, 0x45, 0x23, 0x01, 0xaa, 0xbb };

/* 64-bit LE integer with 4 bytes (corrupted & fails)
 */
uint8_t creg_test_value_64bit_short_data[ 20 ] = {
	0x0b, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x04, 0x00,
	0x51, 0x77, 0x53, 0x68, 0xef, 0xcd, 0xab, 0x89 };

/* Binary value: type=3, name="BinV" (4), data={0xde, 0xad, 0xbe, 0xef}
 */
uint8_t creg_test_value_binary_data[ 20 ] = {
	0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00, 0x04, 0x00,
	0x42, 0x69, 0x6e, 0x56, 0xde, 0xad, 0xbe, 0xef };

/* Tests the libcreg_value_free function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_free(
     void )
{
	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test error cases
	 */
	result = libcreg_value_free(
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

/* Helper to create a value_entry and libcreg_value_t from raw value entry bytes
 */
static int creg_test_value_create_from_data(
            libcreg_io_handle_t *io_handle,
            const uint8_t *data,
            size_t data_size,
            libcreg_value_entry_t **value_entry,
            libcreg_value_t **value,
            libcerror_error_t **error )
{
	if( libcreg_value_entry_initialize(
	     value_entry,
	     error ) != 1 )
	{
		return( -1 );
	}
	( *value_entry )->offset = 0x1234;

	if( libcreg_value_entry_read_data(
	     *value_entry,
	     data,
	     data_size,
	     LIBCREG_CODEPAGE_WINDOWS_1252,
	     error ) != 1 )
	{
		libcreg_value_entry_free(
		 value_entry,
		 NULL );
		return( -1 );
	}
	if( libcreg_value_initialize(
	     value,
	     io_handle,
	     *value_entry,
	     error ) != 1 )
	{
		libcreg_value_entry_free(
		 value_entry,
		 NULL );
		return( -1 );
	}
	return( 1 );
}

/* Tests the libcreg_value_initialize function
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_initialize(
     void )
{
	libcerror_error_t *error           = NULL;
	libcreg_io_handle_t *io_handle     = NULL;
	libcreg_value_entry_t *value_entry = NULL;
	libcreg_value_t *value             = NULL;
	int result                         = 0;

	result = libcreg_io_handle_initialize(
	          &io_handle,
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

	/* Test regular cases
	 */
	result = libcreg_value_initialize(
	          &value,
	          io_handle,
	          value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "value",
	 value );

	CREG_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libcreg_value_free(
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_IS_NULL(
	 "value",
	 value );

	/* Test error cases
	 */
	result = libcreg_value_initialize(
	          NULL,
	          io_handle,
	          value_entry,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	value = (libcreg_value_t *) 0x12345678UL;

	result = libcreg_value_initialize(
	          &value,
	          io_handle,
	          value_entry,
	          &error );

	value = NULL;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_initialize(
	          &value,
	          io_handle,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_entry_free(
	          &value_entry,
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
	if( value != NULL )
	{
		libcreg_value_free(
		 &value,
		 NULL );
	}
	if( value_entry != NULL )
	{
		libcreg_value_entry_free(
		 &value_entry,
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

/* Tests metadata and name getters of libcreg_value_t
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_getters(
     void )
{
	uint8_t buffer[ 32 ];
	uint16_t utf16_buffer[ 32 ];

	libcerror_error_t *error               = NULL;
	libcreg_io_handle_t *io_handle         = NULL;
	libcreg_value_entry_t *value_entry     = NULL;
	libcreg_value_entry_t *default_entry   = NULL;
	libcreg_value_t *value                 = NULL;
	libcreg_value_t *default_value         = NULL;
	libcreg_internal_value_t *int_val      = NULL;
	off64_t offset                         = 0;
	size_t size                            = 0;
	uint32_t value_type                    = 0;
	int result                             = 0;

	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_string_data,
	          24,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_default_data,
	          12,
	          &default_entry,
	          &default_value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	/* Test is_corrupted (0, 1, NULL, missing value_entry)
	 */
	result = libcreg_value_is_corrupted(
	          value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	value_entry->flags |= LIBCREG_VALUE_ENTRY_FLAG_IS_CORRUPTED;

	result = libcreg_value_is_corrupted(
	          value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	value_entry->flags = 0;

	result = libcreg_value_is_corrupted(
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_offset
	 */
	result = libcreg_value_get_offset(
	          value,
	          &offset,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT64(
	 "offset",
	 offset,
	 (int64_t) 0x1234 );

	result = libcreg_value_get_offset(
	          NULL,
	          &offset,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_offset(
	          value,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_name_size and get_name
	 */
	result = libcreg_value_get_name_size(
	          value,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 6 );

	result = libcreg_value_get_name_size(
	          NULL,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_name_size(
	          value,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_name(
	          value,
	          buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          buffer,
	          "StrVal",
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_value_get_name(
	          NULL,
	          buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_name(
	          value,
	          NULL,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_name(
	          value,
	          buffer,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_name(
	          value,
	          buffer,
	          2,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-8 name size and name (named & default/unnamed)
	 */
	result = libcreg_value_get_utf8_name_size(
	          value,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 7 );

	result = libcreg_value_get_utf8_name(
	          value,
	          buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          buffer,
	          "StrVal",
	          7 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_value_get_utf8_name_size(
	          default_value,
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

	result = libcreg_value_get_utf8_name_size(
	          default_value,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf8_name(
	          default_value,
	          buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf8_name_size(
	          NULL,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf8_name(
	          NULL,
	          buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf8_name(
	          value,
	          buffer,
	          2,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test UTF-16 name size and name (named & default/unnamed)
	 */
	result = libcreg_value_get_utf16_name_size(
	          value,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 7 );

	result = libcreg_value_get_utf16_name(
	          value,
	          utf16_buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT16(
	 "utf16_buffer[ 0 ]",
	 utf16_buffer[ 0 ],
	 (uint16_t) 'S' );

	result = libcreg_value_get_utf16_name_size(
	          default_value,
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

	result = libcreg_value_get_utf16_name_size(
	          default_value,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf16_name(
	          default_value,
	          utf16_buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf16_name_size(
	          NULL,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf16_name(
	          NULL,
	          utf16_buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_utf16_name(
	          value,
	          utf16_buffer,
	          2,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test get_value_type, get_value_data_size, get_value_data
	 */
	result = libcreg_value_get_value_type(
	          value,
	          &value_type,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT32(
	 "value_type",
	 value_type,
	 (uint32_t) LIBCREG_VALUE_TYPE_STRING );

	result = libcreg_value_get_value_type(
	          NULL,
	          &value_type,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_value_type(
	          value,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_value_data_size(
	          value,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "size",
	 size,
	 (size_t) 6 );

	result = libcreg_value_get_value_data_size(
	          NULL,
	          &size,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_value_data_size(
	          value,
	          NULL,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_value_data(
	          value,
	          buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	result = memory_compare(
	          buffer,
	          "Hello",
	          6 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	result = libcreg_value_get_value_data(
	          NULL,
	          buffer,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_value_data(
	          value,
	          NULL,
	          32,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_value_data(
	          value,
	          buffer,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	result = libcreg_value_get_value_data(
	          value,
	          buffer,
	          2,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	libcerror_error_free(
	 &error );

	/* Test missing io_handle and missing value_entry error paths
	 */
	int_val = (libcreg_internal_value_t *) value;
	int_val->io_handle = NULL;

	CREG_TEST_ASSERT_EQUAL_INT( "get_offset(no io)", libcreg_value_get_offset( value, &offset, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name_size(no io)", libcreg_value_get_utf8_name_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name(no io)", libcreg_value_get_utf8_name( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name_size(no io)", libcreg_value_get_utf16_name_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name(no io)", libcreg_value_get_utf16_name( value, utf16_buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf8_string_size(no io)", libcreg_value_get_value_utf8_string_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf8_string(no io)", libcreg_value_get_value_utf8_string( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf16_string_size(no io)", libcreg_value_get_value_utf16_string_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf16_string(no io)", libcreg_value_get_value_utf16_string( value, utf16_buffer, 32, &error ), -1 );
	libcerror_error_free( &error );

	int_val->io_handle = io_handle;
	int_val->value_entry = NULL;

	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted(no ve)", libcreg_value_is_corrupted( value, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_offset(no ve)", libcreg_value_get_offset( value, &offset, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_name_size(no ve)", libcreg_value_get_name_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_name(no ve)", libcreg_value_get_name( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name_size(no ve)", libcreg_value_get_utf8_name_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf8_name(no ve)", libcreg_value_get_utf8_name( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name_size(no ve)", libcreg_value_get_utf16_name_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_utf16_name(no ve)", libcreg_value_get_utf16_name( value, utf16_buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_type(no ve)", libcreg_value_get_value_type( value, &value_type, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_data_size(no ve)", libcreg_value_get_value_data_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_data(no ve)", libcreg_value_get_value_data( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf8_string_size(no ve)", libcreg_value_get_value_utf8_string_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf8_string(no ve)", libcreg_value_get_value_utf8_string( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf16_string_size(no ve)", libcreg_value_get_value_utf16_string_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_utf16_string(no ve)", libcreg_value_get_value_utf16_string( value, utf16_buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_binary_data_size(no ve)", libcreg_value_get_value_binary_data_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "get_value_binary_data(no ve)", libcreg_value_get_value_binary_data( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );

	int_val->value_entry = value_entry;

	/* Clean up
	 */
	libcreg_value_free( &default_value, NULL );
	libcreg_value_entry_free( &default_entry, NULL );
	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );
	libcreg_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( default_value != NULL )
	{
		libcreg_value_free( &default_value, NULL );
	}
	if( default_entry != NULL )
	{
		libcreg_value_entry_free( &default_entry, NULL );
	}
	if( value != NULL )
	{
		libcreg_value_free( &value, NULL );
	}
	if( value_entry != NULL )
	{
		libcreg_value_entry_free( &value_entry, NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free( &io_handle, NULL );
	}
	return( 0 );
}

/* Tests typed value getters (32bit, 64bit, utf8/utf16 string, binary)
 * Returns 1 if successful or 0 if not
 */
int creg_test_value_typed_getters(
     void )
{
	uint8_t buffer[ 32 ];
	uint16_t utf16_buffer[ 32 ];

	libcerror_error_t *error           = NULL;
	libcreg_io_handle_t *io_handle     = NULL;
	libcreg_value_entry_t *value_entry = NULL;
	libcreg_value_t *value             = NULL;
	libcreg_internal_value_t *int_val  = NULL;
	size_t size                        = 0;
	uint64_t value_64bit               = 0;
	uint32_t value_32bit               = 0;
	int result                         = 0;

	result = libcreg_io_handle_initialize(
	          &io_handle,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	/* --- 32-bit LE ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_32bit_le_data,
	          20,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcreg_value_get_value_32bit(
	          value,
	          &value_32bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT32( "value_32bit", value_32bit, (uint32_t) 0x12345678UL );

	/* Wrong type errors on 32-bit value
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "64bit on 32bit", libcreg_value_get_value_64bit( value, &value_64bit, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_size on 32bit", libcreg_value_get_value_utf8_string_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8 on 32bit", libcreg_value_get_value_utf8_string( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_size on 32bit", libcreg_value_get_value_utf16_string_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16 on 32bit", libcreg_value_get_value_utf16_string( value, utf16_buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bin_size on 32bit", libcreg_value_get_value_binary_data_size( value, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bin on 32bit", libcreg_value_get_value_binary_data( value, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );

	/* NULL value / missing value_entry on 32bit and 64bit
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "32bit(NULL)", libcreg_value_get_value_32bit( NULL, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "64bit(NULL)", libcreg_value_get_value_64bit( NULL, &value_64bit, &error ), -1 );
	libcerror_error_free( &error );

	int_val = (libcreg_internal_value_t *) value;
	int_val->value_entry = NULL;
	CREG_TEST_ASSERT_EQUAL_INT( "32bit(no ve)", libcreg_value_get_value_32bit( value, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "64bit(no ve)", libcreg_value_get_value_64bit( value, &value_64bit, &error ), -1 );
	libcerror_error_free( &error );
	int_val->value_entry = value_entry;

	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );

	/* --- 32-bit BE over-sized (6 bytes -> corrupted + truncated to 4) ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_32bit_be_over_data,
	          22,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcreg_value_get_value_32bit(
	          value,
	          &value_32bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT32( "value_32bit", value_32bit, (uint32_t) 0x12345678UL );
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted", libcreg_value_is_corrupted( value, &error ), 1 );

	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );

	/* --- 32-bit short (2 bytes -> corrupted + fails) ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_32bit_short_data,
	          18,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcreg_value_get_value_32bit(
	          value,
	          &value_32bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );

	/* --- 64-bit LE ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_64bit_le_data,
	          24,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcreg_value_get_value_64bit(
	          value,
	          &value_64bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT64( "value_64bit", value_64bit, (uint64_t) 0x0123456789abcdefULL );

	/* Wrong type for 32-bit on 64-bit
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "32bit on 64bit", libcreg_value_get_value_32bit( value, &value_32bit, &error ), -1 );
	libcerror_error_free( &error );

	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );

	/* --- 64-bit over-sized (10 bytes -> corrupted + truncated to 8) ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_64bit_over_data,
	          26,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcreg_value_get_value_64bit(
	          value,
	          &value_64bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );
	CREG_TEST_ASSERT_EQUAL_UINT64( "value_64bit", value_64bit, (uint64_t) 0x0123456789abcdefULL );
	CREG_TEST_ASSERT_EQUAL_INT( "is_corrupted", libcreg_value_is_corrupted( value, &error ), 1 );

	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );

	/* --- 64-bit short (4 bytes -> corrupted + fails) ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_64bit_short_data,
	          20,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	result = libcreg_value_get_value_64bit(
	          value,
	          &value_64bit,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, -1 );
	libcerror_error_free( &error );

	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );

	/* --- String value (UTF-8 and UTF-16) ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_string_data,
	          24,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8_size", libcreg_value_get_value_utf8_string_size( value, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 6 );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8", libcreg_value_get_value_utf8_string( value, buffer, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "cmp", memory_compare( buffer, "Hello", 6 ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "utf16_size", libcreg_value_get_value_utf16_string_size( value, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 6 );

	CREG_TEST_ASSERT_EQUAL_INT( "utf16", libcreg_value_get_value_utf16_string( value, utf16_buffer, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_UINT16( "utf16[0]", utf16_buffer[ 0 ], (uint16_t) 'H' );

	/* Test error cases on string getters
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_size(NULL)", libcreg_value_get_value_utf8_string_size( NULL, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8_size(NULL size)", libcreg_value_get_value_utf8_string_size( value, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(NULL)", libcreg_value_get_value_utf8_string( NULL, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(too small)", libcreg_value_get_value_utf8_string( value, buffer, 2, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_size(NULL)", libcreg_value_get_value_utf16_string_size( NULL, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16_size(NULL size)", libcreg_value_get_value_utf16_string_size( value, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(NULL)", libcreg_value_get_value_utf16_string( NULL, utf16_buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(too small)", libcreg_value_get_value_utf16_string( value, utf16_buffer, 2, &error ), -1 );
	libcerror_error_free( &error );

	/* Test invalid codepage conversion errors on name and string getters
	 */
	io_handle->ascii_codepage = -1;

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf8_name_size(bad cp)",
	 libcreg_value_get_utf8_name_size(
	  value,
	  &size,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf16_name_size(bad cp)",
	 libcreg_value_get_utf16_name_size(
	  value,
	  &size,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf8_str_size(bad cp)",
	 libcreg_value_get_value_utf8_string_size(
	  value,
	  &size,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf8_str(bad cp)",
	 libcreg_value_get_value_utf8_string(
	  value,
	  buffer,
	  32,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf16_str_size(bad cp)",
	 libcreg_value_get_value_utf16_string_size(
	  value,
	  &size,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf16_str(bad cp)",
	 libcreg_value_get_value_utf16_string(
	  value,
	  utf16_buffer,
	  32,
	  &error ),
	 -1 );

	libcerror_error_free(
	 &error );

	io_handle->ascii_codepage = LIBCREG_CODEPAGE_WINDOWS_1252;

#if defined( HAVE_CREG_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test memcpy failure in libcreg_value_get_name and libcreg_value_get_value_data
	 */
	creg_test_memcpy_attempts_before_fail = 0;

	result = libcreg_value_get_name(
	          value,
	          buffer,
	          32,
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
	creg_test_memcpy_attempts_before_fail = 0;

	result = libcreg_value_get_value_data(
	          value,
	          buffer,
	          32,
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

	libcreg_value_free( &value, NULL );
	libcreg_value_entry_free( &value_entry, NULL );

	/* --- Binary value ---
	 */
	result = creg_test_value_create_from_data(
	          io_handle,
	          creg_test_value_binary_data,
	          20,
	          &value_entry,
	          &value,
	          &error );

	CREG_TEST_ASSERT_EQUAL_INT( "result", result, 1 );

	CREG_TEST_ASSERT_EQUAL_INT( "bin_size", libcreg_value_get_value_binary_data_size( value, &size, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_SIZE( "size", size, (size_t) 4 );

	CREG_TEST_ASSERT_EQUAL_INT( "bin", libcreg_value_get_value_binary_data( value, buffer, 32, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_UINT8( "buffer[0]", buffer[ 0 ], 0xde );
	CREG_TEST_ASSERT_EQUAL_UINT8( "buffer[3]", buffer[ 3 ], 0xef );

	CREG_TEST_ASSERT_EQUAL_INT( "bin_size(NULL)", libcreg_value_get_value_binary_data_size( NULL, &size, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bin_size(NULL size)", libcreg_value_get_value_binary_data_size( value, NULL, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bin(NULL)", libcreg_value_get_value_binary_data( NULL, buffer, 32, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "bin(too small)", libcreg_value_get_value_binary_data( value, buffer, 2, &error ), -1 );
	libcerror_error_free( &error );

#if defined( HAVE_CREG_TEST_MEMORY ) && defined( OPTIMIZATION_DISABLED )

	/* Test memcpy failure in libcreg_value_get_value_binary_data
	 */
	creg_test_memcpy_attempts_before_fail = 0;

	result = libcreg_value_get_value_binary_data(
	          value,
	          buffer,
	          32,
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

	libcreg_value_free( &value, NULL );

#if defined( HAVE_CREG_TEST_MEMORY )

	/* Test malloc and memset failure in libcreg_value_initialize
	 */
	creg_test_malloc_attempts_before_fail = 0;

	result = libcreg_value_initialize(
	          &value,
	          io_handle,
	          value_entry,
	          &error );

	if( creg_test_malloc_attempts_before_fail != -1 )
	{
		creg_test_malloc_attempts_before_fail = -1;

		if( value != NULL )
		{
			libcreg_value_free(
			 &value,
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
		 "value",
		 value );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
	creg_test_memset_attempts_before_fail = 0;

	result = libcreg_value_initialize(
	          &value,
	          io_handle,
	          value_entry,
	          &error );

	if( creg_test_memset_attempts_before_fail != -1 )
	{
		creg_test_memset_attempts_before_fail = -1;

		if( value != NULL )
		{
			libcreg_value_free(
			 &value,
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
		 "value",
		 value );

		CREG_TEST_ASSERT_IS_NOT_NULL(
		 "error",
		 error );

		libcerror_error_free(
		 &error );
	}
#endif /* defined( HAVE_CREG_TEST_MEMORY ) */

	libcreg_value_entry_free( &value_entry, NULL );

	libcreg_io_handle_free( &io_handle, NULL );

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
	if( value_entry != NULL )
	{
		libcreg_value_entry_free( &value_entry, NULL );
	}
	if( io_handle != NULL )
	{
		libcreg_io_handle_free( &io_handle, NULL );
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
	 "libcreg_value_initialize",
	 creg_test_value_initialize );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	CREG_TEST_RUN(
	 "libcreg_value_free",
	 creg_test_value_free );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

	CREG_TEST_RUN(
	 "libcreg_value_getters",
	 creg_test_value_getters );

	CREG_TEST_RUN(
	 "libcreg_value_typed_getters",
	 creg_test_value_typed_getters );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
