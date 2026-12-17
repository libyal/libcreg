/*
 * Library key_tree functions test program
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

#include "../libcreg/libcreg_definitions.h"
#include "../libcreg/libcreg_io_handle.h"
#include "../libcreg/libcreg_key.h"
#include "../libcreg/libcreg_key_navigation.h"
#include "../libcreg/libcreg_key_tree.h"

/* Complete synthetic CREG file image (347 bytes)
 */
uint8_t creg_test_key_tree_file_data[ 347 ] = {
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
	/* Key name entry 0: "Software", 2 values
	 */
	0x44, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x44, 0x00, 0x00, 0x00, 0x08, 0x00, 0x02, 0x00,
	0x00, 0x00, 0x00, 0x00,
	0x53, 0x6f, 0x66, 0x74, 0x77, 0x61, 0x72, 0x65,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x04, 0x00,
	0x44, 0x65, 0x66, 0x00,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x06, 0x00, 0x06, 0x00,
	0x53, 0x74, 0x72, 0x56, 0x61, 0x6c, 0x48, 0x65, 0x6c, 0x6c, 0x6f, 0x00,
	/* Key name entry 1: "System"
	 */
	0x1a, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x1a, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x53, 0x79, 0x73, 0x74, 0x65, 0x6d,
	/* Key name entry 2: "Child"
	 */
	0x19, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x19, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x43, 0x68, 0x69, 0x6c, 0x64,
	/* Key name entry 3: unused
	 */
	0x14, 0x00, 0x00, 0x00, 0xff, 0xff, 0x00, 0x00, 0x14, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00 };

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

/* Tests libcreg_key_tree_get_sub_key_by_utf8_path and utf16_path
 * Returns 1 if successful or 0 if not
 */
int creg_test_key_tree_get_sub_key_by_path(
     void )
{
	uint8_t invalid_utf8[ 2 ]                = { 0xff, 0xff };
	uint16_t utf16_sep[ 1 ]                  = { '\\' };
	uint16_t utf16_double_sep[ 2 ]           = { '\\', '\\' };
	uint16_t utf16_path[ 15 ]                = { '\\', 'S', 'o', 'f', 't', 'w', 'a', 'r', 'e', '\\', 'C', 'h', 'i', 'l', 'd' };
	uint16_t utf16_missing[ 4 ]              = { 'N', 'o', 'p', 'e' };
	uint16_t invalid_utf16[ 1 ]              = { 0xd800 };

	libbfio_handle_t *file_io_handle         = NULL;
	libcerror_error_t *error                 = NULL;
	libcreg_io_handle_t *io_handle           = NULL;
	libcreg_key_navigation_t *key_navigation = NULL;
	libcreg_key_t *sub_key                   = NULL;

	CREG_TEST_ASSERT_EQUAL_INT( "io_init", libcreg_io_handle_initialize( &io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_init", libcreg_key_navigation_initialize( &key_navigation, io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "bfio_open", creg_test_open_file_io_handle( &file_io_handle, creg_test_key_tree_file_data, 347, &error ), 1 );
	libbfio_handle_seek_offset( file_io_handle, 0x20, SEEK_SET, &error );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_read", libcreg_key_navigation_read_file_io_handle( key_navigation, file_io_handle, &error ), 1 );
	CREG_TEST_ASSERT_EQUAL_INT( "nav_blocks", libcreg_key_navigation_read_data_blocks( key_navigation, file_io_handle, 0xb0, 347, &error ), 1 );

	/* --- UTF-8 path cases ---
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(empty)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "", 0, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 1 );
	libcreg_key_free( &sub_key, NULL );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8(\\)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "\\", 1, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 1 );
	libcreg_key_free( &sub_key, NULL );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8(\\Software\\Child)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "\\Software\\Child", 15, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 1 );
	libcreg_key_free( &sub_key, NULL );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8(\\\\)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "\\\\", 2, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "utf8(miss)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "Nope", 4, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 0 );

	/* UTF-8 error cases
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(NULL str)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(len>max)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "a", (size_t) SSIZE_MAX + 1, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(NULL out)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "a", 1, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, &error ), -1 );
	libcerror_error_free( &error );
	sub_key = (libcreg_key_t *) 0x12345678UL;
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(already set)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "a", 1, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	sub_key = NULL;
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(bad utf8)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, invalid_utf8, 2, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(bad offset)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x9999, (uint8_t *) "Software", 8, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(bad cp)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x20, (uint8_t *) "Software", 8, -1, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf8(bad root off)", libcreg_key_tree_get_sub_key_by_utf8_path( io_handle, file_io_handle, key_navigation, 0x9999, (uint8_t *) "", 0, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );

	/* --- UTF-16 path cases ---
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(empty)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_sep, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 1 );
	libcreg_key_free( &sub_key, NULL );

	CREG_TEST_ASSERT_EQUAL_INT( "utf16(\\)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_sep, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 1 );
	libcreg_key_free( &sub_key, NULL );

	CREG_TEST_ASSERT_EQUAL_INT( "utf16(\\Software\\Child)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_path, 15, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 1 );
	libcreg_key_free( &sub_key, NULL );

	CREG_TEST_ASSERT_EQUAL_INT( "utf16(\\\\)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_double_sep, 2, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 0 );

	CREG_TEST_ASSERT_EQUAL_INT( "utf16(miss)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_missing, 4, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), 0 );

	/* UTF-16 error cases
	 */
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(NULL str)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, NULL, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(len>max)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_sep, (size_t) SSIZE_MAX + 1, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(NULL out)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_sep, 1, LIBCREG_CODEPAGE_WINDOWS_1252, NULL, &error ), -1 );
	libcerror_error_free( &error );
	sub_key = (libcreg_key_t *) 0x12345678UL;
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(already set)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_sep, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	sub_key = NULL;
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(bad utf16)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, invalid_utf16, 1, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(bad offset)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x9999, utf16_path, 15, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(bad cp)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x20, utf16_path, 15, -1, &sub_key, &error ), -1 );
	libcerror_error_free( &error );
	CREG_TEST_ASSERT_EQUAL_INT( "utf16(bad root off)", libcreg_key_tree_get_sub_key_by_utf16_path( io_handle, file_io_handle, key_navigation, 0x9999, utf16_sep, 0, LIBCREG_CODEPAGE_WINDOWS_1252, &sub_key, &error ), -1 );
	libcerror_error_free( &error );

#if defined( HAVE_DEBUG_OUTPUT )
	/* Test UTF-8 and UTF-16 path lookups with verbose output enabled
	 */
	libcreg_notify_set_verbose(
	 1 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf8 verbose",
	 libcreg_key_tree_get_sub_key_by_utf8_path(
	  io_handle,
	  file_io_handle,
	  key_navigation,
	  0x20,
	  (uint8_t *) "Software\\Child",
	  14,
	  LIBCREG_CODEPAGE_WINDOWS_1252,
	  &sub_key,
	  &error ),
	 1 );

	libcreg_key_free(
	 &sub_key,
	 NULL );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "utf16 verbose",
	 libcreg_key_tree_get_sub_key_by_utf16_path(
	  io_handle,
	  file_io_handle,
	  key_navigation,
	  0x20,
	  utf16_path,
	  15,
	  LIBCREG_CODEPAGE_WINDOWS_1252,
	  &sub_key,
	  &error ),
	 1 );

	libcreg_key_free(
	 &sub_key,
	 NULL );

	libcreg_notify_set_verbose(
	 0 );
#endif /* defined( HAVE_DEBUG_OUTPUT ) */

#if defined( HAVE_CREG_TEST_MEMORY )
	/* Test malloc failing in libcreg_key_item_initialize inside UTF-8 and UTF-16 path lookups
	 */
	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_tree_get_sub_key_by_utf8_path(
	     io_handle,
	     file_io_handle,
	     key_navigation,
	     0x20,
	     (uint8_t *) "Software",
	     8,
	     LIBCREG_CODEPAGE_WINDOWS_1252,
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
	creg_test_malloc_attempts_before_fail = 0;

	if( libcreg_key_tree_get_sub_key_by_utf16_path(
	     io_handle,
	     file_io_handle,
	     key_navigation,
	     0x20,
	     utf16_path,
	     15,
	     LIBCREG_CODEPAGE_WINDOWS_1252,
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

	creg_test_close_file_io_handle( &file_io_handle, NULL );
	libcreg_key_navigation_free( &key_navigation, NULL );
	libcreg_io_handle_free( &io_handle, NULL );

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free( &error );
	}
	if( sub_key != NULL )
	{
		libcreg_key_free( &sub_key, NULL );
	}
	if( file_io_handle != NULL )
	{
		libbfio_handle_free( &file_io_handle, NULL );
	}
	if( key_navigation != NULL )
	{
		libcreg_key_navigation_free( &key_navigation, NULL );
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
	 "libcreg_key_tree_get_sub_key_by_path",
	 creg_test_key_tree_get_sub_key_by_path );

#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
