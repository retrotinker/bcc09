/* Copyright (C) 1996 Robert de Bath <rdebath@cix.compulink.co.uk>
 * This file is part of the Linux-8086 C library and is distributed
 * under the GNU Library General Public License.
 */

/* This is an implementation of the C standard IO package.
 *
 * For bcc09: each function is compiled separately (-DL_name); stdio's
 * variables are set up by the first call that needs them, as in dev86 on
 * machines other than the 8086; no MSDOS text translation.  Fixes:
 * fclose unlinked a FILE from the list badly, losing the ones before it;
 * ungetc(EOF) pushed back a byte, and ungetc didn't clear the end of file
 * indicator; fgets with a count of 0 overran the buffer; and fseek's
 * shortcut didn't clear the end of file indicator.
 */

#include <stdio.h>

#include <fcntl.h>
#include <sys/types.h>
#include <malloc.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#ifndef O_BINARY
#define O_BINARY	0
#endif

extern FILE *__IO_list;		/* For fflush at exit */

#define Inline_init __io_init_vars()
extern void __io_init_vars();

/* tmpfile()'s, if it is used: called with a stream just closed (in
   stdlib/exit.c, which every program has) */
extern void (*__stdio_closed)();

#ifdef L__stdio_init

#define buferr (stderr->unbuf)	/* Stderr is unbuffered */

FILE *__IO_list = 0;		/* For fflush at exit */

static char bufin[BUFSIZ];
static char bufout[BUFSIZ];
#ifndef buferr
static char buferr[BUFSIZ];
#endif

FILE  stdin[1] =
{
   {bufin, bufin, bufin, bufin, bufin + sizeof(bufin),
    0, _IOFBF | __MODE_READ | __MODE_IOTRAN}
};

FILE  stdout[1] =
{
   {bufout, bufout, bufout, bufout, bufout + sizeof(bufout),
    1, _IOFBF | __MODE_WRITE | __MODE_IOTRAN}
};

FILE  stderr[1] =
{
   {buferr, buferr, buferr, buferr, buferr + sizeof(buferr),
    2, _IONBF | __MODE_WRITE | __MODE_IOTRAN}
};

/* The stdio initialiser: its main job is to have exit() flush and close
   the streams, after the atexit() functions (bcc09: through
   __stdio_exit, rather than by registering with atexit(), which ran the
   functions registered before stdio was first used after the flush, and
   lost their output) */
extern void (*__stdio_exit)();
extern void (*__stdio_flushout)();

/* flush stdout (for __stdio_flushout: coco.h's cls() and locate() call
   it before they move the cursor) */
static void
__stdio_flushstdout()
{
   fflush(stdout);
}

static void
__stdio_close_all()
{
   FILE *fp;
   fflush(stdout);
   fflush(stderr);
   for (fp = __IO_list; fp; fp = fp->next)
   {
      fflush(fp);
      close(fp->fd);
      /* Note we're not de-allocating the memory */
      /* There doesn't seem to be much point :-) */
      fp->fd = -1;
      if (__stdio_closed)	/* (tmpfile()'s: it removes the file) */
	 (*__stdio_closed)(fp);
   }
}

void
__io_init_vars()
{
   static int first_time = 1;
   if( !first_time ) return ;
   first_time = 0;
   if (isatty(1))
      stdout->mode |= _IOLBF;
   __stdio_exit = __stdio_close_all;
   __stdio_flushout = __stdio_flushstdout;
}
#endif

#ifdef L_fputc
int
fputc(ch, fp)
int   ch;
FILE *fp;
{
   register int v;
   Inline_init;

   /* If last op was a read ... note fflush may change fp->mode and ret OK
      (bcc09: a read that hit EOF is one too: C allows a write after it) */
   if ((fp->mode & (__MODE_READING | __MODE_EOF)) && fflush(fp))
      return EOF;

   v = fp->mode;
   /* Can't write if there's been an EOF or error then return EOF */
   if ((v & (__MODE_WRITE | __MODE_EOF | __MODE_ERR)) != __MODE_WRITE)
      return EOF;

   /* Buffer is full */
   if (fp->bufpos >= fp->bufend && fflush(fp))
      return EOF;

   /* Right! Do it! */
   *(fp->bufpos++) = ch;
   fp->mode |= __MODE_WRITING;

   /* Unbuffered or Line buffered and end of line (bcc09: '\r' too, the
      end of a line on Color BASIC, OS-9 and FLEX) */
   if ((((ch == '\n' || ch == '\r') && (v & _IOLBF)) || (v & _IONBF))
       && fflush(fp))
      return EOF;

   /* Can the macro handle this by itself ? */
   if (v & (__MODE_IOTRAN | _IOLBF | _IONBF))
      fp->bufwrite = fp->bufstart;	/* Nope */
   else
      fp->bufwrite = fp->bufend;	/* Yup */

   /* Correct return val */
   return (unsigned char) ch;
}
#endif

#ifdef L_fgetc
int
fgetc(fp)
FILE *fp;
{
   int   ch;

   if (fp->mode & __MODE_WRITING)
      fflush(fp);

   /* Can't read or there's been an EOF or error then return EOF */
   if ((fp->mode & (__MODE_READ | __MODE_EOF | __MODE_ERR)) != __MODE_READ)
      return EOF;

   /* Nothing in the buffer - fill it up */
   if (fp->bufpos >= fp->bufread)
   {
      /* Bind stdin to stdout if it's open and line buffered */
      if( fp == stdin && stdout->fd >= 0 && (stdout->mode & _IOLBF ))
         fflush(stdout);

      fp->bufpos = fp->bufread = fp->bufstart;
      /* (one read: a terminal's line, not a whole buffer, as fread()
	 would wait for) */
      ch = read(fp->fd, fp->bufpos, fp->bufend - fp->bufstart);
      if (ch <= 0)
      {
	 fp->mode |= ch < 0 ? __MODE_ERR : __MODE_EOF;
	 return EOF;
      }
      fp->bufread += ch;
      fp->mode |= __MODE_READING;
      fp->mode &= ~__MODE_UNGOT;
   }
   ch = *(fp->bufpos++);

   return ch;
}
#endif

#ifdef L_fflush
int
fflush(fp)
FILE *fp;
{
   int   len, cc, rv=0;
   char * bstart;
   if (fp == NULL)		/* On NULL flush the lot. */
   {
      /* (bcc09: the output streams only, as C says, and all of them,
	 even after one fails: an input stream's unread data stays) */
      if ((stdout->mode & __MODE_WRITING) && fflush(stdout))
	 rv = EOF;
      if ((stderr->mode & __MODE_WRITING) && fflush(stderr))
	 rv = EOF;
      for (fp = __IO_list; fp; fp = fp->next)
	 if ((fp->mode & __MODE_WRITING) && fflush(fp))
	    rv = EOF;
      return rv;
   }

   /* If there's output data pending */
   if (fp->mode & __MODE_WRITING)
   {
      len = fp->bufpos - fp->bufstart;

      if (len)
      {
	 bstart = fp->bufstart;
	 /*
	  * The loop is so we don't get upset by signals or partial writes.
	  */
	 do
	 {
	    cc = write(fp->fd, bstart, len);
	    if( cc > 0 )
	    {
	       bstart+=cc; len-=cc;
	    }
	 }
	 while ( len>0 && (cc>0 || (cc == -1 && errno == EINTR)));
	 /*
	  * If we get here with len!=0 there was an error, exactly what to
	  * do about it is another matter ...
	  *
	  * I'll just clear the buffer.
	  */
	 if (len)
	 {
	    fp->mode |= __MODE_ERR;
	    rv = EOF;
	 }
      }
   }
   /* If there's data in the buffer sychronise the file positions */
   else if (fp->mode & __MODE_READING)
   {
      /* Humm, I think this means sync the file like fpurge() ... */
      /* Anyway the user isn't supposed to call this function when reading */

      len = fp->bufread - fp->bufpos;	/* Bytes buffered but unread */
      /* If it's a file, make it good */
      if (len > 0 && lseek(fp->fd, (long)-len, 1) < 0)
      {
	 /* Hummm - Not certain here, I don't think this is reported */
	 /*
	  * fp->mode |= __MODE_ERR; return EOF;
	  */
      }
   }

   /* All done, no problem */
   fp->mode &= (~(__MODE_READING|__MODE_WRITING|__MODE_EOF|__MODE_UNGOT));
   fp->bufread = fp->bufwrite = fp->bufpos = fp->bufstart;
   return rv;
}
#endif

#ifdef L_fgets
/* Nothing special here ... */
char *
fgets(s, count, f)
char *s;
int count;
FILE *f;
{
   char *ret;
   register int i;
   register int ch;

   if (count <= 0)
      return 0;
   ret = s;
   for (i = count-1; i > 0; i--)
   {
      ch = getc(f);
      if (ch == EOF)
      {
	 if (s == ret)
	    return 0;
	 break;
      }
      *s++ = (char) ch;
      if (ch == '\n')
	 break;
   }
   *s = 0;

   if (ferror(f))
      return 0;
   return ret;
}
#endif

#ifdef L_gets
char *
gets(str)			/* BAD function; DON'T use it! */
char *str;
{
   /* Auwlright it will work but of course _your_ program will crash */
   /* if it's given a too long line */
   register char *p = str;
   register int c;

   while (((c = getc(stdin)) != EOF) && (c != '\n'))
      *p++ = c;
   *p = '\0';
   return (((c == EOF) && (p == str)) ? NULL : str);	/* NULL == EOF */
}
#endif

#ifdef L_fputs
int
fputs(str, fp)
char *str;
FILE *fp;
{
   register int n = 0;
   while (*str)
   {
      if (putc(*str++, fp) == EOF)
	 return (EOF);
      ++n;
   }
   return (n);
}
#endif

#ifdef L_puts
int
puts(str)
char *str;
{
   register int n;

   if (((n = fputs(str, stdout)) == EOF)
       || (putc('\n', stdout) == EOF))
      return (EOF);
   return (++n);
}
#endif

#ifdef L_fread
/*
 * fread will often be used to read in large chunks of data calling read()
 * directly can be a big win in this case. Beware also fgetc calls this
 * function to fill the buffer.
 * 
 * This ignores __MODE__IOTRAN; probably exactly what you want. (It _is_ what
 * fgetc wants)
 */
size_t
fread(buf, size, nelm, fp)
char *buf;
size_t size;
size_t nelm;
FILE *fp;
{
   int   len, v;
   unsigned bytes, got = 0;
   Inline_init;

   v = fp->mode;

   /* Want to do this to bring the file pointer up to date */
   if (v & __MODE_WRITING)
      fflush(fp);

   /* Can't read or there's been an EOF or error then return zero */
   if ((v & (__MODE_READ | __MODE_EOF | __MODE_ERR)) != __MODE_READ)
      return 0;

   /* This could be long, doesn't seem much point tho */
   bytes = size * nelm;
   if (bytes == 0)
      return 0;			/* (bcc09: as C says) */

   len = fp->bufread - fp->bufpos;
   if (len >= bytes)		/* Enough buffered */
   {
      memcpy(buf, fp->bufpos, (unsigned) bytes);
      fp->bufpos += bytes;
      return nelm;
   }
   else if (len > 0)		/* Some buffered */
   {
      memcpy(buf, fp->bufpos, len);
      fp->bufpos += len;
      got = len;
   }

   /* Need more; do it with direct reads (bcc09: until there are enough,
      or the end, or an error: a read of a terminal, or of OS-9's
      I$ReadLn, gives a line at a time) */
   while (got < bytes)
   {
      len = read(fp->fd, buf + got, (unsigned) (bytes - got));
      if (len < 0)
      {
	 fp->mode |= __MODE_ERR;
	 break;
      }
      if (len == 0)
      {
	 fp->mode |= __MODE_EOF;
	 break;
      }
      got += len;
   }

   return got / size;
}
#endif

#ifdef L_fwrite
/*
 * Like fread, fwrite will often be used to write out large chunks of
 * data; calling write() directly can be a big win in this case.
 * 
 * But first we check to see if there's space in the buffer.
 * 
 * Again this ignores __MODE__IOTRAN.
 */
size_t
fwrite(buf, size, nelm, fp)
char *buf;
size_t size;
size_t nelm;
FILE *fp;
{
   register int v;
   int   len;
   unsigned bytes, put;

   /* If last op was a read ... note fflush may change fp->mode and ret OK
      (as in fputc(): a read that hit EOF too) */
   if ((fp->mode & (__MODE_READING | __MODE_EOF)) && fflush(fp))
      return 0;

   v = fp->mode;
   /* Can't write or there's been an EOF or error then return 0 */
   if ((v & (__MODE_WRITE | __MODE_EOF | __MODE_ERR)) != __MODE_WRITE)
      return 0;

   /* This could be long, doesn't seem much point tho */
   bytes = size * nelm;
   if (bytes == 0)
      return 0;			/* (bcc09: as C says) */

   len = fp->bufend - fp->bufpos;

   /* Flush the buffer if not enough room */
   if (bytes > len)
      if (fflush(fp))
	 return 0;

   len = fp->bufend - fp->bufpos;
   if (bytes <= len)		/* It'll fit in the buffer ? */
   {
      register int do_flush=0;
      fp->mode |= __MODE_WRITING;
      memcpy(fp->bufpos, buf, bytes);
      if (v & _IOLBF)
      {
         if(memchr(fp->bufpos, '\n', bytes)
	    || memchr(fp->bufpos, '\r', bytes))
	    do_flush=1;
      }
      fp->bufpos += bytes;

      /* If we're unbuffered or line buffered and have seen nl */
      if (do_flush || (v & _IONBF) != 0)
	 fflush(fp);

      return nelm;
   }
   else
      /* Too big for the buffer */
   {
      put = bytes;
      do
      {
         len = write(fp->fd, buf, bytes);
	 if( len > 0 )
	 {
	    buf+=len; bytes-=len;
	 }
      }
      while (bytes > 0 && (len > 0 || (len == -1 && errno == EINTR)));
      /* (bcc09: not again once all is written: a write of 0 bytes was
	 one too many, and Disk BASIC's gave -1) */

      if (bytes > 0)
	 fp->mode |= __MODE_ERR;

      put -= bytes;
   }

   return put / size;
}
#endif

#ifdef L_rewind
void
rewind(fp)
FILE * fp;
{
   fseek(fp, (long)0, 0);
   clearerr(fp);
}
#endif

#ifdef L_fseek
int
fseek(fp, offset, ref)
FILE *fp;
long  offset;
int   ref;
{
#if 1
   /* if __MODE_READING and no ungetc ever done can just move pointer */

   if ( (fp->mode &(__MODE_READING | __MODE_UNGOT)) == __MODE_READING && 
        ( ref == SEEK_SET || ref == SEEK_CUR ))
   {
      long fpos = lseek(fp->fd, 0L, SEEK_CUR);
      if( fpos == -1 ) return EOF;

      if( ref == SEEK_CUR )
      {
         ref = SEEK_SET;
	 offset = fpos + offset + fp->bufpos - fp->bufread;
      }
      if( ref == SEEK_SET )
      {
         if ( offset < fpos && offset >= fpos + fp->bufstart - fp->bufread )
	 {
	    fp->bufpos = offset - fpos + fp->bufread;
	    fp->mode &= ~__MODE_EOF;
	    return 0;
	 }
      }
   }
#endif

   /* Use fflush to sync the pointers */

   if (fflush(fp) == EOF)
      return EOF;
   if (lseek(fp->fd, offset, ref) < 0)
      return EOF;
   return 0;
}
#endif

#ifdef L_ftell
long ftell(fp)
FILE * fp;
{
   long rv;

   /* (bcc09: without flushing, which would drop a character ungetc()
      put back: the file's position, less what is buffered and unread,
      or plus what is buffered and unwritten) */
   if ((rv = lseek(fp->fd, 0L, SEEK_CUR)) < 0)
      return -1L;
   if (fp->mode & __MODE_WRITING)
      return rv + (fp->bufpos - fp->bufstart);
   return rv - (fp->bufread - fp->bufpos);
}
#endif

#ifdef L_fopen
FILE *
fopen(file, mode)
char * file;
char * mode;
{
   return __fopen(file, -1, (FILE*)0, mode);
}
#endif

#ifdef L_freopen
FILE *
freopen(file, mode, fp)
char * file;
char * mode;
FILE * fp;
{
   return __fopen(file, -1, fp, mode);
}
#endif

#ifdef L_fdopen
FILE *
fdopen(file, mode)
int file;
char * mode;
{
   return __fopen((char*)0, file, (FILE*)0, mode);
}
#endif

#ifdef L___fopen
/*
 * This is the common code for all three of fopen, fdopen and freopen.
 */
FILE *
__fopen(fname, fd, fp, mode)
char *fname;
int   fd;
FILE *fp;
char *mode;
{
   int   open_mode = 0;
#if __MODE_IOTRAN && !O_BINARY
   int	 do_iosense = 1;
#endif
   int   fopen_mode = 0;
   FILE *nfp = 0;

   /* If we've got an fp close the old one (freopen) */
   if (fp)
   {
      /* Careful, don't de-allocate it */
      fopen_mode |= (fp->mode & (__MODE_BUF | __MODE_FREEFIL | __MODE_FREEBUF));
      fp->mode &= ~(__MODE_FREEFIL | __MODE_FREEBUF);
      fclose(fp);
   }

   /* decode the new open mode */
   while (*mode)
      switch (*mode++)
      {
      case 'r':
	 fopen_mode |= __MODE_READ;
	 break;
      case 'w':
	 fopen_mode |= __MODE_WRITE;
	 open_mode = (O_CREAT | O_TRUNC);
	 break;
      case 'a':
	 fopen_mode |= __MODE_WRITE;
	 open_mode = (O_CREAT | O_APPEND);
	 break;
      case '+':
	 fopen_mode |= __MODE_RDWR;
	 break;
#if __MODE_IOTRAN || O_BINARY
      case 'b':		/* Binary */
	 fopen_mode &= ~__MODE_IOTRAN;
	 open_mode |= O_BINARY;
#if __MODE_IOTRAN && !O_BINARY
	 do_iosense=0;
#endif
	 break;
      case 't':		/* Text */
	 fopen_mode |= __MODE_IOTRAN;
#if __MODE_IOTRAN && !O_BINARY
	 do_iosense=0;
#endif
	 break;
#endif
      }

   /* Add in the read/write options to mode for open() */
   switch (fopen_mode & (__MODE_READ | __MODE_WRITE))
   {
   case 0:
      return 0;
   case __MODE_READ:
      open_mode |= O_RDONLY;
      break;
   case __MODE_WRITE:
      open_mode |= O_WRONLY;
      break;
   default:
      open_mode |= O_RDWR;
      break;
   }

   /* Allocate the (FILE) before we do anything irreversable */
   if (fp == 0)
   {
      nfp = malloc(sizeof(FILE));
      if (nfp == 0)
	 return 0;
   }

   /* Open the file itself */
   if (fname)
      fd = open(fname, open_mode, 0666);
   if (fd < 0)			/* Grrrr */
   {
      if (nfp)
	 free(nfp);
      if (fp)
      {
	 fp->mode |= fopen_mode;
	 fclose(fp);			/* Deallocate if required */
      }
      return 0;
   }

   /* If this isn't freopen create a (FILE) and buffer for it */
   if (fp == 0)
   {
      fp = nfp;
      fp->next = __IO_list;
      __IO_list = fp;

      fp->mode = __MODE_FREEFIL;
      if( isatty(fd) )
      {
	 fp->mode |= _IOLBF;
#if __MODE_IOTRAN && !O_BINARY
	 if( do_iosense ) fopen_mode |= __MODE_IOTRAN;
#endif
      }
      else
	 fp->mode |= _IOFBF;
      fp->bufstart = malloc(BUFSIZ);
      if (fp->bufstart == 0)	/* Oops, no mem */
      {				/* Humm, full buffering with a two(!) byte
				 * buffer. */
	 fp->bufstart = fp->unbuf;
	 fp->bufend = fp->unbuf + sizeof(fp->unbuf);
      }
      else
      {
	 fp->bufend = fp->bufstart + BUFSIZ;
	 fp->mode |= __MODE_FREEBUF;
      }
   }

   /* Ok, file's ready clear the buffer and save important bits */
   fp->bufpos = fp->bufread = fp->bufwrite = fp->bufstart;
   fp->mode |= fopen_mode;
   fp->fd = fd;

   return fp;
}
#endif

#ifdef L_fclose
int
fclose(fp)
FILE *fp;
{
   int   rv = 0;

   if (fp == 0)
   {
      errno = EINVAL;
      return EOF;
   }
   if (fp->fd != -1)
   {
      if (fflush(fp))		/* (bcc09: closed all the same, as C says) */
	 rv = EOF;

      if (close(fp->fd))
	 rv = EOF;
      fp->fd = -1;
      if (__stdio_closed)	/* (tmpfile()'s: it removes the file) */
	 (*__stdio_closed)(fp);
   }

   if (fp->mode & __MODE_FREEBUF)
   {
      free(fp->bufstart);
      fp->mode &= ~__MODE_FREEBUF;
      fp->bufstart = fp->bufend = 0;
   }

   if (fp->mode & __MODE_FREEFIL)
   {
      FILE *prev = 0, *ptr;
      fp->mode = 0;

      for (ptr = __IO_list; ptr && ptr != fp; ptr = ptr->next)
	 prev = ptr;
      if (ptr == fp)
      {
	 if (prev == 0)
	    __IO_list = fp->next;
	 else
	    prev->next = fp->next;
      }
      free(fp);
   }
   else
      fp->mode = 0;

   return rv;
}
#endif

#ifdef L_setbuffer
void
setbuffer(fp, buf, size)
FILE * fp;
char * buf;
int size;
{
   fflush(fp);
   if( fp->mode & __MODE_FREEBUF ) free(fp->bufstart);
   fp->mode &= ~(__MODE_FREEBUF|__MODE_BUF);

   if( buf == 0 )
   {
      fp->bufstart = fp->unbuf;
      fp->bufend = fp->unbuf + sizeof(fp->unbuf);
      fp->mode |= _IONBF;
   }
   else
   {
      fp->bufstart = buf;
      fp->bufend = buf+size;
      fp->mode |= _IOFBF;
   }
   fp->bufpos = fp->bufread = fp->bufwrite = fp->bufstart;
}
#endif

#ifdef L_setvbuf
int setvbuf(fp, buf, mode, size)
FILE * fp;
char * buf;
int mode;
size_t size;
{
   int rv = 0;
   fflush(fp);
   if( fp->mode & __MODE_FREEBUF ) free(fp->bufstart);
   fp->mode &= ~(__MODE_FREEBUF|__MODE_BUF);
   fp->bufstart = fp->unbuf;
   fp->bufend = fp->unbuf + sizeof(fp->unbuf);
   fp->mode |= _IONBF;

   if( mode == _IOFBF || mode == _IOLBF )
   {
      if( size <= 0  ) size = BUFSIZ;
      if( buf == 0 )
      {
         if( (buf = malloc(size)) != 0 )
	    fp->mode |= __MODE_FREEBUF;
         else rv = EOF;
      }
      if( buf )
      {
         fp->bufstart = buf;
         fp->bufend = buf+size;
         fp->mode &= ~__MODE_BUF;
         fp->mode |= mode;
      }
   }
   fp->bufpos = fp->bufread = fp->bufwrite = fp->bufstart;
   return rv;
}
#endif

#ifdef L_ungetc
int
ungetc(c, fp)
int c;
FILE *fp;
{
   if (fp->mode & __MODE_WRITING)
      fflush(fp);

   /* Can't read or there's been an error then return EOF */
   if (c == EOF || (fp->mode & (__MODE_READ | __MODE_ERR)) != __MODE_READ)
      return EOF;

   /* Can't do fast fseeks; and it's no longer at the end of the file */
   fp->mode |= __MODE_UNGOT;
   fp->mode &= ~__MODE_EOF;

   if( fp->bufpos > fp->bufstart )
      return *--fp->bufpos = (unsigned char) c;
   else if( fp->bufread == fp->bufstart )
      return *fp->bufread++ = (unsigned char) c;
   else
      return EOF;
}
#endif

