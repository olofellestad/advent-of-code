#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define U64 uint64_t
#define I64 int64_t

struct Machine
{
	U64 numIndicators;
	U64 numButtons;
	U64 numJoltage;
	U64	indicators;
	U64	buttons[ 64 ];
	U64 joltage[ 64 ];
};

struct Machine machines[ 1024 ];
U64 numMachines = 0;

int IsDigit( char c ) { return c >= '0' && c <= '9'; }

void ParseMachine( char *line )
{
	struct Machine machine =
	{
		.numIndicators = 0,
		.numButtons = 0,
		.numJoltage = 0,
		.indicators = 0,
		.buttons = {},
		.joltage = {},
	};

	// indicators
	line += *line == '[';
	while ( *line && *line != ']' ) {
		machine.indicators |= ( *line++ == '#' ) << machine.numIndicators++;
	}

	while ( *line && *line != '(' ) line++;

	// buttons
	while ( *line && *line != '{' ) {
		machine.buttons[ machine.numButtons ] = 0;
		line += *line == '(';
		while ( *line && *line != ')' ) {
			const U64 n = *line++ - '0';
			machine.buttons[ machine.numButtons ] |= 1 << n;
			line += *line == ',';
		}

		while ( *line == ')' || *line == ' ' )
			line++;

		machine.numButtons++;
	}

	// joltage
	line += *line == '{';
	while ( *line && *line != '}' ) {
		U64 u = 0;
		while ( *line && IsDigit( *line ) ) {
			u = u * 10 + ( *line++ - '0' );
		}

		machine.joltage[ machine.numJoltage++ ] = u;
		line += *line == ',';
	}
	
	machines[ numMachines++ ] = machine;

	for ( int i = 0; i < 10; i++ ) {
		printf( "%c", machine.indicators & ( 1 << i ) ? '#' : '.' );
	}

	printf( "\t^\t" );

	for ( int i = 0; i < 10; i++ ) {
		printf( "%c", machine.buttons[ 0 ] & ( 1 << i ) ? '#' : '.' );
	}

	printf( "\t=\t" );

	const U64 u = machine.indicators ^ machine.buttons[ 0 ];
	
	for ( int i = 0; i < 10; i++ ) {
		printf( "%c", u & ( 1 << i ) ? '#' : '.' );
	}

	printf( "\n" );
}

U64 Silver( const U64 i )
{
	const struct Machine *machine = &machines[ i ];
	const U64 start = 0x00;
	const U64 end = machine->indicators;
	
	printf( "%llu - %4llu ===================================\n", i, end );

	// for ( U64 a = 0; a < machine->numButtons; a++ ) {
	// 	for ( U64 b = 0; b < machine->numButtons; b++ ) {
	// 		const U64 button1 = machine->buttons[ a ];
	// 		const U64 button2 = machine->buttons[ b ];
	// 		if ( ( ( start ^ button1 ) ^ button2 ) == end ) {
	// 			printf( "%llu ^ %llu ^ %llu = %llu\n",
	// 					start, button1, button2, end );
	// 		}
	// 	}
	// }
	
	U64 answer = 1;
	U64 u[ 64 ];
	for ( U64 x = 0; x < machine->numButtons; x++ ) {
		u[ x ] = machine->buttons[ x ];
		if ( u[ x ] == end ) return 1;
	}

	answer++;
	do {
		for ( U64 x = 0; x < machine->numButtons; x++ ) {
			const U64 button = machine->buttons[ x ];
			for ( U64 y = 0; y < machine->numButtons; y++ ) {
				const U64 n = button ^ u[ y ];
				if ( n == end ) return answer;

				u[ y ] = n;
			}
		}
	} while ( answer++ );

	return 0;
}

int main( int argc, char **argv )
{
	char line[ 1024 ];
	while ( fgets( line, 1024, stdin ) ) {
		ParseMachine( line );
	}

	U64 answer1 = 0;
	U64 answer2 = 0;

	for ( U64 i = 0; i < numMachines; i++ ) {
		answer1 += Silver( i );
	}

	printf( "silver = %lli\n", answer1 );
	printf( "gold = %lli\n", answer2 );
	return 0;
}
