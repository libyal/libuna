/*
 * Library url_stream functions test program
 *
 * Copyright (C) 2008-2026, Joachim Metz <joachim.metz@gmail.com>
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

#include "una_test_libcerror.h"
#include "una_test_libuna.h"
#include "una_test_macros.h"
#include "una_test_unused.h"

#include "../libuna/libuna_url_stream.h"

#if defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT )

/* Tests the libuna_url_stream_size_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_url_stream_size_from_byte_stream(
     void )
{
	uint8_t byte_stream[ 16 ] = { 'A', 'J', 'S', 'a', 'j', 's', '0', '-', '_', '.', '`', ' ', 0x09, 0x0a, 0xa9, 0xff };

	libuna_error_t *error  = NULL;
	size_t url_stream_size = 0;
	int result             = 0;

	/* Test regular cases
	 */
	result = libuna_url_stream_size_from_byte_stream(
	          byte_stream,
	          16,
	          &url_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "url_stream_size",
	 url_stream_size,
	 (size_t) 26 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_url_stream_size_from_byte_stream(
	          NULL,
	          16,
	          &url_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_size_from_byte_stream(
	          byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &url_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_size_from_byte_stream(
	          byte_stream,
	          16,
	          NULL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libuna_url_stream_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_url_stream_copy_from_byte_stream(
     void )
{
	uint8_t byte_stream[ 16 ]         = { 'A', 'J', 'S', 'a', 'j', 's', '0', '-', '_', '.', '`', ' ', 0x09, 0x0a, 0xa9, 0xff };
	uint8_t expected_url_stream[ 26 ] = { 'A', 'J', 'S', 'a', 'j', 's', '0', '-', '_', '.', '`', '%', '2', '0', '%', '0', '9', '%', '0', 'A', '%', 'A', '9', '%', 'F', 'F' };
	uint8_t url_stream[ 32 ];

	libuna_error_t *error             = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libuna_url_stream_copy_from_byte_stream(
	          url_stream,
	          26,
	          byte_stream,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          url_stream,
	          expected_url_stream,
	          26 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_url_stream_copy_from_byte_stream(
	          NULL,
	          26,
	          byte_stream,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_from_byte_stream(
	          url_stream,
	          (size_t) SSIZE_MAX + 1,
	          byte_stream,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_from_byte_stream(
	          url_stream,
	          26,
	          NULL,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_from_byte_stream(
	          url_stream,
	          26,
	          byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_from_byte_stream(
	          url_stream,
	          0,
	          byte_stream,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_from_byte_stream(
	          url_stream,
	          13,
	          byte_stream,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libuna_url_stream_size_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_url_stream_size_to_byte_stream(
     void )
{
	uint8_t url_stream[ 16 ]         = { 'A', '%', '2', '0', '%', 'a', 'f', '%', 'F', 'a', '%', '0', '9', '%', 'A', '0' };
	uint8_t invalid_url_stream1[ 2 ] = { '%', '2' };
	uint8_t invalid_url_stream2[ 3 ] = { '%', 'G', '0' };
	uint8_t invalid_url_stream3[ 3 ] = { '%', '2', 'G' };

	libuna_error_t *error            = NULL;
	size_t byte_stream_size          = 0;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libuna_url_stream_size_to_byte_stream(
	          url_stream,
	          16,
	          &byte_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 6 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_url_stream_size_to_byte_stream(
	          NULL,
	          16,
	          &byte_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_size_to_byte_stream(
	          url_stream,
	          (size_t) SSIZE_MAX + 1,
	          &byte_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_size_to_byte_stream(
	          url_stream,
	          16,
	          NULL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_size_to_byte_stream(
	          invalid_url_stream1,
	          2,
	          &byte_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_size_to_byte_stream(
	          invalid_url_stream2,
	          3,
	          &byte_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_size_to_byte_stream(
	          invalid_url_stream3,
	          3,
	          &byte_stream_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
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

/* Tests the libuna_url_stream_copy_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_url_stream_copy_to_byte_stream(
     void )
{
	uint8_t expected_byte_stream[ 6 ] = { 'A', ' ', 0xaf, 0xfa, 0x09, 0xaf };
	uint8_t url_stream[ 16 ]          = { 'A', '%', '2', '0', '%', 'a', 'f', '%', 'F', 'a', '%', '0', '9', '%', 'A', 'F' };
	uint8_t invalid_url_stream1[ 2 ]  = { '%', '2' };
	uint8_t invalid_url_stream2[ 3 ]  = { '%', 'G', '0' };
	uint8_t invalid_url_stream3[ 3 ]  = { '%', '2', 'G' };
	uint8_t byte_stream[ 16 ];

	libuna_error_t *error             = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libuna_url_stream_copy_to_byte_stream(
	          url_stream,
	          16,
	          byte_stream,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          byte_stream,
	          expected_byte_stream,
	          6 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_url_stream_copy_to_byte_stream(
	          NULL,
	          16,
	          byte_stream,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_to_byte_stream(
	          url_stream,
	          (size_t) SSIZE_MAX + 1,
	          byte_stream,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_to_byte_stream(
	          url_stream,
	          16,
	          NULL,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_to_byte_stream(
	          url_stream,
	          16,
	          byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_to_byte_stream(
	          url_stream,
	          16,
	          byte_stream,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_to_byte_stream(
	          invalid_url_stream1,
	          2,
	          byte_stream,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_to_byte_stream(
	          invalid_url_stream2,
	          3,
	          byte_stream,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_url_stream_copy_to_byte_stream(
	          invalid_url_stream3,
	          3,
	          byte_stream,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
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

#endif /* defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT ) */

/* The main program
 */
#if defined( HAVE_WIDE_SYSTEM_CHARACTER )
int wmain(
     int argc UNA_TEST_ATTRIBUTE_UNUSED,
     wchar_t * const argv[] UNA_TEST_ATTRIBUTE_UNUSED )
#else
int main(
     int argc UNA_TEST_ATTRIBUTE_UNUSED,
     char * const argv[] UNA_TEST_ATTRIBUTE_UNUSED )
#endif
{
	UNA_TEST_UNREFERENCED_PARAMETER( argc )
	UNA_TEST_UNREFERENCED_PARAMETER( argv )

#if defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT )

	UNA_TEST_RUN(
	 "libuna_url_stream_size_from_byte_stream",
	 una_test_url_stream_size_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_url_stream_copy_from_byte_stream",
	 una_test_url_stream_copy_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_url_stream_size_to_byte_stream",
	 una_test_url_stream_size_to_byte_stream );

	UNA_TEST_RUN(
	 "libuna_url_stream_copy_to_byte_stream",
	 una_test_url_stream_copy_to_byte_stream );

#endif /* defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT ) */

	return( EXIT_SUCCESS );

#if defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT )

on_error:
	return( EXIT_FAILURE );

#endif
}
