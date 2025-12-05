#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>

char grid[ 1024 ][ 1024 ];
int w = 0, h = 0;

uint64_t Silver( const int i )
{
	const int x = i % w;
	const int y = i / w;

	if ( grid[ y ][ x ] != '@' ) {
		return 0;
	}

	int n = 0;
	for (int dy = -1; dy <= 1; dy++ ) {
		for ( int dx = -1; dx <= 1; dx++ ) {
			const int X = x + dx;
			const int Y = y + dy;
			if ( X < 0 || X >= w || Y < 0 || Y >= h ) {
				continue;
			}

			if ( dx == 0 && dy == 0 ) {
				continue;
			}

			n += grid[ Y ][ X ] == '@';
		}
	}

	return n < 4;
}

uint64_t Gold( void )
{
	uint64_t n = 0;
	
	for ( int i = 0; i < w * h; i++ ) {
		if ( Silver( i ) ) {
			grid[ i / w ][ i % w ] = 'x';
			n++;
		}
	}

	return n;
}

int main( int argc, char **argv )
{

	while ( fgets( grid[ h++ ], 1024, stdin ) );
	w = strlen( grid[ 0 ] ) - 1;
	h = h - 1;
	
	uint64_t answer1 = 0;
	uint64_t answer2 = 0;
	for ( int i = 0; i < w * h; i++ ) {
		answer1 += Silver( i );
	}

	uint64_t n = 0;
	do {
		n = Gold();
		answer2 += n;	
	} while ( n > 0 );

	printf( "silver = %llu\n", answer1 );
	printf( "gold = %llu\n", answer2 );

	return 0;
}
