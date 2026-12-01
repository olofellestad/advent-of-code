#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define U64 uint64_t
#define I64 int64_t

void ParseLine( char *line )
{

}

int main( int argc, char **argv )
{
	char line[ 1024 ];
	while ( fgets( line, 1024, stdin ) ) {
		ParseLine( line );
	}

	return 0;
}
