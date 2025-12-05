#include <stdbool.h>
#include <stdio.h>
#include <string.h>

typedef unsigned long long u64;

typedef struct
{
	u64 min;
	u64 max;
} range_t;

bool IsDigit( char c )
{
	return c >= '0' && c <= '9';
}

range_t ReadRange( char *line )
{
	range_t range = { 0, 0 };
	u64 num = 0;

	while ( *line && IsDigit( *line ) ) {
		num = num * 10 + ( *line - '0' ); 
		line++;

		if ( *line == '-' ) {
			range.min = num;
			num = 0;
			line++;
		}
	}

	range.max = num;
	return range;
}

bool IsInvalid( u64 id )
{
	char tmp[ 512 ];
	int n = snprintf( tmp, 512, "%llu", id );

	if ( n % 2 != 0 ) {
		return false;
	}

	char *p = tmp;
	char *q = tmp + n / 2;

	return !strncmp( p, q, n / 2 );
}

u64 CheckRange( range_t range )
{
	u64 sum = 0;
	for ( u64 i = range.min; i <= range.max; i++ ) {
		if ( IsInvalid( i ) ) {
			sum += i;
		}
	}

	return sum;
}

int main( int argc, char **argv )
{
	char input[ 4096 ];
	u64 answer1 = 0;
	u64 answer2 = 0;

	int n = fread( input, 1, 4095, stdin );
	input[ n ] = '\0';

	char *tok = strtok( input, ",\n" );
	while ( tok ) {
		range_t range = ReadRange( tok );
		printf( "[ %-12llu, %-12llu ]\n", range.min, range.max );
		answer1 += CheckRange( range );
		tok = strtok( NULL, ",\n" );
	}

	printf( "silver = %llu\ngold = %llu\n",
			answer1, answer2 );
	return 0;
}
