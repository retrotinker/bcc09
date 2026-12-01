; xlngcvt.s: printf's long conversions (%ld and the others), in a program
; that wants them
;
; bcc09 makes a module that passes a long to a printf function, or to a
; function whose prototype ends with ..., refer to __xlngcvt.  This module
; defines it, and has the start-up code call lnginit (an init function:
; see crt0.s), which points printf at __fmtlong (printf.c), so that only
; such a program carries it, and the 32-bit division it needs.  (A
; program that formats a long some other way, through vsprintf in a
; function of its own declared without a prototype, say, can refer to
; __xlngcvt itself.)
;
; Written for bcc09.  Like the rest of libc, it is distributed under the
; GNU Library General Public License, version 2 (see COPYING.LIB).

	loc	3		; (C's globals are in segment 3)
	import	___fmtlong_hook

	.text
	export	___xlngcvt
	import	___fmtlong

___xlngcvt:
lnginit:
	ldx	#___fmtlong
	stx	___fmtlong_hook
	rts

	loc	5		; the init function
	fdb	lnginit
