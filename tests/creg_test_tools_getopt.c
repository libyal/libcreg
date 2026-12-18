/*
 * Tools getopt functions test program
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
#include <narrow_string.h>
#include <system_string.h>
#include <types.h>
#include <wide_string.h>

#if defined( HAVE_STDLIB_H ) || defined( WINAPI )
#include <stdlib.h>
#endif

#include "creg_test_macros.h"
#include "creg_test_unused.h"

#include "../cregtools/cregtools_getopt.h"

/* The test options used by the tests
 */
static const cregtools_option_t creg_test_tools_getopt_options[] =
{
	{ 'c', "codepage", "The ASCII codepage" },
	{ 'h', NULL, "Print the usage information" },
	{ 0, "source", "The source registry file" },
	{ 'v', NULL, NULL },
};

/* Tests the cregtools_getopt_get_options_string function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_getopt_get_options_string(
     void )
{
	system_character_t options_string[ 16 ];
	size_t options_string_length       = 0;
	int result                        = 0;

	/* Test regular cases
	 */
	result = cregtools_getopt_get_options_string(
	          creg_test_tools_getopt_options,
	          4,
	          options_string,
	          sizeof( options_string ) );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	options_string_length = system_string_length(
	                         options_string );

	CREG_TEST_ASSERT_EQUAL_SIZE(
	 "options_string_length",
	 options_string_length,
	 (size_t) 3 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "compare",
	 system_string_compare(
	                   options_string,
	                   _SYSTEM_STRING( "c:h" ),
	                   3 ),
	 0 );

	/* Test without options
	 */
	result = cregtools_getopt_get_options_string(
	          creg_test_tools_getopt_options,
	          0,
	          options_string,
	          sizeof( options_string ) );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "options_string[ 0 ]",
	 (uint8_t) options_string[ 0 ],
	 0 );

	/* Test error cases
	 */
	result = cregtools_getopt_get_options_string(
	          NULL,
	          4,
	          options_string,
	          sizeof( options_string ) );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = cregtools_getopt_get_options_string(
	          creg_test_tools_getopt_options,
	          4,
	          NULL,
	          sizeof( options_string ) );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = cregtools_getopt_get_options_string(
	          creg_test_tools_getopt_options,
	          4,
	          options_string,
	          0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	result = cregtools_getopt_get_options_string(
	          creg_test_tools_getopt_options,
	          4,
	          options_string,
	          3 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	return( 1 );

on_error:
	return( 0 );
}

/* Tests the cregtools_getopt_wrapped_fprint function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_getopt_wrapped_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream     = NULL;
	size_t read_count      = 0;
	size_t iterator        = 0;
	int number_of_lines    = 0;
	int result             = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	cregtools_getopt_wrapped_fprint(
	 NULL,
	 20,
	 0,
	 "",
	 "The quick brown fox",
	 19 );

	cregtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 "",
	 NULL,
	 0 );

	cregtools_getopt_wrapped_fprint(
	 stdout,
	 20,
	 0,
	 NULL,
	 "The quick brown fox",
	 19 );

	/* Test wrapping a text without indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "creg_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	cregtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 0,
	 "",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "creg_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	CREG_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "compare",
	 narrow_string_compare(
	                   buffer,
	                   "The quick brown fox",
	                   19 ),
	 0 );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 20 ]",
	 (uint8_t) buffer[ 20 ],
	 (uint8_t) '\n' );

	for( iterator = 0;
	     iterator < read_count;
	     iterator++ )
	{
		if( buffer[ iterator ] == '\n' )
		{
			number_of_lines++;
		}
	}
	CREG_TEST_ASSERT_EQUAL_INT(
	 "number_of_lines",
	 number_of_lines,
	 3 );

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	/* Test wrapping a text with indentation
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "creg_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	cregtools_getopt_wrapped_fprint(
	 file_stream,
	 20,
	 4,
	 "\t",
	 "The quick brown fox jumps over the lazy dog",
	 43 );

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "creg_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	CREG_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 17 ]",
	 (uint8_t) buffer[ 17 ],
	 (uint8_t) '\t' );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 18 ]",
	 (uint8_t) buffer[ 18 ],
	 (uint8_t) ' ' );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 21 ]",
	 (uint8_t) buffer[ 21 ],
	 (uint8_t) ' ' );

	CREG_TEST_ASSERT_EQUAL_UINT8(
	 "buffer[ 22 ]",
	 (uint8_t) buffer[ 22 ],
	 (uint8_t) 'f' );

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
	}
	return( 0 );
}

/* Tests the cregtools_getopt_usage_fprint function
 * Returns 1 if successful or 0 if not
 */
int creg_test_tools_getopt_usage_fprint(
     void )
{
	char buffer[ 256 ];

	FILE *file_stream = NULL;
	size_t read_count  = 0;
	int result         = 0;

	/* Test error cases
	 * The function should return without printing anything
	 */
	cregtools_getopt_usage_fprint(
	 NULL,
	 "cregtest",
	 "Test description",
	 creg_test_tools_getopt_options,
	 4 );

	cregtools_getopt_usage_fprint(
	 stdout,
	 NULL,
	 "Test description",
	 creg_test_tools_getopt_options,
	 4 );

	cregtools_getopt_usage_fprint(
	 stdout,
	 "cregtest",
	 "Test description",
	 NULL,
	 4 );

	/* Test printing the usage information
	 */
	file_stream = file_stream_open(
	               _SYSTEM_STRING( "creg_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_WRITE );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	cregtools_getopt_usage_fprint(
	 file_stream,
	 "cregtest",
	 "Test description",
	 creg_test_tools_getopt_options,
	 4 );

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	file_stream = file_stream_open(
	               _SYSTEM_STRING( "creg_test_tools_getopt.log" ),
	               FILE_STREAM_OPEN_READ );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "file_stream",
	 file_stream );

	read_count = file_stream_read(
	              file_stream,
	              buffer,
	              sizeof( buffer ) );

	CREG_TEST_ASSERT_GREATER_THAN_INT(
	 "read_count",
	 (int) read_count,
	 0 );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "usage",
	 narrow_string_search_string(
	                      buffer,
	                      "Usage:",
	                      6 ) );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "codepage",
	 narrow_string_search_string(
	                      buffer,
	                      "codepage",
	                      8 ) );

	CREG_TEST_ASSERT_IS_NOT_NULL(
	 "source",
	 narrow_string_search_string(
	                      buffer,
	                      "source",
	                      6 ) );

	result = file_stream_close(
	          file_stream );

	CREG_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	file_stream = NULL;

	return( 1 );

on_error:
	if( file_stream != NULL )
	{
		file_stream_close(
		 file_stream );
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

	CREG_TEST_RUN(
	 "cregtools_getopt_get_options_string",
	 creg_test_tools_getopt_get_options_string );

	CREG_TEST_RUN(
	 "cregtools_getopt_wrapped_fprint",
	 creg_test_tools_getopt_wrapped_fprint );

	CREG_TEST_RUN(
	 "cregtools_getopt_usage_fprint",
	 creg_test_tools_getopt_usage_fprint );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}
