/* volatile.c - volatile objects: every access is kept, and each line that
   reaches one is followed by ;BCC_VOLATILE, so that copt (-O) leaves it
   alone (a store and a load of the same register, here, would lose the
   load); reached by name, through pointers, casts of addresses, a
   typedef, structure members, arrays, a volatile pointer; and read when
   the value is unused, or cast to void; const is ignored */

#define PIA0 (*(volatile unsigned char *)0xFF00)
#define DAC ((volatile unsigned char *)0xFF20)

typedef volatile unsigned char vreg;

struct via {
	unsigned char orb, ora;
	volatile unsigned char t1;
};

volatile int ticks;
volatile long big;
int plain;
const int limit = 10;
struct via *viap;
volatile struct via *vviap;
volatile struct via vvia;
vreg *ctrl;
char *volatile vp;
volatile unsigned char ring[4], *rp, one;

unsigned char regs(unsigned char x)
{
	PIA0 = x;		/* store, load: both kept */
	x = PIA0;
	PIA0;			/* a read whose value is unused */
	(void)PIA0;
	DAC[0] = 2;
	DAC[0] = 2;		/* twice */
	*ctrl = 4;
	x = *ctrl;
	viap->t1 = 5;		/* a volatile member */
	x = viap->t1;
	viap->ora = 6;		/* not volatile */
	x = viap->ora;
	vviap->ora = 7;		/* a member of a volatile structure */
	x = vviap->ora;
	vvia.orb = 8;
	x = vvia.orb;
	return x;
}

void others(const char *s)
{
	ticks = 0;
	while (ticks < limit)	/* read each time round */
		;
	ticks;
	big = 70000L;
	big;
	plain = 3;		/* not volatile: copt may drop the load */
	plain = plain;
	vp = (char *)s;		/* the pointer is volatile, */
	*vp = 1;		/* and read through [vp] */
	ring[1] = 9;
	ring[1] = ring[1];
	rp = ring;
	*rp = 3;
	one = 1;
	one;
}

void args(volatile unsigned char *p, vreg *q, int n)
{
	p[0] = 1;
	p[n] = 2;
	*q = 3;
	(void)*q;
}

/* (found by a review: each access below must be marked) */
volatile struct { int a[3]; int b; } va1;
volatile union { int i; unsigned char c[2]; } vu1;
volatile struct { int m[2][2]; } vm1;
volatile int vi1, varr[3], *vp1;
int *ip1, xx;
void hh(void);
void (*volatile vtab[4])(void);	/* (volatile inside the parentheses) */
void (*plainf)(void);

void review(void)
{
	volatile int *pv;

	va1.a[1] = 4;		/* an array member of a volatile structure */
	xx = va1.a[1];
	vu1.c[1] = 3;
	xx = vu1.c[1];
	vm1.m[1][1] = 1;
	xx = vm1.m[1][1];
	vtab[1] = hh;
	plainf = vtab[1];
	*&vi1 = 7;		/* & of a volatile object */
	xx = *&vi1;
	(&varr[0])[1] = 8;
	xx = (&varr[0])[1];
	xx = (1 ? varr : varr)[1];
	vi1, xx = 1;		/* a comma's left side is read */
	pv = xx ? ip1 : vp1;	/* (was "mismatched types") */
	xx = *pv;
}

/* a volatile int or long narrowed is read whole (its high part too) */
volatile int nvi;
volatile long nvl;
unsigned char nc;
short ns;

void narrow(void)
{
	nc = nvi;
	nc = (unsigned char)nvi;
	ns = nvl;
	nc = nvl;
}
