#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

struct Range { uint64_t min; uint64_t max; };

struct Range ranges[ 1024 ];
int numRanges = 0;

int IsDigit( char c ) { return c >= '0' && c <= '9'; }

uint64_t ReadU64( char *line )
{
	uint64_t num = 0;
	while ( *line && IsDigit( *line ) ) {
		num = num * 10 + ( *line++ - '0' );
	}

	return num;
}

uint64_t Silver( uint64_t ingredient )
{
	for ( int i = 0; i < numRanges; i++ ) {
		if ( ingredient >= ranges[ i ].min
		  && ingredient <= ranges[ i ].max ) {
			return 1;
		}
	}

	return 0;
}

int CmpRange( const void *a, const void *b )
{
	const struct Range *r1 = a;
	const struct Range *r2 = b;
	return r1->min < r2->min
		? -1 : r1->min > r2->min
		? +1 : 0;
}

uint64_t Gold( void )
{
#if 0 // SLOW
	uint64_t min = 0xFFFFFFFFFFFFFFFF;
	uint64_t max = 0x0000000000000000;

	for ( int i = 0; i < numRanges; i++ ) {
		if ( ranges[ i ].min < min ) {
			min = ranges[ i ].min;
		}

		if ( ranges[ i ].max > max ) {
			max = ranges[ i ].max;
		}
	}

	uint64_t total = ( max - min ) + 1;
	uint64_t answer = 0;

	for ( uint64_t u = min; u <= max; u++ ) {
		answer += Silver( u );
	}

	return answer;
#else
	qsort( ranges, numRanges, sizeof( struct Range ), CmpRange );
	for ( int i = 0; i < numRanges; i++ ) {
		struct Range *r1 = &ranges[ i ];

		for ( int j = 0; j < numRanges; j++ ) {
			struct Range *r2 = &ranges[ j ];
			if ( r1 == r2 ) continue;

			if ( r2->min >= r1->min && r2->min <= r1->max ) {
				r1->max = r1->max > r2->max ? r1->max : r2->max;
			}
		}
	}
	
	printf( "RANGES:\n" );
	for ( int i = 0; i < numRanges; i++ ) {
		printf( "%llu - %llu\n", ranges[ i ].min, ranges[ i ].max );
	}

	uint64_t answer = 0;
	return answer;
#endif
}

int main( int argc, char **argv )
{
	uint64_t answer1 = 0;
	uint64_t answer2 = 0;
	char line[ 1024 ];

	while ( fgets( line, 1024, stdin ) ) {
		if ( line[ 0 ] == '\n' ) break;

		struct Range range = { 0, 0 };
		sscanf( line, "%llu-%llu", &range.min, &range.max );
		ranges[ numRanges++ ] = range;
	}

	while ( fgets( line, 1024, stdin ) ) {
		uint64_t i = ReadU64( line );
		answer1 += Silver( i );
	}

	answer2 = Gold();

	printf( "silver = %llu\n", answer1 );
	printf( "gold = %llu\n", answer2 );
	return 0;
}
