; xlngcvt.s: printf's long conversions, for OS-9 (-Mo): as
; ../stdio/xlngcvt.s, with the code position-independent and the data
; through U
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
	leax	___fmtlong,pcr
	stx	___fmtlong_hook,u
	rts

	loc	5		; the init function
	fdb	lnginit
