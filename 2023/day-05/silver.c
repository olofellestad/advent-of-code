#include <stdint.h>
#include <stdio.h>

#define ISDIGIT(c)\
	((c) >= '0' && (c) <= '9')

#define S	20

typedef struct range_t range_t;
struct range_t
{
	uint64_t a, b, n;
};

typedef enum maps_t maps_t;
enum maps_t
{
	NO_MAP		 = -1,
	SEED_TO_SOIL,
	SOIL_TO_FERT,
	FERT_TO_WATR,
	WATR_TO_LGHT,
	LGHT_TO_TEMP,
	TEMP_TO_HUMD,
	HUMD_TO_LOCA
};

char *match(char *p, char *q)
{
	while (*p && *q) {
		if (*p++ != *q++)
			break;
	}

	return p;
}

char *num(char *p, int *i)
{
	int num = 0;
	while (ISDIGIT(*p)) {
		num = num * 10 + (*p++ - '0');
	}

	if (i) {
		*i = num;
	}

	return p;
}

range_t maps[32][7];
maps_t map = NO_MAP;
int seeds[S];

void parse_seed(char *p)
{
	int i = 0;
	p = match(p, "seeds:");
	while (*p) {
		if (ISDIGIT(*p)) {
			p = num(p, &seeds[i++]);
		}

		p++;
	}

	++map;
}

int i = 0;
void parse(char *p)
{
	if (map == NO_MAP) {
		parse_seed(p);
	} else {
		if (*p == '\n') {
			return;
		}

		if (*match(p, "seed-to-soil map:\n") == '\0') {
			map = SEED_TO_SOIL;
			i = 0;
			return;
		} else if (*match(p, "soil-to-fertilizer map:\n") == '\0') {
			map = SOIL_TO_FERT;
			i = 0;
			return;
		} else if (*match(p, "fertilizer-to-water map:\n") == '\0') {
			map = FERT_TO_WATR;
			i = 0;
			return;
		} else if (*match(p, "water-to-light map:\n") == '\0') {
			map = WATR_TO_LGHT;
			i = 0;
			return;
		} else if (*match(p, "light-to-temperature map:\n") == '\0') {
			map = LGHT_TO_TEMP;
			i = 0;
			return;
		} else if (*match(p, "temperature-to-humidity map:\n") == '\0') {
			map = TEMP_TO_HUMD;
			i = 0;
			return;
		} else if (*match(p, "humidity-to-location map:\n") == '\0') {
			map = HUMD_TO_LOCA;
			i = 0;
			return;
		}

		p = num(p, &maps[map][i].a);
		if (*p == ' ')
			p++;

		p = num(p, &maps[map][i].b);
		if (*p == ' ')
			p++;

		p = num(p, &maps[map][i].n);
		if (*p == ' ')
			p++;
		++i;
	}
}

uint64_t map_find(range_t *r, uint64_t v)
{
	while (r->a != -1) {
		if (v >= r->b && v <= r->b + r->n)
			return r->a + (v - r->b);
		++r;
	}

	return v;
}

int main(void)
{
	for (int m = 0; m < 7; m++)
		for (int i = 0; i < 32; i++)
			maps[m][i].a = maps[m][i].b = maps[m][i].n = -1;

	char line[512];
	while (fgets(line, 512, stdin) != NULL) {
		parse(line);
	}

	uint64_t min = UINT64_MAX;
	for (int s = 0; s < S; s++) {
		range_t *r = maps[SEED_TO_SOIL];
	
		uint64_t soil = map_find(r, seeds[s]);

		r = maps[SOIL_TO_FERT];
		uint64_t fert = map_find(r, soil);

		r = maps[FERT_TO_WATR];
		uint64_t watr = map_find(r, fert);

		r = maps[WATR_TO_LGHT];
		uint64_t lght = map_find(r, watr);

		r = maps[LGHT_TO_TEMP];
		uint64_t temp = map_find(r, lght);

		r = maps[TEMP_TO_HUMD];
		uint64_t humd = map_find(r, temp);

		r = maps[HUMD_TO_LOCA];
		uint64_t loca = map_find(r, humd);

		if (loca < min)
			min = loca;
	}

	printf("%llu\n", min);

	return 0;
}
