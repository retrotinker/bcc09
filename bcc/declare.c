/* declare.c - declaration routines for bcc */

/* Copyright (C) 1992 Bruce Evans */

#include "bcc.h"
#include "align.h"
#include "byteord.h"
#include "gencode.h"
#include "input.h"		/* just for orig_cppmode */
#include "reg.h"
#include "sc.h"
#include "scan.h"
#include "sizes.h"
#include "table.h"
#include "type.h"

#undef EXTERN
#define EXTERN
#include "parse.h"

PRIVATE bool_t argsallowed;	/* nonzero to allow args in declarator */
#define MAXPARAMS 32
PRIVATE sym_t gvarsc;		/* sc flags of last identifier declared */
PRIVATE bool_t gvardirect;	/* and if it was declared __direct */
PRIVATE bool_t gvarvol;		/* and if the object declared, so far, is
				   volatile */
PRIVATE char gvar2name[2 + NAMESIZE];	/* space for structure keys and .. */

#define gvarname (gvar2name + 2)	/* last identifier declared */
PRIVATE struct typestruct *gvartype;	/* type of last identifier declared */
PRIVATE bool_t initlistflag;	/* remembers whether initializer is a list */

FORWARD struct typestruct *chainprefix P((struct typestruct * pretype,
					  struct typestruct * sufftype));
FORWARD void declaf P((void));
FORWARD void declarator P((void));
FORWARD struct proto *declproto P((void));
FORWARD struct proto *protolist P((void));
FORWARD bool_pt isprotostart P((void));
FORWARD void declarg P((void));
FORWARD struct typestruct *declenum P((void));
FORWARD void declfunc P((void));
FORWARD void declselt P((struct typestruct * structype, offset_T * psoffset,
			 struct typelist ** ptypelist));
FORWARD bool_pt declspec P((void));
FORWARD struct typestruct *declsu P((void));
FORWARD void idecllist P((void));
struct autoitem;
FORWARD void autoinit P((void));
FORWARD void staticinit P((void));
FORWARD void staticdata P((uoffset_T size));
FORWARD void flushlits P((void));
FORWARD void autoread P((struct typestruct * type,
			  struct symstruct * var));
FORWARD bool_pt isdesig P((void));
FORWARD struct autoitem **autoowners P((uoffset_T size));
FORWARD uoffset_T autoowned P((struct autoitem * item,
			       struct autoitem ** owners));
FORWARD void autobytes P((struct autoitem * item, unsigned char *bytes));
FORWARD unsigned char *autoimage P((uoffset_T size,
				     struct autoitem ** owners));
FORWARD void autofree P((struct autoitem ** owners));
FORWARD struct nodestruct *autovalue P((struct autoitem * item,
					 uoffset_T start,
					 struct typestruct * btype));
FORWARD struct nodestruct *autoassign P((struct symstruct * var,
					  struct autoitem ** owners,
					  bool_pt all, bool_pt comma));
FORWARD void autoitem P((struct typestruct * type, uoffset_T offset));
FORWARD void autodesig P((struct typestruct * type, uoffset_T offset));
FORWARD bool_pt autonext P((bool_pt braced, bool_pt full));
FORWARD void autoequals P((void));
FORWARD void autoarray P((struct typestruct * type, uoffset_T offset,
			  bool_pt braced));
FORWARD struct typelist *autonextmember P((struct typestruct * stype,
					    struct typelist * tl,
					    uoffset_T * pmoffset));
FORWARD void autostruct P((struct typestruct * type, uoffset_T offset,
			   bool_pt braced));
FORWARD void autoscalar P((struct typestruct * type, uoffset_T offset));
FORWARD struct autoitem *newautoitem P((struct typestruct * type,
					 uoffset_T offset, uoffset_T size));
FORWARD struct nodestruct *autolhs P((struct symstruct * var,
				       struct typestruct * type,
				       uoffset_T offset));
FORWARD struct typestruct *blobtype P((uoffset_T size));
FORWARD struct symstruct *autoleaf P((struct symstruct * leaf));
FORWARD bool_pt litsafe P((struct autoitem * item, struct symstruct * dest));
FORWARD struct nodestruct *litlval P((struct nodestruct * dest,
				      struct typestruct * type,
				      uoffset_T offset));
FORWARD struct nodestruct *litstore P((struct nodestruct * dest,
				       uoffset_T size));
FORWARD void initarray P((struct typestruct * type));
FORWARD void inititem P((struct typestruct * type));
FORWARD void initstruct P((struct typestruct * type));
FORWARD void lbrace P((void));
FORWARD void multidecl P((char *sname));
FORWARD void need P((int charneeded));
FORWARD void rdeclarator P((void));
FORWARD bool_pt regdecl P((void));

PRIVATE struct typestruct *chainprefix(pretype, sufftype)
struct typestruct *pretype;
struct typestruct *sufftype;
{
	struct typestruct *type;

	if (pretype->nexttype != NULL) {
		sufftype = chainprefix(pretype->nexttype, sufftype);
		if (pretype->constructor == FUNCTION)
			return functype(sufftype, pretype->proto);
		if (pretype->constructor != ARRAY)
			type = prefix(pretype->constructor, pretype->typesize,
				      sufftype);
		else
			type = prefix(ARRAY,
				      pretype->typesize /
				      pretype->nexttype->typesize *
				      sufftype->typesize, sufftype);
		return pretype->volptr ? volatiletype(type) : type;
	}
	return sufftype;
}

PUBLIC void colon()
{
	if (sym != COLON)
		need(':');
	else
		nextsym();
}

/* isprotostart() - tell if a parameter list starts with a type: a
   prototype's, not an old-style list of names */

PRIVATE bool_pt isprotostart()
{
	switch (sym) {
	case TYPEDECL:
	case TYPEDEFNAME:
	case STRUCTDECL:
	case UNIONDECL:
	case ENUMDECL:
	case SIGNDECL:
	case UNSIGNDECL:
	case VOLATILEDECL:
	case REGDECL:
	case DIRECTDECL:
		return TRUE;
	default:
		return FALSE;
	}
}

/* decllist() - list of local declarations */
/* this does the non-terminal symbols declaration-list, type-declaration */
/* list and declaration */
/* the different cases are and ";" at the end are decided by idecllist() */

PUBLIC void decllist()
{
	while (declspec()) {
		if (gvarsc == NULLDECL)
			gvarsc = AUTODECL;
		idecllist();
	}
}

/* decl1() - one local declaration, the first clause of a for statement */

PUBLIC void decl1()
{
	if (declspec()) {
		if (gvarsc == NULLDECL)
			gvarsc = AUTODECL;
		idecllist();
	}
}

PRIVATE void declaf()
{
	uoffset_T asize;
	bool_t levelnew;
	struct proto *proto;
#ifdef TESTING_PROTOTYPES
	char ogvarname[NAMESIZE];
	sym_t ogvarsc;
	bool_t ogvardirect;
	bool_t ogvarvol;
	struct symstruct *ogvarsymptr;
	struct typestruct *ogvartype;
#endif

	if (sym == LPAREN) {	/* function */
		nextsym();
		if (argsallowed && level == GLBLEVEL) {
			newlevel();
			levelnew = TRUE;
		} else
			levelnew = FALSE;
		if (!levelnew && isprotostart()) {
			/* (C99) a prototype unproto left, as in a declaration
			   after a statement */
			proto = protolist();
			declaf();
			switch (gvartype->constructor) {
			case ARRAY:
				error("function returning array is illegal");
				break;
			case FUNCTION:
				error("function returning function is illegal");
				break;
			}
			gvartype = functype(gvartype, proto);
			return;
		}
#ifdef TESTING_PROTOTYPES
		strcpy(ogvarname, gvarname);
		ogvarsc = gvarsc;
		ogvardirect = gvardirect;
	ogvarvol = gvarvol;
		ogvarsymptr = gvarsymptr;
		ogvartype = gvartype;
		if (declspec()) {
			if (level == ARGLEVEL)
				outstr(gvarname);
			outbyte('(');
			do {
				declarator();
				dbtype(gvartype);
				outbyte(' ');
#if 0
				if (gvarname[0] != 0 && gsymptr != NULL
				    && gsymptr->level == level)
					error("repeated argument");
#endif
				outstr(gvarname);
				if (levelnew)
					addloc(gsname, gvartype);	/* adjust offsets later */
				if (sym != COMMA)
					break;
				outcomma();
				nextsym();
			}
			while (declspec());
			if (sym == STRUCELTOP) {
				/* ... should be lexed. */
				nextsym();
				if (sym == STRUCELTOP) {
					nextsym();
					if (sym == STRUCELTOP) {
						nextsym();
						outstr(" ...");
					}
				}
			}
			outbyte(')');
			if (level == ARGLEVEL)
				outnl();
		} else {
#endif /* TESTING_PROTOTYPES */
			while (sym == IDENT) {
				if (gsymptr != NULL && gsymptr->level == level)
					error("repeated argument");
				if (levelnew)
					addloc(gsname, itype);	/* adjust types and offsets later */
				nextsym();
				if (sym != COMMA)
					break;
				nextsym();
			}
#ifdef TESTING_PROTOTYPES
		}
		strcpy(gvarname, ogvarname);
		gvarsc = ogvarsc;
		gvardirect = ogvardirect;
	gvarvol = ogvarvol;
		gvarsymptr = ogvarsymptr;
		gvartype = ogvartype;
#endif /* TESTING_PROTOTYPES */
		rparen();
		proto = NULL;
		if (sym == IDENT && strcmp(gsname, "__proto") == 0)
			proto = declproto();
		declaf();
		switch (gvartype->constructor) {
		case ARRAY:
			error("function returning array is illegal");
			break;
		case FUNCTION:
			error("function returning function is illegal");
			break;
		}
		gvartype = functype(gvartype, proto);
	} else if (sym == LBRACKET) {
		nextsym();
		if (sym == RBRACKET)
			asize = 0;
		else
			asize = constexpression() & intmaskto;	/* FIXME: warn overflow */
		rbracket();
		declaf();
		if (gvartype->typesize == 0)
			switch (gvartype->constructor) {
			case FUNCTION:
				error("array of functions is illegal");
				break;
			case STRUCTU:
				error("undefined structure");
				break;
			default:	/* array */
				error("null dimension");
				gvartype->typesize = 1;
			}
		gvartype = prefix(ARRAY, asize * gvartype->typesize, gvartype);
		if (gvarvol)	/* (an array of volatile objects) */
			gvartype = volatiletype(gvartype);
	}
}

/* __proto(type name, ...): the parameters' types, which unproto writes
   after the () of a function declaration or the names of a heading that
   had a prototype; a parameter's array or function type is a pointer */
PRIVATE struct proto *declproto()
{
	nextsym();		/* (__proto) */
	lparen();
	return protolist();
}

/* protolist() - a prototype's parameters, after its "(", and the ")":
   __proto's, or (C99) a prototype unproto left (a declaration after a
   statement, or in a for) */

PRIVATE struct proto *protolist()
{
	char ogvarname[NAMESIZE];
	sym_t ogvarsc;
	bool_t ogvardirect;
	bool_t ogvarvol;
	struct symstruct *ogvarsymptr;
	struct typestruct *ogvartype;
	bool_t oargsallowed;
	struct typestruct *types[MAXPARAMS];
	int n = 0, i;
	bool_t varargs = FALSE;
	struct proto *proto;

	strcpy(ogvarname, gvarname);
	ogvarsc = gvarsc;
	ogvardirect = gvardirect;
	ogvarvol = gvarvol;
	ogvarsymptr = gvarsymptr;
	ogvartype = gvartype;
	oargsallowed = argsallowed;
	argsallowed = FALSE;
	while (sym != RPAREN) {
		if (sym == STRUCELTOP) {	/* ... */
			nextsym();
			nextsym();
			nextsym();
			varargs = TRUE;
			break;
		}
		if (!declspec()) {
			error("bad prototype");
			break;
		}
		declarator();
		if (gvartype->constructor == ARRAY)
			gvartype = gvartype->volptr ?
			    volatiletype(pointype(gvartype->nexttype)) :
			    pointype(gvartype->nexttype);
		else if (gvartype->constructor == FUNCTION)
			gvartype = pointype(gvartype);
		if (n < MAXPARAMS)
			types[n++] = gvartype;
		else
			limiterror("too many parameters in a prototype");
		if (sym != COMMA)
			break;
		nextsym();
	}
	rparen();
	if (n == 1 && types[0] == vtype)
		n = 0;		/* ((void): no parameters) */
	proto = qmalloc(sizeof(struct proto) +
			(n ? n - 1 : 0) * sizeof(struct typestruct *));
	proto->nparams = n;
	proto->varargs = varargs;
	for (i = 0; i < n; i++)
		proto->ptypes[i] = types[i];
	strcpy(gvarname, ogvarname);
	gvarsc = ogvarsc;
	gvardirect = ogvardirect;
	gvarvol = ogvarvol;
	gvarsymptr = ogvarsymptr;
	gvartype = ogvartype;
	argsallowed = oargsallowed;
	return proto;
}

PRIVATE void declarator()
{
	rdeclarator();
	if (gvartype->constructor == STRUCTU && gvartype->typesize == 0 &&
	    gvarsc != TYPEDEFDECL && gvarsc != EXTERNDECL)
		error("undefined structure");
}

PRIVATE void declarg()
{
	if (gvarsymptr->level != ARGLEVEL)
		error2error(gvarname, " not in argument list");
	else if (gvarsymptr->flags & INITIALIZED
		 && gvarsymptr->type != gvartype)
		multidecl(gvarname);
	else {
		gvarsymptr->flags = INITIALIZED;	/* flag otherwise unused for locals */
		if (gvartype->constructor & (ARRAY | POINTER)) {
			if (gvartype->volptr)
				gvartype = volatiletype(pointype(gvartype->nexttype));
			else
				gvartype = pointype(gvartype->nexttype);
		}
		gvarsymptr->type = gvartype;
		gvarsymptr->isvol = gvarvol;
		if (gvarsc == REGDECL && regdecl())
			regarg = TRUE;
	}
}

/*
enum-specifier =
	  "enum" [identifier] "{" enumerator {, enumerator} "}"
	| "enum" identifier.
enumerator =
	  identifier
	| identifier = constant-expression.
*/

PRIVATE struct typestruct *declenum()
{
	register struct symstruct *esymptr;
	register struct typestruct *enumtype;
	offset_T ordinal;

	nextsym();
	if (sym != IDENT && sym != TYPEDEFNAME)
		enumtype = addstruct("");
	else if ((esymptr = findstruct(gsname)) == NULL) {
		enumtype = addstruct(gsname);
		nextsym();
	} else {
		nextsym();
		enumtype = esymptr->type;
		if (sym != LBRACE)
			return enumtype;
		if (esymptr->level != level)
			enumtype = addstruct(esymptr->name.namea);
	}
	lbrace();
	if (enumtype->typesize != 0)
		multidecl(enumtype->tname);
	else {
		enumtype->typesize = itypesize;
		enumtype->alignmask = itype->alignmask;
	}
	if (sym != IDENT)
		error("empty enumerator list");
	ordinal = 0;
	while (sym == IDENT) {
		if ((esymptr = gsymptr) != NULL && esymptr->level == level)
			multidecl(gsname);
		else {
			(esymptr = addlorg(gsname, itype))->storage = CONSTANT;
			esymptr->indcount = 0;
		}
		nextsym();
		if (sym == ASSIGNOP) {
			nextsym();
			ordinal = constexpression() & intmaskto;	/* FIXME: warn ovflo */
			if (ordinal > maxintto)
				ordinal -= (maxuintto + 1);
		}
		if (esymptr->storage == CONSTANT)
			esymptr->offset.offv = ordinal++;
		if (sym != COMMA)
			break;
		nextsym();
	}
	rbrace();
	return enumtype;
}

/* declselt - get list of declarations for a structure/union member */

PRIVATE void declselt(structype, psoffset, ptypelist)
struct typestruct *structype;
offset_T *psoffset;
struct typelist **ptypelist;
{
	struct typestruct *basetype;
	value_t fieldwidth;
	value_t fwidth;
	offset_T offset;
	scalar_t scalar = 0;
	bool_t basevol;

	offset = *psoffset;
	declspec();
	if (gvarsc != NULLDECL)
		error("illegal type name");
	basetype = gvartype;
	basevol = gvarvol;
	while (sym != SEMICOLON && sym != EOFSYM) {
		gvartype = basetype;
		gvarvol = basevol;
		declarator();
		fieldwidth = -1;
		if (sym == COLON) {
			scalar = gvartype->scalar;
			if (!(scalar & ISCALAR))
				error("bitfield has non-integral type");
			nextsym();
			fwidth = constexpression();
			if (fwidth < 0)
				error("bitfield has negative width");
			else if (fwidth > INT32BITSTO)	/* XXX */
				error("bitfield is too wide");
			else
				fieldwidth = fwidth;
		}
		if (gvarname[0] == 0) {
			if (fieldwidth == 0)
				offset =
				    (offset +
				     ~gvartype->alignmask) & gvartype->
				    alignmask;
			else
				/* XXX - should really align to fieldwidth'th bit. */
				offset =
				    (offset +
				     ~gvartype->alignmask) & gvartype->
				    alignmask;
		} else {
			if (fieldwidth == 0)
				error("bitfield has zero width");
			else if (fieldwidth > 0 && scalar & ISCALAR) {
				if (fieldwidth <= CHBITSTO)	/* XXX! */
					gvartype = ctype;
				else if (fieldwidth <= INT32BITSTO)	/* XXX */
					gvartype = itype;
				else
					gvartype = ltype;
				if (scalar & UNSIGNED)
					gvartype = tounsigned(gvartype);
			}
			gvar2name[0] = structype->structkey[0];
			gvar2name[1] = structype->structkey[1];
			/* key provides unique name space */
			if (findlorg(gvar2name) != NULL)
				multidecl(gvarname);
			else {
				(gvarsymptr =
				 addlorg(gvar2name, gvartype))->storage =
		       NOSTORAGE;
				gvarsymptr->isvol = gvarvol;
				structype->alignmask &= gvartype->alignmask;
				offset = (gvarsymptr->offset.offi =
					  (offset +
					   ~gvartype->alignmask) & gvartype->
					  alignmask)
				    + gvartype->typesize;
				{
					register struct typelist *newtypelist;

					newtypelist =
					    qmalloc(sizeof *newtypelist);
#ifdef TS
					++ts_n_newtypelist;
					ts_s_newtypelist += sizeof *newtypelist;
#endif
					newtypelist->tlnext = NULL;
					newtypelist->tltype = gvartype;
					if (*ptypelist == NULL)
						structype->listtype =
						    newtypelist;
					else
						(*ptypelist)->tlnext =
						    newtypelist;
					*ptypelist = newtypelist;
				}
			}
		}
		if (sym != COMMA)
			break;
		nextsym();
	}
	semicolon();
	*psoffset = offset;
}

PRIVATE bool_pt declspec()
{
	unsigned nsc;
	unsigned nsigned;
	unsigned ntype;
	unsigned nunsigned;
	bool_t inlinespec = FALSE;

	gvarsc = NULLDECL;
	gvardirect = FALSE;
	gvarvol = FALSE;
	gvartype = itype;
	nsigned = nunsigned = ntype = nsc = 0;
	while (TRUE) {
		switch (sym) {
		case AUTODECL:
			++nsc;
			gvarsc = sym;
			nextsym();
			break;
		case ENUMDECL:
			++ntype;
			declenum();
			gvartype = itype;	/* kludge - ignore type of enum */
			break;
		case EXTERNDECL:
			++nsc;
			gvarsc = sym;
			nextsym();
			break;
		case REGDECL:
			++nsc;
			gvarsc = sym;
			nextsym();
			break;
		case STATICDECL:
			++nsc;
			gvarsc = sym;
			nextsym();
			break;
		case STRUCTDECL:
		case UNIONDECL:
			++ntype;
			gvartype = declsu();
			break;
		case TYPEDECL:
			if (ntype == 1) {
				/* allow short int and long int */
				if (gvartype == itype
				    && (gsymptr->type == stype
					|| gsymptr->type == ltype))
					ntype = 0;

				/* Allow long double and long float */
				if (gvartype == ltype
				    && (gsymptr->type == fltype
					|| gsymptr->type == dtype)) {
					gvartype = dtype;
					nextsym();
					break;
				}

				/* allow int short and int long, blech */
				if (gsymptr->type == itype
				    && (gvartype == stype || gvartype == ltype))
				{
					nextsym();
					break;
				}
			}
			++ntype;
			gvartype = gsymptr->type;
			nextsym();
			break;
		case TYPEDEFDECL:
			++nsc;
			gvarsc = sym;
			nextsym();
			break;
		case DIRECTDECL:
			gvardirect = TRUE;
			nextsym();
			break;
		case VOLATILEDECL:
			gvarvol = TRUE;
			nextsym();
			break;
		case INLINEDECL:	/* (accepted, and ignored) */
			inlinespec = TRUE;
			nextsym();
			break;
		case TYPEDEFNAME:
			if (ntype != 0)
				goto break2;
			++ntype;
			gvartype = gsymptr->type;
			if (gsymptr->isvol)	/* (a volatile type's name) */
				gvarvol = TRUE;
			nextsym();
			break;
		case SIGNDECL:
			++nsigned;
			nextsym();
			break;
		case UNSIGNDECL:
			++nunsigned;
			nextsym();
			break;
		case ASMSYM:
			nextsym();
			doasm();
			break;
		default:
			goto break2;
		}
	}
break2:
	if (nsigned > 0) {
		if (ntype == 0) {
			gvartype = itype;
			ntype = 1;
		}
		gvartype = tosigned(gvartype);
		if (nsigned > 1 || nunsigned > 0)
			ntype = 2;
	}
	if (nunsigned > 0) {
		if (ntype == 0) {
			gvartype = uitype;
			ntype = 1;
		}
		gvartype = tounsigned(gvartype);
		if (nunsigned > 1 || nsigned > 0)
			ntype = 2;
	}
	if (nsc > 0) {
		if (ntype == 0)
			ntype = 1;
		if (nsc > 1)
			error("multiple storage classes in declaration");
	}
	if ((gvardirect || inlinespec || gvarvol) && ntype == 0)
		ntype = 1;
	if (ntype > 1)
		error("multiple types in declaration");
	return nsc > 0 || ntype > 0;
}

/* declsu - get structure or union name and/or declaration, return type */

PRIVATE struct typestruct *declsu()
{
	sym_t ogvarsc;
	bool_t ogvardirect;
	bool_t ogvarvol;
	offset_T soffset;
	offset_T struclength;
	sym_t susym;
	struct typelist *typelist;
	struct typestruct *structype;

	susym = sym;
	nextsym();
	if (sym != IDENT && sym != TYPEDEFNAME)
		structype = addstruct("");
	else if ((gvarsymptr = findstruct(gsname)) == NULL) {
		structype = addstruct(gsname);
		nextsym();
	} else {
		nextsym();
		if (sym == LBRACE && gvarsymptr->level != level)
			structype = addstruct(gvarsymptr->name.namea);
		else
			structype = gvarsymptr->type;
	}
	if (sym != LBRACE)
		return structype;
	if (structype->typesize != 0)
		multidecl(structype->tname);
	nextsym();
	ogvarsc = gvarsc;
	ogvardirect = gvardirect;
	ogvarvol = gvarvol;
	struclength = soffset = 0;
	typelist = NULL;
	while (sym != RBRACE && sym != EOFSYM) {
		declselt(structype, &soffset, &typelist);
		if (susym == STRUCTDECL)
			struclength = soffset;
		else {
			if (struclength < soffset)
				struclength = soffset;
			soffset = 0;
		}
	}
	structype->typesize = (struclength + ~structype->alignmask) &
	    structype->alignmask;
	structype->isunion = susym == UNIONDECL;
	rbrace();
	gvarsc = ogvarsc;
	gvardirect = ogvardirect;
	gvarvol = ogvarvol;
	return structype;
}

/* declfunc() - function name and parameter list */

PRIVATE void declfunc()
{
	offset_T argsp;
	uoffset_T argsize;
	struct symstruct *symptr;
	int main_flag = 0;

	strcpy(funcname, gvarname);
	if (strcmp(funcname, "main") != 0)
		main_flag = -1;
	if (gvarsymptr == NULL)
		gvarsymptr = addglb(gvarname, gvartype);
	else if (gvarsymptr->flags & INITIALIZED)
		multidecl(gvarname);	/* full declare */
	else if (gvarsymptr->type != gvartype) {
		/* (a prototype and an old-style heading are compatible:
		   keep the prototype) */
		struct typestruct *merged;

		if ((merged = funcmerge(gvarsymptr->type, gvartype)) == NULL)
			multidecl(gvarname);	/* different type */
		else
			gvarsymptr->type = merged;
	}
	gvarsymptr->flags = INITIALIZED;	/* show full declare */
	cseg();
	if (gvarsc == STATICDECL)
		private(gvarname);	/* don't need to put STATIC in flags */
	else
		public(gvarname);
	callee1mask = calleemask;
#ifdef FRAMEPOINTER
	frame1list = framelist;
#endif
	func1saveregsize = funcsaveregsize;
#if 0
	if ((returntype = gvartype->nexttype)->scalar & RSCALAR)
#else
	if ((returntype = gvartype->nexttype)->scalar & DOUBLE)
#endif
	{
		callee1mask &= ~doublreturnregs;
#ifdef FRAMEPOINTER
		frame1list &= ~doublreturnregs;
#endif
		func1saveregsize = funcdsaveregsize;
	}

	arg1size =		/* would already be 0 unless last function empty */
#ifdef FRAMEPOINTER
	    framep = stackarg =
#endif
	    reguse = 0;		/* would already be 0 unless last f had reg vars */
	decllist();
	argsp = returnadrsize;
	if (returntype->constructor & STRUCTU)
		argsp += ptypesize;
	softsp = -func1saveregsize;
	for (symptr = &locsyms[0];
	     symptr < locptr && symptr->flags != STRUCTNAME &&
	     *symptr->name.namea >= 'A'; symptr = (struct symstruct *)
	     align(&symptr->name.namea[strlen(symptr->name.namea) + 1])) {
		if (main_flag >= 0)
			main_flag++;
		/* convert arg sizes to offsets */
		if (symptr->type == fltype)
			symptr->type = dtype;
		argsize = symptr->type->typesize;
#ifdef FRAMEPOINTER
		if (!arg1inreg || symptr != &locsyms[0]
		    || symptr->flags != REGVAR)
			stackarg = TRUE;
#endif
		if (arg1inreg && symptr == &locsyms[0]
		    && symptr->flags != REGVAR
		    && !(symptr->type->scalar & DOUBLE)
		    && !(symptr->type->constructor & STRUCTU)) {
			if ((arg1size = argsize) < itypesize)
				arg1size = itypesize;
			argsp = softsp -= arg1size;
		}
#if INT_BIG_ENDIAN
		if (argsize < itypesize &&	/* (a char, promoted; a 1-byte
						   structure is pushed as it is) */
		    !(symptr->type->constructor & STRUCTU))
			argsp += itypesize - argsize;
		symptr->offset.offi = argsp;
		argsp += argsize;
#else
		symptr->offset.offi = argsp;
		if (argsize > itypesize)
			argsp += argsize;
		else
			argsp += itypesize;
#endif
		if (arg1inreg && symptr == &locsyms[0]
		    && !(symptr->type->scalar & DOUBLE)
		    && !(symptr->type->constructor & STRUCTU)) {
			argsp = returnadrsize;	/* skip return adr after 1st arg */
			if (returntype->constructor & STRUCTU)
				argsp += ptypesize;	/* and the result's address */
		}
	}
	lbrace();
	compound();
	clearfunclabels();
}

/* idecllist() - list of init-declarations with a given base type */
/* this does the non-terminal symbols list( init-declarator ) ";" */
/* and list( type-declaration ) ";" */
/* and complete declarations of functions */

PRIVATE void idecllist()
{
	struct typestruct *basetype;
	struct typestruct *inittype;
	scopelev_t levelmark;
	uoffset_T newoffset;
	bool_t basevol;

	argsallowed = level == GLBLEVEL;
	levelmark = level;
	basetype = gvartype;
	basevol = gvarvol;
	while (sym != SEMICOLON) {
		gvartype = basetype;
		gvarvol = basevol;
		declarator();
		if (gvarname[0] == 0)
			needvarname();
		if (gvartype->constructor == FUNCTION) {
			if (sym != COMMA && sym != SEMICOLON) {
				if (level == ARGLEVEL && gvarsc != TYPEDEFDECL)
					declfunc();
				else
					error("illegal non-external function");
				if (level != levelmark) {
					oldlevel();
					locptr = &locsyms[0];
				}
				argsallowed = FALSE;
				return;
			}
		}
		if (level != levelmark) {
			oldlevel();
			locptr = &locsyms[0];
		}
		argsallowed = FALSE;
		if (level == ARGLEVEL) {
			if (gvarsymptr == NULL)
				gvarsymptr = addglb(gvarname, gvartype);	/* error soon */
			declarg();
		} else if (gvarsymptr != NULL && (gvarsymptr->level == level ||
						  gvartype->constructor ==
						  FUNCTION
						  || (gvarsc == EXTERNDECL
						      && gvarsymptr->level ==
						      GLBLEVEL))) {
			if (gvarsymptr->level != GLBLEVEL
			    || gvarsymptr->flags == KEYWORD)
				multidecl(gvarname);
			else if (gvarsymptr->type != gvartype &&
				 funcmerge(gvarsymptr->type, gvartype)
				 != NULL)
				gvarsymptr->type =
				    funcmerge(gvarsymptr->type, gvartype);
			else if (gvarsymptr->type != gvartype) {
				if (gvartype->constructor != ARRAY ||
				    gvarsymptr->type->constructor != ARRAY ||
				    gvartype->nexttype !=
				    gvarsymptr->type->nexttype
				    || (gvartype->typesize != 0
					&& gvarsymptr->type->typesize != 0))
					multidecl(gvarname);
				else if (gvartype->typesize != 0)
					gvarsymptr->type = gvartype;
			}
			if (gvarsc == NULLDECL)
				gvarsymptr->flags &= ~EXTERNAL;
			if (gvartype->constructor != FUNCTION
			    && !gvardirect != !(gvarsymptr->flags & DIRECTPAGE))
				error2error(gvarname,
				    " is __direct in only some of its declarations");
		} else if (level == GLBLEVEL
			   || gvartype->constructor == FUNCTION
			   || gvarsc == EXTERNDECL) {
			gvarsymptr = addglb(gvarname, gvartype);
			if (gvardirect && gvartype->constructor != FUNCTION
			    && gvarsc != TYPEDEFDECL)
				gvarsymptr->flags |= DIRECTPAGE;
			if (gvarsc == EXTERNDECL)
				gvarsymptr->flags |= EXTERNAL;
		} else {
			gvarsymptr = addloc(gvarname, gvartype);
			if ((gvarsc != REGDECL || !regdecl()) &&
			    gvartype->constructor != FUNCTION
			    && gvarsc != STATICDECL && gvarsc != TYPEDEFDECL)
				gvarsymptr->offset.offi = softsp =
				    (softsp & gvartype->alignmask) -
				    gvartype->typesize;
		}
		if (level != ARGLEVEL && gvarsymptr != NULL && gvarvol)
			gvarsymptr->isvol = TRUE;	/* (each access kept) */
		/* __direct: a variable, global or static */
		if (gvardirect) {
			if (gvartype->constructor == FUNCTION)
				error2error(gvarname, ": a function can't be __direct");
			else if (gvarsc == TYPEDEFDECL)
				error("a typedef can't be __direct");
			else if (gvarsymptr->level != GLBLEVEL
				 && gvarsc != STATICDECL && gvarsc != EXTERNDECL)
				error2error(gvarname,
				    ": __direct needs static or extern here");
		}
		if (gvarsc == STATICDECL) {
			gvarsymptr->flags &= ~EXTERNAL;
			gvarsymptr->flags |= STATIC;
			if (gvarsymptr->level != GLBLEVEL) {
				if (gvardirect)
					gvarsymptr->flags |= DIRECTPAGE;
				gvarsymptr->storage = GLOBAL;
				gvarsymptr->offset.offlabel = getlabel();
				/* must leave gvarsymptr->name.label alone */
				/* since name is required for findlorg() */
				/* label is activated by expression() */
			}
		}
		if (gvarsc == TYPEDEFDECL) {
			gvarsymptr->flags = KEYWORD;
			gvarsymptr->offset.offsym = TYPEDEFNAME;
		}
		if (sym == ASSIGNOP) {
			if (gvarsymptr->flags & INITIALIZED)
				multidecl(gvarname);
			nextsym();
			if (level == GLBLEVEL || gvarsc == STATICDECL) {
#ifndef DIRECTPAGE
				dseg();
#else
				if (gvarsymptr->flags & DIRECTPAGE)
					dpseg();
				else
					dseg();
#endif
				if ((inittype = gvartype)->constructor == ARRAY)
					inittype = inittype->nexttype;
				newoffset = (dataoffset + ~inittype->alignmask)
				    & inittype->alignmask;
				defnulls(newoffset - dataoffset);
				dataoffset = newoffset;
				if (gvarsc == STATICDECL) {
					if (level == GLBLEVEL)
						private(gvarname);
					else
						outnlabel(gvarsymptr->offset.
							  offlabel);
				} else
					public(gvarname);
				initlistflag = TRUE;
				if (sym != LBRACE)
					initlistflag = FALSE;
				++inlitstatic;
				if (gvartype->constructor & (ARRAY | STRUCTU))
					staticinit();
				else
					inititem(gvartype);
				--inlitstatic;
				dataoffset += (gvarsymptr->type =
					       gvartype)->typesize;
				flushlits();	/* (compound literals in it) */
				if (gvarsymptr->level == GLBLEVEL)
					gvarsymptr->flags |= INITIALIZED;
				if (level != GLBLEVEL)
					cseg();
			} else {
				if (gvarsc == EXTERNDECL)
					error
					    ("initialization of externs is illegal");
				if (gvartype->constructor == ARRAY ||
				    sym == LBRACE) {
					autoinit();
					gvartype = gvarsymptr->type;
				} else
				switch (gvartype->constructor) {
				case FUNCTION:
					error
					    ("initialization of functions is illegal");
					break;
				default:
					initexpression(gvartype);
					break;
				}
			}
		} else if (level != GLBLEVEL && gvarsc == STATICDECL &&
			   gvartype->constructor != FUNCTION) {
#ifndef DIRECTPAGE
			bssseg();
#else
			if (gvarsymptr->flags & DIRECTPAGE)
				dpseg();
			else
				dseg();
#endif
			lcommlab(gvarsymptr->offset.offlabel);
			outnhex(gvartype->typesize);
			cseg();
		}
		if (sym != COMMA)
			break;
		nextsym();
	}
	semicolon();
	argsallowed = FALSE;
}

/* ----------------------------------------------------------------------------
	Initializers in braces (and strings for char arrays) of automatic
	aggregates, static ones, and compound literals: the items are read
	first, each with its place in the object (C99's designators,
	[index] and .member, choose it; a later item overrides an earlier
	one), so that an array of unknown size has one, and then:
	- an automatic variable's: each is assigned, and the bytes no item
	  gives are cleared; or, when every item is a constant and it makes
	  less code, the whole image goes with the strings and is copied;
	- a static one's: its data are defined in order;
	- a compound literal's: an expression that does the same as an
	  automatic variable's, its value the (unnamed) object.
---------------------------------------------------------------------------- */

struct autoitem {
	struct autoitem *next;
	struct typestruct *type;	/* a scalar's (a structure's for an
					   expression), or the array's for a
					   string */
	uoffset_T offset;	/* in the object */
	uoffset_T size;		/* bytes */
	struct nodestruct *exp;	/* the value, or NULL if it is in leaf */
	struct symstruct leaf;	/* a leaf (constant, variable, string) */
	char *string;		/* a string's bytes (size of them) */
	bool_t done;		/* stored already (as.var) */
	bool_t zero;		/* a part in braces, or a string's array:
				   it overrides earlier items for the whole
				   part, the rest of it zeros (C99 6.7.8) */
};

struct autostate {
	struct autoitem *first;	/* the items read */
	struct autoitem **last;
	struct typestruct *type;	/* the object's (an array's size set) */
	bool_t listflag;	/* the initializer is in braces */
	bool_t desigpending;	/* a designator after a consumed comma */
	struct nodestruct *pendexp;	/* an item read, which wasn't a
					   structure's value: the first
					   scalar's of that structure */
	struct nodestruct *pendetmark;	/* (the tree's marks before it) */
	struct symstruct *pendexprmark;
	struct symstruct *var;	/* an automatic variable whose place is
				   known: an item that isn't a leaf is
				   stored as it is read, so that a long
				   list needn't fit in the tree */
};

PRIVATE struct autostate as;

PRIVATE bool_pt isdesig()
{
	return sym == LBRACKET || sym == STRUCELTOP;
}

/* read an initializer for an object of the given type, into as */

PRIVATE void autoread(type, var)
struct typestruct *type;
struct symstruct *var;
{
	as.var = var;
	as.first = NULL;
	as.last = &as.first;
	as.type = type;
	as.listflag = sym == LBRACE;
	as.desigpending = FALSE;
	as.pendexp = NULL;
	if (!as.listflag && type->constructor & ARRAY && sym != STRINGCONST)
		/* (an expression would be taken for the first element) */
		error("an array's initializer must be in braces, or a string");
	autoitem(type, (uoffset_T) 0);
}

/* owners[i] is the (last) item that gives byte i of the object */

PRIVATE struct autoitem **autoowners(size)
uoffset_T size;
{
	struct autoitem **owners;
	struct autoitem *item;
	uoffset_T i;

	owners = ourmalloc((size + 1) * sizeof *owners);
	for (i = 0; i <= size; i++)
		owners[i] = NULL;
	for (item = as.first; item != NULL; item = item->next)
		for (i = 0; i < item->size && item->offset + i < size; i++)
			owners[item->offset + i] = item->zero ? NULL : item;
	return owners;
}

/* how many of an item's bytes it still gives (0 if overridden); a scalar
   overridden in part is an error */

PRIVATE uoffset_T autoowned(item, owners)
struct autoitem *item;
struct autoitem **owners;
{
	uoffset_T i;
	uoffset_T n;

	for (i = n = 0; i < item->size; i++)
		if (owners[item->offset + i] == item)
			++n;
	if (n != 0 && n != item->size && item->string == NULL) {
		error("initializer overrides part of another");
		return 0;
	}
	return n;
}

/* a constant item's bytes */

PRIVATE void autobytes(item, bytes)
struct autoitem *item;
unsigned char *bytes;
{
	uoffset_T i;

	if (item->string != NULL)
		memcpy(bytes, item->string, item->size);
	else if (item->type->scalar & RSCALAR) {
		unsigned short w[4];
		int n;

		n = item->type->scalar & FLOAT ? 2 : 4;
		fltwords(*item->leaf.offset.offd, n == 2, w);
		for (i = 0; i < (uoffset_T) n; i++) {
			bytes[2 * i] = w[i] >> 8;
			bytes[2 * i + 1] = w[i];
		}
	} else
		for (i = 0; i < item->size; i++)
			bytes[i] = (unsigned char)
			    ((uvalue_t) item->leaf.offset.offv >>
			     (8 * (item->size - 1 - i)));
}

/* the image of the object, of its constant items, zeros elsewhere */

PRIVATE unsigned char *autoimage(size, owners)
uoffset_T size;
struct autoitem **owners;
{
	unsigned char *image;
	unsigned char bytes[8];
	struct autoitem *item;
	uoffset_T i;

	image = ourmalloc(size + 1);
	memset(image, 0, size + 1);
	for (item = as.first; item != NULL; item = item->next) {
		if (item->done || item->exp != NULL || (item->string == NULL &&
		    item->leaf.storage != CONSTANT))
			continue;
		if (item->string != NULL) {
			for (i = 0; i < item->size; i++)
				if (owners[item->offset + i] == item)
					image[item->offset + i] =
					    item->string[i];
		} else if (autoowned(item, owners) != 0) {
			autobytes(item, bytes);
			memcpy(image + item->offset, bytes, item->size);
		}
	}
	return image;
}

PRIVATE void autofree(owners)
struct autoitem **owners;
{
	struct autoitem *item;
	struct autoitem *next;

	ourfree(owners);
	for (item = as.first; item != NULL; item = next) {
		next = item->next;
		if (item->string != NULL)
			ourfree(item->string);
		ourfree(item);
	}
	as.first = NULL;
}

/* the item's value (a string's bytes from start, as many as btype has) */

PRIVATE struct nodestruct *autovalue(item, start, btype)
struct autoitem *item;
uoffset_T start;
struct typestruct *btype;
{
	struct symstruct *symptr;
	char *stop;

	if (item->string != NULL) {
		/* a string constant whose first n bytes are these */
		symptr = constsym((value_t) 0);
		symptr->storage = GLOBAL;
		symptr->flags = LABELLED | STRING;
		stop = item->string + item->size;
		if (item->string[item->size - 1] == 0)
			--stop;
		symptr->name.label = defstr(item->string, stop, FALSE);
		symptr->indcount = 1;
		symptr->offset.offi = (offset_T) start;
		symptr->type = btype;
		return leafnode(symptr);
	}
	if (item->exp != NULL)
		return item->exp;
	return leafnode(autoleaf(&item->leaf));
}

/* the assignments of the items that aren't constants (all of them, if
   all is TRUE), combined with COMMAOP if comma, else made into code */

PRIVATE struct nodestruct *autoassign(var, owners, all, comma)
struct symstruct *var;
struct autoitem **owners;
bool_pt all;
bool_pt comma;
{
	struct autoitem *item;
	struct nodestruct *exp;
	struct nodestruct *list;
	struct typestruct *type;
	uoffset_T i;
	uoffset_T j;
	struct nodestruct *etmark = etptr;
	struct symstruct *exprmark = exprptr;

	list = NULL;
	for (item = as.first; item != NULL; item = item->next) {
		if (!all && item->exp == NULL && (item->string != NULL ||
		    item->leaf.storage == CONSTANT))
			continue;
		if (item->done || autoowned(item, owners) == 0)
			continue;
		for (i = 0; i < item->size; i = j) {
			for (j = i; j < item->size &&
			     (owners[item->offset + j] == item) ==
			     (owners[item->offset + i] == item); j++)
				;
			if (owners[item->offset + i] != item)
				continue;
			type = item->string != NULL ? blobtype(j - i) :
			    item->type;
			exp = node(ASSIGNOP,
				   autolhs(var, type, item->offset + i),
				   autovalue(item, i, type));
			if (!comma) {
				makeleaf(exp);
				etptr = etmark;
				exprptr = exprmark;
			} else if (list == NULL)
				list = exp;
			else
				list = node(COMMAOP, list, exp);
		}
	}
	return list;
}

/* an automatic variable's initializer in braces, or a string */

PRIVATE void autoinit()
{
	struct symstruct *var;
	struct nodestruct *etmark;
	struct symstruct *exprmark;
	struct autoitem *item;
	struct autoitem **owners;
	struct symstruct *symptr;
	struct typestruct *type;
	unsigned char *image;
	uoffset_T size;
	uoffset_T i;
	uoffset_T j;
	uoffset_T n;
	uoffset_T elemcost;
	uoffset_T imagecost;
	bool_t allconst;

	var = gvarsymptr;
	type = gvartype;
	if (!(type->constructor & (ARRAY | STRUCTU))) {
		/* a scalar in braces */
		nextsym();
		initexpression(type);
		if (sym == COMMA)
			nextsym();
		rbrace();
		return;
	}
	if (var->storage != LOCAL) {	/* (a register variable) */
		error("initializer too complicated");
		return;
	}
	etmark = etptr;
	exprmark = exprptr;
	if (type->typesize != 0)
		reslocals();	/* (its place known: items can be stored as
				   they are read) */
	autoread(type, type->typesize != 0 ? var : (struct symstruct *) NULL);
	if (as.type != type) {	/* an array's size, from its items */
		var->type = gvartype = type = as.type;
		var->offset.offi = softsp =
		    (softsp & type->alignmask) - type->typesize;
	}
	reslocals();
	size = type->typesize;
	owners = autoowners(size);

	/* what each way costs */
	allconst = TRUE;
	elemcost = 0;
	for (item = as.first; item != NULL; item = item->next) {
		if ((n = autoowned(item, owners)) == 0)
			continue;
		if (item->string != NULL)
			elemcost += n <= 16 ? (n + 1) / 2 * 5 : 14;
		else if (item->done || item->exp != NULL ||
			 item->leaf.storage != CONSTANT)
			allconst = FALSE;
		else
			elemcost += n <= 2 ? 5 : 5 * n / 2;
	}
	for (i = 0; i < size; i = j) {
		for (j = i; j < size && (owners[j] == NULL) ==
		     (owners[i] == NULL); j++)
			;
		if (owners[i] == NULL)
			elemcost += j - i <= 8 ? 2 + (j - i + 1) / 2 * 2 : 13;
	}
	imagecost = size + (size <= 16 ? (size + 1) / 2 * 5 : 14);

	if (allconst && imagecost < elemcost) {
		image = autoimage(size, owners);
		symptr = constsym((value_t) 0);
		symptr->storage = GLOBAL;
		symptr->flags = LABELLED | STRING;
		symptr->indcount = 1;
		symptr->name.label = defimage(image, size);
		symptr->type = blobtype(size);
		makeleaf(node(ASSIGNOP, autolhs(var, symptr->type, 0),
			      leafnode(symptr)));
		ourfree(image);
	} else {
		autoassign(var, owners, TRUE, FALSE);
		for (i = 0; i < size; i = j) {
			for (j = i; j < size && (owners[j] == NULL) ==
			     (owners[i] == NULL); j++)
				;
			if (owners[i] != NULL)
				continue;
			if (j - i > 8)
				clearstack(var->offset.offi + (offset_T) i,
					   j - i);
			else
				for (n = i; n < j; n += 2)
					makeleaf(node(ASSIGNOP,
					    autolhs(var, n + 1 < j ? itype : ctype, n),
					    leafnode(constsym((value_t) 0))));
		}
	}
	autofree(owners);
	etptr = etmark;
	exprptr = exprmark;
}

/* a static variable's initializer in braces, or a string: its data */

PRIVATE void staticinit()
{
	struct nodestruct *etmark;
	struct symstruct *exprmark;

	etmark = etptr;
	exprmark = exprptr;
	autoread(gvartype, (struct symstruct *) NULL);
	gvartype = as.type;
	staticdata(gvartype->typesize);
	etptr = etmark;
	exprptr = exprmark;
}

/* the data of the items read (as), for an object of the given size */

PRIVATE void staticdata(size)
uoffset_T size;
{
	struct autoitem *item;
	struct autoitem **owners;
	uoffset_T i;
	uoffset_T j;

	owners = autoowners(size);
	for (i = 0; i < size; i = j) {
		item = owners[i];
		for (j = i + 1; j < size && owners[j] == item; j++)
			;
		if (item == NULL)
			defnulls(j - i);
		else if (item->string != NULL)
			defchars(item->string + (i - item->offset),
				 item->string + (j - item->offset));
		else if (autoowned(item, owners) != 0) {
			struct nodestruct *etmark2 = etptr;
			struct symstruct *exprmark2 = exprptr;

			if (item->type->constructor & STRUCTU)
				error("initializer too complicated");
			else
				definit(item->type,
					autovalue(item, 0, (struct typestruct *) NULL));
			etptr = etmark2;
			exprptr = exprmark2;
			j = i + item->size;
		}
	}
	autofree(owners);
}

/* compound literals outside a function's code, or in a static
   initializer: static objects, whose data are defined after the
   declaration's (flushlits()) */

struct pendlit {
	struct pendlit *next;
	label_no label;
	struct typestruct *type;
	struct autoitem *items;
};

PRIVATE struct pendlit *pendlits;

PRIVATE void flushlits()
{
	struct autostate oas;
	struct pendlit *pl;
	uoffset_T newoffset;

	oas = as;
	while ((pl = pendlits) != NULL) {
		pendlits = pl->next;
		dseg();
		newoffset = (dataoffset + ~pl->type->alignmask) &
		    pl->type->alignmask;
		defnulls(newoffset - dataoffset);
		dataoffset = newoffset;
		outnlabel(pl->label);
		as.first = pl->items;	/* (those of a literal in it, too, are
					   put in pendlits) */
		staticdata(pl->type->typesize);
		dataoffset += pl->type->typesize;
		ourfree(pl);
	}
	as = oas;
}

/* a compound literal, (type){ ... }, having seen the "{" */

PUBLIC struct nodestruct *compoundlit(type, dest)
struct typestruct *type;
struct nodestruct *dest;
{
	struct autostate oas;
	struct autoitem **owners;
	struct nodestruct *exp;
	struct nodestruct *init;
	struct nodestruct *value;
	struct symstruct *symptr;
	struct symstruct *var;
	unsigned char *image;
	uoffset_T size;
	uoffset_T i;
	static unsigned count;
	char name[16];

	oas = as;
	autoread(type, (struct symstruct *) NULL);
	type = as.type;
	size = type->typesize;
	/* the whole right side of dest = : stored straight into dest, if
	   that is the same as making the object and copying it */
	if (dest != NULL && dest->nodetype == type && !insizeof &&
	    level != GLBLEVEL && !inlitstatic &&
	    (sym == SEMICOLON || sym == COMMA || sym == RPAREN ||
	     sym == RBRACKET || sym == COLON) &&
	    (value = litstore(dest, size)) != NULL) {
		autofree(autoowners(size));	/* (the items) */
		as = oas;
		litassigned = TRUE;
		return value;
	}
	if (insizeof) {
		autofree(autoowners(size));
		as = oas;
		/* (an object, for its type: sizeof &(type){ ... } too) */
		symptr = constsym((value_t) 0);
		symptr->storage = GLOBAL;
		symptr->type = type;
		symptr->indcount = type->constructor & ARRAY ? 0 : 1;
		value = leafnode(symptr);
		if (!(type->constructor & ARRAY))
			value->flags = LVALUE;
		return value;
	}
	if (level == GLBLEVEL || inlitstatic) {
		/* a static object (whose items are constants, or addresses) */
		struct pendlit *pl;

		pl = ourmalloc(sizeof *pl);
		pl->label = getlabel();
		pl->type = type;
		pl->items = as.first;	/* (kept, for flushlits()) */
		pl->next = pendlits;
		pendlits = pl;
		as = oas;
		symptr = constsym((value_t) 0);
		symptr->storage = GLOBAL;
		symptr->flags = LABELLED;	/* (as a static local) */
		symptr->name.label = pl->label;
		symptr->type = type;
		symptr->indcount = type->constructor & ARRAY ? 0 : 1;
		value = leafnode(symptr);
		if (!(type->constructor & ARRAY))
			value->flags = LVALUE;
		return value;
	}

	/* the object, as a local variable of the block (its name unusable) */
	++count;
	name[0] = '(';	/* "(lit" and the count in hexadecimal */
	strcpy(name + 1, "lit");
	for (i = 0; i < 4; i++)
		name[4 + i] = "0123456789abcdef"[(count >> (12 - 4 * i)) & 15];
	name[8] = ')';
	name[9] = 0;
	/* (not in the symbol table: nothing names it, and a loop gives
	   back the table's space for what its header and body added
	   without taking it out of the hash chains) */
	var = qmalloc(sizeof *var + strlen(name));
	addsym(name, type, var);
	var->storage = LOCAL;
	var->level = level;
	var->prev = NULL;
	var->offset.offi = softsp = (softsp & type->alignmask) - size;
	reslocals();

	/* an image of its constants and zeros, copied, then the rest */
	owners = autoowners(size);
	init = NULL;
	for (i = 0; i < size; i++)
		if (owners[i] == NULL || (owners[i]->exp == NULL &&
		    (owners[i]->string != NULL ||
		     owners[i]->leaf.storage == CONSTANT)))
			break;
	if (i < size) {
		image = autoimage(size, owners);
		symptr = constsym((value_t) 0);
		symptr->storage = GLOBAL;
		symptr->flags = LABELLED | STRING;
		symptr->indcount = 1;
		symptr->name.label = defimage(image, size);
		symptr->type = blobtype(size);
		init = node(ASSIGNOP, autolhs(var, symptr->type, 0),
			    leafnode(symptr));
		ourfree(image);
	}
	if ((exp = autoassign(var, owners, FALSE, TRUE)) != NULL)
		init = init == NULL ? exp : node(COMMAOP, init, exp);
	autofree(owners);
	as = oas;

	symptr = exprsym(var);
	value = leafnode(symptr);
	if (!(type->constructor & ARRAY))
		value->flags = LVALUE;
	if (init != NULL) {
		value = node(COMMAOP, init, value);
		if (!(type->constructor & ARRAY))
			value->flags |= LVALUE;
	}
	return value;
}

/* an item that reads no memory a store into dest (a leaf) can change:
   a constant, a string, a register variable, or a local whose address
   hasn't been taken that isn't dest (and not in a loop: inloop()) */

PRIVATE bool_pt litsafe(item, dest)
struct autoitem *item;
struct symstruct *dest;
{
	struct symstruct *local;

	if (item->string != NULL)
		return TRUE;
	if (item->exp != NULL)
		return FALSE;
	if (item->leaf.storage == CONSTANT ||
	    (item->leaf.flags == REGVAR && item->leaf.indcount == 0))
		return TRUE;	/* (a register's own value, not through it) */
	/* (in a loop, an address taken later in it is taken before the
	   next time round: no local is known to be safe) */
	return !inloop() && item->leaf.indcount == 1 && !item->leaf.isvol &&
	    !(item->leaf.type->constructor & (ARRAY | STRUCTU)) &&
	    (local = localof(&item->leaf)) != NULL && !local->addressed &&
	    !(local->type->constructor & ARRAY) &&	/* (it decays) */
	    local != localof(dest);
}

/* dest (a leaf, an lvalue) as an lvalue of the given type, at offset */

PRIVATE struct nodestruct *litlval(dest, type, offset)
struct nodestruct *dest;
struct typestruct *type;
uoffset_T offset;
{
	struct symstruct *symptr;
	struct nodestruct *exp;

	symptr = dest->left.symptr;
	if (symptr->indcount == 1 && symptr->level != OFFKLUDGELEVEL) {
		/* (a variable) */
		symptr = autoleaf(symptr);
		symptr->type = type;
		symptr->offset.offi += (offset_T) offset;
		exp = leafnode(symptr);
		exp->flags = LVALUE;
		return exp;
	}
	/* (through a pointer: *(type *)((char *)&dest + offset)) */
	exp = leafnode(autoleaf(symptr));
	exp->flags = LVALUE;
	exp = castnode(pointype(ctype), node(ADDRESSOP, exp, NULLNODE));
	if (offset != 0)
		exp = node(ADDOP, exp, leafnode(constsym((value_t) offset)));
	exp = node(INDIRECTOP, castnode(pointype(type), exp), NULLNODE);
	exp->flags |= LVALUE;
	return exp;
}

/* a compound literal's items (as) stored straight into dest (a leaf),
   as an expression whose value is dest; or NULL, if that could differ
   from copying the literal (more than one item that reads memory a
   store into dest could change: that one is stored first), or would
   make more code */

PRIVATE struct nodestruct *litstore(dest, size)
struct nodestruct *dest;
uoffset_T size;
{
	struct autoitem **owners;
	struct autoitem *item;
	struct autoitem *first;
	struct nodestruct *list;
	struct nodestruct *exp;
	struct typestruct *btype;
	uoffset_T i;
	uoffset_T j;
	uoffset_T zeros;
	int pass;

	if (size > 24 || dest->left.symptr->isvol)
		return NULL;
	owners = autoowners(size);
	first = NULL;
	zeros = 0;
	for (i = 0; i < size; i++)
		if (owners[i] == NULL)
			++zeros;
	for (item = as.first; item != NULL; item = item->next)
		if (autoowned(item, owners) != 0 &&
		    !litsafe(item, dest->left.symptr)) {
			if (first != NULL) {
				ourfree(owners);
				return NULL;
			}
			first = item;
		}
	if (zeros > 8) {
		ourfree(owners);
		return NULL;
	}
	list = NULL;
	for (pass = 0; pass < 2; pass++)	/* (first, then the others) */
		for (item = as.first; item != NULL; item = item->next) {
			if ((item == first) != (pass == 0) ||
			    autoowned(item, owners) == 0)
				continue;
			for (i = 0; i < item->size; i = j) {
				for (j = i; j < item->size &&
				     (owners[item->offset + j] == item) ==
				     (owners[item->offset + i] == item); j++)
					;
				if (owners[item->offset + i] != item)
					continue;
				btype = item->string != NULL ?
				    blobtype(j - i) : item->type;
				exp = node(ASSIGNOP,
					   litlval(dest, btype, item->offset + i),
					   autovalue(item, i, btype));
				list = list == NULL ? exp :
				    node(COMMAOP, list, exp);
			}
		}
	for (i = 0; i < size; i = j) {
		for (j = i; j < size && (owners[j] == NULL) ==
		     (owners[i] == NULL); j++)
			;
		if (owners[i] != NULL)
			continue;
		for (; i < j; i += 2) {
			exp = node(ASSIGNOP, litlval(dest, i + 1 < j ? itype : ctype, i),
				   leafnode(constsym((value_t) 0)));
			list = list == NULL ? exp : node(COMMAOP, list, exp);
		}
	}
	ourfree(owners);
	return list == NULL ? dest : node(COMMAOP, list, dest);
}

/* the variable (var) as an lvalue of the given type, at offset in it */

PRIVATE struct nodestruct *autolhs(var, type, offset)
struct symstruct *var;
struct typestruct *type;
uoffset_T offset;
{
	struct symstruct *symptr;
	struct nodestruct *lhs;

	symptr = exprsym(var);
	symptr->type = type;
	symptr->offset.offi += (offset_T) offset;
	symptr->indcount = 1;	/* (an array's is its address) */
	lhs = leafnode(symptr);
	lhs->flags = LVALUE;
	return lhs;
}

/* a copy of a leaf kept in an item, in the expression's symbols */

PRIVATE struct symstruct *autoleaf(leaf)
struct symstruct *leaf;
{
	struct symstruct *symptr;

	symptr = exprsym(leaf);
	*symptr = *leaf;	/* (exprsym() would take its name for an array) */
	symptr->level = EXPRLEVEL;
	return symptr;
}

/* a structure type of the given size, for copying bytes */

PRIVATE struct typestruct *blobtype(size)
uoffset_T size;
{
	struct typestruct *type;

	type = newtype();
	type->constructor = STRUCTU;
	type->alignmask = ctype->alignmask;
	type->typesize = size;
	return type;
}

PRIVATE struct autoitem *newautoitem(type, offset, size)
struct typestruct *type;
uoffset_T offset;
uoffset_T size;
{
	struct autoitem *item;

	item = ourmalloc(sizeof *item);
	item->next = NULL;
	item->type = type;
	item->offset = offset;
	item->size = size;
	item->exp = NULL;
	item->string = NULL;
	item->done = FALSE;
	item->zero = FALSE;
	item->leaf.storage = 0;
	*as.last = item;
	as.last = &item->next;
	return item;
}

/* an item: in braces, or not (its parts then the next items) */

PRIVATE void autoitem(type, offset)
struct typestruct *type;
uoffset_T offset;
{
	sym_t startsym;

	if (as.pendexp != NULL) {	/* (an expression read: see below) */
		if (type->constructor & ARRAY)
			autoarray(type, offset, FALSE);
		else if (type->constructor & STRUCTU &&
			 as.pendexp->nodetype != type)
			autostruct(type, offset, FALSE);
		else
			autoscalar(type, offset);
		return;
	}
	if ((startsym = sym) == LBRACE) {
		nextsym();
		if (type->constructor & (ARRAY | STRUCTU) && type->typesize != 0)
			newautoitem(type, offset, type->typesize)->zero = TRUE;
	}
	switch (type->constructor) {
	case ARRAY:
		autoarray(type, offset, startsym == LBRACE);
		break;
	case STRUCTU:
		/* a structure's part not in braces: its value (C99 6.7.8:
		   an expression of its type), or its first scalar's, so the
		   expression is read first */
		if (startsym != LBRACE && sym != STRINGCONST) {
			as.pendetmark = etptr;
			as.pendexprmark = exprptr;
			as.pendexp = assignment_exp();
			if (as.pendexp->nodetype == type)
				autoscalar(type, offset);
			else
				autostruct(type, offset, FALSE);
		} else
			autostruct(type, offset, startsym == LBRACE);
		break;
	case FUNCTION:
		error("initialization of functions is illegal");
		break;
	default:
		autoscalar(type, offset);
	}
	if (startsym == LBRACE) {
		if (sym == COMMA) {
			nextsym();
			if (sym != RBRACE)
				error("too many initializers");
		}
		rbrace();
	}
}

/* the rest of a designator, from a part of type at offset; then its
   value, and the items after it, in that part */

PRIVATE void autodesig(type, offset)
struct typestruct *type;
uoffset_T offset;
{
	if (type->constructor & ARRAY)
		autoarray(type, offset, FALSE);
	else if (type->constructor & STRUCTU)
		autostruct(type, offset, FALSE);
	else {
		error("designator in a scalar");
		nextsym();
	}
}

/* go on to the next item of an aggregate: FALSE if there is none here
   (an unbraced part's items have ended at its end, or at a designator,
   which as.desigpending passes to the braced object it is in) */

PRIVATE bool_pt autonext(braced, full)
bool_pt braced;
bool_pt full;
{
	if (as.desigpending) {
		if (!braced)
			return FALSE;
		as.desigpending = FALSE;
		return TRUE;
	}
	if (sym != COMMA || !as.listflag || (!braced && full))
		return FALSE;
	nextsym();
	if (sym == RBRACE)
		return FALSE;
	if (isdesig()) {
		if (braced)
			return TRUE;
		as.desigpending = TRUE;
		return FALSE;
	}
	if (full) {
		error("too many initializers");
		return FALSE;
	}
	return TRUE;
}

/* "=" after a designator (none before a brace: GNU C's old form) */

PRIVATE void autoequals()
{
	if (sym == ASSIGNOP)
		nextsym();
	else if (sym != LBRACE)
		need('=');
}

PRIVATE void autoarray(type, offset, braced)
struct typestruct *type;
uoffset_T offset;
bool_pt braced;
{
	uoffset_T basesize;
	struct typestruct *basetype;
	uoffset_T dimension;
	uoffset_T count;
	uoffset_T length;
	uoffset_T maxcount;
	value_t index;
	struct autoitem *item;

	if ((basesize = (basetype = type->nexttype)->typesize) == 0)
		dimension = 0;
	else
		dimension = type->typesize / basesize;
	count = maxcount = 0;
	if (sym == STRINGCONST && (basetype->scalar & CHAR)) {
		length = charptr - constant.value.s + 1;	/* with its 0 */
		if (dimension != 0 && length > dimension) {
			if (length - 1 > dimension)
				error("string longer than dimension");
			length = dimension;	/* (C drops the 0 that won't fit) */
		}
		if (dimension != 0)	/* (the whole array, overriding) */
			newautoitem(type, offset, type->typesize)->zero = TRUE;
		item = newautoitem(type, offset, length);
		item->string = ourmalloc(length);
		memcpy(item->string, constant.value.s, length);
		if (charptr - constant.value.s + 1 == length)
			item->string[length - 1] = 0;
		maxcount = length;
		nextsym();
	} else
		do {
			if (isdesig()) {
				if (sym != LBRACKET) {
					error("designator: need '['");
					nextsym();
				} else
					nextsym();
				index = constexpression();
				rbracket();
				if (index < 0 || (dimension != 0 &&
						  (uoffset_T) index >= dimension)) {
					error("designator outside the array");
					index = 0;
				}
				count = (uoffset_T) index;
				if (isdesig())
					autodesig(basetype,
						  offset + count * basesize);
				else {
					autoequals();
					autoitem(basetype,
						 offset + count * basesize);
				}
			} else
				autoitem(basetype, offset + count * basesize);
			if (++count > maxcount)
				maxcount = count;
		}
		while (autonext(braced, dimension != 0 && count >= dimension));
	if (dimension == 0 && type == as.type)
		as.type = prefix(ARRAY, maxcount * basesize, basetype);
}

/* the next member after one of type at moffset in a structure (none in
   a union), with its offset */

PRIVATE struct typelist *autonextmember(stype, tl, pmoffset)
struct typestruct *stype;
struct typelist *tl;
uoffset_T *pmoffset;
{
	if (stype->isunion || tl == NULL)
		return NULL;
	*pmoffset += tl->tltype->typesize;
	if ((tl = tl->tlnext) != NULL)
		*pmoffset = (*pmoffset + ~tl->tltype->alignmask) &
		    tl->tltype->alignmask;
	return tl;
}

PRIVATE void autostruct(type, offset, braced)
struct typestruct *type;
uoffset_T offset;
bool_pt braced;
{
	struct typelist *tl;
	uoffset_T moffset;
	struct symstruct *member;

	moffset = 0;
	if ((tl = type->listtype) != NULL)
		moffset = (moffset + ~tl->tltype->alignmask) &
		    tl->tltype->alignmask;
	do {
		if (isdesig()) {
			if (sym != STRUCELTOP) {
				error("designator: need '.'");
				nextsym();
				break;
			}
			nextsym();
			gs2name[0] = type->structkey[0];
			gs2name[1] = type->structkey[1];
			if ((member = findlorg(gs2name)) == NULL) {
				struct autoitem **last;

				error("undefined structure element");
				nextsym();
				autoequals();
				last = as.last;
				autoitem(itype, offset);	/* (read, and dropped) */
				*(as.last = last) = NULL;
				tl = NULL;
				continue;
			}
			nextsym();
			/* (its place in the list, for the members after it) */
			moffset = 0;
			for (tl = type->listtype; tl != NULL; tl = tl->tlnext) {
				moffset = (moffset + ~tl->tltype->alignmask) &
				    tl->tltype->alignmask;
				if (tl->tltype == member->type &&
				    (type->isunion ||
				     moffset == (uoffset_T) member->offset.offi))
					break;
				if (!type->isunion)
					moffset += tl->tltype->typesize;
				else
					moffset = 0;
			}
			if (tl == NULL) {
				error("undefined structure element");
				break;
			}
			if (isdesig())
				autodesig(tl->tltype, offset + moffset);
			else {
				autoequals();
				autoitem(tl->tltype, offset + moffset);
			}
		} else if (tl == NULL) {
			error("too many initializers");
			as.pendexp = NULL;
			break;
		} else
			autoitem(tl->tltype, offset + moffset);
		tl = autonextmember(type, tl, &moffset);
	}
	while (autonext(braced, tl == NULL));
}

/* a scalar's item (or a structure's, from a variable) */

PRIVATE void autoscalar(type, offset)
struct typestruct *type;
uoffset_T offset;
{
	struct nodestruct *etmark;
	struct nodestruct *exp;
	struct symstruct *exprmark;
	struct autoitem *item;

	if (as.pendexp != NULL) {	/* (read already) */
		etmark = as.pendetmark;
		exprmark = as.pendexprmark;
		exp = as.pendexp;
		as.pendexp = NULL;
	} else {
		etmark = etptr;
		exprmark = exprptr;
		exp = assignment_exp();
	}
	if (type == btype)		/* (0 or 1, from any scalar) */
		exp = castnode(btype, exp);
	if (exp->tag == LEAF && exp->left.symptr->storage == CONSTANT &&
	    !(type->constructor & (POINTER | STRUCTU)))
		exp = castnode(type, exp);
	item = newautoitem(type, offset, type->typesize);
	if (exp->tag == LEAF) {
		/* (kept here, so that a long list needn't fit in the tree) */
		item->leaf = *exp->left.symptr;
		etptr = etmark;
		exprptr = exprmark;
	} else if (as.var != NULL) {
		/* (stored now, in turn: one after overrides it still) */
		makeleaf(node(ASSIGNOP, autolhs(as.var, type, offset), exp));
		item->done = TRUE;
		etptr = etmark;
		exprptr = exprmark;
	} else
		item->exp = exp;
}

PRIVATE void initarray(type)
struct typestruct *type;
{
	uoffset_T basesize;
	struct typestruct *basetype;
	uoffset_T dimension;
	char *stringend;
	uoffset_T stringlength;
	uoffset_T remaining;

	if ((basesize = (basetype = type->nexttype)->typesize) == 0)
		dimension = remaining = 0;
	else
		dimension = remaining = type->typesize / basesize;
	if (sym == STRINGCONST && (basetype->scalar & CHAR)) {
		stringlength = (stringend = charptr) - constant.value.s;
		if (remaining != 0 && stringlength >= remaining)
			/* same dim should be allowed but defstr always nullterms */
		{
			error("string longer than dimension");
			stringend = constant.value.s + ( /* size_t */ unsigned)
			    (stringlength = remaining - 1);
		}
		defstr(constant.value.s, stringend, TRUE);
		remaining -= (stringlength + 1);
		nextsym();
	} else
		do
			inititem(basetype);
		while (--remaining != 0 && sym == COMMA && initlistflag &&
		       (nextsym(), sym != RBRACE));
	if (dimension == 0) {
		if (type == gvartype)
			gvartype =
			    prefix(ARRAY, -remaining * basesize, basetype);
	} else
		defnulls(remaining * basesize);
}

PRIVATE void inititem(type)
struct typestruct *type;
{
	sym_t startsym;

	if ((startsym = sym) == LBRACE)
		nextsym();
	switch (type->constructor) {
	case ARRAY:
		initarray(type);
		break;
	case STRUCTU:
		initstruct(type);
		break;
	case FUNCTION:
		error("initialization of functions is illegal");
		break;
	default:
		initexpression(type);
	}
	if (startsym == LBRACE) {
		if (sym == COMMA) {
			nextsym();
			if (sym != RBRACE)
				error("too many initializers");
		}
		rbrace();
	}
}

PRIVATE void initstruct(type)
struct typestruct *type;
{
	struct typestruct *memtype;
	uoffset_T newoffset;
	uoffset_T offset;
	struct typelist *typelist;

	offset = 0;
	if ((typelist = type->listtype) != NULL)
		do {
			memtype = typelist->tltype;
			newoffset =
			    (offset + ~memtype->alignmask) & memtype->alignmask;
			defnulls(newoffset - offset);
			offset = newoffset + memtype->typesize;
			inititem(memtype);
		}
		while (!type->isunion &&
		       (typelist = typelist->tlnext) != NULL && sym == COMMA &&
		       initlistflag && (nextsym(), sym != RBRACE));
	/* eof here will break next time */
	defnulls(type->typesize - offset);
}

PRIVATE void lbrace()
{
	if (sym != LBRACE)
		need('{');
	else
		nextsym();
}

PUBLIC void lparen()
{
	if (sym != LPAREN)
		need('(');
	else
		nextsym();
}

PRIVATE void multidecl(sname)
char *sname;
{
	error2error(sname, " already declared");
}

PRIVATE void need(charneeded)
int charneeded;
{
	static char message[] = "need 'x'";

	message[6] = charneeded;
	error(message);
}

PUBLIC void needvarname()
{
	error("need variable name");
	nextsym();
}

PUBLIC void program()
{
#ifdef BUILTIN_CPP
	if (orig_cppmode)
		cppscan(0);
	else
#endif
	{
		nextsym();
		while (sym != EOFSYM) {
			declspec();
			idecllist();
		}
	}
}

PUBLIC void rbrace()
{
	if (sym != RBRACE)
		need('}');
	else
		nextsym();
}

PUBLIC void rbracket()
{
	if (sym != RBRACKET)
		need(']');
	else
		nextsym();
}

PRIVATE void rdeclarator()
{
	while (sym == STAR) {
		nextsym();
		gvartype = pointype(gvartype);
		if (gvarvol)	/* (a pointer to a volatile object) */
			gvartype = volatiletype(gvartype);
		gvarvol = FALSE;
		while (sym == VOLATILEDECL) {	/* (the pointer itself) */
			nextsym();
			gvarvol = TRUE;
		}
	}
	if (sym == LPAREN) {
		struct typestruct *pretype;
		struct typestruct *sufftype;
		bool_t basevol;
		bool_t innervol;

		nextsym();
		sufftype = gvartype;
		gvartype = ctype;
		basevol = gvarvol;
		gvarvol = FALSE;
		rdeclarator();
		rparen();
		innervol = gvarvol;
		gvarvol = basevol;
		pretype = gvartype;
		gvartype = sufftype;
		declaf();
		gvartype = chainprefix(pretype, gvartype);
		gvarvol = innervol;
	} else if (sym == IDENT || sym == TYPEDEFNAME) {
		strcpy(gvarname, gsname);
		gvarsymptr = gsymptr;
		nextsym();
	} else {
		gvarname[0] = 0;
		gvarsymptr = NULL;
	}
	declaf();
}

PRIVATE bool_pt regdecl()
{
	store_t regavail;

#if !NOTFINISHED
	if (gvarsymptr->type->constructor != POINTER)
		return FALSE;
#endif
	if (gvarsymptr->type->constructor != POINTER)
		return FALSE;
	if (!(regavail = regregs & ~reguse))
		return FALSE;
	gvarsymptr->flags = REGVAR;
	gvarsymptr->indcount = 0;
#define LOWBITMASK(bits) (bits - (bits & (bits - 1)))	/* & chops low bit */
	reguse |= gvarsymptr->storage = LOWBITMASK(regavail);
	return TRUE;
}

PUBLIC void rparen()
{
	if (sym != RPAREN)
		need(')');
	else
		nextsym();
}

PUBLIC void semicolon()
{
	outnstr(";BCC_EOS");
	if (sym != SEMICOLON)
		need(';');
	else
		nextsym();
}

PUBLIC struct typestruct *typename()
{
	char ogvarname[NAMESIZE];
	sym_t ogvarsc;
	bool_t ogvardirect;
	bool_t ogvarvol;
	struct symstruct *ogvarsymptr;
	struct typestruct *ogvartype;
	struct typestruct *type;

	/* the global variable data must be preserved */
	/* although this is only called for casts and sizeof, */
	/* the casts can be in initialisers */
	/* and the sizeof in an array size expression */
	strcpy(ogvarname, gvarname);
	ogvarsc = gvarsc;
	ogvardirect = gvardirect;
	ogvarvol = gvarvol;
	ogvarsymptr = gvarsymptr;
	ogvartype = gvartype;
	if (declspec()) {
		declarator();
		if (gvarsc != NULLDECL || gvarname[0] != 0)
			error("illegal type name");
		type = gvartype;
	} else
		type = NULL;
	strcpy(gvarname, ogvarname);
	gvarsc = ogvarsc;
	gvardirect = ogvardirect;
	gvarvol = ogvarvol;
	gvarsymptr = ogvarsymptr;
	gvartype = ogvartype;
	return type;
}
