/* initedge.c - initializer lists' edge cases, static and automatic
   (each case both ways): unions with designators, designator chains,
   brace elision around designators, strings in parts and partly
   overridden, arrays sized by designators, _Bool, enum indexes,
   bitfields; a part not in braces given a structure's value (a function's
   result, *p, a[i]) or its first scalar's; a long list of values that
   aren't constants (stored as they are read: it needn't fit in the
   expression tree); it must print the same as with the host's compiler */

#include <stdio.h>
#include <string.h>

struct pt { int x, y; };
union u { long l; unsigned char c[4]; };
struct hold { char tag; union u v; struct pt p; };
struct named { char name[6]; int n; };
struct grid { int a[2][2]; struct pt p; };
struct bits { unsigned a : 3, b : 5; int c; };
enum color { RED, GREEN, BLUE };
typedef _Bool bool_t;

#define SHOWP(s, p) printf("%s %d %d\n", s, (p).x, (p).y)

void ints(char *s, int *p, int n)
{
	printf("%s:", s);
	while (n-- > 0)
		printf(" %d", *p++);
	printf("\n");
}

void chars(char *s, char *p, int n)
{
	printf("%s:", s);
	while (n-- > 0)
		printf(" %d", *p++);
	printf("\n");
}

#define CASES(Q) \
	Q union u u1 = { .c = { 1, 2 } }; \
	Q union u u2 = { .c[2] = 5 }; \
	Q struct hold h1 = { 'h', .v.c[1] = 3, .p = { 4, 5 } }; \
	Q struct hold h2 = { .p.y = 9, .tag = 't' }; \
	Q struct grid g1 = { 1, 2, 3, 4, 5, 6 }; \
	Q struct grid g2 = { { [1] = { 7 } }, .p = { 8 } }; \
	Q char w[3][4] = { [1] = "ab", "cd" }; \
	Q struct named n1 = { "abc", 5 }; \
	Q struct named n2 = { .name = "xy", 6 }; \
	Q struct named n3 = { "hello", .name[1] = 'E' }; \
	Q struct pt ps[3] = { [1].y = 5, 6 }; \
	Q int m[2][3] = { [0][1] = 1, 2, 3, 4 }; \
	Q struct pt ov = { .x = 1, .y = 2, .x = 3 }; \
	Q int sz[] = { [3] = 1, 2, [1] = 5 }; \
	Q char bs[] = { "abc" }; \
	Q char *pa[4] = { [2] = "two", 0, }; \
	Q double d[3] = { [2] = 2.5, [0] = -1 }; \
	Q long ls[3] = { [1] = -70000L }; \
	Q bool_t bb[3] = { [1] = 5, 0 }; \
	Q char *cn[] = { [BLUE] = "blue", [RED] = "red" }; \
	Q signed char sc[3] = { -1, [2] = -128 }; \
	Q struct pt pl[] = { 1, 2, 3 }; \
	Q int big[40] = { [39] = 1, [20] = 2 }; \
	Q struct bits bi = { 5, 17, -3 }; \
	Q struct bits bj = { .b = 3, .c = 4 };

#define SHOW(P) \
	printf(P "u1 %d %d %d %d\n", u1.c[0], u1.c[1], u1.c[2], u1.c[3]); \
	printf(P "u2 %d %d %d %d\n", u2.c[0], u2.c[1], u2.c[2], u2.c[3]); \
	printf(P "h1 %c %d %d %d\n", h1.tag, h1.v.c[1], h1.p.x, h1.p.y); \
	printf(P "h2 %c %d %d\n", h2.tag, h2.p.x, h2.p.y); \
	ints(P "g1", &g1.a[0][0], 6); \
	ints(P "g2", &g2.a[0][0], 6); \
	printf(P "w %s %s %s\n", w[0], w[1], w[2]); \
	printf(P "n %s %d %s %d %s %d\n", n1.name, n1.n, n2.name, n2.n, n3.name, n3.n); \
	ints(P "ps", &ps[0].x, 6); \
	ints(P "m", m[0], 6); \
	SHOWP(P "ov", ov); \
	ints(P "sz", sz, (int)(sizeof sz / sizeof sz[0])); \
	printf(P "bs %s %d\n", bs, (int)sizeof bs); \
	printf(P "pa %d %d %s %d\n", pa[0] == 0, pa[1] == 0, pa[2], pa[3] == 0); \
	printf(P "d %g %g %g\n", d[0], d[1], d[2]); \
	printf(P "ls %ld %ld %ld\n", ls[0], ls[1], ls[2]); \
	printf(P "bb %d %d %d\n", bb[0], bb[1], bb[2]); \
	printf(P "cn %s %d %s %d\n", cn[0], cn[1] == 0, cn[2], (int)(sizeof cn / sizeof cn[0])); \
	printf(P "sc %d %d %d\n", sc[0], sc[1], sc[2]); \
	printf(P "pl %d %d %d %d %d\n", pl[0].x, pl[0].y, pl[1].x, pl[1].y, (int)(sizeof pl / sizeof pl[0])); \
	printf(P "big %d %d %d %d\n", big[0], big[20], big[39], big[38]); \
	printf(P "bi %d %d %d bj %d %d %d\n", bi.a, bi.b, bi.c, bj.a, bj.b, bj.c);

CASES(static)

void statics(void)
{
	SHOW("s ")
}

void autos(void)
{
	CASES()
	SHOW("a ")
}

void dirty(void)
{
	char junk[400];

	memset(junk, 0x5A, sizeof junk);
	printf("dirty %d\n", junk[399]);
}

struct line { struct pt a, b; int w; };
struct named4 { char name[4]; int n; };
struct pt mk(int n) { struct pt p; p.x = n; p.y = n * 10; return p; }
struct pt g = { 7, 8 };
struct pt *gp = &g;


#define T10(k) k, k + 1, k + 2, k + 3, k + 4, k + 5, k + 6, k + 7, k + 8, k + 9
#define T100(k) T10(k), T10(k + 10), T10(k + 20), T10(k + 30), T10(k + 40), \
	T10(k + 50), T10(k + 60), T10(k + 70), T10(k + 80), T10(k + 90)

int longlist(int k)
{
	int a[300] = { T100(k), T100(k + 100), T100(k + 200) };
	int s = 0, i;

	for (i = 0; i < 300; i++)
		s += a[i] - i;
	return s;
}

void exprs(void)
{
	struct pt arr[2] = { { 1, 2 }, { 3, 4 } };
	struct line l1 = { mk(1), mk(2), 5 };
	struct line l2 = { *gp, arr[1], 6 };
	struct line l3 = { g, .w = 9, .b = mk(3) };
	struct line l4 = { 1, 2, 3, 4, 5 };
	struct named4 ns[] = { "ab", 1, "cd", 2 };
	struct pt *pp = &(struct pt){ .y = mk(4).y };

	printf("l1 %d %d %d %d %d\n", l1.a.x, l1.a.y, l1.b.x, l1.b.y, l1.w);
	printf("l2 %d %d %d %d %d\n", l2.a.x, l2.a.y, l2.b.x, l2.b.y, l2.w);
	printf("l3 %d %d %d %d %d\n", l3.a.x, l3.a.y, l3.b.x, l3.b.y, l3.w);
	printf("l4 %d %d %d %d %d\n", l4.a.x, l4.a.y, l4.b.x, l4.b.y, l4.w);
	printf("ns %s %d %s %d %d\n", ns[0].name, ns[0].n, ns[1].name, ns[1].n, (int)(sizeof ns / sizeof ns[0]));
	printf("pp %d %d\n", pp->x, pp->y);
}

int main()
{
	statics();
	dirty();
	autos();
	exprs();
	printf("longlist %d\n", longlist(2));
	return 0;
}
