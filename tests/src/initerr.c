/* initerr.c - an array's initializer must be a list in braces, or a
   string: an expression (which was taken for the first element, quietly)
   is an error */

int b[2];
int ga[3] = (int[3]){ 4, 5 };	/* error */

void f(void)
{
	int a[2] = b;			/* error */
	char c[3] = (char *)0;		/* error */
	char d[4] = "ab";
	int e[2] = { 1 };
	char w[2][3] = { "ab", "c" };
}
