mp: mp.c
	cc -Wall -Wextra -g -fsanitize=address -pedantic -std=c11 -o mp mp.c
