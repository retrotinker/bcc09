/* review.c - bugs an independent review of the C99 work found (fixed):
   compound literals in a loop's header or a body without braces left
   their names in the symbol table's chains, which lost other names; a
   1-byte structure or union passed by value was read a byte off; a
   compound literal assigned straight into its destination took a value
   through a register pointer, or an element of an array (which decays
   to a pointer: its address is out), for one the stores couldn't change;
   a designated part in braces, or a string, didn't override what earlier
   items gave its parts; volatile couldn't start a declaration after a
   statement; ?: of a volatile and a plain pointer was "mismatched
   types"; a prototype's volatile array parameter didn't match its
   definition's pointer.  It must print the same as with the host's
   compiler. */

#include <stdio.h>

struct P { int x, y; };
struct T { char c; };
union U { char c; };
struct Q { char n[5]; struct P p[2]; };
struct S { int x, y; };

int gzyy = 7;
struct S g = { 1, 2 }, *gp;
struct Q qa = { .n = "abcd", .n = "x" };
struct Q qb = { .p[0].y = 5, .p[0] = { 6 } };
struct Q qc = { .p[1] = { 1, 2 }, .p = { [0].x = 3 } };

int names(int r)
{
	int i, t = 0;

	while ((struct P){ r, 0 }.x < 3)
		r++;
	for (i = 0; ((int []){ i })[0] < 3; i += ((int []){ 1 })[0])
		t++;
	do
		t += (struct P){ 1, 2 }.y;
	while ((struct P){ t, 0 }.x < 10);
	for (i = 0; i < 9; i++) {
		if (i & 1)
			continue;
		t++;
	}
	{ int k = 1; r += k; }
	return r + t + gzyy;
}

int f5(struct T t, int z) { return t.c * 3 + z; }
int f6(int z, struct T t, int w) { return t.c * 3 + z + w * 7; }
int f7(union U u, long l, struct T t) { return u.c + (int)l + t.c; }

void keep(int *a) { gp = (struct S *)a; }

void showq(char *s, struct Q *q)
{
	printf("%s %d %d %d %d %d / %d %d %d %d\n", s, q->n[0], q->n[1],
	       q->n[2], q->n[3], q->n[4], q->p[0].x, q->p[0].y, q->p[1].x,
	       q->p[1].y);
}

int vsum(volatile int p[], int n);

int vsum(volatile int *p, int n)
{
	int s = 0;

	while (n-- > 0)
		s += *p++;
	return s;
}

int main()
{
	struct T t = { 9 };
	union U u;
	register struct S *rp = &g;
	register int *ip = &g.x;
	int ia[2], r = 1, x = 0;
	volatile int vi = 5, *vp = &vi;
	int *pi = &x, *q;

	printf("names %d\n", names(0));
	u.c = 4;
	printf("by value %d %d %d\n", f5(t, 1), f6(1, t, 2), f7(u, 100L, t));
	g = (struct S){ rp->y, rp->x };
	printf("rp %d %d\n", g.x, g.y);
	g = (struct S){ ip[1], *ip };
	printf("ip %d %d\n", g.x, g.y);
	keep(ia);
	ia[0] = 1;
	ia[1] = 2;
	*gp = (struct S){ ia[1], ia[0] };
	printf("ia %d %d\n", ia[0], ia[1]);
	showq("qa", &qa);
	showq("qb", &qb);
	showq("qc", &qc);
	{
		struct Q la = { .n = "abcd", .n = "x" };
		struct Q lb = { .p[0].y = 5, .p[0] = { 6 } };
		struct Q lc = { .p[1] = { 1, 2 }, .p = { [0].x = 3 } };

		showq("la", &la);
		showq("lb", &lb);
		showq("lc", &lc);
	}
	r++;
	volatile int v = r + 1;
	r += v;
	for (volatile int j = 0; j < 2; j++)
		r += j;
	printf("volatile %d\n", r);
	q = (int *)(x ? pi : vp);
	printf("?: %d %d\n", *q, vsum((volatile int []){ 1, 2, 3 }, 3));
	return 0;
}
