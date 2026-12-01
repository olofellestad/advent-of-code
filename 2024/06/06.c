#include <string.h>
#include <stdio.h>

#define LNSZ	512
#define GRDSZ	LNSZ

typedef struct tile_t tile_t;
struct tile_t
{
	int visited;
	char c;
};

char guard[4] = { '<', '^', '>', 'v' };

static int is_guard(char c)
{
	for (int i = 0; i < 4; i++)
	{
		if (c == guard[i])
			return i;
	}

	return 0;
}

int main(void)
{
	tile_t grid[GRDSZ][GRDSZ];
	int w = 0, h = 0;

	int gx = 0, gy = 0;
	
	char line[LNSZ];
	while (fgets(line, LNSZ, stdin) != NULL)
	{
		w = strlen(line) - 1;

		for (int i = 0; i < w; i++)
		{
			grid[h][i] = (tile_t){
				.visited = 0,
				.c = line[i]
			};

			if (is_guard(grid[h][i].c))
			{
				grid[h][i].visited = 1;
				gx = i;
				gy = h;
			}
		}

		h++;
	}

	// walk path
	while ((gx >= 0 && gx < w)
		&& (gy >= 0 && gy < h))
	{
		char gc = grid[gy][gx].c;
		int g = is_guard(gc);
		int dx = gx, dy = gy;

		switch (gc)
		{
		case '<':	dx--;	break;
		case '^':	dy--;	break;
		case '>':	dx++;	break;
		case 'v':	dy++;	break;
		}

		if ((dx >= 0 && dx < w)
		 && (dy >= 0 && dy < h))
		{
			if (grid[dy][dx].c == '#')
			{
				grid[gy][gx].c = guard[(g + 1) % 4];
				continue;
			}

			grid[dy][dx] = (tile_t){
				.visited = 1,
				.c = gc
			};

			grid[gy][gx].c = '.';
		}

		gx = dx;
		gy = dy;
	}

	// final result
	int sum = 0;
	
	for (int y = 0; y < h; y++)
	{
		for (int x = 0; x < w; x++)
		{
			sum += grid[y][x].visited;
			printf("%c", grid[y][x].visited
				? 'X' : grid[y][x].c);
		}

		fputc('\n', stdout);
	}

	printf("sum: %i\n", sum);

	return 0;
}

