/*
 * Library base64 stream functions test program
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

#if defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT )

int libuna_base64_character_copy_to_sixtet(
     uint32_t base64_character,
     uint8_t *base64_sixtet,
     uint32_t base64_variant,
     libcerror_error_t **error );

#endif /* defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT ) */

uint8_t una_test_base64_stream_byte_stream[ 16 ] = {
	'T', 'h', 'i', 's', ' ', 'i', 's', ' ', 0xc3, 0xa1, ' ', 't', 'e', 's', 't', '.' };

uint8_t una_test_base64_stream_rfc1421_byte_stream[ 25 ] = {
	'V', 'G', 'h', 'p', 'c', 'y', 'B', 'p', 'c', 'y', 'D', 'D', 'o', 'S', 'B', '0', 'Z', 'X', 'N', '0',
        'L', 'g', '=', '=', '\n' };

uint8_t una_test_base64_stream_rfc1642_byte_stream[ 22 ] = {
	'V', 'G', 'h', 'p', 'c', 'y', 'B', 'p', 'c', 'y', 'D', 'D', 'o', 'S', 'B', '0', 'Z', 'X', 'N', '0',
        'L', 'g' };

uint8_t una_test_base64_stream_rfc1421_utf16be_stream[ 48 ] = {
	0, 'V', 0, 'G', 0, 'h', 0, 'p', 0, 'c', 0, 'y', 0, 'B', 0, 'p', 0, 'c', 0, 'y', 0, 'D', 0, 'D',
        0, 'o', 0, 'S', 0, 'B', 0, '0', 0, 'Z', 0, 'X', 0, 'N', 0, '0', 0, 'L', 0, 'g', 0, '=', 0, '=' };

uint8_t una_test_base64_stream_rfc1421_utf16le_stream[ 48 ] = {
	'V', 0, 'G', 0, 'h', 0, 'p', 0, 'c', 0, 'y', 0, 'B', 0, 'p', 0, 'c', 0, 'y', 0, 'D', 0, 'D', 0,
        'o', 0, 'S', 0, 'B', 0, '0', 0, 'Z', 0, 'X', 0, 'N', 0, '0', 0, 'L', 0, 'g', 0, '=', 0, '=', 0 };

uint8_t una_test_base64_stream_rfc1421_utf32be_stream[ 96 ] = {
	0, 0, 0, 'V', 0, 0, 0, 'G', 0, 0, 0, 'h', 0, 0, 0, 'p', 0, 0, 0, 'c', 0, 0, 0, 'y', 0, 0, 0, 'B',
        0, 0, 0, 'p', 0, 0, 0, 'c', 0, 0, 0, 'y', 0, 0, 0, 'D', 0, 0, 0, 'D', 0, 0, 0, 'o', 0, 0, 0, 'S',
        0, 0, 0, 'B', 0, 0, 0, '0', 0, 0, 0, 'Z', 0, 0, 0, 'X', 0, 0, 0, 'N', 0, 0, 0, '0', 0, 0, 0, 'L',
        0, 0, 0, 'g', 0, 0, 0, '=', 0, 0, 0, '=' };

uint8_t una_test_base64_stream_rfc1421_utf32le_stream[ 96 ] = {
	'V', 0, 0, 0, 'G', 0, 0, 0, 'h', 0, 0, 0, 'p', 0, 0, 0, 'c', 0, 0, 0, 'y', 0, 0, 0, 'B', 0, 0, 0,
        'p', 0, 0, 0, 'c', 0, 0, 0, 'y', 0, 0, 0, 'D', 0, 0, 0, 'D', 0, 0, 0, 'o', 0, 0, 0, 'S', 0, 0, 0,
        'B', 0, 0, 0, '0', 0, 0, 0, 'Z', 0, 0, 0, 'X', 0, 0, 0, 'N', 0, 0, 0, '0', 0, 0, 0, 'L', 0, 0, 0,
        'g', 0, 0, 0, '=', 0, 0, 0, '=', 0, 0, 0 };

#if defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT )

/* Tests the libuna_base64_character_copy_to_sixtet function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_character_copy_to_sixtet(
     void )
{
	libcerror_error_t *error = NULL;
	uint8_t base64_sixtet    = 0;
	int result               = 0;

	/* Test regular cases
	 */
	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 'A',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 'J',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 9 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 'S',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 18 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 'a',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 26 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 'j',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 35 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 's',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 44 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) '0',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 52 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) '+',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 62 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) '/',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 63 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) '-',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_URL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 62 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 0xffffffffUL,
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) '#',
	          &base64_sixtet,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	base64_sixtet = 0;

	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 'A',
	          NULL,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid alphabet
	 */
	result = libuna_base64_character_copy_to_sixtet(
	          (uint32_t) 'A',
	          &base64_sixtet,
	          0x000f0000UL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "result",
	 base64_sixtet,
	 0 );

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

/* Tests the libuna_base64_triplet_copy_from_base64_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_triplet_copy_from_base64_stream(
     void )
{
	uint8_t invalid_stream[ 4 ] = { '!', 'A', 'A', 'A' };
	uint8_t pad_ok[ 4 ]         = { 'A', 'A', '=', '=' };
	uint8_t pad_stream1[ 4 ]    = { 'A', 'A', '=', 'A' };
	uint8_t pad_stream2[ 4 ]    = { 'A', 'A', '!', '=' };
	uint8_t pad_stream3[ 4 ]    = { 'A', 'A', 'A', '!' };
	uint8_t pad_stream4[ 4 ]    = { 'A', '!', 'A', 'A' };
	uint8_t short_stream[ 3 ]   = { 'A', 'A', 'A' };

	libcerror_error_t *error    = NULL;
	size_t base64_stream_index  = 0;
	uint32_t base64_triplet     = 0;
	uint8_t padding_size        = 0;
	int result                  = 0;

	/* Test regular cases
	 */
	base64_triplet      = 0;
	base64_stream_index = 0;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x00546869UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 4 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_triplet      = 0;
	base64_stream_index = 0;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_utf16be_stream,
	          48,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x00546869UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 8 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_triplet      = 0;
	base64_stream_index = 0;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_utf16le_stream,
	          48,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x00546869UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 8 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_triplet      = 0;
	base64_stream_index = 0;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_utf32be_stream,
	          96,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x00546869UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 16 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_triplet      = 0;
	base64_stream_index = 0;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_utf32le_stream,
	          96,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x00546869UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 16 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_triplet      = 0;
	base64_stream_index = 20;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          22,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_NONE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x002e0000UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 22 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 2 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_triplet      = 0;
	base64_stream_index = 20;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_OPTIONAL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x002e0000UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 24 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 2 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_triplet      = 0;
	base64_stream_index = 20;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x002e0000UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 24 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 2 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	base64_triplet      = 0;
	base64_stream_index = 0;
	padding_size        = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          NULL,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          NULL,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          NULL,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	base64_stream_index = 24;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 24 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          NULL,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid character limit
	 */
	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          0x000000ffUL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid alphabet
	 */
	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          0x000f0000UL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid encoding
	 */
	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &base64_stream_index,
	          &padding_size,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test missing and invalid base64 characters and padding errors
	 */
	/* Invalid 1st character
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          invalid_stream,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Missing 2nd character
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          short_stream,
	          1,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Invalid 2nd character
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_stream4,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Missing 3rd character when padding required
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          short_stream,
	          2,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Invalid 3rd character
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_stream2,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Padding at 3rd with PADDING_NONE
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_ok,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_NONE,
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

	/* Missing 4th character when padding required
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          short_stream,
	          3,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Non-padding 4th after padding 3rd
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_stream1,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Invalid 4th character
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_stream3,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Padding at 4th with PADDING_NONE
	 */
	pad_ok[ 2 ]         = 'A';
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_ok,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_NONE,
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

	/* Unsupported padding variant
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_ok,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | 0x0f000000UL,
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

	/* PADDING_INVALID accepts invalid 3rd/4th char as padding
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_stream2,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_INVALID,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 2 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_stream3,
	          4,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_INVALID,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Truncated 3-byte with PADDING_REQUIRED after 3rd '='
	 */
	pad_ok[ 2 ]         = '=';
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_from_base64_stream(
	          &base64_triplet,
	          pad_ok,
	          3,
	          &base64_stream_index,
	          &padding_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

/* Tests the libuna_base64_triplet_copy_to_base64_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_triplet_copy_to_base64_stream(
     void )
{
	uint8_t base64_stream[ 32 ];

	libcerror_error_t *error   = NULL;
	size_t base64_stream_index = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          &base64_stream_index,
	          0,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 4 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          &base64_stream_index,
	          0,
	          LIBUNA_BASE64_VARIANT_ALPHABET_URL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 4 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          NULL,
	          32,
	          &base64_stream_index,
	          0,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          (size_t) SSIZE_MAX + 1,
	          &base64_stream_index,
	          0,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          NULL,
	          0,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	base64_stream_index = 32;

	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          &base64_stream_index,
	          0,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 32 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	base64_stream_index = 0;

	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          &base64_stream_index,
	          3,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid character limit
	 */
	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          &base64_stream_index,
	          0,
	          0x000000ffUL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid alphabet
	 */
	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          &base64_stream_index,
	          0,
	          0x000f0000UL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid encoding
	 */
	result = libuna_base64_triplet_copy_to_base64_stream(
	          0x00546869UL,
	          base64_stream,
	          32,
	          &base64_stream_index,
	          0,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_index",
	 base64_stream_index,
	 (size_t) 0 );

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

/* Tests the libuna_base64_triplet_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_triplet_copy_from_byte_stream(
     void )
{
	libcerror_error_t *error = NULL;
	size_t byte_stream_index = 0;
	uint32_t base64_triplet  = 0;
	uint8_t padding_size     = 0;
	int result               = 0;

	/* Test regular cases
	 */
	base64_triplet    = 0;
	byte_stream_index = 0;
	padding_size      = 0;

	result = libuna_base64_triplet_copy_from_byte_stream(
	          &base64_triplet,
	          una_test_base64_stream_byte_stream,
	          16,
	          &byte_stream_index,
	          &padding_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0x00546869UL );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 3 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	base64_triplet    = 0;
	byte_stream_index = 0;
	padding_size      = 0;

	result = libuna_base64_triplet_copy_from_byte_stream(
	          NULL,
	          una_test_base64_stream_byte_stream,
	          16,
	          &byte_stream_index,
	          &padding_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_from_byte_stream(
	          &base64_triplet,
	          NULL,
	          16,
	          &byte_stream_index,
	          &padding_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_from_byte_stream(
	          &base64_triplet,
	          una_test_base64_stream_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &byte_stream_index,
	          &padding_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_from_byte_stream(
	          &base64_triplet,
	          una_test_base64_stream_byte_stream,
	          16,
	          NULL,
	          &padding_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_index = 16;

	result = libuna_base64_triplet_copy_from_byte_stream(
	          &base64_triplet,
	          una_test_base64_stream_byte_stream,
	          16,
	          &byte_stream_index,
	          &padding_size,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 16 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_index = 0;

	result = libuna_base64_triplet_copy_from_byte_stream(
	          &base64_triplet,
	          una_test_base64_stream_byte_stream,
	          16,
	          &byte_stream_index,
	          NULL,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_UINT32(
	 "base64_triplet",
	 base64_triplet,
	 (uint32_t) 0 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_EQUAL_UINT8(
	 "padding_size",
	 padding_size,
	 0 );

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

/* Tests the libuna_base64_triplet_copy_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_triplet_copy_to_byte_stream(
     void )
{
	uint8_t byte_stream[ 32 ];

	libcerror_error_t *error = NULL;
	size_t byte_stream_index = 0;
	int result               = 0;

	/* Test regular cases
	 */
	byte_stream_index = 0;

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          byte_stream,
	          32,
	          &byte_stream_index,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 3 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	byte_stream_index = 0;

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          NULL,
	          32,
	          &byte_stream_index,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &byte_stream_index,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          byte_stream,
	          32,
	          NULL,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_index = 32;

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          byte_stream,
	          32,
	          &byte_stream_index,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 32 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_index = 0;

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          byte_stream,
	          32,
	          &byte_stream_index,
	          3,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_index",
	 byte_stream_index,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Test buffer too small for 1, 2, 3 bytes
	 */
	byte_stream_index = 0;

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          byte_stream,
	          2,
	          &byte_stream_index,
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

	byte_stream_index = 0;

	result = libuna_base64_triplet_copy_to_byte_stream(
	          0x00546869UL,
	          byte_stream,
	          1,
	          &byte_stream_index,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_base64_stream_size_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_stream_size_to_byte_stream(
     void )
{
	libcerror_error_t *error = NULL;
	size_t byte_stream_size  = 0;
	int result               = 0;

	/* Test regular cases
	 */
	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 16 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_utf16be_stream,
	          48,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 16 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_utf16le_stream,
	          48,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 16 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_utf32be_stream,
	          96,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 16 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_utf32le_stream,
	          96,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 16 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Test error cases
	 */
	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          NULL,
	          24,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          NULL,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          25,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64 | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 16 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Invalid character limit
	 */
	byte_stream_size = 0;

	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &byte_stream_size,
	          0x000000ffUL,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid alphabet
	 */
	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &byte_stream_size,
	          0x000f0000UL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid encoding
	 */
	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &byte_stream_size,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
	          0,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 0 );

	UNA_TEST_ASSERT_IS_NOT_NULL(
	 "error",
	 error );

	libcerror_error_free(
	 &error );

	/* Invalid flags
	 */
	result = libuna_base64_stream_size_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0xff,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 -1 );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "byte_stream_size",
	 byte_stream_size,
	 (size_t) 0 );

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

/* Tests the libuna_base64_stream_copy_to_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_stream_copy_to_byte_stream(
     void )
{
	uint8_t byte_stream[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          0,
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
	          una_test_base64_stream_byte_stream,
	          16 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_base64_stream_copy_to_byte_stream(
	          NULL,
	          24,
	          byte_stream,
	          16,
	          LIBUNA_BASE16_VARIANT_CASE_LOWER | LIBUNA_BASE16_VARIANT_CHARACTER_LIMIT_NONE,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          NULL,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Invalid character limit
	 */
	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          byte_stream,
	          16,
	          0x000000ffUL,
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

	/* Invalid alphabet
	 */
	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          byte_stream,
	          16,
	          0x000f0000UL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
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

	/* Invalid encoding
	 */
	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          byte_stream,
	          16,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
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

	/* Invalid flags
	 */
	result = libuna_base64_stream_copy_to_byte_stream(
	          una_test_base64_stream_rfc1421_byte_stream,
	          24,
	          byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	return( 1 );

on_error:
	if( error != NULL )
	{
		libcerror_error_free(
		 &error );
	}
	return( 0 );
}

/* Tests the libuna_base64_stream_size_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_stream_size_from_byte_stream(
     void )
{
	libcerror_error_t *error  = NULL;
	size_t base64_stream_size = 0;
	int result                = 0;

	/* Test regular cases
	 */
	base64_stream_size = 0;

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_size",
	 base64_stream_size,
	 (size_t) 24 );

	base64_stream_size = 0;

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_size",
	 base64_stream_size,
	 (size_t) 48 );

	base64_stream_size = 0;

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_size",
	 base64_stream_size,
	 (size_t) 48 );

	base64_stream_size = 0;

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_size",
	 base64_stream_size,
	 (size_t) 96 );

	base64_stream_size = 0;

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_size",
	 base64_stream_size,
	 (size_t) 96 );

	base64_stream_size = 0;

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64 | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	UNA_TEST_ASSERT_EQUAL_SIZE(
	 "base64_stream_size",
	 base64_stream_size,
	 (size_t) 25 );

	/* Test error cases
	 */
	base64_stream_size = 0;

	result = libuna_base64_stream_size_from_byte_stream(
	          NULL,
	          16,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          &base64_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          NULL,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Invalid character limit
	 */
	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          0x000000ffUL,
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

	/* Invalid alphabet
	 */
	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          0x000f0000UL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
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

	/* Invalid encoding
	 */
	result = libuna_base64_stream_size_from_byte_stream(
	          una_test_base64_stream_byte_stream,
	          16,
	          &base64_stream_size,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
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

/* Tests the libuna_base64_stream_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_stream_copy_from_byte_stream(
     void )
{
	uint8_t base64_stream[ 256 ];

	libcerror_error_t *error = NULL;
	int result               = 0;

	/* Test regular cases
	 */
	result = libuna_base64_stream_copy_from_byte_stream(
	          base64_stream,
	          24,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          base64_stream,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	result = libuna_base64_stream_copy_from_byte_stream(
	          NULL,
	          24,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

/* Tests the libuna_base64_stream_with_index_copy_from_byte_stream function
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_stream_with_index_copy_from_byte_stream(
     void )
{
	uint8_t base64_stream[ 256 ];

	libcerror_error_t *error   = NULL;
	size_t base64_stream_index = 0;
	int result                 = 0;

	/* Test regular cases
	 */
	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          24,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          base64_stream,
	          una_test_base64_stream_rfc1421_byte_stream,
	          24 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          48,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          base64_stream,
	          una_test_base64_stream_rfc1421_utf16be_stream,
	          48 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          48,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          base64_stream,
	          una_test_base64_stream_rfc1421_utf16le_stream,
	          48 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          96,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          base64_stream,
	          una_test_base64_stream_rfc1421_utf32be_stream,
	          96 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          96,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF32_LITTLE_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          base64_stream,
	          una_test_base64_stream_rfc1421_utf32le_stream,
	          96 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          25,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64 | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = memory_compare(
	          base64_stream,
	          una_test_base64_stream_rfc1421_byte_stream,
	          25 );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 0 );

	/* Test error cases
	 */
	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          NULL,
	          25,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          (size_t) SSIZE_MAX + 1,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          25,
	          NULL,
	          una_test_base64_stream_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          25,
	          &base64_stream_index,
	          NULL,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          25,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          (size_t) SSIZE_MAX + 1,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Invalid character limit
	 */
	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          25,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          0x000000ffUL,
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

	/* Invalid alphabet
	 */
	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          25,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          0x000f0000UL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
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

	/* Invalid encoding
	 */
	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          base64_stream,
	          25,
	          &base64_stream_index,
	          una_test_base64_stream_byte_stream,
	          16,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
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

/* Tests base64 stream variants, encodings, whitespace stripping, and error cases
 * Returns 1 if successful or 0 if not
 */
int una_test_base64_stream_variants(
     void )
{
	uint8_t long_byte_stream[ 62 ];
	uint8_t encoded_stream[ 512 ];
	uint8_t decoded_stream[ 64 ];
	uint8_t crlf_stream[ 256 ];
	uint32_t encodings[ 5 ] = {
		0x00000000UL,
		LIBUNA_BASE64_VARIANT_ENCODING_UTF16_BIG_ENDIAN,
		LIBUNA_BASE64_VARIANT_ENCODING_UTF16_LITTLE_ENDIAN,
		LIBUNA_BASE64_VARIANT_ENCODING_UTF32_BIG_ENDIAN,
		LIBUNA_BASE64_VARIANT_ENCODING_UTF32_LITTLE_ENDIAN };
	uint32_t char_limits[ 3 ] = {
		LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE,
		LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64,
		LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_76 };
	uint32_t paddings[ 3 ] = {
		LIBUNA_BASE64_VARIANT_PADDING_NONE,
		LIBUNA_BASE64_VARIANT_PADDING_OPTIONAL,
		LIBUNA_BASE64_VARIANT_PADDING_REQUIRED };
	uint32_t alphabets[ 2 ] = {
		LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL,
		LIBUNA_BASE64_VARIANT_ALPHABET_URL };
	uint8_t ws_stream[ 36 ]         = "  VGhpcyBpcyBhIHRlc3QuAA== \t\r\n  ";
	uint8_t bad_char_stream[ 8 ]    = "VGhp!yBp";
	uint8_t bad_after_pad[ 8 ]      = "AA==AAAA";
	uint8_t bad_line_limit[ 12 ]    = "AAAA\nAAAA";
	uint8_t bad_ws_after[ 12 ]      = "AAAA  AAAA";
	uint8_t bad_leading_nl[ 8 ]     = "\nAAAA";
	size_t byte_stream_sizes[ 3 ]   = { 60, 61, 62 };

	const char *crlf_ascii          = " AAAA \r\n AAAA \r\n";
	libcerror_error_t *error        = NULL;
	size_t base64_stream_index      = 0;
	size_t base64_stream_size       = 0;
	size_t byte_stream_size         = 0;
	size_t crlf_index               = 0;
	size_t encoding_size            = 0;
	size_t idx                      = 0;
	uint32_t variant                = 0;
	int alphabet_index              = 0;
	int char_limit_index            = 0;
	int encoding_index              = 0;
	int padding_index               = 0;
	int result                      = 0;
	int size_index                  = 0;

	for( idx = 0;
	     idx < 62;
	     idx++ )
	{
		long_byte_stream[ idx ] = (uint8_t) ( 0xf8 + ( idx & 0x07 ) );
	}
	for( encoding_index = 0;
	     encoding_index < 5;
	     encoding_index++ )
	{
		for( char_limit_index = 0;
		     char_limit_index < 3;
		     char_limit_index++ )
		{
			for( padding_index = 0;
			     padding_index < 3;
			     padding_index++ )
			{
				for( alphabet_index = 0;
				     alphabet_index < 2;
				     alphabet_index++ )
				{
					variant = encodings[ encoding_index ]
					        | char_limits[ char_limit_index ]
					        | paddings[ padding_index ]
					        | alphabets[ alphabet_index ];

					for( size_index = 0;
					     size_index < 3;
					     size_index++ )
					{
						result = libuna_base64_stream_size_from_byte_stream(
						          long_byte_stream,
						          byte_stream_sizes[ size_index ],
						          &base64_stream_size,
						          variant,
						          &error );

						UNA_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						UNA_TEST_ASSERT_IS_NULL(
						 "error",
						 error );

						base64_stream_index = 0;

						result = libuna_base64_stream_with_index_copy_from_byte_stream(
						          encoded_stream,
						          base64_stream_size,
						          &base64_stream_index,
						          long_byte_stream,
						          byte_stream_sizes[ size_index ],
						          variant,
						          &error );

						UNA_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						UNA_TEST_ASSERT_IS_NULL(
						 "error",
						 error );

						result = libuna_base64_stream_size_to_byte_stream(
						          encoded_stream,
						          base64_stream_index,
						          &byte_stream_size,
						          variant,
						          0,
						          &error );

						UNA_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						if( paddings[ padding_index ] == LIBUNA_BASE64_VARIANT_PADDING_REQUIRED )
						{
							UNA_TEST_ASSERT_EQUAL_SIZE(
							 "byte_stream_size",
							 byte_stream_size,
							 byte_stream_sizes[ size_index ] );
						}
						UNA_TEST_ASSERT_IS_NULL(
						 "error",
						 error );

						result = libuna_base64_stream_copy_to_byte_stream(
						          encoded_stream,
						          base64_stream_index,
						          decoded_stream,
						          byte_stream_size,
						          variant,
						          0,
						          &error );

						UNA_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 1 );

						UNA_TEST_ASSERT_IS_NULL(
						 "error",
						 error );

						result = memory_compare(
						          decoded_stream,
						          long_byte_stream,
						          byte_stream_sizes[ size_index ] );

						UNA_TEST_ASSERT_EQUAL_INT(
						 "result",
						 result,
						 0 );
					}
				}
			}
		}
	}
	/* Test CRLF across all 5 encodings in size_to_byte_stream and copy_to_byte_stream
	 */
	for( encoding_index = 0;
	     encoding_index < 5;
	     encoding_index++ )
	{
		variant = encodings[ encoding_index ]
		        | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL
		        | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE
		        | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED;

		if( encoding_index == 0 )
		{
			encoding_size = 1;
		}
		else if( encoding_index <= 2 )
		{
			encoding_size = 2;
		}
		else
		{
			encoding_size = 4;
		}
		crlf_index = 0;

		for( idx = 0;
		     idx < 16;
		     idx++ )
		{
			if( encoding_index == 0 )
			{
				crlf_stream[ crlf_index ] = (uint8_t) crlf_ascii[ idx ];
			}
			else if( encoding_index == 1 )
			{
				crlf_stream[ crlf_index ]     = 0;
				crlf_stream[ crlf_index + 1 ] = (uint8_t) crlf_ascii[ idx ];
			}
			else if( encoding_index == 2 )
			{
				crlf_stream[ crlf_index ]     = (uint8_t) crlf_ascii[ idx ];
				crlf_stream[ crlf_index + 1 ] = 0;
			}
			else if( encoding_index == 3 )
			{
				crlf_stream[ crlf_index ]     = 0;
				crlf_stream[ crlf_index + 1 ] = 0;
				crlf_stream[ crlf_index + 2 ] = 0;
				crlf_stream[ crlf_index + 3 ] = (uint8_t) crlf_ascii[ idx ];
			}
			else
			{
				crlf_stream[ crlf_index ]     = (uint8_t) crlf_ascii[ idx ];
				crlf_stream[ crlf_index + 1 ] = 0;
				crlf_stream[ crlf_index + 2 ] = 0;
				crlf_stream[ crlf_index + 3 ] = 0;
			}
			crlf_index += encoding_size;
		}
		result = libuna_base64_stream_size_to_byte_stream(
		          crlf_stream,
		          crlf_index,
		          &byte_stream_size,
		          variant,
		          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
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

		result = libuna_base64_stream_copy_to_byte_stream(
		          crlf_stream,
		          crlf_index,
		          decoded_stream,
		          6,
		          variant,
		          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
		          &error );

		UNA_TEST_ASSERT_EQUAL_INT(
		 "result",
		 result,
		 1 );

		UNA_TEST_ASSERT_IS_NULL(
		 "error",
		 error );
	}
	/* Test whitespace stripping and error cases in size_to_byte_stream and copy_to_byte_stream
	 */
	result = libuna_base64_stream_size_to_byte_stream(
	          ws_stream,
	          32,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_base64_stream_copy_to_byte_stream(
	          ws_stream,
	          32,
	          decoded_stream,
	          byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	/* Error cases: stream too small for encoding, whitespace without flag, trailing ws then char, leading nl, invalid char, line limit mismatch, last line exceeds limit, data after padding, byte stream too small
	 */
	result = libuna_base64_stream_size_to_byte_stream(
	          ws_stream,
	          1,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          ws_stream,
	          1,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ENCODING_UTF16_BIG_ENDIAN | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_size_to_byte_stream(
	          ws_stream,
	          32,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          ws_stream,
	          32,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_size_to_byte_stream(
	          bad_ws_after,
	          10,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          bad_ws_after,
	          10,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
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

	result = libuna_base64_stream_size_to_byte_stream(
	          bad_leading_nl,
	          5,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          bad_leading_nl,
	          5,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          LIBUNA_BASE64_FLAG_STRIP_WHITESPACE,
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

	result = libuna_base64_stream_size_to_byte_stream(
	          bad_char_stream,
	          8,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          bad_char_stream,
	          8,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_size_to_byte_stream(
	          bad_line_limit,
	          9,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64 | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          bad_line_limit,
	          9,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64 | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          bad_after_pad,
	          8,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Last line exceeds character limit 64
	 */
	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          encoded_stream,
	          512,
	          &base64_stream_index,
	          long_byte_stream,
	          60,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
	          &error );

	UNA_TEST_ASSERT_EQUAL_INT(
	 "result",
	 result,
	 1 );

	UNA_TEST_ASSERT_IS_NULL(
	 "error",
	 error );

	result = libuna_base64_stream_size_to_byte_stream(
	          encoded_stream,
	          80,
	          &byte_stream_size,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64 | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	result = libuna_base64_stream_copy_to_byte_stream(
	          encoded_stream,
	          80,
	          decoded_stream,
	          64,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_64 | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Byte stream too small in copy_to_byte_stream
	 */
	result = libuna_base64_stream_copy_to_byte_stream(
	          encoded_stream,
	          80,
	          decoded_stream,
	          2,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Invalid encoding with valid padding in size_from_byte_stream and with_index_copy_from_byte_stream
	 */
	result = libuna_base64_stream_size_from_byte_stream(
	          long_byte_stream,
	          16,
	          &base64_stream_size,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          encoded_stream,
	          512,
	          &base64_stream_index,
	          long_byte_stream,
	          16,
	          0xf0000000UL | LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	/* Base64 stream index out of bounds and buffer too small
	 */
	base64_stream_index = 512;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          encoded_stream,
	          512,
	          &base64_stream_index,
	          long_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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

	base64_stream_index = 0;

	result = libuna_base64_stream_with_index_copy_from_byte_stream(
	          encoded_stream,
	          4,
	          &base64_stream_index,
	          long_byte_stream,
	          16,
	          LIBUNA_BASE64_VARIANT_ALPHABET_NORMAL | LIBUNA_BASE64_VARIANT_CHARACTER_LIMIT_NONE | LIBUNA_BASE64_VARIANT_PADDING_REQUIRED,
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
	 "libuna_base64_character_copy_to_sixtet",
	 una_test_base64_character_copy_to_sixtet );

#endif /* defined( __GNUC__ ) && !defined( LIBUNA_DLL_IMPORT ) */

	UNA_TEST_RUN(
	 "libuna_base64_triplet_copy_from_base64_stream",
	 una_test_base64_triplet_copy_from_base64_stream );

	UNA_TEST_RUN(
	 "libuna_base64_triplet_copy_to_base64_stream",
	 una_test_base64_triplet_copy_to_base64_stream );

	UNA_TEST_RUN(
	 "libuna_base64_triplet_copy_from_byte_stream",
	 una_test_base64_triplet_copy_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_base64_triplet_copy_to_byte_stream",
	 una_test_base64_triplet_copy_to_byte_stream );

	UNA_TEST_RUN(
	 "libuna_base64_stream_size_to_byte_stream",
	 una_test_base64_stream_size_to_byte_stream );

	UNA_TEST_RUN(
	 "libuna_base64_stream_copy_to_byte_stream",
	 una_test_base64_stream_copy_to_byte_stream );

	UNA_TEST_RUN(
	 "libuna_base64_stream_size_from_byte_stream",
	 una_test_base64_stream_size_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_base64_stream_copy_from_byte_stream",
	 una_test_base64_stream_copy_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_base64_stream_with_index_copy_from_byte_stream",
	 una_test_base64_stream_with_index_copy_from_byte_stream );

	UNA_TEST_RUN(
	 "libuna_base64_stream_variants",
	 una_test_base64_stream_variants );

	return( EXIT_SUCCESS );

on_error:
	return( EXIT_FAILURE );
}

