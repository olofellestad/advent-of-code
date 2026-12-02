#include <stdlib.h>
#include <stdio.h>

#define U64 unsigned long long

char waypoints[ 6 ] = { 'r', 'o', 'y', 'g', 'b', 'v' };

int GetDistance( char a, char b )
{
	if ( a == b )	return 6;

	for ( int i = 0; i < 6; i++ ) {
		if ( waypoints[ i ] != a ) continue;

		int j = i + 1;
		int n = 1;
		while ( j != i ) {
			if ( j > 5 )
				j = 0;
			if ( waypoints[ j ] == b ) {
				return n;
			}
			j++;
			n++;
		}
	}

	return -1;
}

int main( void )
{
#if SILVER
	int silver = 0;

	int x;

	char start = 'r';

	while ( ( x = fgetc( stdin ) ) != EOF ) {
		if ( x == '\n' )	break;
		char c	= x & 0xFF;
		int d	= GetDistance( start, c );
		printf( "'%c' -> '%c': %i\n", start, c, d );
		start	= c;
		silver += d;
	}

	printf( "%i\n", silver );

	return 0;
#else
	char *pProgram = malloc( 1024 * 1024 );
	char *pp = pProgram;
	char *pq = pProgram;
	int x;
	while ( ( x = fgetc( stdin ) ) != EOF ) {
		if ( x == '\n' )	break;
		*pq++ = x & 0xFF;
	}

	printf( "%.*s\n", (int)(pq - pp), pp );
	char prev = 'r';

	for ( char *pi = pp; pi < pq; pi++ ) {
		char *maxi	= pi;
		int maxd	= -1;
		for ( char *pj = pi; pj < pq; pj++ ) {
			int d = GetDistance( prev, *pj );
			if ( d > maxd ) {
				maxd = d;
				maxi = pj;
			}

			if ( d == 6 ) {
				break;
			}
		}

		char tmp = *pi;

		*pi = *maxi;
		*maxi = tmp;

		prev = *pi;
	}
	
	printf( "%.*s\n", (int)(pq - pp), pp );
	U64 gold = 0;
	char start = 'r';

	for ( char *pi = pp; pi < pq; pi++ ) {
		int d	= GetDistance( start, *pi );
		printf( "'%c' -> '%c': %i\n", start, *pi, d );
		start	= *pi;
		gold	+= d;
	}

	printf( "%llu\n", gold );

	return 0;
#endif
}
