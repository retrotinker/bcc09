/* c99test.c - C99's declarations: after statements, in a for statement's
   first clause, inline; it must print the same as with the host's
   compiler */

#include <stdio.h>

typedef int num;
typedef struct { int a, b; } pair;

static inline int sq(int n)
{
	return n * n;
}

inline static long lsq(long n)
{
	return n * n;
}

int sum(int n)
{
	printf("sum %d\n", n);
	int s = 0;
	for (int i = 1; i <= n; i++)
		s += i;
	num t = s * 2;
	for (num i = 0, j = 10; i < j; i++, j--)
		t += j - i;
	return t;
}

int shadow(int x)
{
	int r = x;
	{
		r += x;
		int x = 100;
		r += x;
		for (int x = 0; x < 3; x++)
			r += x;
		r += x;
	}
	return r + x;
}

int loops(void)
{
	int n = 0;
	for (int i = 0; i < 5; i++) {
		if (i == 1)
			continue;
		long big = 100000L * i;
		if (i == 4)
			break;
		n += (int)(big / 1000);
		char c = 'a' + i;
		n += c;
	}
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++) {
			int k = i * 3 + j;
			n += k;
		}
	return n;
}

int sw(int v)
{
	int r = 0;
	switch (v) {
	case 0:
		r = 1;
		int a = 7;
		r += a;
		break;
	case 1:;
		pair p;
		p.a = 3;
		p.b = 4;
		r = p.a * p.b;
		break;
	case 2: {
		int b = 9;
		for (int i = 0; i < b; i++)
			r += i;
		}
		break;
	default:
		r = -1;
	}
	return r;
}

int lab(int n)
{
	int r = 0;
again:
	r += n;
	num m = n - 1;
	if (m > 0) {
		n = m;
		goto again;
	}
	return r;
}

int main()
{
	puts("c99");
	int i = 3;
	printf("sq %d %ld\n", sq(i), lsq(300L));
	printf("sum %d\n", sum(10));
	printf("shadow %d\n", shadow(5));
	printf("loops %d\n", loops());
	for (int v = 0; v < 4; v++)
		printf("sw %d %d\n", v, sw(v));
	printf("lab %d\n", lab(4));
	double d = 2.5;
	d *= i;
	printf("d %g\n", d);
	pair q;
	q.a = 1;
	q.b = 2;
	printf("q %d %d\n", q.a, q.b);
	return 0;
}
