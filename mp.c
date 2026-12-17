#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#define da_append(da, item)\
	do {\
		if ((da)->count >= (da)->capacity) {\
			if ((da)->capacity == 0) (da)->capacity = 8;\
			(da)->capacity *= 2;\
			(da)->items = realloc((da)->items, (da)->capacity * sizeof((item)));\
		}\
		(da)->items[(da)->count] = (item);\
		(da)->count += 1;\
	} while (0)

#define LIMB_LIMIT 10000000000000000000

typedef struct {
	uint32_t count;
	uint32_t capacity;
	uint64_t *items;
} Limbs;

typedef struct {
	Limbs wholes;
	Limbs decimals;
} MP;
// its going to be only positive for now

MP mp_init(uint64_t number)
{
	MP mp = {0};

	da_append(&mp.wholes, number);
	return mp;
}

void mp_print(MP mp)
{
	for (int64_t i = 0; i < mp.wholes.count; i += 1)
}

int main(void)
{
	return 0;
}
