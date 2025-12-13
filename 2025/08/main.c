#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>

#define U64 uint64_t

struct JunctionBox { U64 x, y, z; };
struct Connection { U64 a, b; U64 distance; };

struct JunctionBox boxes[ 1024 ];
U64 numBoxes = 0;

struct Connection connections[ 4294967295 ];
U64 numConnections = 0;

U64 circuits[ 1024 ][ 1024 ];
U64 numCircuits = 0;

U64 GetDistance( struct JunctionBox *a, struct JunctionBox *b )
{
	const U64 d1 = b->x - a->x;
	const U64 d2 = b->y - a->y;
	const U64 d3 = b->z - a->z;
	return  d1 * d1 + d2 * d2 + d3 * d3;
}

void CreateConnections( U64 box )
{
	for ( U64 i = box + 1; i < numBoxes; i++ ) {
		// int skip = i == box;
		// for ( U64 x = 0; !skip && x < numConnections; x++ ) {
			// if ( connections[ x ].a == i )
				// skip = 1;
		// }

		// if ( skip ) continue;
		
		// printf( "before! ( %llu )\n", numConnections );

		U64 d = GetDistance( &boxes[ box ], &boxes[ i ] );
		connections[ numConnections++ ] = ( struct Connection )
		{
			.a = box,
			.b = i,
			.distance = d,
		};
	}
}

int CmpConnection( const void *a, const void *b )
{
	const struct Connection *c1 = a;
	const struct Connection *c2 = b;
	return c1->distance == c2->distance
		? 0
		: c1->distance < c2->distance
			? -1
			: +1;
}

int CmpSum( const void *a, const void *b )
{
	const U64 *u1 = a;
	const U64 *u2 = b;
	return *u1 == *u2
		? 0
		: *u1 < *u2
			? +1
			: -1;
}

U64 FindInCircuit( U64 box, U64 circuit )
{
	U64 x = 0;
	while ( circuits[ circuit ][ x ] != -1 ) {
		if ( circuits[ circuit ][ x ] == box )
			return x;
		x++;
	}

	return -1;
}

U64 FindParentCircuit( U64 box )
{
	for ( U64 i = 0; i < numCircuits; i++ ) {
		U64 x = 0;
		while ( circuits[ i ][ x ] != -1 ) {
			if ( circuits[ i ][ x ] == box )
				return i;
			x++;
		}
	}

	return -1;
}

void AddToCircuit( U64 box, U64 circuit )
{
	U64 x = 0;
	while ( circuits[ circuit ][ x ] != -1 ) {
		if ( circuits[ circuit ][ x ] == box )
			return;
		x++;
	}

	circuits[ circuit ][ x ] = box;
}

void MergeCircuits( U64 src, U64 dst )
{
	U64 x = 0;
	while ( circuits[ src ][ x ] != -1 ) {
		AddToCircuit( circuits[ src ][ x ], dst );
		circuits[ src ][ x ] = -1;
		x++;
	}
}

void Silver( U64 i )
{
	const struct Connection *connection = &connections[ i ];

	// printf( "/ processing connection ( %4llu, %4llu )\n", connection->a, connection->b );
	// printf( "\t[ looking for parent circuits ]\t" );
	const U64 ac = FindParentCircuit( connection->a );
	const U64 bc = FindParentCircuit( connection->b );

	// printf( "a = %p; b = %p\n", ac, bc );

	const U64 d = ac == -1 ? bc : ac;

	if ( d == -1 ) {
		// printf( "\t[ creating new circuit " );
		const U64 n = numCircuits++;
		circuits[ n ][ 0 ] = connection->a;
		circuits[ n ][ 1 ] = connection->b;
		// printf( "%llu ]\n", n );
		return;
	}
	
	if ( ac == bc ) {
		// printf( "\t[ already in circuit ]\n" );
		return;
	}

	if ( ac != -1 && bc != -1 ) {
		// printf( "\t[ merging circuits %llu -> %llu ]\n", bc, ac );
		const U64 src = bc;
		const U64 dst = ac;
		MergeCircuits( src, dst );
		return;
	}

	// printf( "\t[ adding to circuit %llu ]\n", d );

	AddToCircuit( connection->a, d );
	AddToCircuit( connection->b, d );
}

void Gold( U64 i, const struct Connection **last )
{
	const struct Connection *connection = &connections[ i ];

	// printf( "/ processing connection ( %4llu, %4llu )\n", connection->a, connection->b );
	// printf( "\t[ looking for parent circuits ]\t" );
	const U64 ac = FindParentCircuit( connection->a );
	const U64 bc = FindParentCircuit( connection->b );

	// printf( "a = %p; b = %p\n", ac, bc );

	const U64 d = ac == -1 ? bc : ac;

	if ( d == -1 ) {
		// printf( "\t[ creating new circuit " );
		const U64 n = numCircuits++;
		circuits[ n ][ 0 ] = connection->a;
		circuits[ n ][ 1 ] = connection->b;
		// printf( "%llu ]\n", n );
		*last = connection;
		return;
	}
	
	if ( ac == bc ) {
		// printf( "\t[ already in circuit ]\n" );
		return;
	}

	if ( ac != -1 && bc != -1 ) {
		// printf( "\t[ merging circuits %llu -> %llu ]\n", bc, ac );
		const U64 src = bc;
		const U64 dst = ac;
		MergeCircuits( src, dst );
		*last = connection;
		return;
	}

	// printf( "\t[ adding to circuit %llu ]\n", d );

	AddToCircuit( connection->a, d );
	AddToCircuit( connection->b, d );
	*last = connection;
}

int main( int argc, char **argv )
{
	char line[ 4096 ];

	while ( fgets( line, 4096, stdin ) ) {
		struct JunctionBox *box = &boxes[ numBoxes++ ];
		sscanf( line, "%llu,%llu,%llu",
				&box->x,
				&box->y,
				&box->z );
	}

	for ( U64 i = 0; i < numBoxes; i++ ) {
		CreateConnections( i );
	}

	qsort( connections, numConnections,
			sizeof( struct Connection ),
			CmpConnection );

	// SILVER
	U64 n = 1024 * 1024 * sizeof( U64 );
	memset( circuits, 0xFF, n );

	U64 silverCount = numBoxes == 20 ? 10 : 1000;

	U64 answer1 = 1;
	U64 answer2 = 0;
	for ( U64 i = 0; i < silverCount; i++ ) {
		Silver( i );
	}

	U64 circuitSums[ 1024 ];
	for ( U64 i = 0; i < numCircuits; i++ ) {
		U64 x = 0;
		while ( circuits[ i ][ x ] != -1 ) {
			x++;
		}

		circuitSums[ i ] = x;
	}

	qsort( circuitSums, numCircuits, sizeof( U64 ), CmpSum );
	for ( U64 i = 0; i < 3; i++ ) {
		answer1 *= circuitSums[ i ];
	}

	// GOLD
	const struct Connection *last = NULL;
	for ( U64 i = 0; i < numConnections; i++ ) {
		Gold( i, &last );
	}

	if ( last != NULL ) {
		answer2 = boxes[ last->a ].x
				* boxes[ last->b ].x;
	}

	/*
	printf( "================================\n" );
	for ( U64 i = 0; i < numConnections; i++ ) {
		printf( "%llu : [ %4llu %4llu ]\n", i,
				connections[ i ].a,
				connections[ i ].b );
	}

	printf( "================================\n" );
	for ( U64 i = 0; i < numCircuits; i++ ) {
		printf( "%llu : [", i );
		U64 x = 0;
		while ( circuits[ i ][ x ] != -1 ) {
			printf( " %4llu", circuits[ i ][ x ] );
			x++;
		}

		printf( "]\n" );
	}
	*/

	printf( "silver = %llu\n", answer1 );
	printf( "gold = %llu\n", answer2 );
	return 0;
}
