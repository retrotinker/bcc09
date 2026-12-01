; 1 
; 1 # 1 "cbtest.c"
; 1 # 6
; 6  
; 7 # 8 "../prefix.tmp/share/bcc09/include/stdio.h"
; 8  
; 9 # 6 "../prefix.tmp/share/bcc09/include/features.h"
; 6  
; 7 # 16
; 16  
; 17 # 27
; 27  
; 28 # 5 "../prefix.tmp/share/bcc09/include/sys/types.h"
; 5  
; 6 # 6 "../prefix.tmp/share/bcc09/include/features.h"
; 6  
; 7 # 10 "../prefix.tmp/share/bcc09/include/sys/types.h"
; 10 # 14
; 14 typedef unsigned int size_t;	 
;BCC_EOS
; 15 
; 16 typedef int ssize_t;
;BCC_EOS
; 17 typedef int ptrdiff_t;
;BCC_EOS
; 18 
; 19 typedef long off_t;
;BCC_EOS
; 20 typedef long time_t;
;BCC_EOS
; 21 typedef unsigned int mode_t;
;BCC_EOS
; 22 typedef long ino_t;
;BCC_EOS
; 23 # 44 "../prefix.tmp/share/bcc09/include/stdio.h"
; 44  
; 45 struct __stdio_file {
; 46   unsigned char *bufpos;    
;BCC_EOS
; 47   unsigned char *bufread;   
;BCC_EOS
; 48   unsigned char *bufwrite;  
;BCC_EOS
; 49   unsigned char *bufstart;  
;BCC_EOS
; 50   unsigned char *bufend;
;BCC_EOS
; 51     
; 52 
; 53   int fd;  
;BCC_EOS
; 54   int mode;
;BCC_EOS
; 55 
; 56   char unbuf[8];	    
;BCC_EOS
; 57 
; 58   struct __stdio_file * next;
;BCC_EOS
; 59 };
;BCC_EOS
; 60 # 66
; 66 typedef struct __stdio_file FILE;
;BCC_EOS
; 67 # 74
; 74 extern FILE stdin[1];
;BCC_EOS
; 75 extern FILE stdout[1];
;BCC_EOS
; 76 extern FILE stderr[1];
;BCC_EOS
; 77 # 94
; 94  
; 95 
; 96 
; 97  
; 98 
; 99  
; 100 
; 101 extern int setvbuf () __proto(FILE*,char*,int,size_t);
;BCC_EOS
; 102 
; 103  
; 104 
; 105 extern void setbuffer () __proto(FILE*,char*,int);
;BCC_EOS
; 106 
; 107 extern int fgetc () __proto(FILE*);
;BCC_EOS
; 108 extern int fputc () __proto(int,FILE*);
;BCC_EOS
; 109 extern int ungetc () __proto(int,FILE*);
;BCC_EOS
; 110 
; 111 extern int fclose () __proto(FILE*);
;BCC_EOS
; 112 extern int fflush () __proto(FILE*);
;BCC_EOS
; 113 extern char *fgets () __proto(char*,int,FILE*);
;BCC_EOS
; 114 
; 115  
; 116 extern ssize_t getdelim () __proto(char**,size_t*,int,FILE*);
;BCC_EOS
; 117 extern ssize_t getline () __proto(char**,size_t*,FILE*);
;BCC_EOS
; 118 extern char *gets () __proto(char*);		 
;BCC_EOS
; 119 extern size_t fread () __proto(void*,size_t,size_t,FILE*);
;BCC_EOS
; 120 extern size_t fwrite () __proto(const  void*,size_t,size_t,FILE*);
;BCC_EOS
; 121 
; 122 extern FILE *fopen () __proto(const  char*,const  char*);
;BCC_EOS
; 123 extern int remove () __proto(const  char*);
;BCC_EOS
; 124 extern int rename () __proto(const  char*,const  char*);	 
;BCC_EOS
; 125 extern FILE *fdopen () __proto(int,const  char*);
;BCC_EOS
; 126 extern FILE *freopen  () __proto(const  char*,const  char*,FILE*);
;BCC_EOS
; 127 extern FILE *__fopen () __proto(const  char*,int,FILE*,const  char*);
;BCC_EOS
; 128 
; 129 extern int fseek () __proto(FILE*,long,int);
;BCC_EOS
; 130 extern long ftell () __proto(FILE*);
;BCC_EOS
; 131 extern void rewind () __proto(FILE*);
;BCC_EOS
; 132 typedef long fpos_t;
;BCC_EOS
; 133 extern int fgetpos (
; 133 ) __proto(FILE*,fpos_t*);
;BCC_EOS
; 134 extern int fsetpos () __proto(FILE*,const  fpos_t*);
;BCC_EOS
; 135 
; 136 
; 137 
; 138  
; 139 extern void perror () __proto(const  char*);
;BCC_EOS
; 140 
; 141 extern char *tmpnam () __proto(char*);
;BCC_EOS
; 142 extern FILE *tmpfile () __proto();
;BCC_EOS
; 143 
; 144 extern int fputs () __proto(const  char*,FILE*);
;BCC_EOS
; 145 extern int puts () __proto(const  char*);
;BCC_EOS
; 146 
; 147 extern int printf () __proto(const  char*,...);
;BCC_EOS
; 148 extern int fprintf () __proto(FILE*,const  char*,...);
;BCC_EOS
; 149 extern int sprintf () __proto(char*,const  char*,...);
;BCC_EOS
; 150 extern int snprintf () __proto(char*,size_t,const  char*,...);
;BCC_EOS
; 151  
; 152 extern int vprintf () __proto(const  char*,char*);
;BCC_EOS
; 153 extern int vfprintf () __proto(FILE*,const  char*,char*);
;BCC_EOS
; 154 extern int vsprintf () __proto(char*,const  char*,char*);
;BCC_EOS
; 155 extern int vsnprintf () __proto(char*,size_t,const  char*,char*);
;BCC_EOS
; 156 
; 157 extern int scanf () __proto(const  char*,...);
;BCC_EOS
; 158 extern int fscanf () __proto(FILE*,const  char*,...);
;BCC_EOS
; 159 extern int sscanf () __proto(const  char*,const  char*,...);
;BCC_EOS
; 160 extern int vscanf () __proto(const  char*,char*);
;BCC_EOS
; 161 extern int vfscanf () __proto(FILE*,const  char*,char*);
;BCC_EOS
; 162 extern int vsscanf () __proto(const  char*,const  char*,char*);
;BCC_EOS
; 163 # 5 "../prefix.tmp/share/bcc09/include/stdlib.h"
; 5  
; 6 # 6 "../prefix.tmp/share/bcc09/include/features.h"
; 6  
; 7 # 9 "../prefix.tmp/share/bcc09/include/stdlib.h"
; 9 # 5 "../prefix.tmp/share/bcc09/include/sys/types.h"
; 5  
; 6 # 10 "../prefix.tmp/share/bcc09/include/stdlib.h"
; 10 # 5 "../prefix.tmp/share/bcc09/include/stddef.h"
; 5  
; 6 # 5 "../prefix.tmp/share/bcc09/include/sys/types.h"
; 5  
; 6 # 10 "../prefix.tmp/share/bcc09/include/stddef.h"
; 10 # 18
; 18 typedef char wchar_t;		 
;BCC_EOS
; 19 # 18 "../prefix.tmp/share/bcc09/include/stdlib.h"
; 18 typedef struct { int quot, rem; } div_t;
;BCC_EOS
;BCC_EOS
; 19 typedef struct { long quot, rem; } ldiv_t;
;BCC_EOS
;BCC_EOS
; 20 
; 21 extern int atoi () __proto(const  char *);
;BCC_EOS
; 22 extern long atol () __proto(const  char *);
;BCC_EOS
; 23 extern long strtol () __proto(const  char *,char **,int);
;BCC_EOS
; 24 extern unsigned long strtoul () __proto(const  char *,char **,int);
;BCC_EOS
; 25 extern double strtod () __proto(const  char *,char **);
;BCC_EOS
; 26 extern double atof () __proto(const  char *);
;BCC_EOS
; 27 
; 28 extern int abs () __proto(int);
;BCC_EOS
; 29 extern long labs () __proto(long);
;BCC_EOS
; 30 
; 31 
; 31 extern int rand () __proto();
;BCC_EOS
; 32 extern void srand () __proto(unsigned int);
;BCC_EOS
; 33 
; 34 extern void qsort () __proto(void *,size_t,size_t,int (*)());
;BCC_EOS
; 35 extern void * bsearch 
; 36 
; 37 # 35
; 35 
; 36 () __proto(const  void *,const  void *,size_t,size_t
; 37 # 35 "../prefix.tmp/share/bcc09/include/stdlib.h"
; 35 ,
; 36 int (*)());
;BCC_EOS
; 37 
; 38 extern void * malloc () __proto(size_t);
;BCC_EOS
; 39 extern void * calloc () __proto(size_t,size_t);
;BCC_EOS
; 40 extern void * realloc () __proto(void *,size_t);
;BCC_EOS
; 41 extern void free () __proto(void *);
;BCC_EOS
; 42 
; 43 extern int atexit () __proto(void (*)());
;BCC_EOS
; 44 extern void exit () __proto(int);
;BCC_EOS
; 45 extern void _exit () __proto(int);
;BCC_EOS
; 46 extern void abort () __proto();		 
;BCC_EOS
; 47 
; 48 extern div_t div () __proto(int,int);
;BCC_EOS
; 49 extern ldiv_t ldiv () __proto(long,long);
;BCC_EOS
; 50 
; 51 
; 52  
; 53 extern char * getenv () __proto(const  char *);
;BCC_EOS
; 54 extern int system () __proto(const  char *);
;BCC_EOS
; 55 
; 56  
; 57 extern int mblen () __proto(const  char *,size_t);
;BCC_EOS
; 58 extern int mbtowc () __proto(wchar_t *,const  char *,size_t);
;BCC_EOS
; 59 extern int wctomb () __proto(char *,wchar_t);
;BCC_EOS
; 60 extern size_t mbstowcs () __proto(wchar_t *,const  char *,size_t);
;BCC_EOS
; 61 extern size_t wcstombs () __proto(char *,const  wchar_t *,size_t);
;BCC_EOS
; 62 
; 63  
; 64 extern char * itoa () __proto(int);
;BCC_EOS
; 65 extern char * ltoa () __proto(long);
;BCC_EOS
; 66 extern char * ultoa () __proto(unsigned long);
;BCC_EOS
; 67 extern char * ltostr () __proto(long,int);
;BCC_EOS
; 68 extern char * ultostr () __proto(unsigned long,int);
;BCC_EOS
; 69 # 5 "../prefix.tmp/share/bcc09/include/string.h"
; 5  
; 6 # 6 "../prefix.tmp/share/bcc09/include/features.h"
; 6  
; 7 # 9 "../prefix.tmp/share/bcc09/include/string.h"
; 9 # 5 "../prefix.tmp/share/bcc09/include/sys/types.h"
; 5  
; 6 # 10 "../prefix.tmp/share/bcc09/include/string.h"
; 10 # 5 "../prefix.tmp/share/bcc09/include/stddef.h"
; 5  
; 6 # 11 "../prefix.tmp/share/bcc09/include/string.h"
; 11 
; 12 
; 13  
; 14 extern size_t strlen () __proto(const  char* __str);
;BCC_EOS
; 15 
; 16 extern char * strcat () __proto(char*,const  char*);
;BCC_EOS
; 17 extern char * strcpy () __proto(char*,const  char*);
;BCC_EOS
; 18 extern int strcmp () __proto(const  char*,const  char*);
;BCC_EOS
; 19 
; 20 extern char * strncat () __proto(char*,const  char*,size_t);
;BCC_EOS
; 21 extern char * strncpy () __proto(char*,const  char*,size_t);
;BCC_EOS
; 22 extern int strncmp () __proto(const  char*,con
; 22 st  char*,size_t);
;BCC_EOS
; 23 
; 24 extern char * strchr () __proto(const  char*,int);
;BCC_EOS
; 25 extern char * strrchr () __proto(const  char*,int);
;BCC_EOS
; 26 extern char * strdup () __proto(const  char*);
;BCC_EOS
; 27 
; 28  
; 29 extern void * memcpy () __proto(void*,const  void*,size_t);
;BCC_EOS
; 30 extern void * memccpy () __proto(void*,const  void*,int,size_t);
;BCC_EOS
; 31 extern void * memchr () __proto(const  void*,int,size_t);
;BCC_EOS
; 32 extern void * memset () __proto(void*,int,size_t);
;BCC_EOS
; 33 extern int memcmp () __proto(const  void*,const  void*,size_t);
;BCC_EOS
; 34 
; 35 extern void * memmove () __proto(void*,const  void*,size_t);
;BCC_EOS
; 36 
; 37  
; 38 
; 39 
; 40  
; 41 
; 42 
; 43 
; 44  
; 45 extern char * strpbrk () __proto(const  char *,const  char *);
;BCC_EOS
; 46 extern char * strsep () __proto(char **,const  char *);
;BCC_EOS
; 47 extern char * strstr () __proto(const  char *,const  char *);
;BCC_EOS
; 48 extern char * strtok () __proto(char *,const  char *);
;BCC_EOS
; 49 extern size_t strcspn () __proto(const  char *,const  char *);
;BCC_EOS
; 50 extern size_t strspn () __proto(const  char *,const  char *);
;BCC_EOS
; 51 
; 52 extern char * strerror () __proto(int);
;BCC_EOS
; 53  
; 54 extern int strcmp  () __proto(const  char *,const  char *);
;BCC_EOS
; 55 extern size_t strxfrm () __proto(char *,const  char *,size_t);
;BCC_EOS
; 56 # 12 "cbtest.c"
; 12 int main()
; 13 {
	EXPORT	_main
_main:
; 14 	char *line = 0, *p;
	LEAS	-2,S
; Debug: eq int = const 0 to * char line = [S+2-2] (used reg = )
	LDD	#0
	STD	0,S
;BCC_EOS
; 15 	size_t size = 0;
	LEAS	-4,S
; Debug: eq int = const 0 to unsigned int size = [S+6-6] (used reg = )
	LDD	#0
	STD	0,S
;BCC_EOS
; 16 	int n, lines = 0;
	LEAS	-4,S
; Debug: eq int = const 0 to int lines = [S+$A-$A] (used reg = )
	LDD	#0
	STD	0,S
;BCC_EOS
; 17 
; 18 	printf("hello from Color BASIC\r");
	LOC	1
.1:
	FCC	"hello from Color BASIC"
	FCB	$D
	FCB	0
	LOC	0
; Debug: rootlist * char = .1+0 (used reg = )
	LDX	#.1
; Debug: func () int = printf+0 (used reg = )
	JSR	>_printf
;BCC_EOS
; 19 	while ((n = getdelim(&line,&size,'\r',stdin))> 0) {
	BRA	.3
.4:
; 20 		lines++;
; Debug: postinc int lines = [S+$A-$A] (used reg = )
	LDD	0,S
	ADDD	#1
	STD	0,S
;BCC_EOS
; 21 		printf("got %d: [%.*s]\r",n,n - 1,line);
	LOC	1
.5:
	FCC	"got %d: [%.*s]"
	FCB	$D
	FCB	0
	LOC	0
; Debug: list * char line = [S+$A-2] (used reg = )
	LDX	8,S
	PSHS	X
; Debug: sub int = const 1 to int n = [S+$C-8] (used reg = )
	LDD	4,S
; Debug: list int = D-1 (used reg = )
	ADDD	#-1
	PSHS	D
; Debug: list int n = [S+$E-8] (used reg = )
	LDD	6,S
	PSHS	D
; Debug: rootlist * char = .5+0 (used reg = )
	LDX	#.5
; Debug: func () int = printf+0 (used reg = )
	JSR	>_printf
	LEAS	6,S
;BCC_EOS
; 22 	}
; 23 	p = malloc(1000);
.3:
; Debug: list * struct __stdio_file = stdin+0 (used reg = )
	LDX	#_stdin
	PSHS	X
; Debug: list int = const $D (used reg = )
	LDD	#$D
	PSHS	D
; Debug: list * unsigned int size = S+$E-6 (used reg = )
	LEAX	8,S
	PSHS	X
; Debug: rootlist * * char line = S+$10-2 (used reg = )
	LEAX	$E,S
; Debug: func () int = getdelim+0 (used reg = )
	JSR	>_getdelim
	LEAS	6,S
; Debug: eq int = X+0 to int n = [S+$A-8] (used reg = )
	STX	2,S
; Debug: gt int = const 0 to int = X+0 (used reg = )
	CMPX	#0
	BGT	.4
.6:
.2:
; Debug: rootlist unsigned int = const $3E8 (used reg = )
	LDX	#$3E8
; Debug: func () * void = malloc+0 (used reg = )
	JSR	>_malloc
; Debug: eq * void = X+0 to * char p = [S+$A-4] (used reg = )
	STX	6,S
;BCC_EOS
; 24 	printf("malloc %s\r",p ? "ok": "failed");
	LOC	1
.7:
	FCC	"malloc %s"
	FCB	$D
	FCB	0
	LOC	0
	LOC	1
.8:
	FCC	"ok"
	FCB	0
	LOC	0
	LOC	1
.9:
	FCC	"failed"
	FCB	0
	LOC	0
	LDD	6,S
		BEQ	.A
.B:
	LDX	#.8
	BRA	.C
.A:
	LDX	#.9
.C:
; Debug: list * char = X+0 (used reg = )
	PSHS	X
; Debug: rootlist * char = .7+0 (used reg = )
	LDX	#.7
; Debug: func () int = printf+0 (used reg = )
	JSR	>_printf
	LEAS	2,S
;BCC_EOS
; 25 	printf("%d lines\r",lines);
	LOC	1
.D:
	FCC	"%d lines"
	FCB	$D
	FCB	0
	LOC	0
; Debug: list int lines = [S+$A-$A] (used reg = )
	LDD	0,S
	PSHS	D
; Debug: rootlist * char = .D+0 (used reg = )
	LDX	#.D
; Debug: func () int = printf+0 (used reg = )
	JSR	>_printf
	LEAS	2,S
;BCC_EOS
; 26 	return lines;
	LDX	0,S
	LEAS	$A,S
	RTS
;BCC_EOS
; 27 }
; 28 

; 0 errors detected
