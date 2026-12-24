// build: ltcg /Ob1 /Zc:wchar_t-
// Which calls can be inlined before the partial inliner has run (inline.obj).
#include "tuple.h"

struct tagFUNC;
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// The thread's state; members are named after their offsets in it. The link of this file puts the variable at 0x110.
struct ThreadState {
    char pad_0[0xdca0 - 0x110];
    unsigned field_dca0;                            // 0xdca0: type of a pointer
    unsigned field_dca4;                            // 0xdca4: type of a reference
    char pad_dca8[0xdccc - 0xdca8];
    struct tagSYMBOL **segments;                    // 0xdccc: the segment list of the current function
    char pad_dcd0[0x1073c - 0xdcd0];
    int pgoInline;                                  // 0x1073c: whole-program inlining is on (1: PGO)
};
extern __declspec(thread) ThreadState tls_110;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    int attributes;                                 // 0x20
    char field_24[0x17];
    unsigned returnType;                            // 0x3b
    char field_3f[5];
    unsigned long returnSize;                       // 0x44
    char field_48[0x1a];
    short formalCount;                              // 0x62: parameters before the struct one
    char field_64[0x46];
    tagSYMBOL *field_aa;                             // 0xaa
    int field_ae;                                   // 0xae: 0x400: inlined always; 0x80: inlined anyway
};
#pragma pack(pop)

struct InlOperand {
    char pad_0[0x18];
    Tuple *definition;                              // 0x18: the only definition of the symbol
};

int __fastcall MscHasStructParam(int attributes, TupleType type, unsigned long size);
int __fastcall UsesMBArg(Tuple *t);
int __fastcall InlBadSegmentCrossing(tagSYMBOL *a, tagSYMBOL *b);
int __fastcall PogoAlwaysInline(tagSYMBOL *sym);
extern const TupleType g_103e7a7c;
TupleType ParsePackLength(unsigned long, unsigned short, unsigned short);
__declspec(noreturn) void assert(const unsigned short *, int);
extern const TupleType g_103e7378, g_103e737c, g_103e7380, g_103e7384, g_103e7388;
extern const TupleType g_103e738c, g_103e7390, g_103e7394, g_103e7398;

// Keep the type conversion visible: the whole-program link sees that the two last arguments are not read.
TupleType p2type(unsigned kind, unsigned long size, unsigned short, unsigned short)
{
    TupleType type = g_103e7378;
    switch (kind) {
    case 0: break;
    case 1: type.bits = 0x1000 | (size & 0xfff); break;
    case 2: type.bits = 0x2000 | (size & 0xfff); break;
    case 3: case 11: case 12:
        type.bits = (tls_110.field_dca0 & 0x1f000) | (size & 0xfff);
        break;
    case 4: type.bits = (tls_110.field_dca4 & 0x1f000) | (size & 0xfff); break;
    case 5: case 10: type.bits = 0x5000 | (size & 0xfff); break;
    case 6: type.bits = 0x6000 | (size < 0x1000 ? size : 0); break;
    case 7:
        if (size)
            type.bits = 0x6000 | (size & 0xfff);
        else
            type = g_103e7394;
        break;
    case 13: type = ParsePackLength(size, 0, 0); break;
    case 14: type = g_103e7398; break;
    case 17: type = g_103e7384; break;
    case 18: type = g_103e7380; break;
    case 19: type = g_103e737c; break;
    case 20: type = g_103e7388; break;
    case 21: type = g_103e7390; break;
    case 22: type = g_103e738c; break;
    default: assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\getattr.c", 0x3e4);
    }
    return type;
}


// How many parameters the function has, with the address of a returned struct.
static __forceinline int MscNumFormalParameters(tagSYMBOL *function)
{
    TupleType type = p2type(function->returnType & 0x1f, function->returnSize, 0, 0);
    if (MscHasStructParam(function->attributes, type, function->returnSize))
        return function->formalCount + 1;
    return function->formalCount;
}

static __forceinline int IsSymbolOrReg(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline Tuple *DefinitionOf(InlOperand *s)
{
    __assume(s != 0);
    return s->definition;
}
static __forceinline int OpcodeOf(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}
static __forceinline int IsParameterDef(InlOperand *s)
{
    Tuple *def = DefinitionOf(s);
    return OpcodeOf(def) == 0x50d || OpcodeOf(def) == 0x524;
}
// The original reads it from memory at each test. Not volatile: a volatile read counts as a use of every local whose
// address was taken, and then the second type can't share the stack slot of flag.
static __forceinline int PgoInline()
{
    ThreadState *state = &tls_110;
    __assume(state != 0);
    return state->pgoInline;
}
// @ 0x100bdb10 forced 0,9,17,18,19,20,21,22,24,25,26,27,29,30,31,1,3,4,5,6,8,23~,28,2/7,10,11,12,13,14,15,16; prio _count$1 last; recalcload _count$1 off
int __fastcall InlCallTupleIsPtInlCandidate(Tuple *t, tagFUNC *func, tagSYMBOL *sym, int flag)
{
    if (t->dst) {
        TupleType type;
        type = p2type(sym->returnType & 0x1f, sym->returnSize, 0, 0);
        if (MscHasStructParam(sym->attributes, type, sym->returnSize))
            type = g_103e7a7c;
        if (!t->type.IsCompatibleWith(type)) {
            unsigned base = t->type.BaseType();
            if (((1 << base) & 0x1e) == 0 || ((1 << type.BaseType()) & 0x1e) == 0) {
                if (base != 5 || (type.bits & 0x1f000) != 0x5000)
                    return 0;
            }
        }
    }
    if (PgoInline() != 0) {
        if (PgoInline() == 1 && (sym->field_ae & 0x400))
            sym = sym->field_aa;
        if (!PogoAlwaysInline(sym)) {
            if (flag == 0 && PgoInline() == 1)
                return 0;
            if (sym->field_ae & 0x80)
                return 0;
        }
    }
    if (UsesMBArg(t))
        return 0;
    int count = 0;
    for (Tuple *p = t->src->next; p; p = p->next) {
        if (IsSymbolOrReg(p->kind)) {
            InlOperand *s = (InlOperand *)p->field_24;
            if (s->definition) {
                _ReadWriteBarrier();                // the definition is read again after the test
                if (IsParameterDef(s))
                    ++count;
            }
        }
    }
    int formal = MscNumFormalParameters(sym);
    if (count != formal)
        return 0;
    return InlBadSegmentCrossing(sym, *tls_110.segments) == 0;
}
