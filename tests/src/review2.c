/* review2.c - the rest of what the review of the C99 work found (fixed):
   a volatile int or long narrowed (to a char or short) is read whole,
   not its low byte or word alone; ++ and -- take a compound literal, and
   sizeof & one; a prototype declarator unproto leaves (after a
   statement, or in a for) is read by cc1.  It must print the same as
   with the host's compiler. */

#include <stdio.h>

typedef unsigned char byte;

volatile int vi = 0x1234;
volatile long vl = 0x12345678L;
volatile int vn = -2;
volatile unsigned short vs = 0xABCD;

struct S { int a, b; char c; };

int helper(int x) { return x + 1; }
int twice(int x) { return 2 * x; }
int apply(int (*f)(int), int v) { return f(v); }

int lit(int k)
{
	return ++(int){ k } + --(int){ k * 2 };
}

int main()
{
	unsigned char c;
	signed char s;
	unsigned short us;
	int n = 1;

	c = vi;
	printf("narrow %x", c);
	c = (unsigned char)vi;
	us = vl;
	printf(" %x %x", c, us);
	c = vl;
	s = vn;
	printf(" %x %d", c, s);
	c = vs;
	printf(" %x\n", c);
	printf("literals %d %d %d\n", lit(3),
	       (int)(sizeof &(struct S){ 1 } == sizeof (struct S *)),
	       (int)(sizeof *&(struct S){ 1 } == sizeof (struct S)));
	n++;
	int (*fp)(int) = helper;
	n = fp(n);
	for (int (*g)(int) = helper; n < 10; )
		n = g(n);
	int (*tab[2])(int) = { helper, twice };
	int helper(int);
	int (*h)(byte, int (*)(int)) = 0;
	int (*v)(void) = 0;
	printf("prototypes %d %d %d %d %d\n", n, tab[1](n), apply(tab[0], 3),
	       h == 0, v == 0);
	return 0;
}
