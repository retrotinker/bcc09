/* desig.c - C99's designated initializers ([index] =, .member =, chains
   of them, a later one overriding an earlier one, positional items after
   them, sizing an array) for automatic and static objects, and compound
   literals ((type){ ... }: as values, their addresses, arrays, in loops,
   in calls, a new one each time it is evaluated, in loops' bodies); and a
   structure passed by value (its copy's address was lost); it must print
   the same as with the host's compiler */

#include <stdio.h>

struct pt { int x, y; };
struct box { struct pt lo, hi; char tag[4]; };
union num { long l; unsigned char b[4]; int i; };

static int sq[8] = { [2] = 4, [5] = 25, 36 };
static int sized[] = { 1, [6] = 7 };
static struct pt sp = { .y = 2 };
static struct box sb = { .hi.x = 30, .tag = "sb", .lo = { 1, 2 } };
static struct box sbs[2] = { [1].hi = { 9, 8 }, [0].tag[1] = 'q' };
static char *names[5] = { [3] = "three", [1] = "one" };
static union num su = { .b = { 1, 2, 3, 4 } };
static int over[4] = { 1, 2, 3, 4, [1] = 20 };

int g = 5;

int sum(int *p, int n)
{
	int s = 0;

	while (n-- > 0)
		s += *p++;
	return s;
}

int area(struct pt p)
{
	return p.x * p.y;
}

int span(struct box *b)
{
	return (b->hi.x - b->lo.x) * (b->hi.y - b->lo.y);
}

void ints(char *what, int *p, int n)
{
	printf("%s:", what);
	while (n-- > 0)
		printf(" %d", *p++);
	printf("\n");
}

void boxes(char *what, struct box *b)
{
	printf("%s: %d %d %d %d %d %d %d\n", what, b->lo.x, b->lo.y, b->hi.x,
	       b->hi.y, b->tag[0], b->tag[1], b->tag[2]);
}

void autos(int n)
{
	int a[8] = { [2] = n, [5] = n * 5, n * 6 };
	int b[] = { 1, [6] = 7 };
	struct pt p = { .y = n };
	struct box bx = { .hi.x = 30, .tag = "ab", .lo = { n, 2 } };
	struct box bxs[2] = { [1].hi = { 9, 8 }, [0].tag[1] = 'q' };
	char *nm[5] = { [3] = "three", [1] = "one" };
	union num u = { .b = { 1, 2, 3, 4 } };
	union num ui = { .i = -2 };
	int ov[4] = { 1, 2, 3, 4, [1] = 20 + n };
	int m[3][3] = { [1] = { 4, 5 }, [2][2] = 9, [0][1] = 2 };
	char s[8] = { [4] = 'x', 'y' };

	ints("a", a, 8);
	ints("b", b, (int)(sizeof b / sizeof b[0]));
	printf("p %d %d\n", p.x, p.y);
	boxes("bx", &bx);
	boxes("bxs0", &bxs[0]);
	boxes("bxs1", &bxs[1]);
	printf("nm %s %s %s\n", nm[0] ? nm[0] : "-", nm[1], nm[3]);
	printf("u %d %d %d %d ui %d\n", u.b[0], u.b[1], u.b[2], u.b[3], ui.i);
	ints("ov", ov, 4);
	ints("m", m[0], 9);
	printf("s %d %c%c %d\n", s[0], s[4], s[5], s[6]);
}

void statics(void)
{
	ints("sq", sq, 8);
	ints("sized", sized, (int)(sizeof sized / sizeof sized[0]));
	printf("sp %d %d\n", sp.x, sp.y);
	boxes("sb", &sb);
	boxes("sbs0", &sbs[0]);
	boxes("sbs1", &sbs[1]);
	printf("names %s %s %s\n", names[0] ? names[0] : "-", names[1],
	       names[3]);
	printf("su %d %d %d %d\n", su.b[0], su.b[1], su.b[2], su.b[3]);
	ints("over", over, 4);
}

void literals(int n)
{
	struct pt *pp;
	int *ip;
	int i, total;
	struct pt q;

	q.x = n;
	q.y = 9;
	printf("q %d\n", area(q));
	printf("area %d %d\n", area((struct pt){ 3, 4 }),
	       area((struct pt){ .y = n, .x = 2 }));
	printf("sum %d %d\n", sum((int[]){ 1, 2, 3, 4 }, 4),
	       sum((int[3]){ n, n, [2] = 10 }, 3));
	printf("span %d\n", span(&(struct box){ .hi = { 10, 10 },
					     .lo = { 2, n } }));
	pp = &(struct pt){ 7, 8 };
	ip = (int[]){ 10, 20, 30 };
	printf("pp %d %d ip %d %d\n", pp->x, pp->y, ip[0], ip[2]);
	printf("member %d index %d\n", (struct pt){ 5, 6 }.y,
	       (int[]){ 4, 5, 6 }[n % 3]);
	printf("sizeof %d %d\n", (int)(sizeof (int[]){ 1, 2, 3 } / sizeof (int)),
	       (int)(sizeof (struct pt){ 1, 2 } / sizeof (int)));
	total = 0;
	for (i = 0; i < 4; i++) {
		int *q = (int[]){ i, i * 2 };	/* a new one each turn */

		q[0] += 100;
		total += q[0] + q[1];
	}
	printf("loop %d\n", total);
	total = 0;
	i = 0;
	while (sum((int[]){ i, 1 }, 2) < 5)
		total += ++i;
	printf("while %d\n", total);
	for (i = 0, total = 0; area((struct pt){ i, 2 }) < 8; i++)
		total += (struct pt){ i, g }.y;
	printf("for %d\n", total);
	switch (n) {
	case 3:
		pp = &(struct pt){ n, n * 2 };
		printf("switch %d %d\n", pp->x, pp->y);
		break;
	}
	{
		struct pt a = (struct pt){ 1, 2 }, b;

		b = (struct pt){ .y = a.x + 10 };
		printf("assign %d %d %d %d\n", a.x, a.y, b.x, b.y);
	}
}

int main()
{
	autos(3);
	statics();
	literals(3);
	return 0;
}
