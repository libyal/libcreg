/*
 * Library data_type type test program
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
#include <narrow_string.h>
#include <types.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_libcerror.h"
#include "creg_test_libcreg.h"
#include "creg_test_macros.h"
#include "creg_test_memory.h"
#include "creg_test_unused.h"

#include "../libcreg/libcreg_data_type.h"

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

/* Tests the libcreg_data_type_get_identifier function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_type_get_identifier(
     void )
{
	const char *string = NULL;
	int result         = 0;

	/* Test regular cases
	 */
	string = libcreg_data_type_get_identifier(
	          0x0000 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "REG_NONE",
	          9 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libcreg_data_type_get_identifier(
	          0x0001 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "REG_SZ",
	          7 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libcreg_data_type_get_identifier(
	          0x000b );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "REG_QWORD_LITTLE_ENDIAN",
	          24 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test unknown data type
	 */
	string = libcreg_data_type_get_identifier(
	          0x00ff );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "_UNKNOWN_",
	          10 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the libcreg_data_type_get_description function
 * Returns 1 if successful or 0 if not
 */
int creg_test_data_type_get_description(
     void )
{
	const char *string = NULL;
	int result         = 0;

	/* Test regular cases
	 */
	string = libcreg_data_type_get_description(
	          0x0000 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Undefined",
	          10 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libcreg_data_type_get_description(
	          0x0001 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "String",
	          7 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	string = libcreg_data_type_get_description(
	          0x000b );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Integer 64-bit signed little-endian",
	          36 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test unknown data type
	 */
	string = libcreg_data_type_get_description(
	          0x00ff );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "string",
	 string );

	result = narrow_string_compare(
	          string,
	          "Unknown",
	          8 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	return( 1 );

on_error:
	return( 0 );
}

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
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
#if defined( HAVE_DEBUG_OUTPUT )

	CREG_TEST_RUN(
	 "libcreg_data_type_get_identifier",
	 creg_test_data_type_get_identifier );

	CREG_TEST_RUN(
	 "libcreg_data_type_get_description",
	 creg_test_data_type_get_description );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT )
#if defined( HAVE_DEBUG_OUTPUT )

on_error:
	return( EXIT_FAILURE );

#endif /* defined( HAVE_DEBUG_OUTPUT ) */
#endif /* defined( __GNUC__ ) && !defined( LIBCREG_DLL_IMPORT ) */
}
