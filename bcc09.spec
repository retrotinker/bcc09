Name:           bcc09
Version:        2.0.0
Release:        1%{?dist}
Summary:        C compiler and C library for the Motorola 6809

# The compiler is dev86's (GPL-2.0-or-later); libc is dev86's
# (LGPL-2.0-or-later) with bcc09's own files (LGPL-2.0-only), and its math
# functions are Sun's fdlibm (SunPro)
%global bcc09_license GPL-2.0-or-later AND LGPL-2.0-or-later AND LGPL-2.0-only AND SunPro
License:        %{bcc09_license}
URL:            https://github.com/retrotinker/bcc09
Source0:        %{url}/archive/v%{version}/%{name}-%{version}.tar.gz
Source1:        %{name}.rpmlintrc

BuildRequires:  gcc
BuildRequires:  make
# the assembler, linker, librarian and binary utilities, which bcc09 runs
# (https://github.com/retrotinker/mc6809-tools; part of bcc09 until 2.0.0)
BuildRequires:  mc6809-tools >= 1.0.0
Requires:       mc6809-tools >= 1.0.0
# for %%check: the simulator the tests run their programs on
# (mc6809-tools', https://github.com/retrotinker/mc6809-tools)
BuildRequires:  sim6809 >= 1.3.0
BuildRequires:  python3
BuildRequires:  groff-base
# the PDF manuals (installed with it unless left out)
Recommends:     %{name}-doc = %{version}-%{release}

%description
bcc09 is a C compiler for the Motorola MC6809, with its preprocessor and
peephole optimizer; it assembles and links with mc6809-tools' as09 and
ld09. It is derived from the 6809 configuration of Bruce Evans' C
compiler, as dev86 has it.

It includes a C library (standard I/O, strings, memory allocation, the
math functions with IEEE floating point, and fixed-width integer and
boolean types), and start-up code and system functions for the Tandy
Color Computer and Dragon (Color BASIC and Disk BASIC), OS-9 and
NitrOS-9, and FLEX.

%package doc
Summary:        Manuals for bcc09, with guides for BASIC, Vectrex, OS-9 and FLEX
# and doc/rocks.c and doc/worm.c, example games, under the ISC license, to
# be copied
License:        %{bcc09_license} AND ISC
BuildArch:      noarch

%description doc
The PDF manuals for bcc09, the C compiler and tools for the Motorola 6809:
the user's manual (building and installing, the C it compiles, each target,
the C library, the calling conventions, the tools and the tests, with
bcc09's manual pages as an appendix); bcc09 for BASIC Programmers, a guide to C
for those who know the Color Computer's and Dragon's Color BASIC, and bcc09
for Vectrex Programmers, C on the Vectrex for those who know its BIOS and
6809 assembly, each with an example game; and bcc09 for OS-9 Programmers
and bcc09 for FLEX Programmers, C for each system for those who know it.

%prep
%autosetup
# three READMEs: libc's two are packaged under their own names
cp -p libc/README README.libc
cp -p libc/math/README README.libm

%build
%set_build_flags
%make_build PREFIX=%{_prefix}

%install
%make_install PREFIX=%{_prefix} MANDIR=%{_mandir}

%check
%make_build PREFIX=%{_prefix} check

%files
%license COPYING libc/COPYING.LIB
%doc README FAQ.md README.libc README.libm BUGS TODO
%{_bindir}/bcc09
%{_libexecdir}/%{name}/
%{_datadir}/%{name}/
%{_mandir}/man1/bcc09.1*
%{_mandir}/man1/bcc09-*.1*

%files doc
%license COPYING libc/COPYING.LIB
%doc doc/manual.pdf doc/basic.pdf doc/vectrex.pdf doc/os9.pdf doc/flex.pdf
%doc doc/rocks.c doc/worm.c

%changelog
* Mon Dec 07 2026 John W. Linville <linville@tuxdriver.com> - 2.0.0-1
- The assembler, linker, librarian and binary utilities (as09, ld09,
  ar09, objdump09, nm09, size09, objcopy09) are now a project of their
  own, mc6809-tools: bcc09 requires its package, which provides the same
  programs; their own tests and man pages are there
- The build and tests find the tools on PATH, or as AS09, LD09, AR09,
  OBJDUMP09 and OBJCOPY09 name them

* Fri Dec 04 2026 John W. Linville <linville@tuxdriver.com> - 1.0.1-1
- Version 1.0.1
- as09: an unknown operation is an error ("opcode expected"), not a
  label with the rest of the line taken for a comment
- objcopy09 -O os9: an edition byte after the module's name, 1 or -e's

* Wed Dec 02 2026 John W. Linville <linville@tuxdriver.com> - 1.0.0-1
- Version 1.0.0
- as09: an error (status 1) if it can't write its object, listing or
  symbol file; the failure was ignored
- ar09: a member name over 15 characters keeps its ".o" when the file
  is in a directory
- objdump09: its read of an a.out's string table is checked, and the
  table ends with a NUL
- The host code builds without compiler warnings (-Wall, and Fedora's
  flags)

* Wed Dec 02 2026 John W. Linville <linville@tuxdriver.com> - 0.18.2-1
- libc: realloc(p, 0) frees p and returns 0; OS-9's getcwd(NULL, size)
  frees its buffer when it fails; OS-9's lseek() refuses an unknown
  whence with EINVAL

* Wed Dec 02 2026 John W. Linville <linville@tuxdriver.com> - 0.18.1-1
- libc: fixes from a review: large fwrites to Disk BASIC files, fclose
  after a failed flush, fread of OS-9 binary files at a CR, ftell after
  ungetc, writing after EOF, fflush(NULL), zero-size fread/fwrite, huge
  malloc, FLEX's failed lseek
- objcopy09: data linked just after the code, -p, -T moving the data,
  OS-9 entry offsets, empty and oversized modules, -T 0, long names
- ld09: definitions in LOC 15, 8-bit PC-relative range, empty script
  sections, -d -i, script fill, KEEP(*(COMMON)), forward references

* Tue Dec 01 2026 John W. Linville <linville@tuxdriver.com> - 0.18.0-1
- libc, cc1: printf's long conversions are linked only into a program
  that passes a long to a printf function (or to a function with a
  variadic prototype): a plain printf program is 456 bytes smaller

* Tue Dec 01 2026 John W. Linville <linville@tuxdriver.com> - 0.17.4-1
- cc1: a narrowed volatile int or long is read whole; ++, -- and
  sizeof & take a compound literal; an array initialized from an
  expression (not braces, not a string) is an error; a prototype
  declarator after a statement or in a for (int (*fp)(int)) is read

* Tue Dec 01 2026 John W. Linville <linville@tuxdriver.com> - 0.17.3-1
- cc1: fixes from a review of the C99 and volatile work: compound
  literals in loops lost other names; a 1-byte structure passed by value
  was read a byte off; two aliasing cases in compound literals stored
  straight in; designated parts in braces didn't override earlier items;
  volatile lost in several places, and volatile at a declaration's start
  after a statement; ?: of a volatile and a plain pointer; a comma's
  left side wasn't read

* Tue Dec 01 2026 John W. Linville <linville@tuxdriver.com> - 0.17.2-1
- cc1: a structure's value (a call's result, *p) in an initializer list
  initializes that part, and a long list of values that aren't
  constants no longer overflows the expression tree
- cc1: a compound literal assigned is stored straight into its
  destination when that comes to the same as making and copying it
- Docs: volatile for hardware, and the C99 parts, in the guides and FAQ

* Tue Dec 01 2026 John W. Linville <linville@tuxdriver.com> - 0.17.1-1
- cc1, copt: volatile keeps every access to an object, also with -O;
  const is accepted and ignored; coco.h's peek() and poke() and
  vectrex.h's VIA_t1_cnt_lo are volatile
- cc1: compound literals at file scope and in static initializers
  (static objects), and in a do-while's condition

* Tue Dec 01 2026 John W. Linville <linville@tuxdriver.com> - 0.17.0-1
- cc1: from C99, declarations after statements and in a for, designated
  initializers, compound literals, and inline and restrict (ignored)
- cc1: initializer lists for automatic arrays, structures and unions,
  which C89 has (and, as C99 allows, of values that aren't constants)
- cc1: fixed blocks with local variables in a switch (an error before)
  and structures passed by value (the callee got garbage)
- libvec: the Vectrex BIOS's collision tests (Obj_Hit, Obj_Will_Hit),
  Compare_Score, Print_Str_hwyx, and more vector list routines

* Thu Nov 12 2026 John W. Linville <linville@tuxdriver.com> - 0.16.2-1
- The tests need sim6809 1.3.0 (BuildRequires sim6809 >= 1.3.0), which
  renames files as OS-9's RBF does, so make check tests OS-9's rename()

* Thu Nov 12 2026 John W. Linville <linville@tuxdriver.com> - 0.16.1-1
- libc: rename() on OS-9 and Disk BASIC, which completes C89's library
  on each system with files
- unproto: a function returning a pointer to a function can be declared
  and then defined with prototypes, and one returning a pointer to an
  array compiles
- cc1: & of an array that indexing gave (&tab[i] of int tab[3][4])

* Thu Nov 12 2026 John W. Linville <linville@tuxdriver.com> - 0.16.0-1
- cc1: functions returning structures got their arguments wrong (the
  first was lost, the rest read 2 bytes off); a structure as the first
  argument didn't compile; a structure returned in a first argument
  stayed on the stack
- cc1: "e ? (void) 0 : f()" (as assert() is written) crashed it
- Comparisons with a NaN are IEEE 754's: false but != (> and >= were
  true)
- libc: the rest of C89's library: assert.h, setjmp.h, signal.h,
  locale.h, float.h, time.h (time() is OS-9's clock and FLEX's date),
  abort, div, ldiv, getenv, system, strerror, perror, strcoll,
  strxfrm, fgetpos, fsetpos, tmpnam, tmpfile, the multibyte functions

* Thu Nov 12 2026 John W. Linville <linville@tuxdriver.com> - 0.15.0-1
- cc1: chars are compared as C says, as ints: a signed char compared
  with a constant from 0 to 255 was compared unsigned ("c < 0" was
  never true), as were a signed and an unsigned char, and an unsigned
  char and a negative int
- ld09: a ONEPAGE whose contents end at the page's end stays in that
  page (128 bytes of __direct variables on the Vectrex moved)
- coco.h: inkey() writes out what stdout has buffered first, so a
  prompt shows before a program waits for a key
- doc/os9.pdf and doc/flex.pdf: bcc09 for OS-9 Programmers and for
  FLEX Programmers, in bcc09-doc
- doc/worm.c: an example game for the Color Computer and the Dragon,
  in bcc09-doc, described in bcc09 for BASIC Programmers
- Documentation corrected throughout; BUGS lists comparisons with a
  NaN (> and >= are true)

* Wed Nov 11 2026 John W. Linville <linville@tuxdriver.com> - 0.14.0-1
- libvec: more of the Vectrex BIOS from C: vector lists (Draw_VL_a,
  Draw_VLcs, Draw_VLp, Mov_Draw_VL_a, Draw_Pat_VL_a, Dot_List,
  Rot_VL_ab), text (Print_Str_yx, Print_List, Print_Ships), scores,
  sound (Sound_Byte, Sound_Bytes, Clear_Sound, Explosion_Snd, the
  BIOS's tunes), input (Read_Btns_Mask, Joy_Analog) and Select_Game
- cc1: after assembly code outside a function, it says which segment
  it is in again (a Vectrex header's loc 12 took the next data), so a
  Vectrex header can be written in C
- doc/vectrex.pdf: bcc09 for Vectrex Programmers, in bcc09-doc, with
  doc/rocks.c, an example game (ISC license)
- ld09, as09: more of dev86's leftovers removed (their output is the same)

* Wed Nov 11 2026 John W. Linville <linville@tuxdriver.com> - 0.13.4-1
- ld09: an import under another segment than its definition (or common
  block, or EQU constant) is satisfied by it, whichever module is read
  first, with a warning; with the import first, the symbol was undefined

* Wed Nov 11 2026 John W. Linville <linville@tuxdriver.com> - 0.13.3-1
- dev86's leftovers removed: bcc09's -z and -Q (they always failed),
  cpp's x86 -0 and -3 (and its -f defines __FIRST_ARG_IN_X__), cc1's
  inline-assembly output routines, the MS-DOS, EDOS and Minix host code
- The C and assembly they compile to is the same

* Wed Nov 11 2026 John W. Linville <linville@tuxdriver.com> - 0.13.2-1
- copt: rules see what the ones before them made (bcc09 runs it with
  -b4), and three more rules: smaller code with -O (libc 349 bytes)
- ar09: s is accepted and ignored (its symbol table was always empty)
- dev86's x86 leftovers removed: ld09's DATASEGS, objchop, catimage

* Wed Nov 11 2026 John W. Linville <linville@tuxdriver.com> - 0.13.1-1
- objcopy09: -p for data linked apart from the code, above it or below:
  binary -p wrote a 4 GB file when the data was below the code, and cas,
  wav and ddos can now take such a program as one block
- The manual answers common questions (chapter 10), also in FAQ.md

* Wed Nov 11 2026 John W. Linville <linville@tuxdriver.com> - 0.13.0-1
- Direct-page variables: cc1's __direct puts a global or static variable
  in the 6809's direct page (a byte smaller and a cycle faster to reach);
  the start-up code sets DP to its page, and libc's calls into Color
  BASIC's ROM, FLEX, the Vectrex BIOS and OS-9 keep it; ld09 refuses
  modules that disagree on a variable being __direct
- as09: OS9, an OS-9 system call, and $ in symbols (I$WritLn)
- cc1: -c- and -f- are errors (they were silently ignored)
- make install puts bcc09 in /usr/local by default

* Tue Nov 10 2026 John W. Linville <linville@tuxdriver.com> - 0.12.0-1
- libc: %%a and %%A in printf, as glibc prints them
- libc: faster floating point (float arithmetic 2 to 2.5 times as fast,
  double division 1.8 times), every result the same
- ld09: a common block is no reason to load another module (FLEX
  programs with files 10K smaller, programs with math.h 7K)

* Tue Nov 10 2026 John W. Linville <linville@tuxdriver.com> - 0.11.2-3
- bcc09 recommends bcc09-doc, the PDF manuals

* Tue Nov 10 2026 John W. Linville <linville@tuxdriver.com> - 0.11.2-2
- The PDF manuals (the user's manual and bcc09 for BASIC Programmers) are
  in a noarch subpackage, bcc09-doc

* Tue Nov 10 2026 John W. Linville <linville@tuxdriver.com> - 0.11.2-1
- libc: rmdir() and getcwd() for OS-9 (-Mo), which has no calls for them
- The tests need sim6809 1.2.0 (BuildRequires sim6809 >= 1.2.0)

* Tue Nov 10 2026 John W. Linville <linville@tuxdriver.com> - 0.11.1-1
- coco.h: sound(tone, duration), as BASIC's SOUND, with its pitches
- The tests run on sim6809 from its own project (BuildRequires sim6809),
  which times sound()'s periods to the cycle
- BUGS: the direct-page entry described nothing cc1 does

* Tue Nov 10 2026 John W. Linville <linville@tuxdriver.com> - 0.11.0-1
- coco.h: inkey, cls, locate and joystk for Color BASIC programs and
  cartridges; stdio flushes stdout at the end of a '\r' line
- doc/basic.pdf: bcc09 for BASIC Programmers, a guide to C from Color
  BASIC, packaged as documentation
- copt: five more rules (libc 499 bytes smaller)

* Mon Nov 09 2026 John W. Linville <linville@tuxdriver.com> - 0.10.0-1
- bcc09 -Mv: Vectrex cartridges, with the BIOS's routines in vectrex.h
- ld09: a symbol defined again is warned about only if both modules are
  linked

* Mon Nov 09 2026 John W. Linville <linville@tuxdriver.com> - 0.9.0-1
- ld09: linker scripts (-S, -A, -P, -Z), from ld01 in mc6801-tools; the
  default script gives the same layout as before
- bcc09 -Mr: Color BASIC ROM cartridges for the CoCo and the Dragon
- libc: exit() flushes stdio after the atexit() functions
- bcc09, as09 and ld09 print their version with -v

* Mon Nov 09 2026 John W. Linville <linville@tuxdriver.com> - 0.8.0-1
- First package
