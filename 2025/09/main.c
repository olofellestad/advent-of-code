#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define U64 uint64_t
#define I64 int64_t

struct Point { I64 x, y; };
struct Rectangle
{
	struct Point *a;
	struct Point *b;
};

struct Point points[ 1024 ];
I64 numPoints = 0;

struct Rectangle bounds[ 1024 ];
I64 numBounds = 0;

int RectContains( const struct Rectangle *a, const struct Rectangle *b )
{
	return ( b->a->x >= a->a->x && b->a->x <= a->b->x )
		&& ( b->a->y >= a->a->y && b->a->y <= a->b->y )
		&& ( b->b->x >= a->a->x && b->b->x <= a->b->x )
		&& ( b->b->y >= a->a->y && b->b->y <= a->b->y );
}

void MakeBounds( void )
{
}

I64 GetArea( const struct Rectangle *r )
{
	const I64 w = r->a->x - r->b->x + 1;
	const I64 h = r->a->y - r->b->y + 1;
	return w * h;
}

I64 Silver( void )
{
	struct Rectangle r = {};
	I64 max = 0;
	for ( I64 i = 0; i < numPoints; i++ ) {
		for ( I64 j = 0; j < numPoints; j++ ) {
			if ( i == j ) continue;

			struct Rectangle r2 = { .a = &points[ i ], .b = &points[ j ] };
			const I64 d = GetArea( &r2 );
			if ( d > max ) { max = d; r = r2; }
		}
	}

	return GetArea( &r );
}

int IsRedOrGreen( const struct Rectangle *r )
{
	// for ( I64 i = 0; i < numBounds; i++ ) {
		// if ( RectContains( &bounds[ i ], r ) ) {
			// return 1;
		// }
	// }
	
	int x = 1;

	for ( I64 i = 1; i < numPoints; i++ ) {
		struct Rectangle r2 = { .a = &points[ i - 1 ], .b = &points[ i ] };
		x = RectContains( r, &r2 );
	}

	return x;
}

I64 Gold( void )
{
	struct Rectangle r = { .a = points, .b = points };
	I64 max = 0;
	for ( I64 i = 0; i < numPoints; i++ ) {
		for ( I64 j = 0; j < numPoints; j++ ) {
			if ( i == j ) continue;

			struct Rectangle r2 = { .a = &points[ i ], .b = &points[ j ] };
			if ( !IsRedOrGreen( &r2 ) ) continue;

			const I64 d = GetArea( &r2 );
			if ( d > max ) { max = d; r = r2; }
		}
	}

	return GetArea( &r );
}

int main( int argc, char **argv )
{
	char line[ 4096 ];
	while ( fgets( line, 4096, stdin ) ) {
		struct Point *p = &points[ numPoints++ ];
		sscanf( line, "%lli,%lli", &p->x, &p->y );
	}

	MakeBounds();

	for ( I64 i = 0; i < numBounds; i++ ) {
		printf( "{ %lli, %lli } - { %lli, %lli }\n",
			bounds[ i ].a->x, bounds[ i ].a->y,
			bounds[ i ].b->x, bounds[ i ].b->y );
	}

	const I64 answer1 = Silver();
	const U64 answer2 = Gold();
	printf( "silver = %lli\n", answer1 );
	printf( "gold = %lli\n", answer2 );

	return 0;
}
