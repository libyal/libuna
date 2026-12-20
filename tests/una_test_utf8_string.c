/*
 * Library utf8_string functions test program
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

#include "../libuna/libuna_utf8_string.h"

uint8_t una_test_utf8_string_byte_stream[ 16 ] = {
	'T', 'h', 'i', 's', ' ', 'i', 's', ' ', 0xe1, ' ', 't', 'e', 's', 't', '.', 0 };

uint8_t una_test_utf8_string_scsu_stream1[ 10 ] = {
	0xd6, 0x6c, 0x20, 0x66, 0x6c, 0x69, 0x65, 0xdf, 0x74, 0x00 };

uint8_t una_test_utf8_string_scsu_stream2[ 8 ] = {
	0x12, 0x9c, 0xbe, 0xc1, 0xba, 0xb2, 0xb0, 0x00 };

uint8_t una_test_utf8_string_scsu_stream3[ 179 ] = {
	0x08, 0x00, 0x1b, 0x4c, 0xea, 0x16, 0xca, 0xd3, 0x94, 0x0f, 0x53, 0xef, 0x61, 0x1b, 0xe5, 0x84,
	0xc4, 0x0f, 0x53, 0xef, 0x61, 0x1b, 0xe5, 0x84, 0xc4, 0x16, 0xca, 0xd3, 0x94, 0x08, 0x02, 0x0f,
	0x53, 0x4a, 0x4e, 0x16, 0x7d, 0x00, 0x30, 0x82, 0x52, 0x4d, 0x30, 0x6b, 0x6d, 0x41, 0x88, 0x4c,
	0xe5, 0x97, 0x9f, 0x08, 0x0c, 0x16, 0xca, 0xd3, 0x94, 0x15, 0xae, 0x0e, 0x6b, 0x4c, 0x08, 0x0d,
	0x8c, 0xb4, 0xa3, 0x9f, 0xca, 0x99, 0xcb, 0x8b, 0xc2, 0x97, 0xcc, 0xaa, 0x84, 0x08, 0x02, 0x0e,
	0x7c, 0x73, 0xe2, 0x16, 0xa3, 0xb7, 0xcb, 0x93, 0xd3, 0xb4, 0xc5, 0xdc, 0x9f, 0x0e, 0x79, 0x3e,
	0x06, 0xae, 0xb1, 0x9d, 0x93, 0xd3, 0x08, 0x0c, 0xbe, 0xa3, 0x8f, 0x08, 0x88, 0xbe, 0xa3, 0x8d,
	0xd3, 0xa8, 0xa3, 0x97, 0xc5, 0x17, 0x89, 0x08, 0x0d, 0x15, 0xd2, 0x08, 0x01, 0x93, 0xc8, 0xaa,
	0x8f, 0x0e, 0x61, 0x1b, 0x99, 0xcb, 0x0e, 0x4e, 0xba, 0x9f, 0xa1, 0xae, 0x93, 0xa8, 0xa0, 0x08,
	0x02, 0x08, 0x0c, 0xe2, 0x16, 0xa3, 0xb7, 0xcb, 0x0f, 0x4f, 0xe1, 0x80, 0x05, 0xec, 0x60, 0x8d,
	0xea, 0x06, 0xd3, 0xe6, 0x0f, 0x8a, 0x00, 0x30, 0x44, 0x65, 0xb9, 0xe4, 0xfe, 0xe7, 0xc2, 0x06,
	0xcb, 0x82, 0x00 };

uint8_t una_test_utf8_string_scsu_stream4[ 36 ] = {
	0x41, 0xdf, 0x12, 0x81, 0x03, 0x5f, 0x10, 0xdf, 0x1b, 0x03, 0xdf, 0x1c, 0x88, 0x80, 0x0b, 0xbf,
	0xff, 0xff, 0x0d, 0x0a, 0x41, 0x10, 0xdf, 0x12, 0x81, 0x03, 0x5f, 0x10, 0xdf, 0x13, 0xdf, 0x14,
	0x80, 0x15, 0xff, 0x00 };

uint8_t una_test_utf8_string_utf16_stream[ 32 ] = {
	'T', 0, 'h', 0, 'i', 0, 's', 0, ' ', 0, 'i', 0, 's', 0, ' ', 0, 0xe1, 0,
	' ', 0, 't', 0, 'e', 0, 's', 0, 't', 0, '.', 0, 0, 0 };

uint8_t una_test_utf8_string_utf32_stream[ 64 ] = {
	'T', 0, 0, 0, 'h', 0, 0, 0, 'i', 0, 0, 0, 's', 0, 0, 0, ' ', 0, 0, 0,
	'i', 0, 0, 0, 's', 0, 0, 0, ' ', 0, 0, 0, 0xe1, 0, 0, 0, ' ', 0, 0, 0,
	't', 0, 0, 0, 'e', 0, 0, 0, 's', 0, 0, 0, 't', 0, 0, 0, '.', 0, 0, 0, 0, 0, 0, 0 };

uint8_t una_test_utf8_string_utf7_stream[ 20 ] = {
	'T', 'h', 'i', 's', ' ', 'i', 's', ' ', '+', 'A', 'O', 'E', '-', ' ', 't', 'e', 's', 't', '.', 0 };

uint8_t una_test_utf8_string_utf8_stream[ 17 ] = {
	'T', 'h', 'i', 's', ' ', 'i', 's', ' ', 0xc3, 0xa1, ' ', 't', 'e', 's', 't', '.', 0 };

uint16_t una_test_utf8_string_utf16_string[ 16 ] = {
	'T', 'h', 'i', 's', ' ', 'i', 's', ' ', 0xe1, ' ', 't', 'e', 's', 't', '.', 0 };

uint32_t una_test_utf8_string_utf32_string[ 16 ] = {
	'T', 'h', 'i', 's', ' ', 'i', 's', ' ', 0xe1, ' ', 't', 'e', 's', 't', '.', 0 };

uint8_t una_test_utf8_string_utf8_string[ 17 ] = {
	'T', 'h', 'i', 's', ' ', 'i', 's', ' ', 0xc3, 0xa1, ' ', 't', 'e', 's', 't', '.', 0 };

/* Tests the libuna_utf8_string_size_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_byte_stream(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_byte_stream(
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_byte_stream(
	          una_test_utf8_string_byte_stream,
	          15,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_byte_stream(
	          una_test_utf8_string_byte_stream,
	          0,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_byte_stream(
	          NULL,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_byte_stream(
	          una_test_utf8_string_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_byte_stream(
	          una_test_utf8_string_byte_stream,
	          16,
	          -1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_byte_stream(
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

/* Tests the libuna_utf8_string_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_byte_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_byte_stream(
	          utf8_string,
	          32,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_byte_stream(
	          NULL,
	          32,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

/* Tests the libuna_utf8_string_with_index_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_byte_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          15,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          16 - 1,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          NULL,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          0,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_byte_stream,
	          16,
	          -1,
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

/* Tests the libuna_utf8_string_compare_with_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_compare_with_byte_stream(
     void )
{
	uint8_t byte_stream_equal[ 5 ]   = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t byte_stream_great[ 5 ]   = { 'g', 'r', 'e', 'a', 't' };
	uint8_t byte_stream_less[ 4 ]    = { 'l', 'e', 's', 's' };
	uint8_t byte_stream_lesser[ 6 ]  = { 'l', 'e', 's', 's', 'e', 'r' };
	uint8_t byte_stream_more[ 4 ]    = { 'm', 'o', 'r', 'e' };
	uint8_t utf8_string_equal[ 5 ]   = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_string_greater[ 7 ] = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]    = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]    = { 'm', 'o', 'r', 'e' };

	libuna_error_t *error            = NULL;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_compare_with_byte_stream(
	          utf8_string_equal,
	          5,
	          byte_stream_equal,
	          5,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_byte_stream(
	          utf8_string_more,
	          4,
	          byte_stream_less,
	          4,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_byte_stream(
	          utf8_string_less,
	          4,
	          byte_stream_more,
	          4,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_byte_stream(
	          utf8_string_greater,
	          7,
	          byte_stream_great,
	          5,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_byte_stream(
	          utf8_string_less,
	          4,
	          byte_stream_lesser,
	          6,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_compare_with_byte_stream(
	          NULL,
	          17,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_compare_with_byte_stream(
	          una_test_utf8_string_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          una_test_utf8_string_byte_stream,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_compare_with_byte_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          NULL,
	          16,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_compare_with_byte_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_CODEPAGE_WINDOWS_1252,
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

	result = libuna_utf8_string_compare_with_byte_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_byte_stream,
	          16,
	          -1,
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

/* Tests the libuna_utf8_string_size_from_utf7_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_utf7_stream(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_utf7_stream(
	          una_test_utf8_string_utf7_stream,
	          20,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf7_stream(
	          una_test_utf8_string_utf7_stream,
	          19,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf7_stream(
	          una_test_utf8_string_utf7_stream,
	          0,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_utf7_stream(
	          NULL,
	          20,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf7_stream(
	          una_test_utf8_string_utf7_stream,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf7_stream(
	          una_test_utf8_string_utf7_stream,
	          20,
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

/* Tests the libuna_utf8_string_copy_from_utf7_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_utf7_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          una_test_utf8_string_utf7_stream,
	          20,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_utf7_stream(
	          NULL,
	          32,
	          una_test_utf8_string_utf7_stream,
	          20,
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

/* Tests the libuna_utf8_string_with_index_copy_from_utf7_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_utf7_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf7_stream,
	          20,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf7_stream,
	          19,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf7_stream,
	          20 - 1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf7_stream,
	          20,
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

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_utf7_stream,
	          20,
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

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_utf7_stream,
	          20,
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

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          NULL,
	          20,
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

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf7_stream,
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

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf7_stream,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_compare_with_utf7_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_compare_with_utf7_stream(
     void )
{
	uint8_t utf7_stream_equal[ 5 ]   = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf7_stream_great[ 5 ]   = { 'g', 'r', 'e', 'a', 't' };
	uint8_t utf7_stream_less[ 4 ]    = { 'l', 'e', 's', 's' };
	uint8_t utf7_stream_lesser[ 6 ]  = { 'l', 'e', 's', 's', 'e', 'r' };
	uint8_t utf7_stream_more[ 4 ]    = { 'm', 'o', 'r', 'e' };
	uint8_t utf8_string_equal[ 5 ]   = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_string_greater[ 7 ] = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]    = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]    = { 'm', 'o', 'r', 'e' };

	libuna_error_t *error            = NULL;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_compare_with_utf7_stream(
	          utf8_string_equal,
	          5,
	          utf7_stream_equal,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf7_stream(
	          utf8_string_more,
	          4,
	          utf7_stream_less,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf7_stream(
	          utf8_string_less,
	          4,
	          utf7_stream_more,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf7_stream(
	          utf8_string_greater,
	          7,
	          utf7_stream_great,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf7_stream(
	          utf8_string_less,
	          4,
	          utf7_stream_lesser,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_compare_with_utf7_stream(
	          NULL,
	          17,
	          una_test_utf8_string_utf7_stream,
	          20,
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

	result = libuna_utf8_string_compare_with_utf7_stream(
	          una_test_utf8_string_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          una_test_utf8_string_utf7_stream,
	          20,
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

	result = libuna_utf8_string_compare_with_utf7_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          NULL,
	          20,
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

	result = libuna_utf8_string_compare_with_utf7_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf7_stream,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_size_from_utf8_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_utf8_stream(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_utf8_stream(
	          una_test_utf8_string_utf8_stream,
	          17,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf8_stream(
	          una_test_utf8_string_utf8_stream,
	          16,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf8_stream(
	          una_test_utf8_string_utf8_stream,
	          0,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_utf8_stream(
	          NULL,
	          17,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf8_stream(
	          una_test_utf8_string_utf8_stream,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf8_stream(
	          una_test_utf8_string_utf8_stream,
	          17,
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

/* Tests the libuna_utf8_string_copy_from_utf8_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_utf8_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          una_test_utf8_string_utf8_stream,
	          17,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_utf8_stream(
	          NULL,
	          32,
	          una_test_utf8_string_utf8_stream,
	          17,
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

/* Tests the libuna_utf8_string_with_index_copy_from_utf8_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_utf8_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf8_stream,
	          17,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf8_stream,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf8_stream,
	          17 - 1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf8_stream,
	          17,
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

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_utf8_stream,
	          17,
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

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_utf8_stream,
	          17,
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

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          NULL,
	          17,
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

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf8_stream,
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

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf8_stream,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_compare_with_utf8_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_compare_with_utf8_stream(
     void )
{
	uint8_t utf8_stream_equal[ 5 ]   = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_stream_great[ 5 ]   = { 'g', 'r', 'e', 'a', 't' };
	uint8_t utf8_stream_less[ 4 ]    = { 'l', 'e', 's', 's' };
	uint8_t utf8_stream_lesser[ 6 ]  = { 'l', 'e', 's', 's', 'e', 'r' };
	uint8_t utf8_stream_more[ 4 ]    = { 'm', 'o', 'r', 'e' };
	uint8_t utf8_string_equal[ 5 ]   = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_string_greater[ 7 ] = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]    = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]    = { 'm', 'o', 'r', 'e' };

	libuna_error_t *error            = NULL;
	int result                       = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_compare_with_utf8_stream(
	          utf8_string_equal,
	          5,
	          utf8_stream_equal,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf8_stream(
	          utf8_string_more,
	          4,
	          utf8_stream_less,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf8_stream(
	          utf8_string_less,
	          4,
	          utf8_stream_more,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf8_stream(
	          utf8_string_greater,
	          7,
	          utf8_stream_great,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf8_stream(
	          utf8_string_less,
	          4,
	          utf8_stream_lesser,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_compare_with_utf8_stream(
	          NULL,
	          17,
	          una_test_utf8_string_utf8_stream,
	          20,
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

	result = libuna_utf8_string_compare_with_utf8_stream(
	          una_test_utf8_string_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          una_test_utf8_string_utf8_stream,
	          20,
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

	result = libuna_utf8_string_compare_with_utf8_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          NULL,
	          20,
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

	result = libuna_utf8_string_compare_with_utf8_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf8_stream,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_size_from_utf16 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_utf16(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_utf16(
	          una_test_utf8_string_utf16_string,
	          16,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf16(
	          una_test_utf8_string_utf16_string,
	          15,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf16(
	          una_test_utf8_string_utf16_string,
	          0,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_utf16(
	          NULL,
	          16,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf16(
	          una_test_utf8_string_utf16_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf16(
	          una_test_utf8_string_utf16_string,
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

/* Tests the libuna_utf8_string_copy_from_utf16 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_utf16(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_utf16(
	          utf8_string,
	          32,
	          una_test_utf8_string_utf16_string,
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
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_utf16(
	          NULL,
	          32,
	          una_test_utf8_string_utf16_string,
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

/* Tests the libuna_utf8_string_with_index_copy_from_utf16 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_utf16(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_string,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_string,
	          15,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_string,
	          16 - 1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_utf16_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          32,
	          &utf8_string_index,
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

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_compare_with_utf16 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_compare_with_utf16(
     void )
{
	uint16_t utf16_string_equal[ 5 ]  = { 'e', 'q', 'u', 'a', 'l' };
	uint16_t utf16_string_great[ 5 ]  = { 'g', 'r', 'e', 'a', 't' };
	uint16_t utf16_string_less[ 4 ]   = { 'l', 'e', 's', 's' };
	uint16_t utf16_string_lesser[ 6 ] = { 'l', 'e', 's', 's', 'e', 'r' };
	uint16_t utf16_string_more[ 4 ]   = { 'm', 'o', 'r', 'e' };
	uint8_t utf8_string_equal[ 5 ]    = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_string_greater[ 7 ]  = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]     = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]     = { 'm', 'o', 'r', 'e' };

	libuna_error_t *error             = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_compare_with_utf16(
	          utf8_string_equal,
	          5,
	          utf16_string_equal,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16(
	          utf8_string_more,
	          4,
	          utf16_string_less,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16(
	          utf8_string_less,
	          4,
	          utf16_string_more,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16(
	          utf8_string_greater,
	          7,
	          utf16_string_great,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16(
	          utf8_string_less,
	          4,
	          utf16_string_lesser,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_compare_with_utf16(
	          NULL,
	          17,
	          una_test_utf8_string_utf16_string,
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

	result = libuna_utf8_string_compare_with_utf16(
	          una_test_utf8_string_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          una_test_utf8_string_utf16_string,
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

	result = libuna_utf8_string_compare_with_utf16(
	          una_test_utf8_string_utf8_string,
	          17,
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

	result = libuna_utf8_string_compare_with_utf16(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf16_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_size_from_utf16_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_utf16_stream(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_utf16_stream(
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf16_stream(
	          una_test_utf8_string_utf16_stream,
	          30,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf16_stream(
	          una_test_utf8_string_utf16_stream,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_utf16_stream(
	          NULL,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf16_stream(
	          una_test_utf8_string_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf16_stream(
	          una_test_utf8_string_utf16_stream,
	          32,
	          -1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf16_stream(
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

/* Tests the libuna_utf8_string_copy_from_utf16_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_utf16_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_utf16_stream(
	          NULL,
	          32,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

/* Tests the libuna_utf8_string_with_index_copy_from_utf16_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_utf16_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          30,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          32 - 2,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          NULL,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf16_stream,
	          32,
	          -1,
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

/* Tests the libuna_utf8_string_compare_with_utf16_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_compare_with_utf16_stream(
     void )
{
	uint8_t utf16_stream_equal[ 10 ]  = { 'e', 0, 'q', 0, 'u', 0, 'a', 0, 'l', 0 };
	uint8_t utf16_stream_great[ 10 ]  = { 'g', 0, 'r', 0, 'e', 0, 'a', 0, 't', 0 };
	uint8_t utf16_stream_less[ 8 ]    = { 'l', 0, 'e', 0, 's', 0, 's', 0 };
	uint8_t utf16_stream_lesser[ 12 ] = { 'l', 0, 'e', 0, 's', 0, 's', 0, 'e', 0, 'r', 0 };
	uint8_t utf16_stream_more[ 8 ]    = { 'm', 0, 'o', 0, 'r', 0, 'e', 0 };
	uint8_t utf8_string_equal[ 5 ]    = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_string_greater[ 7 ]  = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]     = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]     = { 'm', 'o', 'r', 'e' };

	libuna_error_t *error     = NULL;
	int result                = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_compare_with_utf16_stream(
	          utf8_string_equal,
	          5,
	          utf16_stream_equal,
	          10,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16_stream(
	          utf8_string_more,
	          4,
	          utf16_stream_less,
	          8,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16_stream(
	          utf8_string_less,
	          4,
	          utf16_stream_more,
	          8,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16_stream(
	          utf8_string_greater,
	          7,
	          utf16_stream_great,
	          10,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16_stream(
	          utf8_string_less,
	          4,
	          utf16_stream_lesser,
	          12,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_compare_with_utf16_stream(
	          NULL,
	          17,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf16_stream(
	          una_test_utf8_string_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          una_test_utf8_string_utf16_stream,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf16_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          NULL,
	          32,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf16_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf16_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf16_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf16_stream,
	          32,
	          -1,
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

/* Tests the libuna_utf8_string_size_from_utf32 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_utf32(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_utf32(
	          una_test_utf8_string_utf32_string,
	          16,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf32(
	          una_test_utf8_string_utf32_string,
	          15,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf32(
	          una_test_utf8_string_utf32_string,
	          0,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_utf32(
	          NULL,
	          16,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf32(
	          una_test_utf8_string_utf32_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf32(
	          una_test_utf8_string_utf32_string,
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

/* Tests the libuna_utf8_string_copy_from_utf32 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_utf32(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_utf32(
	          utf8_string,
	          32,
	          una_test_utf8_string_utf32_string,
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
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_utf32(
	          NULL,
	          32,
	          una_test_utf8_string_utf32_string,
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

/* Tests the libuna_utf8_string_with_index_copy_from_utf32 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_utf32(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_string,
	          16,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_string,
	          15,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_string,
	          16 - 1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_utf32_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          32,
	          &utf8_string_index,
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

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_string,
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

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_compare_with_utf32 function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_compare_with_utf32(
     void )
{
	uint32_t utf32_string_equal[ 5 ]  = { 'e', 'q', 'u', 'a', 'l' };
	uint32_t utf32_string_great[ 5 ]  = { 'g', 'r', 'e', 'a', 't' };
	uint32_t utf32_string_less[ 4 ]   = { 'l', 'e', 's', 's' };
	uint32_t utf32_string_lesser[ 6 ] = { 'l', 'e', 's', 's', 'e', 'r' };
	uint32_t utf32_string_more[ 4 ]   = { 'm', 'o', 'r', 'e' };
	uint8_t utf8_string_equal[ 5 ]    = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_string_greater[ 7 ]  = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]     = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]     = { 'm', 'o', 'r', 'e' };

	libuna_error_t *error             = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_compare_with_utf32(
	          utf8_string_equal,
	          5,
	          utf32_string_equal,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32(
	          utf8_string_more,
	          4,
	          utf32_string_less,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32(
	          utf8_string_less,
	          4,
	          utf32_string_more,
	          4,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32(
	          utf8_string_greater,
	          7,
	          utf32_string_great,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32(
	          utf8_string_less,
	          4,
	          utf32_string_lesser,
	          6,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_compare_with_utf32(
	          NULL,
	          17,
	          una_test_utf8_string_utf32_string,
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

	result = libuna_utf8_string_compare_with_utf32(
	          una_test_utf8_string_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          una_test_utf8_string_utf32_string,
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

	result = libuna_utf8_string_compare_with_utf32(
	          una_test_utf8_string_utf8_string,
	          17,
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

	result = libuna_utf8_string_compare_with_utf32(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf32_string,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_utf8_string_size_from_utf32_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_utf32_stream(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_utf32_stream(
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf32_stream(
	          una_test_utf8_string_utf32_stream,
	          60,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf32_stream(
	          una_test_utf8_string_utf32_stream,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_utf32_stream(
	          NULL,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf32_stream(
	          una_test_utf8_string_utf32_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_ENDIAN_LITTLE,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf32_stream(
	          una_test_utf8_string_utf32_stream,
	          64,
	          -1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_utf32_stream(
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

/* Tests the libuna_utf8_string_copy_from_utf32_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_utf32_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_utf32_stream(
	          NULL,
	          32,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

/* Tests the libuna_utf8_string_with_index_copy_from_utf32_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_utf32_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          60,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          64 - 4,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 17 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          una_test_utf8_string_utf8_string,
	          utf8_string,
	          sizeof( uint8_t ) * 17 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          NULL,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          0,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_utf32_stream,
	          64,
	          -1,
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

/* Tests the libuna_utf8_string_compare_with_utf32_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_compare_with_utf32_stream(
     void )
{
	uint8_t utf32_stream_equal[ 20 ]  = { 'e', 0, 0, 0, 'q', 0, 0, 0, 'u', 0, 0, 0, 'a', 0, 0, 0, 'l', 0, 0, 0 };
	uint8_t utf32_stream_great[ 20 ]  = { 'g', 0, 0, 0, 'r', 0, 0, 0, 'e', 0, 0, 0, 'a', 0, 0, 0, 't', 0, 0, 0 };
	uint8_t utf32_stream_less[ 16 ]   = { 'l', 0, 0, 0, 'e', 0, 0, 0, 's', 0, 0, 0, 's', 0, 0, 0 };
	uint8_t utf32_stream_lesser[ 24 ] = { 'l', 0, 0, 0, 'e', 0, 0, 0, 's', 0, 0, 0, 's', 0, 0, 0, 'e', 0, 0, 0, 'r', 0, 0, 0 };
	uint8_t utf32_stream_more[ 16 ]   = { 'm', 0, 0, 0, 'o', 0, 0, 0, 'r', 0, 0, 0, 'e', 0, 0, 0 };
	uint8_t utf8_string_equal[ 5 ]    = { 'e', 'q', 'u', 'a', 'l' };
	uint8_t utf8_string_greater[ 7 ]  = { 'g', 'r', 'e', 'a', 't', 'e', 'r' };
	uint8_t utf8_string_less[ 4 ]     = { 'l', 'e', 's', 's' };
	uint8_t utf8_string_more[ 4 ]     = { 'm', 'o', 'r', 'e' };

	libuna_error_t *error             = NULL;
	int result                        = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_compare_with_utf32_stream(
	          utf8_string_equal,
	          5,
	          utf32_stream_equal,
	          20,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32_stream(
	          utf8_string_more,
	          4,
	          utf32_stream_less,
	          16,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32_stream(
	          utf8_string_less,
	          4,
	          utf32_stream_more,
	          16,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32_stream(
	          utf8_string_greater,
	          7,
	          utf32_stream_great,
	          20,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_GREATER );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32_stream(
	          utf8_string_less,
	          4,
	          utf32_stream_lesser,
	          24,
	          LIBUNA_ENDIAN_LITTLE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_LESS );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_compare_with_utf32_stream(
	          NULL,
	          17,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf32_stream(
	          una_test_utf8_string_utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          una_test_utf8_string_utf32_stream,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf32_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          NULL,
	          64,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf32_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf32_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf32_stream(
	          una_test_utf8_string_utf8_string,
	          17,
	          una_test_utf8_string_utf32_stream,
	          64,
	          -1,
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

/* Tests the libuna_utf8_string_size_from_scsu_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_size_from_scsu_stream(
     void )
{
	libuna_error_t *error   = NULL;
	size_t utf8_string_size = 0;
	int result              = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_size_from_scsu_stream(
	          una_test_utf8_string_scsu_stream1,
	          10,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 12 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_scsu_stream(
	          una_test_utf8_string_scsu_stream2,
	          8,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 13 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_scsu_stream(
	          una_test_utf8_string_scsu_stream3,
	          179,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 349 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_scsu_stream(
	          una_test_utf8_string_scsu_stream4,
	          36,
	          &utf8_string_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_size",
	 utf8_string_size,
	 (size_t) 39 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	result = libuna_utf8_string_size_from_scsu_stream(
	          NULL,
	          64,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_scsu_stream(
	          una_test_utf8_string_scsu_stream1,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_size,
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

	result = libuna_utf8_string_size_from_scsu_stream(
	          una_test_utf8_string_scsu_stream1,
	          64,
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

/* Tests the libuna_utf8_string_copy_from_scsu_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_copy_from_scsu_stream(
     void )
{
	uint8_t utf8_string[ 32 ];

	uint8_t expected_utf8_string1[ 12 ] = {
		0xc3, 0x96, 'l', ' ', 'f', 'l', 'i', 'e', 0xc3, 0x9f, 't', 0 };

	libuna_error_t *error = NULL;
	int result            = 0;

	/* Test regular cases
	 */
	result = libuna_utf8_string_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          una_test_utf8_string_scsu_stream1,
	          10,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          expected_utf8_string1,
	          utf8_string,
	          sizeof( uint8_t ) * 12 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_utf8_string_copy_from_scsu_stream(
	          NULL,
	          32,
	          una_test_utf8_string_scsu_stream1,
	          10,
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

/* Tests the libuna_utf8_string_with_index_copy_from_scsu_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_with_index_copy_from_scsu_stream(
     void )
{
	uint8_t utf8_string[ 512 ];

	uint8_t expected_utf8_string1[ 12 ] = {
		0xc3, 0x96, 'l', ' ', 'f', 'l', 'i', 'e', 0xc3, 0x9f, 't', 0 };
	uint8_t expected_utf8_string2[ 13 ] = {
		0xd0, 0x9c, 0xd0, 0xbe, 0xd1, 0x81, 0xd0, 0xba, 0xd0, 0xb2, 0xd0, 0xb0, 0 };
	uint8_t expected_utf8_string3[ 349 ] = {
		0xe3, 0x80, 0x80, 0xe2, 0x99, 0xaa, 0xe3, 0x83, 0xaa, 0xe3, 0x83, 0xb3, 0xe3, 0x82, 0xb4, 0xe5,
		0x8f, 0xaf, 0xe6, 0x84, 0x9b, 0xe3, 0x81, 0x84, 0xe3, 0x82, 0x84, 0xe5, 0x8f, 0xaf, 0xe6, 0x84,
		0x9b, 0xe3, 0x81, 0x84, 0xe3, 0x82, 0x84, 0xe3, 0x83, 0xaa, 0xe3, 0x83, 0xb3, 0xe3, 0x82, 0xb4,
		0xe3, 0x80, 0x82, 0xe5, 0x8d, 0x8a, 0xe4, 0xb8, 0x96, 0xe7, 0xb4, 0x80, 0xe3, 0x82, 0x82, 0xe5,
		0x89, 0x8d, 0xe3, 0x81, 0xab, 0xe6, 0xb5, 0x81, 0xe8, 0xa1, 0x8c, 0xe3, 0x81, 0x97, 0xe3, 0x81,
		0x9f, 0xe3, 0x80, 0x8c, 0xe3, 0x83, 0xaa, 0xe3, 0x83, 0xb3, 0xe3, 0x82, 0xb4, 0xe3, 0x81, 0xae,
		0xe6, 0xad, 0x8c, 0xe3, 0x80, 0x8d, 0xe3, 0x81, 0x8c, 0xe3, 0x81, 0xb4, 0xe3, 0x81, 0xa3, 0xe3,
		0x81, 0x9f, 0xe3, 0x82, 0x8a, 0xe3, 0x81, 0x99, 0xe3, 0x82, 0x8b, 0xe3, 0x81, 0x8b, 0xe3, 0x82,
		0x82, 0xe3, 0x81, 0x97, 0xe3, 0x82, 0x8c, 0xe3, 0x81, 0xaa, 0xe3, 0x81, 0x84, 0xe3, 0x80, 0x82,
		0xe7, 0xb1, 0xb3, 0xe3, 0x82, 0xa2, 0xe3, 0x83, 0x83, 0xe3, 0x83, 0x97, 0xe3, 0x83, 0xab, 0xe3,
		0x82, 0xb3, 0xe3, 0x83, 0xb3, 0xe3, 0x83, 0x94, 0xe3, 0x83, 0xa5, 0xe3, 0x83, 0xbc, 0xe3, 0x82,
		0xbf, 0xe7, 0xa4, 0xbe, 0xe3, 0x81, 0xae, 0xe3, 0x83, 0x91, 0xe3, 0x82, 0xbd, 0xe3, 0x82, 0xb3,
		0xe3, 0x83, 0xb3, 0xe3, 0x80, 0x8c, 0xe3, 0x83, 0x9e, 0xe3, 0x83, 0x83, 0xe3, 0x82, 0xaf, 0xef,
		0xbc, 0x88, 0xe3, 0x83, 0x9e, 0xe3, 0x83, 0x83, 0xe3, 0x82, 0xad, 0xe3, 0x83, 0xb3, 0xe3, 0x83,
		0x88, 0xe3, 0x83, 0x83, 0xe3, 0x82, 0xb7, 0xe3, 0x83, 0xa5, 0xef, 0xbc, 0x89, 0xe3, 0x80, 0x8d,
		0xe3, 0x82, 0x92, 0xe3, 0x80, 0x81, 0xe3, 0x81, 0x93, 0xe3, 0x82, 0x88, 0xe3, 0x81, 0xaa, 0xe3,
		0x81, 0x8f, 0xe6, 0x84, 0x9b, 0xe3, 0x81, 0x99, 0xe3, 0x82, 0x8b, 0xe4, 0xba, 0xba, 0xe3, 0x81,
		0x9f, 0xe3, 0x81, 0xa1, 0xe3, 0x81, 0xae, 0xe3, 0x81, 0x93, 0xe3, 0x81, 0xa8, 0xe3, 0x81, 0xa0,
		0xe3, 0x80, 0x82, 0xe3, 0x80, 0x8c, 0xe3, 0x82, 0xa2, 0xe3, 0x83, 0x83, 0xe3, 0x83, 0x97, 0xe3,
		0x83, 0xab, 0xe4, 0xbf, 0xa1, 0xe8, 0x80, 0x85, 0xe3, 0x80, 0x8d, 0xe3, 0x81, 0xaa, 0xe3, 0x82,
		0x93, 0xe3, 0x81, 0xa6, 0xe8, 0xa8, 0x80, 0xe3, 0x81, 0x84, 0xe6, 0x96, 0xb9, 0xe3, 0x81, 0xbe,
		0xe3, 0x81, 0xa7, 0xe3, 0x81, 0x82, 0xe3, 0x82, 0x8b, 0xe3, 0x80, 0x82, 0 };
	uint8_t expected_utf8_string4[ 41 ] = {
		'A', 0xc3, 0x9f, 0xd0, 0x81, 0xc5, 0x9f, 0xc3, 0x9f, 0xc7, 0x9f, 0xef, 0x80, 0x80, 0xf4, 0x8f,
		0xbf, 0xbf, '\r', '\n', 'A', 0xc3, 0x9f, 0xd0, 0x81, 0xc5, 0x9f, 0xc3, 0x9f, 0xc7, 0x9f, 0xef,
		0x80, 0x80, 0xf4, 0x8f, 0xbf, 0xbf, 0 };

	libuna_error_t *error    = NULL;
	size_t utf8_string_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream1,
	          10,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 12 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          expected_utf8_string1,
	          utf8_string,
	          sizeof( uint8_t ) * 12 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream2,
	          8,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 13 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          expected_utf8_string2,
	          utf8_string,
	          sizeof( uint8_t ) * 13 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          512,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream3,
	          179,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 349 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          expected_utf8_string3,
	          utf8_string,
	          sizeof( uint8_t ) * 349 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          64,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream4,
	          36,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 39 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          expected_utf8_string4,
	          utf8_string,
	          sizeof( uint8_t ) * 39 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test input without end-of-string character
	 */

	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream1,
	          10 - 1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "utf8_string_index",
	 utf8_string_index,
	 (size_t) 12 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          expected_utf8_string1,
	          utf8_string,
	          sizeof( uint8_t ) * 12 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	utf8_string_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          NULL,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream1,
	          10,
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

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          (size_t) SSIZE_MAX + 1,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream1,
	          10,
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

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          NULL,
	          una_test_utf8_string_scsu_stream1,
	          10,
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

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          NULL,
	          9,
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

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream1,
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

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          utf8_string,
	          32,
	          &utf8_string_index,
	          una_test_utf8_string_scsu_stream1,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests edge cases, BOM handling, SCSU tags, and error paths for utf8 string functions
 * Returns 1 if successful or 0 if not
 */
int una_test_utf8_string_edge_cases(
     void )
{
	libuna_utf8_character_t out_buf[ 64 ];
	libuna_utf8_character_t ok_str[ 2 ]          = { 'A', 0 };
	libuna_utf8_character_t bad_str[ 2 ]         = { 0xff, 0 };
	uint8_t byte_ok[ 2 ]                    = { 'A', 0 };
	uint8_t byte_bad[ 1 ]                   = { 0x81 };
	uint8_t utf7_ok[ 2 ]                    = { 'A', 0 };
	uint8_t utf7_bad[ 2 ]                   = { 0x80, 0 };
	uint8_t utf8s_bom[ 5 ]                  = { 0xef, 0xbb, 0xbf, 'A', 0 };
	uint8_t utf8s_bad[ 2 ]                  = { 0xff, 0 };
	uint8_t utf16s_be_bom[ 6 ]              = { 0xfe, 0xff, 0x00, 'A', 0x00, 0x00 };
	uint8_t utf16s_le_bom[ 6 ]              = { 0xff, 0xfe, 'A', 0x00, 0x00, 0x00 };
	uint8_t utf16s_unpair[ 4 ]              = { 0x00, 0xd8, 0x00, 0x00 };
	uint8_t utf16s_bad[ 4 ]                 = { 0x00, 0xd8, 0x41, 0x00 };
	uint8_t utf32s_be_bom[ 12 ]             = { 0x00, 0x00, 0xfe, 0xff, 0x00, 0x00, 0x00, 'A', 0x00, 0x00, 0x00, 0x00 };
	uint8_t utf32s_le_bom[ 12 ]             = { 0xff, 0xfe, 0x00, 0x00, 'A', 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
	uint8_t utf32s_bad[ 4 ]                 = { 0x00, 0x00, 0x11, 0x00 };
	uint8_t scsu_nonul[ 1 ]                 = { 'A' };
	uint8_t scsu_uqu_udx[ 10 ]              = { 0x0f, 0xf0, 0x00, 'A', 0xf1, 0x00, 0x01, 0x80, 0x00, 0x00 };
	uint8_t scsu_t1[ 2 ]                    = { 0x0f, 0x00 };
	uint8_t scsu_t2[ 2 ]                    = { 0x0f, 0xe8 };
	uint8_t scsu_t3[ 3 ]                    = { 0x0f, 0xf0, 0x00 };
	uint8_t scsu_t4[ 3 ]                    = { 0x0f, 0xf1, 0x00 };
	uint8_t scsu_t5[ 1 ]                    = { 0x01 };
	uint8_t scsu_t6[ 2 ]                    = { 0x0b, 0x00 };
	uint8_t scsu_t7[ 2 ]                    = { 0x0e, 0x00 };
	uint8_t scsu_t8[ 1 ]                    = { 0x18 };
	uint8_t scsu_bad_uni[ 3 ]               = { 0x0e, 0xd8, 0x00 };
	uint8_t *scsu_errs[ 9 ];
	size_t scsu_err_sizes[ 9 ]              = { 2, 2, 3, 3, 1, 2, 2, 1, 3 };
	libuna_utf16_character_t utf16_ok[ 2 ]  = { 'A', 0 };
	libuna_utf16_character_t utf16_bad[ 2 ] = { 0xd800, 0 };
	libuna_utf32_character_t utf32_ok[ 2 ]  = { 'A', 0 };
	libuna_utf32_character_t utf32_bad[ 2 ] = { 0x00110000UL, 0 };

	libuna_error_t *error                   = NULL;
	size_t idx                              = 0;
	size_t out_index                        = 0;
	size_t out_size                         = 0;
	int result                              = 0;

	result = libuna_utf8_string_size_from_byte_stream(
	          byte_bad,
	          1,
	          -1,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          out_buf,
	          1,
	          &out_index,
	          byte_ok,
	          2,
	          LIBUNA_CODEPAGE_ASCII,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_byte_stream(
	          out_buf,
	          64,
	          &out_index,
	          byte_bad,
	          1,
	          -1,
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

	result = libuna_utf8_string_compare_with_byte_stream(
	          ok_str,
	          2,
	          byte_ok,
	          2,
	          LIBUNA_CODEPAGE_ASCII,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_byte_stream(
	          bad_str,
	          2,
	          byte_ok,
	          2,
	          LIBUNA_CODEPAGE_ASCII,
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

	result = libuna_utf8_string_compare_with_byte_stream(
	          ok_str,
	          2,
	          byte_bad,
	          1,
	          -1,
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

	result = libuna_utf8_string_size_from_utf7_stream(
	          utf7_bad,
	          2,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          out_buf,
	          1,
	          &out_index,
	          utf7_ok,
	          2,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf7_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf7_bad,
	          2,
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

	result = libuna_utf8_string_compare_with_utf7_stream(
	          ok_str,
	          2,
	          utf7_ok,
	          2,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf7_stream(
	          bad_str,
	          2,
	          utf7_ok,
	          2,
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

	result = libuna_utf8_string_compare_with_utf7_stream(
	          ok_str,
	          2,
	          utf7_bad,
	          2,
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

	result = libuna_utf8_string_size_from_utf8_stream(
	          utf8s_bom,
	          5,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf8s_bom,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf8_stream(
	          ok_str,
	          2,
	          utf8s_bom,
	          5,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf8_stream(
	          utf8s_bad,
	          2,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          out_buf,
	          1,
	          &out_index,
	          utf8s_bom,
	          5,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf8_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf8s_bad,
	          2,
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

	result = libuna_utf8_string_compare_with_utf8_stream(
	          bad_str,
	          2,
	          utf8s_bom,
	          5,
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

	result = libuna_utf8_string_compare_with_utf8_stream(
	          ok_str,
	          2,
	          utf8s_bad,
	          2,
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

	result = libuna_utf8_string_size_from_utf16(
	          utf16_bad,
	          2,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          out_buf,
	          1,
	          &out_index,
	          utf16_ok,
	          2,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16(
	          out_buf,
	          64,
	          &out_index,
	          utf16_bad,
	          2,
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

	result = libuna_utf8_string_compare_with_utf16(
	          ok_str,
	          2,
	          utf16_ok,
	          2,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16(
	          bad_str,
	          2,
	          utf16_ok,
	          2,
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

	result = libuna_utf8_string_compare_with_utf16(
	          ok_str,
	          2,
	          utf16_bad,
	          2,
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

	result = libuna_utf8_string_size_from_utf16_stream(
	          utf16s_be_bom,
	          6,
	          0,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf16s_be_bom,
	          6,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16_stream(
	          ok_str,
	          2,
	          utf16s_be_bom,
	          6,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf16_stream(
	          utf16s_le_bom,
	          6,
	          0,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf16s_le_bom,
	          6,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf16_stream(
	          ok_str,
	          2,
	          utf16s_le_bom,
	          6,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf16_stream(
	          utf16s_unpair,
	          4,
	          LIBUNA_ENDIAN_LITTLE | LIBUNA_UTF16_STREAM_ALLOW_UNPAIRED_SURROGATE,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf16s_unpair,
	          4,
	          LIBUNA_ENDIAN_LITTLE | LIBUNA_UTF16_STREAM_ALLOW_UNPAIRED_SURROGATE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf16_stream(
	          utf16s_le_bom,
	          6,
	          0xff,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf16s_le_bom,
	          6,
	          0xff,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          out_buf,
	          1,
	          &out_index,
	          utf16s_le_bom,
	          6,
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

	result = libuna_utf8_string_size_from_utf16_stream(
	          utf16s_bad,
	          4,
	          LIBUNA_ENDIAN_LITTLE,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf16_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf16s_bad,
	          4,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf16_stream(
	          ok_str,
	          2,
	          utf16s_le_bom,
	          6,
	          0xff,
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

	result = libuna_utf8_string_compare_with_utf16_stream(
	          bad_str,
	          2,
	          utf16s_le_bom,
	          6,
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

	result = libuna_utf8_string_compare_with_utf16_stream(
	          ok_str,
	          2,
	          utf16s_bad,
	          4,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_size_from_utf32(
	          utf32_bad,
	          2,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          out_buf,
	          1,
	          &out_index,
	          utf32_ok,
	          2,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32(
	          out_buf,
	          64,
	          &out_index,
	          utf32_bad,
	          2,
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

	result = libuna_utf8_string_compare_with_utf32(
	          ok_str,
	          2,
	          utf32_ok,
	          2,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32(
	          bad_str,
	          2,
	          utf32_ok,
	          2,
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

	result = libuna_utf8_string_compare_with_utf32(
	          ok_str,
	          2,
	          utf32_bad,
	          2,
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

	result = libuna_utf8_string_size_from_utf32_stream(
	          utf32s_be_bom,
	          12,
	          0,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf32s_be_bom,
	          12,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32_stream(
	          ok_str,
	          2,
	          utf32s_be_bom,
	          12,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf32_stream(
	          utf32s_le_bom,
	          12,
	          0,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf32s_le_bom,
	          12,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_compare_with_utf32_stream(
	          ok_str,
	          2,
	          utf32s_le_bom,
	          12,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 LIBUNA_COMPARE_EQUAL );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_utf32_stream(
	          utf32s_le_bom,
	          12,
	          0xff,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf32s_le_bom,
	          12,
	          0xff,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          out_buf,
	          1,
	          &out_index,
	          utf32s_le_bom,
	          12,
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

	result = libuna_utf8_string_size_from_utf32_stream(
	          utf32s_bad,
	          4,
	          LIBUNA_ENDIAN_LITTLE,
	          &out_size,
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

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_utf32_stream(
	          out_buf,
	          64,
	          &out_index,
	          utf32s_bad,
	          4,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_compare_with_utf32_stream(
	          ok_str,
	          2,
	          utf32s_le_bom,
	          12,
	          0xff,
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

	result = libuna_utf8_string_compare_with_utf32_stream(
	          bad_str,
	          2,
	          utf32s_le_bom,
	          12,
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

	result = libuna_utf8_string_compare_with_utf32_stream(
	          ok_str,
	          2,
	          utf32s_bad,
	          4,
	          LIBUNA_ENDIAN_LITTLE,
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

	result = libuna_utf8_string_size_from_scsu_stream(
	          scsu_nonul,
	          0,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_utf8_string_size_from_scsu_stream(
	          scsu_nonul,
	          1,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          out_buf,
	          64,
	          &out_index,
	          scsu_nonul,
	          1,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          out_buf,
	          1,
	          &out_index,
	          scsu_nonul,
	          1,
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

	result = libuna_utf8_string_size_from_scsu_stream(
	          scsu_uqu_udx,
	          9,
	          &out_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          out_buf,
	          64,
	          &out_index,
	          scsu_uqu_udx,
	          9,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	out_index = 0;

	result = libuna_utf8_string_with_index_copy_from_scsu_stream(
	          out_buf,
	          1,
	          &out_index,
	          scsu_uqu_udx,
	          9,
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

	scsu_errs[ 0 ] = scsu_t1;
	scsu_errs[ 1 ] = scsu_t2;
	scsu_errs[ 2 ] = scsu_t3;
	scsu_errs[ 3 ] = scsu_t4;
	scsu_errs[ 4 ] = scsu_t5;
	scsu_errs[ 5 ] = scsu_t6;
	scsu_errs[ 6 ] = scsu_t7;
	scsu_errs[ 7 ] = scsu_t8;
	scsu_errs[ 8 ] = scsu_bad_uni;

	for( idx = 0;
	     idx < 9;
	     idx++ )
	{
		result = libuna_utf8_string_size_from_scsu_stream(
		          scsu_errs[ idx ],
		          scsu_err_sizes[ idx ],
		          &out_size,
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

		out_index = 0;

		result = libuna_utf8_string_with_index_copy_from_scsu_stream(
		          out_buf,
		          64,
		          &out_index,
		          scsu_errs[ idx ],
		          scsu_err_sizes[ idx ],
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
	}
	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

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

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_byte_stream",
	 una_test_utf8_string_size_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_byte_stream",
	 una_test_utf8_string_copy_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_byte_stream",
	 una_test_utf8_string_with_index_copy_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_compare_with_byte_stream",
	 una_test_utf8_string_compare_with_byte_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_utf7_stream",
	 una_test_utf8_string_size_from_utf7_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_utf7_stream",
	 una_test_utf8_string_copy_from_utf7_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_utf7_stream",
	 una_test_utf8_string_with_index_copy_from_utf7_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_compare_with_utf7_stream",
	 una_test_utf8_string_compare_with_utf7_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_utf8_stream",
	 una_test_utf8_string_size_from_utf8_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_utf8_stream",
	 una_test_utf8_string_copy_from_utf8_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_utf8_stream",
	 una_test_utf8_string_with_index_copy_from_utf8_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_compare_with_utf8_stream",
	 una_test_utf8_string_compare_with_utf8_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_utf16",
	 una_test_utf8_string_size_from_utf16 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_utf16",
	 una_test_utf8_string_copy_from_utf16 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_utf16",
	 una_test_utf8_string_with_index_copy_from_utf16 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_compare_with_utf16",
	 una_test_utf8_string_compare_with_utf16 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_utf16_stream",
	 una_test_utf8_string_size_from_utf16_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_utf16_stream",
	 una_test_utf8_string_copy_from_utf16_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_utf16_stream",
	 una_test_utf8_string_with_index_copy_from_utf16_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_compare_with_utf16_stream",
	 una_test_utf8_string_compare_with_utf16_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_utf32",
	 una_test_utf8_string_size_from_utf32 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_utf32",
	 una_test_utf8_string_copy_from_utf32 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_utf32",
	 una_test_utf8_string_with_index_copy_from_utf32 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_compare_with_utf32",
	 una_test_utf8_string_compare_with_utf32 );

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_utf32_stream",
	 una_test_utf8_string_size_from_utf32_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_utf32_stream",
	 una_test_utf8_string_copy_from_utf32_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_utf32_stream",
	 una_test_utf8_string_with_index_copy_from_utf32_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_compare_with_utf32_stream",
	 una_test_utf8_string_compare_with_utf32_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_size_from_scsu_stream",
	 una_test_utf8_string_size_from_scsu_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_copy_from_scsu_stream",
	 una_test_utf8_string_copy_from_scsu_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_with_index_copy_from_scsu_stream",
	 una_test_utf8_string_with_index_copy_from_scsu_stream );

	UNA_TEST_RUN(
	 "libuna_utf8_string_edge_cases",
	 una_test_utf8_string_edge_cases );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

