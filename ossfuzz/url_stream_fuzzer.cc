/*
 * OSS-Fuzz target for libuna URL stream type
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

#include "../libuna/libuna_url_stream.h"

/* The maximum size of a string allocated based on an untrusted size getter
 */
static const size_t max_string_size = 8 * 1024 * 1024;

/* The fuzzer support tested flag
 */
static int fuzzer_support_tested = 0;

/* Exercises the error functions
 */
static void url_stream_fuzzer_exercise_error(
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
static void url_stream_fuzzer_exercise_support(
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
	if( libuna_url_stream_size_from_byte_stream(
	     NULL,
	     0,
	     NULL,
	     &error ) != 1 )
	{
		url_stream_fuzzer_exercise_error(
		 &error );
	}
}

static void fuzzer_url_stream_from_byte_stream(
      const uint8_t *data,
      size_t size )
{
	uint8_t *url_stream    = NULL;
	size_t url_stream_size = 0;
	int result             = 0;

	result = libuna_url_stream_size_from_byte_stream(
	          (uint8_t *) data,
	          size,
	          &url_stream_size,
	          NULL );

	if( ( result == 1 )
	 && ( url_stream_size > 0 )
	 && ( url_stream_size < max_string_size ) )
	{
		url_stream = (uint8_t *) malloc( url_stream_size );

		if( url_stream != NULL )
		{
			libuna_url_stream_copy_from_byte_stream(
			 url_stream,
			 url_stream_size,
			 (uint8_t *) data,
			 size,
			 NULL );

			free( url_stream );

			url_stream = NULL;
		}
	}
}

static void fuzzer_url_stream_to_byte_stream(
      const uint8_t *data,
      size_t size )
{
	uint8_t *byte_stream    = NULL;
	size_t byte_stream_size = 0;
	int result              = 0;

	result = libuna_url_stream_size_to_byte_stream(
	          (uint8_t *) data,
	          size,
	          &byte_stream_size,
	          NULL );

	if( ( result == 1 )
	 && ( byte_stream_size > 0 )
	 && ( byte_stream_size < max_string_size ) )
	{
		byte_stream = (uint8_t *) malloc( byte_stream_size );

		if( byte_stream != NULL )
		{
			libuna_url_stream_copy_to_byte_stream(
			 (uint8_t *) data,
			 size,
			 byte_stream,
			 byte_stream_size,
			 NULL );

			free( byte_stream );

			byte_stream = NULL;
		}
	}
}

int LLVMFuzzerTestOneInput(
     const uint8_t *data,
     size_t size )
{
	url_stream_fuzzer_exercise_support();

	fuzzer_url_stream_from_byte_stream(
	 data,
	 size );

	fuzzer_url_stream_to_byte_stream(
	 data,
	 size );

	return( 0 );
}

} /* extern "C" */