#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define U64 unsigned long long

int main( void )
{
	char map[ 1024 ][ 1024 ];
	int x;
	int i = 0, j = 0;
	int w = 0, h = 0;
	while ( ( x = fgetc( stdin ) ) != EOF ) {
		map[ i++ ][ j ] = x;
		w = i > w ? i : w;
		h = j > h ? j : h;
		if ( x == '\n' ) { i = 0; j++; }
	}

	w--;
	h++;
	printf( "w = %i\n", w );
	printf( "h = %i\n", h );

#ifdef SILVER
	U64 silver = 0;

	for ( int i = 0; i < w * h; i++ ) {
		const int x = i % w;
		const int y = i / w;
		if ( map[ y ][ x ] == '.' )
			continue;

		printf( "searching (%i, %i)...\n", y, x );
		for ( int nx = x + 1; nx < w; nx++ ) {
			if ( map[ y ][ nx ] == '.' )
				continue;

			const int d = nx - x;
			printf( "\t(%i, %i) -> %s!\n", y + d, x, map[ y + d ][ x ] == '#' ? "found" : "not found" );
			printf( "\t(%i, %i) -> %s!\n", y, x + d, map[ y ][ x + d ] == '#' ? "found" : "not found" );
			printf( "\t(%i, %i) -> %s!\n", y + d, x + d, map[ y + d ][ x + d ] == '#' ? "found" : "not found" );
			silver += map[ y + d ][ x ] == '#'
				   && map[ y ][ x + d ] == '#'
				   && map[ y + d ][ x + d ] == '#';
		}
	}

	printf( "%llu\n", silver );
#else
	U64 gold = 0;
	
	for ( int i = 0; i < w * h; i++ ) {
		const int x = i % w;
		const int y = i / w;
		if ( map[ y ][ x ] == '.' )
			continue;

		for ( int j = 0; j < w * h; j++ ) {
			const int nx = j % w;
			const int ny = j / w;
			if ( nx == x && ny == y )
				continue;
			if ( map[ ny ][ nx ] == '.' )
				continue;

			int ax = x, ay = y, bx = nx, by = ny;
			int sum = 0;

			// printf( "searching (%i, %i) -> (%i, %i)...\n", ay, ax, by, bx );

			while ( sum < 4 ) {
				if ( bx < 0 || bx >= w || by < 0 || by >= h )
					break;
				// printf( "\t(%i, %i) -> (%i, %i): '%c'\n",
						// ay, ax, by, bx, map[ by ][ bx ] );
				if ( map[ by ][ bx ] != '#' ) break;
				sum++;
				const int cx = bx - ( by - ay );
				const int cy = by + ( bx - ax );
				ax = bx;ay = by;bx = cx;by = cy;
			}

			if ( sum == 4 ) gold++;
		}
	}

	printf( "%llu\n", gold / 4 );
#endif
	return 0;
}
