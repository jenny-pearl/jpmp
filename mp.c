#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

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

#define LIMB_LIMIT 1000000000000000000ULL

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

MP mp_init(char *format)
{
	MP mp = {0};

	int64_t dot = 0;

	while (format[dot] != '.' && format[dot] != '\0') dot += 1;

	int64_t number = 0;
	int64_t digit_value = 1;

	for (int64_t i = 0; i < dot; i += 1) {
		number += (format[dot - 1 - i] - '0') * digit_value;
		digit_value *= 10;

		if (i != 0 && i % 17 == 0) {
			da_append(&mp.wholes, number);
			number = 0;
			digit_value = 1;
		}
	}

	if (number != 0) da_append(&mp.wholes, number);

	number = 0;

	if (format[dot] != '.') return mp;

	return mp;
}

void mp_print(MP mp)
{
	if (mp.wholes.count <= 0) return;

	printf("%lu", mp.wholes.items[mp.wholes.count - 1]);
	for (int64_t i = mp.wholes.count - 2; i >= 0; i -= 1) printf("%018lu", mp.wholes.items[i]);

	printf("\n");
}

void mp_add(MP *one, MP two)
{
	int64_t limb_index = 0;

	uint64_t carry = 0;
	while (limb_index < one->wholes.count && limb_index < two.wholes.count) {
		uint64_t middle = one->wholes.items[limb_index] + two.wholes.items[limb_index];
		middle += carry;
		carry = middle / LIMB_LIMIT;
		middle = middle % LIMB_LIMIT;

		one->wholes.items[limb_index] = middle;

		limb_index += 1;
	}

	if (limb_index < two.wholes.count) {
		while (limb_index < two.wholes.count) {
			uint64_t middle = two.wholes.items[limb_index] + carry;
			carry = middle / LIMB_LIMIT;
			middle = middle % LIMB_LIMIT;

			da_append(&one->wholes, middle);

			limb_index += 1;
		}
	}

	if (carry != 0) {
		da_append(&one->wholes, carry);
	}
}

void mp_free(MP *mp)
{
	if (mp->wholes.items) free(mp->wholes.items);
	if (mp->decimals.items) free(mp->decimals.items);

	*mp = (MP){0};
}

MP mp_copy(MP mp)
{
	MP copy = mp;

	copy.wholes.items = malloc(sizeof(uint64_t) * copy.wholes.capacity);
	copy.decimals.items = malloc(sizeof(uint64_t) * copy.decimals.capacity);

	memcpy(copy.wholes.items, mp.wholes.items, sizeof(uint64_t) * copy.wholes.count);
	memcpy(copy.decimals.items, mp.decimals.items, sizeof(uint64_t) * copy.decimals.count);

	return copy;
}

int main(void)
{
	MP one = mp_init("1234567890123456789");

	printf("one limbs = %d\n", one.wholes.count);
	mp_print(one);

	return 0;
}
