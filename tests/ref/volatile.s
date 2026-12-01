; 1 
; 1 # 1 "volatile.c"
; 1 # 6
; 6  
; 7 # 11
; 11 typedef volatile unsigned char vreg;
;BCC_EOS
; 12 
; 13 struct via {
; 14 	unsigned char orb, ora;
;BCC_EOS
; 15 	volatile unsigned char t1;
;BCC_EOS
; 16 };
;BCC_EOS
; 17 
; 18 volatile int ticks;
;BCC_EOS
; 19 volatile long big;
;BCC_EOS
; 20 int plain;
;BCC_EOS
; 21 const int limit = 10;
	LOC	3
	EXPORT	_limit
_limit:
	FDB	$A
;BCC_EOS
; 22 struct via *viap;
;BCC_EOS
; 23 volatile struct via *vviap;
;BCC_EOS
; 24 volatile struct via vvia;
;BCC_EOS
; 25 vreg *ctrl;
;BCC_EOS
; 26 char *volatile vp;
;BCC_EOS
; 27 volatile unsigned char ring[4], *rp, one;
;BCC_EOS
; 28 
; 29 unsigned char regs(x) __proto(unsigned char x)
; 30 # 29 "volatile.c"
; 29 unsigned char x;
	LOC	0
	EXPORT	_regs
_regs:
;BCC_EOS
; 30 {
; 31 	(*(volatile unsigned char *)0xFF00)  = x;		 
	PSHS	X
; Debug: eq unsigned char x = [S+2-1] to unsigned char = [+$FF00] (used reg = )
	LDB	1,S
	STB	>$FF00
;BCC_VOLATILE
;BCC_EOS
; 32 	x = (*(volatile unsigned char *)0xFF00) ;
; Debug: eq unsigned char = [+$FF00] to unsigned char x = [S+2-1] (used reg = )
	LDB	>$FF00
;BCC_VOLATILE
	STB	1,S
;BCC_EOS
; 33 	(*(volatile unsigned char *)0xFF00) ;			 
	LDB	>$FF00
;BCC_VOLATILE
;BCC_EOS
; 34 	(void)(*(volatile unsigned char *)0xFF00) ;
; Debug: cast void = const 0 to unsigned char = [+$FF00] (used reg = )
	LDB	>$FF00
;BCC_VOLATILE
;BCC_EOS
; 35 	((volatile unsigned char *)0xFF20) [0] = 2;
; Debug: eq int = const 2 to unsigned char = [+$FF20] (used reg = )
	LDB	#2
	STB	>$FF20
;BCC_VOLATILE
;BCC_EOS
; 36 	((volatile unsigned char *)0xFF20) [0] = 2;		 
; Debug: eq int = const 2 to unsigned char = [+$FF20] (used reg = )
	LDB	#2
	STB	>$FF20
;BCC_VOLATILE
;BCC_EOS
; 37 	*ctrl = 4;
; Debug: eq int = const 4 to unsigned char = [[ctrl+0]] (used reg = )
	LDB	#4
	STB	[>_ctrl]
;BCC_VOLATILE
;BCC_EOS
; 38 	x = *ctrl;
; Debug: eq unsigned char = [[ctrl+0]] to unsigned char x = [S+2-1] (used reg = )
	LDB	[>_ctrl]
;BCC_VOLATILE
	STB	1,S
;BCC_EOS
; 39 	viap->t1 = 5;		 
	LDX	>_viap
; Debug: eq int = const 5 to unsigned char = [X+2] (used reg = )
	LDB	#5
	STB	2,X
;BCC_VOLATILE
;BCC_EOS
; 40 	x = viap->t1;
	LDX	>_viap
; Debug: eq unsigned char = [X+2] to unsigned char x = [S+2-1] (used reg = )
	LDB	2,X
;BCC_VOLATILE
	STB	1,S
;BCC_EOS
; 41 	viap->ora = 6;		 
	LDX	>_viap
; Debug: eq int = const 6 to unsigned char = [X+1] (used reg = )
	LDB	#6
	STB	1,X
;BCC_EOS
; 42 	x = viap->ora;
	LDX	>_viap
; Debug: eq unsigned char = [X+1] to unsigned char x = [S+2-1] (used reg = )
	LDB	1,X
	STB	1,S
;BCC_EOS
; 43 	vviap->ora = 7;		 
	LDX	>_vviap
;BCC_VOLATILE
; Debug: eq int = const 7 to unsigned char = [X+1] (used reg = )
	LDB	#7
	STB	1,X
;BCC_VOLATILE
;BCC_EOS
; 44 	x = vviap->ora;
	LDX	>_vviap
;BCC_VOLATILE
; Debug: eq unsigned char = [X+1] to unsigned char x = [S+2-1] (used reg = )
	LDB	1,X
;BCC_VOLATILE
	STB	1,S
;BCC_EOS
; 45 	vvia.orb = 8;
; Debug: eq int = const 8 to unsigned char = [vvia+0] (used reg = )
	LDB	#8
	STB	>_vvia
;BCC_VOLATILE
;BCC_EOS
; 46 	x = vvia.orb;
; Debug: eq unsigned char = [vvia+0] to unsigned char x = [S+2-1] (used reg = )
	LDB	>_vvia
;BCC_VOLATILE
	STB	1,S
;BCC_EOS
; 47 	return x;
	LDB	1,S
	CLRA
	TFR	D,X
	PULS	Y,PC
;BCC_EOS
; 48 }
; 49 
; 50 void others(s) __proto(const char *s)
; 51 # 50 "volatile.c"
; 50 const char *s;
	EXPORT	_others
_others:
;BCC_EOS
; 51 {
; 52 	ticks = 0;
	PSHS	X
; Debug: eq int = const 0 to int = [ticks+0] (used reg = )
	LDD	#0
	STD	>_ticks
;BCC_VOLATILE
;BCC_EOS
; 53 	while (ticks < limit)	 
; 54 		;
	BRA	.2
.3:
;BCC_EOS
; 55 	ticks;
.2:
; Debug: lt int = [limit+0] to int = [ticks+0] (used reg = )
	LDD	>_ticks
;BCC_VOLATILE
	SUBD	>_limit
	BLT	.3
.4:
.1:
	LDD	>_ticks
;BCC_VOLATILE
;BCC_EOS
; 56 	big = 70000L;
; Debug: eq long = const $11170 to long = [big+0] (used reg = )
	LDD	#1
	LDX	#$1170
	STD	>_big
;BCC_VOLATILE
	STX	>_big+2
;BCC_VOLATILE
;BCC_EOS
; 57 	big;
	LDD	>_big
;BCC_VOLATILE
	LDD	>_big+2
;BCC_VOLATILE
;BCC_EOS
; 58 	plain = 3;		 
; Debug: eq int = const 3 to int = [plain+0] (used reg = )
	LDD	#3
	STD	>_plain
;BCC_EOS
; 59 	plain = plain;
; Debug: eq int = [plain+0] to int = [plain+0] (used reg = )
;BCC_EOS
; 60 	vp = (char *)s;		 
; Debug: eq * char s = [S+2-2] to * char = [vp+0] (used reg = )
	LDX	0,S
	STX	>_vp
;BCC_VOLATILE
;BCC_EOS
; 61 	*vp = 1;		 
; Debug: eq int = const 1 to char = [[vp+0]] (used reg = )
	LDB	#1
	STB	[>_vp]
;BCC_VOLATILE
;BCC_EOS
; 62 	ring[1] = 9;
; Debug: eq int = const 9 to unsigned char = [ring+1] (used reg = )
	LDB	#9
	STB	>_ring+1
;BCC_VOLATILE
;BCC_EOS
; 63 	ring[1] = ring[1];
; Debug: eq unsigned char = [ring+1] to unsigned char = [ring+1] (used reg = )
	LDB	>_ring+1
;BCC_VOLATILE
	STB	>_ring+1
;BCC_VOLATILE
;BCC_EOS
; 64 	rp = ring;
; Debug: eq [4] unsigned char = ring+0 to * unsigned char = [rp+0] (used reg = )
	LDX	#_ring
	STX	>_rp
;BCC_EOS
; 65 	*rp = 3;
; Debug: eq int = const 3 to unsigned char = [[rp+0]] (used reg = )
	LDB	#3
	STB	[>_rp]
;BCC_VOLATILE
;BCC_EOS
; 66 	one = 1;
; Debug: eq int = const 1 to unsigned char = [one+0] (used reg = )
	LDB	#1
	STB	>_one
;BCC_VOLATILE
;BCC_EOS
; 67 	one;
	LDB	>_one
;BCC_VOLATILE
;BCC_EOS
; 68 }
	PULS	Y,PC
; 69 
; 70 void args(p,q,n) __proto(volatile unsigned char *p,vreg *q,int n)
; 71 # 70 "volatile.c"
; 70 volatile unsigned char *p;
	EXPORT	_args
_args:
;BCC_EOS
; 71 # 70 "volatile.c"
; 70 vreg *q;
;BCC_EOS
; 71 # 70 "volatile.c"
; 70 int n;
;BCC_EOS
; 71 {
; 72 	p[0] = 1;
	PSHS	X
; Debug: ptradd int = const 0 to * unsigned char p = [S+2-2] (used reg = )
; Debug: eq int = const 1 to unsigned char p = [[S+2-2]] (used reg = )
	LDB	#1
	STB	[0,S]
;BCC_VOLATILE
;BCC_EOS
; 73 	p[n] = 2;
; Debug: ptradd int n = [S+2+4] to * unsigned char p = [S+2-2] (used reg = )
	LDD	6,S
	ADDD	0,S
	TFR	D,X
; Debug: eq int = const 2 to unsigned char = [X+0] (used reg = )
	LDB	#2
	STB	0,X
;BCC_VOLATILE
;BCC_EOS
; 74 	*q = 3;
; Debug: eq int = const 3 to unsigned char q = [[S+2+2]] (used reg = )
	LDB	#3
	STB	[4,S]
;BCC_VOLATILE
;BCC_EOS
; 75 	(void)*q;
; Debug: cast void = const 0 to unsigned char q = [[S+2+2]] (used reg = )
	LDB	[4,S]
;BCC_VOLATILE
;BCC_EOS
; 76 }
	PULS	Y,PC
; 77 
; 78  
; 79 volatile struct { int a[3]; int b; } va1;
;BCC_EOS
;BCC_EOS
;BCC_EOS
; 80 volatile union { int i; unsigned char c[2]; } vu1;
;BCC_EOS
;BCC_EOS
;BCC_EOS
; 81 volatile struct { int m[2][2]; } vm1;
;BCC_EOS
;BCC_EOS
; 82 volatile int vi1, varr[3], *vp1;
;BCC_EOS
; 83 int *ip1, xx;
;BCC_EOS
; 84 void hh() __proto();
;BCC_EOS
; 85 void (*volatile vtab[4])() __proto();	 
;BCC_EOS
; 86 void (*plainf)() __proto();
;BCC_EOS
; 87 
; 88 void review() __proto()
; 89 {
	EXPORT	_review
_review:
; 90 	volatile int *pv;
;BCC_EOS
; 91 
; 92 	va1.a[1] = 4;		 
	LEAS	-2,S
; Debug: eq int = const 4 to int = [va1+2] (used reg = )
	LDD	#4
	STD	>_va1+2
;BCC_VOLATILE
;BCC_EOS
; 93 	xx = va1.a[1];
; Debug: eq int = [va1+2] to int = [xx+0] (used reg = )
	LDD	>_va1+2
;BCC_VOLATILE
	STD	>_xx
;BCC_EOS
; 94 	vu1.c[1] = 3;
; Debug: eq int = const 3 to unsigned char = [vu1+1] (used reg = )
	LDB	#3
	STB	>_vu1+1
;BCC_VOLATILE
;BCC_EOS
; 95 	xx = vu1.c[1];
; Debug: eq unsigned char = [vu1+1] to int = [xx+0] (used reg = )
	LDB	>_vu1+1
;BCC_VOLATILE
	CLRA
	STD	>_xx
;BCC_EOS
; 96 	vm1.m[1][1] = 1;
; Debug: eq int = const 1 to int = [vm1+6] (used reg = )
	LDD	#1
	STD	>_vm1+6
;BCC_VOLATILE
;BCC_EOS
; 97 	xx = vm1.m[1][1];
; Debug: eq int = [vm1+6] to int = [xx+0] (used reg = )
	LDD	>_vm1+6
;BCC_VOLATILE
	STD	>_xx
;BCC_EOS
; 98 	vtab[1] = hh;
; Debug: eq () void = hh+0 to * () void = [vtab+2] (used reg = )
	LDX	#_hh
	STX	>_vtab+2
;BCC_VOLATILE
;BCC_EOS
; 99 	plainf = vtab[1];
; Debug: eq * () void = [vtab+2] to * () void = [plainf+0] (used reg = )
	LDX	>_vtab+2
;BCC_VOLATILE
	STX	>_plainf
;BCC_EOS
; 100 	*&vi1 = 7;		 
; Debug: eq int = const 7 to int = [vi1+0] (used reg = )
	LDD	#7
	STD	>_vi1
;BCC_VOLATILE
;BCC_EOS
; 101 	xx = *&vi1;
; Debug: eq int = [vi1+0] to int = [xx+0] (used reg = )
	LDD	>_vi1
;BCC_VOLATILE
	STD	>_xx
;BCC_EOS
; 102 	(&varr[0])[1] = 8;
; Debug: eq int = const 8 to int = [varr+2] (used reg = )
	LDD	#8
	STD	>_varr+2
;BCC_VOLATILE
;BCC_EOS
; 103 	xx = (&varr[0])[1];
; Debug: eq int = [varr+2] to int = [xx+0] (used reg = )
	LDD	>_varr+2
;BCC_VOLATILE
	STD	>_xx
;BCC_EOS
; 104 	xx = (1 ? varr : varr)[1];
; Debug: eq int = [varr+2] to int = [xx+0] (used reg = )
	LDD	>_varr+2
;BCC_VOLATILE
	STD	>_xx
;BCC_EOS
; 105 	vi1, xx = 1;		 
	LDD	>_vi1
;BCC_VOLATILE
; Debug: eq int = const 1 to int = [xx+0] (used reg = )
	LDD	#1
	STD	>_xx
;BCC_EOS
; 106 	pv = xx ? ip1 : vp1;	 
	LDD	>_xx
		BEQ	.5
.6:
	LDX	>_ip1
	BRA	.7
.5:
	LDX	>_vp1
.7:
; Debug: eq * int = X+0 to * int pv = [S+2-2] (used reg = )
	STX	0,S
;BCC_EOS
; 107 	xx = *pv;
; Debug: eq int pv = [[S+2-2]] to int = [xx+0] (used reg = )
	LDD	[0,S]
;BCC_VOLATILE
	STD	>_xx
;BCC_EOS
; 108 }
	PULS	Y,PC
; 109 
; 110  
; 111 volatile int nvi;
;BCC_EOS
; 112 volatile long nvl;
;BCC_EOS
; 113 unsigned char nc;
;BCC_EOS
; 114 short ns;
;BCC_EOS
; 115 
; 116 voi
; 116 d narrow() __proto()
; 117 {
	EXPORT	_narrow
_narrow:
; 118 	nc = nvi;
; Debug: eq int = [nvi+0] to unsigned char = [nc+0] (used reg = )
	LDD	>_nvi
;BCC_VOLATILE
	STB	>_nc
;BCC_EOS
; 119 	nc = (unsigned char)nvi;
; Debug: cast unsigned char = const 0 to int = [nvi+0] (used reg = )
	LDD	>_nvi
;BCC_VOLATILE
; Debug: eq unsigned char = B+0 to unsigned char = [nc+0] (used reg = )
	STB	>_nc
;BCC_EOS
; 120 	ns = nvl;
; Debug: eq long = [nvl+0] to short = [ns+0] (used reg = )
	LDD	>_nvl
;BCC_VOLATILE
	LDD	>_nvl+2
;BCC_VOLATILE
	STD	>_ns
;BCC_EOS
; 121 	nc = nvl;
; Debug: eq long = [nvl+0] to unsigned char = [nc+0] (used reg = )
	LDD	>_nvl
;BCC_VOLATILE
	LDD	>_nvl+2
;BCC_VOLATILE
	STB	>_nc
;BCC_EOS
; 122 }
	RTS
; 123 
	LOC	3
_ip1		COMM	2
_vu1		COMM	2
_ticks		COMM	2
_vviap		COMM	2
_plain		COMM	2
_one		COMM	1
_viap		COMM	2
_vm1		COMM	8
_vi1		COMM	2
_ctrl		COMM	2
_big		COMM	4
_vp		COMM	2
_ns		COMM	2
_va1		COMM	8
_rp		COMM	2
_vtab		COMM	8
_varr		COMM	6
_nc		COMM	1
_vvia		COMM	3
_plainf		COMM	2
_xx		COMM	2
_nvl		COMM	4
_vp1		COMM	2
_nvi		COMM	2
_ring		COMM	4

; 0 errors detected
