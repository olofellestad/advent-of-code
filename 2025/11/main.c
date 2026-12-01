#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define U64 uint64_t
#define I64 int64_t

#define ISFFT	1
#define ISDAC	2

struct Device
{
	U64 numOutputs;
	U64 out[ 32 ];
	char outputs[ 32 ][ 3 ];
	char name[ 3 ];
	int flags;
};

struct Device devices[ 2048 ];
U64 numDevices = 0;

U64 you = -1;
U64 out = -1;
U64 svr = -1;

void ParseLine( char *line )
{
	struct Device *device = &devices[ numDevices++ ];

	device->name[ 0 ] = *line++;
	device->name[ 1 ] = *line++;
	device->name[ 2 ] = *line++;
	line++;

	while ( *line == ' ' ) {
		line++;

		device->outputs[ device->numOutputs ][ 0 ] = *line++;
		device->outputs[ device->numOutputs ][ 1 ] = *line++;
		device->outputs[ device->numOutputs ][ 2 ] = *line++;
		device->numOutputs++;
	}

	device->flags = 0;
	if ( strncmp( device->name, "fft", 3 ) == 0 )
		device->flags |= ISFFT;
	if ( strncmp( device->name, "dac", 3 ) == 0 )
		device->flags |= ISDAC;
}

U64 FindDevice( char *name )
{
	for ( U64 i = 0; i < numDevices; i++ ) {
		if ( strncmp( devices[ i ].name, "out", 3 ) == 0 ) {
			out = i;
		} else if ( strncmp( devices[ i ].name, "you", 3 ) == 0 ) {
			you = i;
		} else if ( strncmp( devices[ i ].name, "svr", 3 ) == 0 ) {
			svr = i;
		}

		if ( strncmp( devices[ i ].name, name, 3 ) == 0 ) {
			return i;
		}
	}

	return -1;
}

U64 Silver( const struct Device *device )
{
	U64 answer = 0;

	for ( U64 i = 0; i < device->numOutputs; i++ ) {
		const U64 output = device->out[ i ];
		if ( output == out ) {
			answer++;
			continue;
		}

		const struct Device *d2 = &devices[ output ];
		answer += Silver( d2 );
	}

	return answer;
}

U64 Gold( const struct Device *device, int *hasFFT, int *hasDAC )
{
	U64 answer = 0;

	for ( U64 i = 0; i < device->numOutputs; i++ ) {
		const U64 output = device->out[ i ];
		if ( output == out ) {
			answer += *hasFFT && *hasDAC;
			continue;
		}

		if ( devices[ output ].flags & ISFFT )
			*hasFFT = 1;

		if ( devices[ output ].flags & ISDAC )
			*hasDAC = 1;

		const struct Device *d2 = &devices[ output ];
		answer += Gold( d2, hasFFT, hasDAC );
	}

	if ( device->flags & ISFFT )
		*hasFFT = 0;

	if ( device->flags & ISDAC )
		*hasDAC = 0;

	return answer;
}

int main( int argc, char **argv )
{
	char line[ 1024 ];
	while ( fgets( line, 1024, stdin ) ) {
		ParseLine( line );
	}

	for ( U64 i = 0; i < numDevices; i++ ) {
		for ( U64 j = 0; j < devices[ i ].numOutputs; j++ ) {
			U64 out = FindDevice( devices[ i ].outputs[ j ] );
			devices[ i ].out[ j ] = out;	// -1 == out
		}
	}

	const struct Device *device1 = &devices[ you ];
	U64 answer1 = Silver( device1 );
	printf( "silver = %llu\n", answer1 );

	const struct Device *device2 = &devices[ svr ];
	int hasFFT = 0;
	int hasDAC = 0;
	U64 answer2 = Gold( device2, &hasFFT, &hasDAC );
	printf( "gold = %llu\n", answer2 );


	return 0;
}
