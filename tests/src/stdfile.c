/* stdfile.c - stdio on files, bugs a review found (fixed), run as an OS-9
   module (sim6809 --os9, NitrOS-9): fread of a binary file goes on past a
   CR (OS-9's I$ReadLn gives a line at a time); ftell after ungetc keeps
   the character put back; a write after a read that hit the end of the
   file works; and fread and fwrite of size 0 give 0. */

#include <stdio.h>

int main()
{
	FILE *fp;
	char buf[100];
	int i, n, c;
	long pos;

	fp = fopen("stdfile.tmp", "wb");
	for (i = 0; i < 100; i++)
		putc(i, fp);
	fclose(fp);
	fp = fopen("stdfile.tmp", "rb");
	n = (int)fread(buf, 1, 100, fp);
	for (i = 0; i < n && buf[i] == i; i++)
		;
	printf("fread 100: %d, %d in order, eof %d\n", n, i, feof(fp));
	fclose(fp);

	fp = fopen("stdfile.tmp", "wb");
	fputs("abcdef", fp);
	fclose(fp);
	fp = fopen("stdfile.tmp", "rb");
	c = getc(fp);
	ungetc('X', fp);
	pos = ftell(fp);
	c = getc(fp);
	printf("ftell after ungetc: %ld, then %c", pos, c);
	c = getc(fp);
	printf("%c\n", c);
	printf("size 0: %d %d\n", (int)fread(buf, 0, 4, fp),
	       (int)fwrite(buf, 0, 4, fp));
	fclose(fp);

	fp = fopen("stdfile.tmp", "wb");
	fclose(fp);
	fp = fopen("stdfile.tmp", "r+b");
	c = getc(fp);
	printf("empty: getc %d, then putc %d", c, putc('x', fp));
	fclose(fp);
	fp = fopen("stdfile.tmp", "rb");
	printf(", file holds %c\n", getc(fp));
	fclose(fp);
	remove("stdfile.tmp");
	return 0;
}
