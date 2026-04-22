prime_s: main.c
	gcc -o prime_s main.c -lm -Wall -Wpadded -fsanitize=address -O3 -g

.PHONEY: clean
clean:
	rm prime_s