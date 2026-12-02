/* flexseek.c - FLEX's lseek(), a bug a review found (fixed): one that
   fails (past the end of the file) leaves the position where it was, as
   POSIX says (it had read to the end). */

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

int main()
{
	int fd;
	char c, s[3];
	long pos;

	fd = open("SEEK.TXT", O_WRONLY | O_CREAT | O_TRUNC);
	write(fd, "ABCDEFGH", 8);
	close(fd);
	fd = open("SEEK.TXT", O_RDONLY);
	read(fd, s, 2);
	errno = 0;
	pos = lseek(fd, 100L, SEEK_SET);
	printf("past the end: %ld errno %d", pos, errno);
	printf(", then at %ld", lseek(fd, 0L, SEEK_CUR));
	read(fd, &c, 1);
	printf(", reads %c\r\n", c);
	close(fd);
	unlink("SEEK.TXT");
	return 0;
}
