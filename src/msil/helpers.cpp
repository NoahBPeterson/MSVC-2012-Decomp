// build: ltcg /Zc:wchar_t-
// Small msil.obj helpers.
#include "tuple.h"

struct tagLABELOFFSETLIST;
struct tagCILMETASCOPE {
    void *mappedView;
    char field_4[0x14];
    Tuple *field_18;
};
struct tagMOD;
struct tagSYMBOL;
struct RVAMapStruct;
struct tagMEMPOOL;

typedef void (__fastcall *PFN)(Tuple *, Tuple *);

extern int tls_index;
extern unsigned g_103fa184;
extern void *g_103fa16c;
extern int g_103fa170;

void __fastcall IMetaExeReadFinish(tagCILMETASCOPE *);
int __fastcall IMetaIsMethodToken(tagCILMETASCOPE *, unsigned long);
tagSYMBOL *__fastcall MSILMakeTokenSym(tagCILMETASCOPE *, unsigned long, int);
Tuple *__fastcall MSILGetArgSym(unsigned);
Tuple *__fastcall MSILGetLocSym(unsigned);
Tuple *__fastcall MSILGenFieldAddress(tagCILMETASCOPE *, Tuple *, Tuple *, Tuple *, int);
Tuple *__fastcall MSILGenArrayElemAddress(Tuple *, Tuple *, Tuple *, Tuple *);
Tuple *__fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *, unsigned);
// MakeBranch is Tuple::MakeBranch from tuple.h
Tuple *__fastcall MakeUnaryNoDst(unsigned, TupleType, Tuple *, PFN, Tuple *);
Tuple *__fastcall MakeTmpUnary(unsigned, TupleType, Tuple *, PFN, Tuple *);
Tuple *__fastcall MakeExcept(unsigned, TupleType);
Tuple *__fastcall MakeIntConst(TupleType, __int64);
Tuple *__fastcall Copy(Tuple *, tagMEMPOOL);
Tuple *__fastcall sub_100dacf0(Tuple *, int);  // Tuple::Copy (its tagMEMPOOL parameter is an enum)
Tuple *__fastcall AppendSrc(Tuple *, Tuple *, Tuple *);
void __fastcall Free(Tuple *);
// InsertBefore is Tuple::InsertBefore from tuple.h
extern "C" __declspec(dllimport) void __stdcall UnmapViewOfFile(void *);
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
int __fastcall MSILRvaToSection(void *, void *, void *, unsigned, void **);

void __fastcall set_isGcPtrRef(Tuple *t, unsigned char v);

struct tagMOD {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;
};

typedef void (__cdecl *BranchFn)(Tuple *, Tuple *);

// @ 0x101fe5d0 forced frame align pad
void __fastcall MSILJmp(Tuple *a, Tuple *b)
{
    Tuple *tmp = a;
    Tuple::MakeBranch(0x547, 0, tmp, 0, 0, (PFN)&Tuple::InsertBefore, b);
}

// @ 0x101fe5f0 exact
Tuple *__fastcall MSILJmpI(Tuple *a, Tuple *b)
{
    Tuple *old = a->prev;
    Tuple::MakeBranch(0x547, 0, a, 0, 0, (PFN)&Tuple::InsertBefore, b);
    return old;
}

struct tagSYMBOLInner { char field_0[0x14]; unsigned char corMethodType; };

struct tagLABELOFFSETLIST {
    tagLABELOFFSETLIST *next;
    Tuple *label;
    unsigned offset;
};

// @ 0x101fdad0 exact
Tuple *__fastcall MSILGetTargetLabel(tagLABELOFFSETLIST *list, unsigned off)
{
    for (tagLABELOFFSETLIST *p = list; ; p = p->next) {
        if (!p) {
            unsigned line = 0x864;
            const unsigned short *msg = L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\wvm\\msil.c";
            assert(msg, (int)line);
        }
        if (p->offset == off)
            return p->label;
    }
}

// @ 0x101fc1a0 exact
Tuple *__fastcall MSILCkfinite(Tuple *t, Tuple *b)
{
    Tuple *old = t->prev;
    TupleType ty = t->type;
    Tuple *r = Tuple::MakeTmpUnary(0x51c, ty, t, (PFN)&Tuple::InsertBefore, b);
    Tuple *c = sub_100dacf0(r->dst, 0);
    c->prev = old;
    return c;
}

// The original was linked knowing that this setter leaves ecx alone, so its caller keeps the
// new tuple in ecx across the call. Keep a body in this file for the whole-program link.
__declspec(noinline) void Tuple::set_isGcPtrRef(unsigned char value)
{
    flags = (unsigned char)((flags & 0x7f) | (value << 7));
}

// @ 0x101ff4a0 forced frame align pad
Tuple *__fastcall MSILLoweredUnary(unsigned long opcode, Tuple *t, Tuple *b, int gc)
{
    Tuple *r = Tuple::MakeUnaryNoDst(opcode, t->type, t, (PFN)&Tuple::InsertBefore, b);
    r->set_isGcPtrRef((unsigned char)gc);
    return r;
}

// @ 0x101fd1a0 forced frame align pad
Tuple *__fastcall MSILExceptSrc(Tuple *t, unsigned long code, Tuple *b)
{
    Tuple *e = Tuple::MakeExcept(code, t->type);
    Tuple::AppendSrc(e, t);
    Tuple::InsertBefore(b, e);
    return t->prev;
}

// @ 0x101feac0 forced frame align pad
Tuple *__fastcall MSILLoadFieldA(tagCILMETASCOPE *scope, Tuple *a, Tuple *b, Tuple *c)
{
    Tuple *prev = a->prev;
    Tuple *r = MSILGenFieldAddress(scope, a, b, c, 0);
    r->prev = prev;
    return r;
}

// @ 0x101fe8d0 exact
Tuple *__fastcall MSILLoadElemA(Tuple *t, Tuple *a, Tuple *b)
{
    Tuple *base = t->prev;
    Tuple *old = base->prev;
    Tuple *r = MSILGenArrayElemAddress(base, t, a, b);
    r->prev = old;
    return r;
}

// @ 0x102009e0 exact
void __fastcall MSILSetCorMethodType(Tuple *t, int type)
{
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    if (!sym)
        return;
    tagSYMBOLInner *inner = *(tagSYMBOLInner **)((char *)sym + 0x54);
    if (inner->corMethodType != 0xff)
        return;
    inner->corMethodType = (unsigned char)type;
}

// @ 0x101fd1e0 exact
void __fastcall MSILFinish(tagMOD *mod)
{
    tagCILMETASCOPE *scope = &mod->scope;
    IMetaExeReadFinish(scope);
    UnmapViewOfFile(scope->mappedView);
}

// @ 0x101ffa70 exact
Tuple *__fastcall MSILReadArgNum_S(tagCILMETASCOPE *scope, unsigned char **instr, unsigned int *count)
{
    unsigned int n = (unsigned char)**instr;
    --*count;
    ++*instr;
    return MSILGetArgSym(n);
}

// @ 0x101ffba0 exact
Tuple *__fastcall MSILReadLocNum_S(tagCILMETASCOPE *scope, unsigned char **instr, unsigned int *count)
{
    unsigned int n = (unsigned char)**instr;
    --*count;
    ++*instr;
    return MSILGetLocSym(n);
}

// @ 0x101ffa50 exact
Tuple *__fastcall MSILReadArgNum(tagCILMETASCOPE *scope, unsigned char **instr, unsigned int *count)
{
    unsigned int n = *(unsigned short *)*instr;
    *count -= 2;
    (unsigned short *&)*instr += 1;
    return MSILGetArgSym(n);
}

// @ 0x101ffb80 exact
Tuple *__fastcall MSILReadLocNum(tagCILMETASCOPE *scope, unsigned char **instr, unsigned int *count)
{
    unsigned int n = *(unsigned short *)*instr;
    *count -= 2;
    (unsigned short *&)*instr += 1;
    return MSILGetLocSym(n);
}

// @ 0x101ffa20 exact
Tuple *__fastcall MSILReadAnnPhi(tagCILMETASCOPE *scope, unsigned char **instr, unsigned int *count)
{
    unsigned int n = (unsigned char)**instr;
    int delta = -1 - 2 * n;
    *count += delta;
    *instr += 2 * n + 1;
    return 0;
}

// @ 0x101ff580 forced frame align pad
tagSYMBOL *__fastcall MSILMakeSsrFromToken(tagCILMETASCOPE *scope, unsigned long token)
{
    int isMethod = IMetaIsMethodToken(scope, token);
    return MSILMakeTokenSym(scope, token, isMethod);
}

// @ 0x102014d0 exact
int __fastcall MSIL_itoa_Hex(char *const buf, unsigned char v)
{
    unsigned char hi = v >> 4;
    if (hi < 10) hi += '0'; else hi += 'A';
    buf[0] = hi;
    v &= 0xf;
    if (v < 10) v += '0'; else v += 'A';
    buf[1] = v;
    buf[2] = 0;
    return 2;
}
