/* cbfile2.c - Disk BASIC's files, bugs a review found (fixed): write()
   of 0 bytes gives 0 (it gave -1, so that every fwrite() over 256 bytes,
   whose last write() is of 0, set the error); and fclose() whose flush
   fails (the disk full) closes the file all the same (it kept the
   descriptor).  Run with cbrom.s and cbdisk.s: 4 granules free. */

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

char big[600];

int main()
{
	FILE *fp;
	int fd, i, r;

	fd = open("ZERO.DAT", O_WRONLY | O_CREAT | O_TRUNC);
	printf("write 0: %d\r", write(fd, big, 0));
	close(fd);
	unlink("ZERO.DAT");
	for (i = 0; i < 600; i++)
		big[i] = i;
	fp = fopen("BIG.DAT", "w");
	r = (int)fwrite(big, 1, 600, fp);
	printf("fwrite 600: %d ferror %d putc %d\r", r, ferror(fp),
	       putc('a', fp));
	fclose(fp);
	unlink("BIG.DAT");
	fp = fopen("FULL.DAT", "w");
	for (i = 0; i < 9216 + 100; i++)
		putc('x', fp);
	errno = 0;
	r = fclose(fp);
	printf("fclose of a full disk: %d errno %d\r", r, errno);
	unlink("FULL.DAT");
	fd = open("AGAIN.DAT", O_WRONLY | O_CREAT | O_TRUNC);
	printf("the next file's descriptor: %d (the first)\r", fd);
	close(fd);
	return 0;
}
