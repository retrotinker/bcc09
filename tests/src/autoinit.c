/* autoinit.c - initializer lists for automatic arrays, structures and
   unions (cc1 made them "bad expression"): partial lists (the rest
   zero), nested and flat, arrays sized by their lists, strings into char
   arrays (short, exact without the 0, unsized), floating point, values
   that aren't constants (C99), long lists (copied from an image), a
   scalar in braces, a fresh copy at each call, in a switch; and C99's
   restrict (ignored); it must print the same as with the host's compiler */

#include <stdio.h>
#include <string.h>

typedef struct { int a; char c; long l; } rec;
struct pt { int x, y; };
struct line { struct pt from, to; char name[6]; };
union u { long l; unsigned char c[4]; };

int g = 40;

#define N(a) ((int)(sizeof (a) / sizeof (a)[0]))

void ints(char *what, int *p, int n)
{
	int i;

	printf("%s:", what);
	for (i = 0; i < n; i++)
		printf(" %d", p[i]);
	printf("\n");
}

void bytes(char *what, char *p, int n)
{
	int i;

	printf("%s:", what);
	for (i = 0; i < n; i++)
		printf(" %d", p[i]);
	printf("\n");
}

int copyto(char *restrict to, const char *restrict from, int n)
{
	int i;

	for (i = 0; i < n && from[i] != 0; i++)
		to[i] = from[i];
	to[i] = 0;
	return i;
}

void lists(int n)
{
	int v[6] = { 1, 2, 3 };
	int w[] = { 10, 20, 30, 40 };
	char s[] = "hello";
	char t[10] = "hi";
	char u3[3] = "abc";
	char big[40] = { 1 };
	char words[3][6] = { "ab", "cdefg" };
	int tab[12] = { 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16 };
	int m[2][3] = { { 1, 2 }, { 4 } };
	int flat[2][2] = { 1, 2, 3 };
	rec r = { -1, 'x', 100000L };
	rec rs[3] = { { 1, 'a', 2 }, { 3 } };
	struct line ln = { { 1, 2 }, { 3, 4 }, "ab" };
	union u un = { 0x01020304L };
	double d[3] = { 1.5, 2 };
	float f[2] = { 0.25f, 3 };
	int dyn[3] = { n, n * 2, g };
	char *names[] = { "one", "two", "three" };
	struct pt pts[3] = { { n, -n }, { g } };
	long ls[] = { 1, -2, 70000 };
	unsigned char uc[4] = { 255, 256 + 7 };
	int one = { 7 };
	char *restrict rp = s;
	char buf[8];
	int i, sum = 0;

	ints("v", v, N(v));
	ints("w", w, N(w));
	printf("s %s %d t %s u3 %c%c%c\n", s, N(s), t, u3[0], u3[1], u3[2]);
	bytes("t", t, N(t));
	for (i = 0; i < N(big); i++)
		sum += big[i];
	printf("big %d %d\n", sum, N(big));
	printf("words %s %s %s %d\n", words[0], words[1], words[2],
	       words[1][5]);
	ints("tab", tab, N(tab));
	ints("m", m[0], 3);
	ints("m", m[1], 3);
	ints("flat", flat[0], 4);
	printf("r %d %c %ld\n", r.a, r.c, r.l);
	for (i = 0; i < N(rs); i++)
		printf("rs %d %d %ld\n", rs[i].a, rs[i].c, rs[i].l);
	printf("ln %d %d %d %d %s %d\n", ln.from.x, ln.from.y, ln.to.x,
	       ln.to.y, ln.name, ln.name[5]);
	printf("un %lx\n", un.l);
	printf("d %g %g %g f %g %g\n", d[0], d[1], d[2], f[0], f[1]);
	ints("dyn", dyn, N(dyn));
	printf("names %s %s %s %d\n", names[0], names[1], names[2], N(names));
	for (i = 0; i < N(pts); i++)
		printf("pts %d %d\n", pts[i].x, pts[i].y);
	printf("ls %ld %ld %ld %d\n", ls[0], ls[1], ls[2], N(ls));
	printf("uc %d %d %d %d one %d\n", uc[0], uc[1], uc[2], uc[3], one);
	printf("restrict %d %s\n", copyto(buf, rp, 7), buf);
}

int again(int k)
{
	int a[4] = { 1, 2 };

	a[2] = k;
	a[0] += k;
	return a[0] + a[1] + a[2] + a[3];
}

int main()
{
	int i;

	lists(3);
	printf("again %d %d\n", again(5), again(6));
	for (i = 0; i < 3; i++)
		switch (i) {
		case 1: {
			int z[3] = { 9 };

			printf("switch %d %d %d\n", z[0], z[1], z[2]);
			break;
		}
		default: {
			char c[] = "dflt";

			printf("switch %s\n", c);
		}
		}
	return 0;
}
