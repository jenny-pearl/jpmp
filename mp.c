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

#define LIMB_LIMIT 10000000000000000000ULL

typedef struct {
	int32_t count;
	int32_t capacity;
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

	uint64_t temp = number % LIMB_LIMIT;
	number = number / LIMB_LIMIT;

	da_append(&mp.wholes, temp);

	if (number) da_append(&mp.wholes, number);

	return mp;
}

void mp_print(MP mp)
{
	if (mp.wholes.count <= 0) return;

	printf("whole limbs count = %u\n", mp.wholes.count);

	printf("%llu", mp.wholes.items[mp.wholes.count - 1]);

	for (int64_t i = mp.wholes.count - 2; i >= 0; i -= 1) printf("%019llu", mp.wholes.items[i]);

	printf("\n");
}

int main(void)
{
	MP mp = mp_init(8446744073709551615ULL);

	mp_print(mp);

	return 0;
}
