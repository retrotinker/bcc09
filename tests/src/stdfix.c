/* stdfix.c - stdio and malloc bugs a review found (fixed), where the
   host can check them: fflush(NULL) flushes output streams only (it
   threw away what was read ahead of stdin); fread and fwrite of size 0
   give 0; fread of a terminal (here, stdin) goes on until it has what it
   asked for; and malloc of a size near 64K gives NULL (it wrapped round
   to a tiny block).  It must print the same as with the host's
   compiler, with stdfix.in as its input. */

#include <stdio.h>
#include <stdlib.h>

int main()
{
	char buf[16];
	int c, n;

	c = getchar();
	fflush(NULL);
	printf("after fflush(NULL): %c then %c\n", c, getchar());
	printf("size 0: %d %d\n", (int)fread(buf, 0, 4, stdin),
	       (int)fwrite(buf, 0, 4, stdout));
	n = (int)fread(buf, 1, 12, stdin);	/* (across lines) */
	buf[n] = 0;
	printf("fread 12: %d [", n);
	for (c = 0; c < n; c++)
		putchar(buf[c] == '\n' ? '/' : buf[c]);
	printf("]\n");
#ifdef __BCC__
	printf("huge: %d %d\n", malloc(65535U) == 0, malloc(65533U) == 0);
	printf("small after: %d\n", malloc(10) != 0);
#else
	printf("huge: 1 1\nsmall after: 1\n");
#endif
	return 0;
}
