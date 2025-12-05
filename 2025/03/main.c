#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

bool IsDigit( char c )
{
	return c >= '0' && c <= '9';
}

int Silver( char *line )
{
	char *p = line;
	for ( char *s = p; *s; s++ ) {
		if ( s[ 1 ] == '\0' || s[ 1 ] == '\n' ) {
			break;
		}

		if ( IsDigit( *s ) && *s > *p ) {
			p = s;
		}
	}
	
	char *q = p + 1;
	for ( char *s = q; *s; s++ ) {
		if ( IsDigit( *s ) && *s > *q ) {
			q = s;
		}
	}

	return ( *p - '0' ) * 10
		 + ( *q - '0' );
}

uint64_t Gold( char *line )
{
	char *end = line + strlen( line );
	char *digits[ 12 ] = { line };
	uint64_t answer = 0;

	printf( "'%s'\n", line );

	for ( int i = 0; i < 12; i++ ) {
		char *p = digits[ i ];

		printf( "[ %02i ] -", i );

		for ( char *s = digits[ i ]; *s; s++ ) {
			printf( " '%c' : ", *s );

			if ( end - s < ( 12 - i ) ) {
				printf( "skip ;" );
				break;
			}

			if ( IsDigit( *s ) && *s > *digits[ i ] ) {
				printf( "take ;" );
				digits[ i ] = s;
			}
			else { printf( "none ;" ); }
		}
	
		digits[ i + 1 ] = digits[ i ] + 1;
		printf(" final = '%c'\n", *digits[ i ] );
	}
	
	for ( int i = 0; i < 12; i++ ) {
		answer = answer * 10
			   + ( *digits[ i ] - '0' );
	}

	return answer;
}

int main( int argc, char **argv )
{
	char input[ 65536 ];
	int answer1 = 0;
	uint64_t answer2 = 0;
	
	int n = fread( input, 1, 65535, stdin );
	input[ n ] = '\0';

	char *line = strtok( input, "\n" );
	while ( line ) {
		answer1 += Silver( line );
		answer2 += Gold( line );
		line = strtok( NULL, "\n" );
	}

	printf( "silver = %i\n", answer1 );
	printf( "gold = %llu\n", answer2 );
	return 0;
}
