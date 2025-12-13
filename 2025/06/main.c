#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

uint64_t	num[ 4096 ][ 4 ];
uint8_t		opr[ 4096 ];
char 		chr[ 4096 ][ 4 ][ 4 ];
uint64_t	w = 0, h = 0;

int IsDigit( char c ) { return c >= '0' && c <= '9'; }

void ParseNum( char *line, uint64_t h )
{
	int x = 0;
	for ( char *p = line; *p && *p != '\n'; p++ ) {
		if ( *p == ' ' ) continue;

		uint64_t n = 0;
		while ( *p && IsDigit( *p ) ) {
			n = n * 10 + ( *p++ - '0' );
		}

		num[ x++ ][ h ] = n;
	}
}

void ParseOpr( char *line )
{
	for ( char *p = line; *p && *p != '\n'; p++ ) {
		if ( *p == ' ' ) continue;

		opr[ w++ ] = *p;
	}
}

void ParseChr( char *line, uint64_t h )
{
	int x = 0;
	int i = 0;
	for ( char *p = line; *p && *p != '\n'; p++ ) {
		if ( i == 3 ) {
			i = 0;
			x++;
			continue;
		}

		chr[ x ][ h ][ i++ ] = *p;
	}
}

void ParseLine( char *line, uint64_t h )
{
	if ( *line == '+' || *line == '*' ) {
		return ParseOpr( line );
	}

	ParseChr( line, h );
	ParseNum( line, h );
}

uint64_t Silver( int i )
{
	uint64_t sum = num[ i ][ 0 ];
	for ( int j = 1; j < h; j++ ) {
		sum = opr[ i ] == '+'
			? sum + num[ i ][ j ]
			: sum * num[ i ][ j ];
	}

	return sum;
}

uint64_t Gold( int i )
{
	char tmp[ 4 ];

	return 0;
}

int main( int argc, char **argv )
{
	uint64_t answer1 = 0;
	uint64_t answer2 = 0;
	char line[ 4096 ];

	memset( chr, 4096 * 4 * 4, ' ' );

	while ( fgets( line, 4096, stdin ) ) {
		ParseLine( line, h++ );
	}

	h--;

	for ( int j = 0; j < h; j++ ) {
		printf( "[-" );
		for ( int i = 0; i < w; i++ ) {
			printf( "%3s-", chr[ i ][ j ] );
		}
		printf( "]\n" );
	}

	printf( "w = %llu\nh = %llu\n", w, h );
	for ( int i = 0; i < w; i++ ) {
		answer1 += Silver( i );
	}

	for ( int i = w - 1; i >= 0; i-- ) {
		answer2 += Gold( i );
	}

	printf( "silver = %llu\n", answer1 );
	printf( "gold = %llu\n", answer2 );
	return 0;
}

