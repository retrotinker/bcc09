/* litasg.c - a compound literal that is the whole right side of an =
   is stored straight into the left side when that is the same as making
   it and copying it: constants, strings, and locals whose address hasn't
   been taken, and one other value, stored first; else (it reads the
   left side, or two calls) through the literal; it must print the same
   as with the host's compiler */

#include <stdio.h>

struct pt { int x, y; };
struct thing { char size; int y, x, vy, vx; };
struct thing things[2];
struct pt g, *gp = &g;
int calls;

int bump(void)
{
	/* reads and changes things[0], which a literal stored straight
	   into it would have changed first */
	calls++;
	things[0].y += 100;
	return things[0].size + things[0].y;
}

int readg(void)
{
	return g.x * 10 + g.y;
}

void show(char *s, struct pt p)
{
	printf("%s %d %d\n", s, p.x, p.y);
}

int main()
{
	struct pt v, w, *pv = &v;
	struct thing *r = &things[0];
	int n = 5, a = 1, b = 2, *pa = &a;
	char size = 3;

	v = (struct pt){ 1, 2 };		/* constants */
	show("v", v);
	v = (struct pt){ v.y, v.x };		/* reads itself: a swap */
	show("swap", v);
	w = (struct pt){ n, .y = n * 2 };	/* a local, one expression */
	show("w", w);
	*pv = (struct pt){ pv->y, pv->x };	/* itself, through a pointer */
	show("swap2", v);
	g = (struct pt){ 7, 8 };
	g = (struct pt){ readg(), g.x };	/* a call and g read: the call
						   sees the old g */
	show("g", g);
	*gp = (struct pt){ .y = readg() };	/* one call: first */
	show("gp", g);
	r->size = 1;
	*r = (struct thing){ size, a, b, bump(), bump() };	/* two calls */
	printf("r %d %d %d %d %d %d\n", r->size, r->y, r->x, r->vy, r->vx, calls);
	*pa = 10;				/* a's address taken */
	w = (struct pt){ a, *pa };
	show("pa", w);
	{
		struct pt *q = (struct pt *)&a;	/* (only through a char-ish
						   view would it alias) */
		w = (struct pt){ b, size };
		show("q", w);
		(void)q;
	}
	w = v = (struct pt){ 11, 12 };		/* chained */
	show("chain", w);
	show("chain2", v);
	for (n = 0; n < 3; n++) {
		v = (struct pt){ n, v.x };	/* v read: through a literal */
		w = (struct pt){ n, 0 };
	}
	show("loop", v);
	show("loop2", w);
	return 0;
}
