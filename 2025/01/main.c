//------------------------------------------------------------------------------------------------
// Part One
//------------------------------------------------------------------------------------------------

/*
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

int ReadInt( char *line, int size )
{
	int num = 0;
	while ( *line ) {
		if ( !isdigit( *line ) ) {
			break;
		}

		num = num * 10 + ( *line - '0' );
		line++;
	}

	return num;
}

int ReadInstr( char *line, int size )
{
	int dir = *line == 'L' ? -1 : *line == 'R' ? +1 : 0;
	return ReadInt( line + 1, size ) * dir;
}

int main( int argc, char **argv )
{
	int password = 0;
	int dial = 50;

	char line[ 1024 ];

	while ( fgets( line, 1024, stdin ) ) {
		int n = ReadInstr( line, 1024 );

		dial = ( dial + n ) % 100;
		if ( dial < 0 ) {
			dial = 100 + dial;
		}

		password += dial == 0;
	}

	printf( "password = %i\n", password );
	return 0;
}
*/

//------------------------------------------------------------------------------------------------
// Part Two
//------------------------------------------------------------------------------------------------
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>
#include <math.h>

int ReadInt( char *line, int size )
{
	int num = 0;
	while ( *line ) {
		if ( !isdigit( *line ) ) {
			break;
		}

		num = num * 10 + ( *line - '0' );
		line++;
	}

	return num;
}

int ReadInstr( char *line, int size )
{
	int dir = *line == 'L' ? -1 : *line == 'R' ? +1 : 0;
	return ReadInt( line + 1, size ) * dir;
}

int main( int argc, char **argv )
{
	int password = 0;
	int dial = 50;

	char line[ 1024 ];

	while ( fgets( line, 1024, stdin ) ) {
		int n = ReadInstr( line, 1024 );

		if ( n < 0 ) {
			int m = abs( dial - 100 );
			int x = m + abs( n );
			int p = x / 100 - ( dial == 0 );
			password += p;
		} else {
			int x = dial + n;
			int p = x / 100;
			password += p;
		}

		dial = ( dial + n ) % 100;
		while ( dial < 0 ) {
			dial = 100 + dial;
		}
	}

	printf( "password = %i\n", password );
	return 0;
}

