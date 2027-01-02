/*
 * OSS-Fuzz target for libuna UTF-16 string type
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

static const int test_codepages[ 3 ] = {
	LIBUNA_CODEPAGE_ASCII,
	LIBUNA_CODEPAGE_WINDOWS_1252,
	LIBUNA_CODEPAGE_WINDOWS_936
};

static const int test_byte_orders[ 2 ] = {
	LIBUNA_ENDIAN_LITTLE,
	LIBUNA_ENDIAN_BIG
};

/* The maximum size of a string allocated based on an untrusted size getter
 */
static const size_t max_string_size = 8 * 1024 * 1024;

/* The fuzzer support tested flag
 */
static int fuzzer_support_tested = 0;

/* Exercises the error functions
 */
static void utf16_string_fuzzer_exercise_error(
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
static void utf16_string_fuzzer_exercise_support(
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
	if( libuna_utf16_string_with_index_copy_from_byte_stream(
	     NULL,
	     0,
	     NULL,
	     NULL,
	     0,
	     LIBUNA_CODEPAGE_ASCII,
	     &error ) != 1 )
	{
		utf16_string_fuzzer_exercise_error(
		 &error );
	}
}

static void fuzzer_utf16_string_from_byte_stream(
      const uint8_t *data,
      size_t size,
      int codepage )
{
	libuna_utf16_character_t *utf16_string = NULL;
	size_t utf16_string_index              = 0;
	size_t utf16_string_size               = 0;
	int result                             = 0;

	/* Also exercise the compare function
	 */
	libuna_utf16_string_compare_with_byte_stream(
	 (const libuna_utf16_character_t *) data,
	 size / 2,
	 data,
	 size,
	 codepage,
	 NULL );

	result = libuna_utf16_string_size_from_byte_stream(
	          data,
	          size,
	          codepage,
	          &utf16_string_size,
	          NULL );

	if( ( result == 1 )
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (libuna_utf16_character_t *) malloc( utf16_string_size * sizeof( libuna_utf16_character_t ) );

		if( utf16_string != NULL )
		{
			libuna_utf16_string_copy_from_byte_stream(
			 utf16_string,
			 utf16_string_size,
			 data,
			 size,
			 codepage,
			 NULL );

			utf16_string_index = 0;
			libuna_utf16_string_with_index_copy_from_byte_stream(
			 utf16_string,
			 utf16_string_size / 2,
			 &utf16_string_index,
			 data,
			 size,
			 codepage,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

static void fuzzer_utf16_string_from_utf7_stream(
      const uint8_t *data,
      size_t size )
{
	libuna_utf16_character_t *utf16_string = NULL;
	size_t utf16_string_index              = 0;
	size_t utf16_string_size               = 0;
	int result                             = 0;

	/* Also exercise the compare function
	 */
	libuna_utf16_string_compare_with_utf7_stream(
	 (const libuna_utf16_character_t *) data,
	 size / 2,
	 data,
	 size,
	 NULL );

	result = libuna_utf16_string_size_from_utf7_stream(
	          data,
	          size,
	          &utf16_string_size,
	          NULL );

	if( ( result == 1 )
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (libuna_utf16_character_t *) malloc( utf16_string_size * sizeof( libuna_utf16_character_t ) );

		if( utf16_string != NULL )
		{
			libuna_utf16_string_copy_from_utf7_stream(
			 utf16_string,
			 utf16_string_size,
			 data,
			 size,
			 NULL );

			utf16_string_index = 0;
			libuna_utf16_string_with_index_copy_from_utf7_stream(
			 utf16_string,
			 utf16_string_size / 2,
			 &utf16_string_index,
			 data,
			 size,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

static void fuzzer_utf16_string_from_utf8_string(
      const uint8_t *data,
      size_t size )
{
	libuna_utf16_character_t *utf16_string = NULL;
	size_t utf16_string_index              = 0;
	size_t utf16_string_size               = 0;
	int result                             = 0;

	result = libuna_utf16_string_size_from_utf8(
	          data,
	          size,
	          &utf16_string_size,
	          NULL );

	if( ( result == 1 )
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (libuna_utf16_character_t *) malloc( utf16_string_size * sizeof( libuna_utf16_character_t ) );

		if( utf16_string != NULL )
		{
			libuna_utf16_string_copy_from_utf8(
			 utf16_string,
			 utf16_string_size,
			 data,
			 size,
			 NULL );

			utf16_string_index = 0;
			libuna_utf16_string_with_index_copy_from_utf8(
			 utf16_string,
			 utf16_string_size / 2,
			 &utf16_string_index,
			 data,
			 size,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

static void fuzzer_utf16_string_from_utf8_stream(
      const uint8_t *data,
      size_t size )
{
	libuna_utf16_character_t *utf16_string = NULL;
	size_t utf16_string_index              = 0;
	size_t utf16_string_size               = 0;
	int result                             = 0;

	/* Also exercise the compare function
	 */
	libuna_utf16_string_compare_with_utf8_stream(
	 (const libuna_utf16_character_t *) data,
	 size / 2,
	 data,
	 size,
	 NULL );

	result = libuna_utf16_string_size_from_utf8_stream(
	          data,
	          size,
	          &utf16_string_size,
	          NULL );

	if( ( result == 1 )
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (libuna_utf16_character_t *) malloc( utf16_string_size * sizeof( libuna_utf16_character_t ) );

		if( utf16_string != NULL )
		{
			libuna_utf16_string_copy_from_utf8_stream(
			 utf16_string,
			 utf16_string_size,
			 data,
			 size,
			 NULL );

			utf16_string_index = 0;
			libuna_utf16_string_with_index_copy_from_utf8_stream(
			 utf16_string,
			 utf16_string_size / 2,
			 &utf16_string_index,
			 data,
			 size,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

static void fuzzer_utf16_string_from_utf16_stream(
      const uint8_t *data,
      size_t size,
      int byte_order )
{
	libuna_utf16_character_t *utf16_string = NULL;
	size_t utf16_string_index              = 0;
	size_t utf16_string_size               = 0;
	int result                             = 0;

	/* Also exercise the compare function
	 */
	libuna_utf16_string_compare_with_utf16_stream(
	 (const libuna_utf16_character_t *) data,
	 size / 2,
	 data,
	 size,
	 byte_order,
	 NULL );

	result = libuna_utf16_string_size_from_utf16_stream(
	          data,
	          size,
	          byte_order,
	          &utf16_string_size,
	          NULL );

	if( ( result == 1 )
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (libuna_utf16_character_t *) malloc( utf16_string_size * sizeof( libuna_utf16_character_t ) );

		if( utf16_string != NULL )
		{
			libuna_utf16_string_copy_from_utf16_stream(
			 utf16_string,
			 utf16_string_size,
			 data,
			 size,
			 byte_order,
			 NULL );

			utf16_string_index = 0;
			libuna_utf16_string_with_index_copy_from_utf16_stream(
			 utf16_string,
			 utf16_string_size / 2,
			 &utf16_string_index,
			 data,
			 size,
			 byte_order,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

static void fuzzer_utf16_string_from_utf32_string(
      const uint8_t *data,
      size_t size )
{
	libuna_utf16_character_t *utf16_string = NULL;
	size_t utf16_string_index              = 0;
	size_t utf16_string_size               = 0;
	int result                             = 0;

	/* Also exercise the compare function
	 */
	libuna_utf16_string_compare_with_utf32(
	 (const libuna_utf16_character_t *) data,
	 size / 2,
	 (const libuna_utf32_character_t *) data,
	 size / 4,
	 NULL );

	result = libuna_utf16_string_size_from_utf32(
	          (const libuna_utf32_character_t *) data,
	          size / 4,
	          &utf16_string_size,
	          NULL );

	if( ( result == 1 )
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (libuna_utf16_character_t *) malloc( utf16_string_size * sizeof( libuna_utf16_character_t ) );

		if( utf16_string != NULL )
		{
			libuna_utf16_string_copy_from_utf32(
			 utf16_string,
			 utf16_string_size,
			 (const libuna_utf32_character_t *) data,
			 size / 4,
			 NULL );

			utf16_string_index = 0;
			libuna_utf16_string_with_index_copy_from_utf32(
			 utf16_string,
			 utf16_string_size / 2,
			 &utf16_string_index,
			 (const libuna_utf32_character_t *) data,
			 size / 4,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

static void fuzzer_utf16_string_from_utf32_stream(
      const uint8_t *data,
      size_t size,
      int byte_order )
{
	libuna_utf16_character_t *utf16_string = NULL;
	size_t utf16_string_index              = 0;
	size_t utf16_string_size               = 0;
	int result                             = 0;

	/* Also exercise the compare function
	 */
	libuna_utf16_string_compare_with_utf32_stream(
	 (const libuna_utf16_character_t *) data,
	 size / 2,
	 data,
	 size,
	 byte_order,
	 NULL );

	result = libuna_utf16_string_size_from_utf32_stream(
	          data,
	          size,
	          byte_order,
	          &utf16_string_size,
	          NULL );

	if( ( result == 1 )
	 && ( utf16_string_size > 0 )
	 && ( utf16_string_size < max_string_size ) )
	{
		utf16_string = (libuna_utf16_character_t *) malloc( utf16_string_size * sizeof( libuna_utf16_character_t ) );

		if( utf16_string != NULL )
		{
			libuna_utf16_string_copy_from_utf32_stream(
			 utf16_string,
			 utf16_string_size,
			 data,
			 size,
			 byte_order,
			 NULL );

			utf16_string_index = 0;
			libuna_utf16_string_with_index_copy_from_utf32_stream(
			 utf16_string,
			 utf16_string_size / 2,
			 &utf16_string_index,
			 data,
			 size,
			 byte_order,
			 NULL );

			free( utf16_string );

			utf16_string = NULL;
		}
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	size_t byte_order_index = 0;
	size_t codepage_index   = 0;

	utf16_string_fuzzer_exercise_support();

	for( codepage_index = 0;
	     codepage_index < ( sizeof( test_codepages ) / sizeof( test_codepages[ 0 ] ) );
	     codepage_index++ )
	{
		const int codepage = test_codepages[ codepage_index ];

		fuzzer_utf16_string_from_byte_stream(
		 data,
		 size,
		 codepage );
	}
	fuzzer_utf16_string_from_utf7_stream(
	 data,
	 size );

	fuzzer_utf16_string_from_utf8_string(
	 data,
	 size );

	fuzzer_utf16_string_from_utf8_stream(
	 data,
	 size );

	for( byte_order_index = 0;
	     byte_order_index < ( sizeof( test_byte_orders ) / sizeof( test_byte_orders[ 0 ] ) );
	     byte_order_index++ )
	{
		const int byte_order = test_byte_orders[ byte_order_index ];

		fuzzer_utf16_string_from_utf16_stream(
		 data,
		 size,
		 byte_order );

		fuzzer_utf16_string_from_utf32_stream(
		 data,
		 size,
		 byte_order );
	}
	fuzzer_utf16_string_from_utf32_string(
	 data,
	 size );

	return( 0 );
}

} /* extern "C" */