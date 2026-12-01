/* swlocal.c - blocks with local variables in a switch statement (cc1
   made them an error: "local variables in switch statement don't
   work"): a block in a case, a case's label inside a block, break,
   continue, goto and return out of blocks, loops in cases; it must
   print the same as with the host's compiler */

#include <stdio.h>
int f(int x)
{
	int a = 1;
	switch (x) {
	case 1: { int y = 5; a += y; break; }
	case 2: { int z = 7; long w = 3; a += z + (int)w; }
	case 3: a += 100; break;
	case 4: { int k; for (k = 0; k < 3; k++) { int q = k * 2; if (q == 4) break; a += q; } }
		break;
	case 5: { int i = 9; char buf[4];
	case 6: buf[0] = 1; a += 1000; if (x == 6) break; a += i; return a; }
	default: { long big = 70000; a += big > 65536L; }
	}
	return a;
}
int g(int n)
{
	int s = 0, i;
	for (i = 0; i < n; i++) {
		switch (i & 3) {
		case 0: { int t = i; s += t; continue; }
		case 1: { int u[3]; u[1] = 2; s += u[1]; goto out; }
		case 2: s += 1000;
		}
	out:	s += 1;
	}
	return s;
}
int main()
{
	int i;
	for (i = 0; i < 8; i++)
		printf("f(%d) = %d\n", i, f(i));
	printf("g = %d\n", g(10));
	return 0;
}
