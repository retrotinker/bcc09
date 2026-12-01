/* complit.c - compound literals outside a function's code (static
   objects: an array, a structure's address, arrays of pointers to them,
   one in another), in a static variable's initializer (static too, as
   C23 lets one say; not portable C99, so not on the host), and in a
   do-while's condition (its space taken and given back each time round,
   with continue and break); it must print the same as with the host's
   compiler */

#include <stdio.h>

struct pt { int x, y; };

int *gp = (int[]){ 10, 20, 30 };
struct pt *gpt = &(struct pt){ .y = 7 };
char *words[] = { (char[]){ "one" }, "two", (char[8]){ 't', 'h', 'r' } };
struct pt *pts[2] = { &(struct pt){ 1, 2 }, &(struct pt){ 3, 4 } };
int **pp = (int *[]){ (int[]){ 5, 6 }, (int[]){ 7 } };

int sum(int *p, int n)
{
	int s = 0;

	while (n-- > 0)
		s += *p++;
	return s;
}

#ifdef __BCC__
int counter(void)
{
	static int *cp = (int[]){ 0 };	/* (static, as C23's static literals) */

	return ++*cp;
}
#else
int counter(void)
{
	static int c;

	return ++c;
}
#endif

int main()
{
	int i, n, total;

	printf("gp %d %d %d\n", gp[0], gp[1], gp[2]);
	gp[1] = 21;
	printf("gp %d\n", sum(gp, 3));
	printf("gpt %d %d\n", gpt->x, gpt->y);
	printf("words %s %s %s\n", words[0], words[1], words[2]);
	words[2][3] = 'e';
	printf("words %s\n", words[2]);
	printf("pts %d %d %d %d\n", pts[0]->x, pts[0]->y, pts[1]->x, pts[1]->y);
	printf("pp %d %d %d\n", pp[0][0], pp[0][1], pp[1][0]);
	counter();
	counter();
	printf("counter %d\n", counter());

	i = 0;
	total = 0;
	do {
		total += i;
		i++;
	} while (sum((int[]){ i, 1 }, 2) < 6);
	printf("do %d %d\n", i, total);
	i = 0;
	n = 0;
	do {
		if (i == 2) {
			i++;
			continue;
		}
		if (i == 7)
			break;
		n += i++;
	} while ((struct pt){ i, 10 }.y > i);
	printf("do2 %d %d\n", i, n);
	return 0;
}
