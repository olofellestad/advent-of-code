#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define U64 uint64_t

char grid[ 4096 ][ 4096 ];
U64 w = 0, h = 0;

U64 R_Beam( U64 x, U64 y )
{
	while ( x < w && y < h ) {
		if ( grid[ y ][ x ] == '|' ) {
			return 0;
		}

		if ( grid[ y ][ x ] == '^' ) {
			// grid[ y ][ x ] = '';
			return R_Beam( x - 1, y )
				 + R_Beam( x + 1, y )
				 + 1;
		}

		grid[ y++][ x ] = '|';
	}

	return 0;
}

U64 Silver( U64 x, U64 y )
{
	return R_Beam( x, y + 1 );
}

U64 R_Beam2( U64 x, U64 y )
{
	while ( x < w && y < h ) {
		if ( grid[ y ][ x ] == '|' ) {
			// return 0;
		}

		if ( grid[ y ][ x ] == '^' ) {
			// grid[ y ][ x ] = '';
			return ( R_Beam( x - 1, y )
				   + R_Beam( x + 1, y ) )
				   * 2;
		}

		grid[ y++][ x ] = '|';
	}

	return 1;
}

U64 Gold( U64 x, U64 y )
{
	return R_Beam2( x, y + 1 );
}

int main( int argc, char **argv )
{
	U64 x = 0, y = 0;	// start
	while ( fgets( grid[ h ], 4096, stdin ) ) {
		char *p = strchr( grid[ h ], 'S' );
		if ( p != NULL ) {
			x = p - grid[ h ];
			y = h;
		}

		h++;
	}

	w = strlen( grid[ 0 ] ) - 1;

	U64 answer1 = Silver( x, y );

	// for ( int i = 0; i < h; i++ ) {
		// printf( "%s", grid[ i ] );
	// }
	for ( U64 i = 0; i < h; i++ ) {
		for ( U64 j = 0; j < w; j++ ) {
			grid[ i ][ j ] = grid[ i ][ j ] == '|'
				? '.' : grid[ i ][ j ];
		}
	}

	U64 answer2 = Gold( x, y );
	
	printf( "silver = %llu\n", answer1 );
	printf( "gold = %llu\n", answer2 );

	return 0;
}
