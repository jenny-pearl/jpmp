#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MIN(x, y) ((x) < (y) ? (x) : (y))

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

int64_t powi(int64_t base, int64_t pow)
{
	int64_t number = 1;

	if (pow <= 0) {
		return 1;
	}

	while (pow > 0) {
		number *= base;
		pow -= 1;
	}

	return number;
}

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
	if (format[dot] != '.') return mp;

	number = 0;
	int64_t i = 0;

	while (format[dot + 1 + i] != '\0') {
		number *= 10;
		number += format[dot + 1 + i] - '0';

		if (i != 0 && i % 17 == 0) {
			da_append(&mp.decimals, number);
			number = 0;
		}

		i += 1;
	}

	if (number != 0) {
		number *= powi(10, 18 - (i % 18));
		da_append(&mp.decimals, number);
	}

	return mp;
}

void mp_print(MP mp)
{
	if (mp.wholes.count <= 0) return;

	printf("%lu", mp.wholes.items[mp.wholes.count - 1]);
	for (int64_t i = mp.wholes.count - 2; i >= 0; i -= 1) printf("%018lu", mp.wholes.items[i]);
	printf(".");
	for (int64_t i = 0; i < mp.decimals.count; i += 1) printf("%lu", mp.decimals.items[i]);

	printf("\n");
}

void mp_add(MP *one, MP two)
{
	int64_t limb_index = one->decimals.count;

	if (limb_index < two.decimals.count) {
		while (limb_index < two.decimals.count) {
			da_append(&one->decimals, two.decimals.items[limb_index]);
			limb_index += 1;
		}
	}

	limb_index = one->decimals.count - 1;
	uint64_t carry = 0;

	while (limb_index >= 0) {
		uint64_t middle = one->decimals.items[limb_index] + two.decimals.items[limb_index] + carry;
		carry = middle / LIMB_LIMIT;
		middle %= LIMB_LIMIT;

		one->decimals.items[limb_index] = middle;

		limb_index -= 1;
	}

	limb_index = 0;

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
	MP one = mp_init("12.21");
	MP two = mp_init("23.32");

	mp_print(one);
	mp_print(two);

	mp_add(&one, two);

	mp_print(one);

	return 0;
}
