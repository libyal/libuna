/*
 * OSS-Fuzz target for libuna Unicode character type
 *
 * Copyright (C) 2011-2027, Joachim Metz <joachim.metz@gmail.com>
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

#include <stddef.h>
#include <stdint.h>

#include <stdio.h>
#include <stdlib.h>

/* Note that some of the OSS-Fuzz engines use C++
 */
extern "C" {

#include "ossfuzz_libuna.h"

/* The fuzzer support tested flag
 */
static int fuzzer_support_tested = 0;

/* Exercises the error functions
 */
static void unicode_character_fuzzer_exercise_error(
      libuna_error_t **error )
{
	char string[ 1024 ] = { 0 };
	FILE *stream        = NULL;
	int print_count     = 0;

	if( ( error == NULL )
	 || ( *error == NULL ) )
	{
		return;
	}
	print_count = libuna_error_sprint(
	              *error,
	              string,
	              sizeof( string ) );

	if( print_count == -1 )
	{
		/* No action required
		 */
	}
	print_count = libuna_error_backtrace_sprint(
	              *error,
	              string,
	              sizeof( string ) );

	if( print_count == -1 )
	{
		/* No action required
		 */
	}
	stream = fopen(
	        "/dev/null",
	        "w" );

	if( stream != NULL )
	{
		print_count = libuna_error_fprint(
		              *error,
		              stream );

		if( print_count == -1 )
		{
			/* No action required
			 */
		}
		print_count = libuna_error_backtrace_fprint(
		              *error,
		              stream );

		if( print_count == -1 )
		{
			/* No action required
			 */
		}
		fclose(
		       stream );
	}
	libuna_error_free(
	    error );
}

/* Exercises the library support and error functions once
 */
static void unicode_character_fuzzer_exercise_support(
      void )
{
	libuna_error_t *error = NULL;

	if( fuzzer_support_tested != 0 )
	{
		return;
	}
	fuzzer_support_tested = 1;

	/* Test the library support function once
	 */
	libuna_get_version();

	/* Test the error functions using errors triggered by invalid values
	 * note that the invalid value error branches of the public functions
	 * cannot be triggered by the fuzz data
	 */
	if( libuna_unicode_character_copy_from_ucs2(
	     NULL,
	     NULL,
	     0,
	     NULL,
	     &error ) != 1 )
	{
		unicode_character_fuzzer_exercise_error(
		 &error );
	}
}

static void fuzzer_unicode_character_from_ucs2(
      const uint8_t *data,
      size_t size )
{
	uint16_t ucs2_string[ 2 ]                    = { 0, 0 };
	uint8_t utf8_string[ 8 ]                     = { 0 };
	libuna_unicode_character_t unicode_character = 0;
	size_t stream_index                          = 0;
	size_t ucs2_character_size                   = 0;
	size_t ucs2_string_index                     = 0;
	size_t utf8_character_size                   = 0;
	size_t utf8_string_index                     = 0;
	int result                                   = 0;

	while( stream_index < ( size / 2 ) )
	{
		ucs2_string_index = stream_index;
		unicode_character = 0;

		result = libuna_unicode_character_copy_from_ucs2(
		          &unicode_character,
		          (const libuna_utf16_character_t *) data,
		          size / 2,
		          &ucs2_string_index,
		          NULL );

		if( result < 1 )
		{
			break;
		}
		/* Note the index advances by the size of the consumed character
		 */
		if( ucs2_string_index <= stream_index )
		{
			ucs2_string_index = stream_index + 1;
		}
		stream_index = ucs2_string_index;
		/* Round-trip the character to a UCS-2 string
		 */
		ucs2_character_size = 0;
		libuna_unicode_character_size_to_ucs2(
		 unicode_character,
		 &ucs2_character_size,
		 NULL );

		ucs2_string_index = 0;
		libuna_unicode_character_copy_to_ucs2(
		 unicode_character,
		 ucs2_string,
		 sizeof( ucs2_string ) / sizeof( ucs2_string[ 0 ] ),
		 &ucs2_string_index,
		 NULL );

		/* Also exercise the UTF-8 conversions
		 */
		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8_rfc2279(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_string_index = 0;
		libuna_unicode_character_copy_to_utf8_rfc2279(
		 unicode_character,
		 utf8_string,
		 sizeof( utf8_string ),
		 &utf8_string_index,
		 NULL );
	}
}

static void fuzzer_unicode_character_from_ucs4(
      const uint8_t *data,
      size_t size )
{
	uint32_t ucs4_string[ 1 ]                    = { 0 };
	uint8_t utf8_string[ 8 ]                     = { 0 };
	libuna_unicode_character_t unicode_character = 0;
	size_t stream_index                          = 0;
	size_t ucs4_character_size                   = 0;
	size_t ucs4_string_index                     = 0;
	size_t utf8_character_size                   = 0;
	size_t utf8_string_index                     = 0;
	int result                                   = 0;

	while( stream_index < ( size / 4 ) )
	{
		ucs4_string_index = stream_index;
		unicode_character = 0;

		result = libuna_unicode_character_copy_from_ucs4(
		          &unicode_character,
		          (const libuna_utf32_character_t *) data,
		          size / 4,
		          &ucs4_string_index,
		          NULL );

		if( result < 1 )
		{
			break;
		}
		/* Note the index advances by the size of the consumed character
		 */
		if( ucs4_string_index <= stream_index )
		{
			ucs4_string_index = stream_index + 1;
		}
		stream_index = ucs4_string_index;
		/* Round-trip the character to a UCS-4 string
		 */
		ucs4_character_size = 0;
		libuna_unicode_character_size_to_ucs4(
		 unicode_character,
		 &ucs4_character_size,
		 NULL );

		ucs4_string_index = 0;
		libuna_unicode_character_copy_to_ucs4(
		 unicode_character,
		 ucs4_string,
		 sizeof( ucs4_string ) / sizeof( ucs4_string[ 0 ] ),
		 &ucs4_string_index,
		 NULL );

		/* Also exercise the UTF-8 conversions
		 */
		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8_rfc2279(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_string_index = 0;
		libuna_unicode_character_copy_to_utf8_rfc2279(
		 unicode_character,
		 utf8_string,
		 sizeof( utf8_string ),
		 &utf8_string_index,
		 NULL );
	}
}

static void fuzzer_unicode_character_from_utf16(
      const uint8_t *data,
      size_t size )
{
	uint16_t utf16_string[ 2 ]                   = { 0, 0 };
	uint8_t utf8_string[ 8 ]                     = { 0 };
	libuna_unicode_character_t unicode_character = 0;
	size_t stream_index                          = 0;
	size_t utf8_character_size                   = 0;
	size_t utf16_character_size                  = 0;
	size_t utf8_string_index                     = 0;
	size_t utf16_string_index                    = 0;
	int result                                   = 0;

	while( stream_index < ( size / 2 ) )
	{
		utf16_string_index = stream_index;
		unicode_character = 0;

		result = libuna_unicode_character_copy_from_utf16(
		          &unicode_character,
		          (const libuna_utf16_character_t *) data,
		          size / 2,
		          &utf16_string_index,
		          NULL );

		if( result < 1 )
		{
			break;
		}
		/* Note the index advances by the size of the consumed character
		 */
		if( utf16_string_index <= stream_index )
		{
			utf16_string_index = stream_index + 1;
		}
		stream_index = utf16_string_index;
		/* Round-trip the character to an UTF-16 string
		 */
		utf16_character_size = 0;
		libuna_unicode_character_size_to_utf16(
		 unicode_character,
		 &utf16_character_size,
		 NULL );

		utf16_string_index = 0;
		libuna_unicode_character_copy_to_utf16(
		 unicode_character,
		 utf16_string,
		 sizeof( utf16_string ) / sizeof( utf16_string[ 0 ] ),
		 &utf16_string_index,
		 NULL );

		/* Also exercise the UTF-8 conversions
		 */
		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8_rfc2279(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_string_index = 0;
		libuna_unicode_character_copy_to_utf8_rfc2279(
		 unicode_character,
		 utf8_string,
		 sizeof( utf8_string ),
		 &utf8_string_index,
		 NULL );
	}
}

static void fuzzer_unicode_character_from_utf32(
      const uint8_t *data,
      size_t size )
{
	uint32_t utf32_string[ 1 ]                   = { 0 };
	uint8_t utf8_string[ 8 ]                     = { 0 };
	libuna_unicode_character_t unicode_character = 0;
	size_t stream_index                          = 0;
	size_t utf8_character_size                   = 0;
	size_t utf32_character_size                  = 0;
	size_t utf8_string_index                     = 0;
	size_t utf32_string_index                    = 0;
	int result                                   = 0;

	while( stream_index < ( size / 4 ) )
	{
		utf32_string_index = stream_index;
		unicode_character = 0;

		result = libuna_unicode_character_copy_from_utf32(
		          &unicode_character,
		          (const libuna_utf32_character_t *) data,
		          size / 4,
		          &utf32_string_index,
		          NULL );

		if( result < 1 )
		{
			break;
		}
		/* Note the index advances by the size of the consumed character
		 */
		if( utf32_string_index <= stream_index )
		{
			utf32_string_index = stream_index + 1;
		}
		stream_index = utf32_string_index;
		/* Round-trip the character to an UTF-32 string
		 */
		utf32_character_size = 0;
		libuna_unicode_character_size_to_utf32(
		 unicode_character,
		 &utf32_character_size,
		 NULL );

		utf32_string_index = 0;
		libuna_unicode_character_copy_to_utf32(
		 unicode_character,
		 utf32_string,
		 sizeof( utf32_string ) / sizeof( utf32_string[ 0 ] ),
		 &utf32_string_index,
		 NULL );

		/* Also exercise the UTF-8 conversions
		 */
		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_character_size = 0;
		libuna_unicode_character_size_to_utf8_rfc2279(
		 unicode_character,
		 &utf8_character_size,
		 NULL );

		utf8_string_index = 0;
		libuna_unicode_character_copy_to_utf8_rfc2279(
		 unicode_character,
		 utf8_string,
		 sizeof( utf8_string ),
		 &utf8_string_index,
		 NULL );
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	unicode_character_fuzzer_exercise_support();

	fuzzer_unicode_character_from_ucs2(
	 data,
	 size );

	fuzzer_unicode_character_from_ucs4(
	 data,
	 size );

	fuzzer_unicode_character_from_utf16(
	 data,
	 size );

	fuzzer_unicode_character_from_utf32(
	 data,
	 size );

	return( 0 );
}

} /* extern "C" */