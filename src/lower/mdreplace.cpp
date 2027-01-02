// Lowering: brings one operand of an instruction into a form that the machine instruction can take, through a new
// temporary register where it has to.
#include "module.h"
#include "fesymbol.h"
#include "accessors.h"
#include "symbol.h"
#include "context.h"

extern TupleType g_103fa7b8;                        // a pointer
extern TupleType g_103fa7b4;
extern TupleType g_103fa7c0;

Tuple *LoMakeTmpVarReg(TupleType type);
Tuple *LoMdLoadOprToReg(Tuple *t, Tuple *opr);
tagSYM *MscFloatConst(Tuple *t, bool);
tagSYM *SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
unsigned long LoMOVorLEA(Tuple *t);
unsigned long MapOpcode(unsigned long op);
Tuple *LoDoAlignedLoad(Tuple *t, Tuple *opr, unsigned align);
Tuple *LoDoAlignedStore(Tuple *t, Tuple *opr, unsigned align);

typedef Tuple *(__fastcall *Replace)(Tuple *, Tuple *, Tuple *);

static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }
static __forceinline unsigned char AlignmentOf(tagSYM *s) { unsigned char a = s->alignment; __assume(s != 0); return a; }
// The volatile stands for an accessor that c2 did not merge: the original reads the member twice.
static __forceinline tagSYMBOL *SymbolOf(tagSYM *s) { return *(tagSYMBOL *volatile *)&s->symbol; }
static __forceinline bool IsKind1000(tagSYMBOL *s) { return s->kind == 1 && (s->flags & 0x1000); }
template<class T> static __forceinline unsigned long Read_opcode(T *p)
{
    __assume(p != 0);
    return p->opcode_u32;
}

static __forceinline Tuple *AlignedAccess(Tuple *t, Tuple *opr, unsigned align, Replace replace)
{
    if (replace == Tuple::ReplaceSrc)
        return LoDoAlignedLoad(t, opr, align);
    return LoDoAlignedStore(t, opr, align);
}

// @ 0x10145d10 forced 0,1,2,3,4,5,59,48,49,55,56,57,24,25,28,29,30,31,7,8,9,10,11,12,13,14,15,16,17,19,20,33,34,35,40,41,42,43,32,27,38,39,44,45,37,18~,6,46/21,22,23,26,36,47,50,51,52,53,54,58; frame align pad; reg _sym$1#3 ecx; reg _size$1#2 ecx; reg _size$1#4 ecx; reg s1070 edx; reg t810 ecx; reg s1065 edx; reg t827 ecx
Tuple *LoMdReplaceOperand(Tuple *t, Tuple *opr, Replace replace)
{
    switch (opr->kind) {
    case 2: {
        tagSYM *sym = opr->sym;
        unsigned char alignment = AlignmentOf(sym);
        if (alignment && (tlsContext.module->flags_394 & 0x10000000)) {
            unsigned align = (unsigned)(1i64 << (unsigned char)(alignment - 1));
            if (align < (unsigned short)(opr->type.bits & 0xfff))
                opr = AlignedAccess(t, opr, align, replace);
        }
        if ((Read_opcode(t) == 0x13d || Read_opcode(t) == 0x13c) && sym->id_24 < 0x10)
            t->opcode_u32 = MapOpcode(Read_opcode(t) == 0x13d ? 0x159 : 0x154);
        break;
    }
    case 3: {
        TupleType type = opr->type;
        tagSYM *sym = opr->sym;
        if (SymbolOf(sym) && IsKind1000(SymbolOf(sym))) {
            Tuple *tmp = LoMakeTmpVarReg(g_103fa7b4);
            Tuple::MakeUnary(0x13b, g_103fa7c0, tmp, opr, Tuple::InsertBefore, t);
            opr = Tuple::ReplaceSrc(t, opr, tmp);
            break;
        }
        unsigned short size = (unsigned short)(type.bits & 0xfff);
        if (size == 8) {
            if (opr->opcode_u32 == 0x4fc) {
                if (Read_opcode(t) == 0x114)
                    break;
                Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
                Tuple::MakeUnary(0x114, g_103fa7b8, tmp, opr, Tuple::InsertBefore, t);
                opr = Tuple::ReplaceSrc(t, opr, tmp);
            } else {
                if (Read_opcode(t) == 0x13b)
                    break;
                Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
                Tuple::MakeUnary(0x13b, g_103fa7b8, tmp, opr, Tuple::InsertBefore, t);
                opr = Tuple::ReplaceSrc(t, opr, tmp);
            }
        } else {
            opr->type = g_103fa7b8;
            opr->sym = SymMakeEquiv(opr->sym, g_103fa7b8, 8, 0);
            Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
            Tuple::MakeUnary(LoMOVorLEA(opr), g_103fa7b8, tmp, opr, Tuple::InsertBefore, t);
            opr = Tuple::ReplaceSrc(t, opr, Tuple::MakeReg(0x4fb, type, SymMakeEquiv(tmp->sym, type, size, 0), 0));
            if (Read_opcode(t) == 0x114)
                t->opcode_u32 = MapOpcode(0x13b);
        }
        break;
    }
    case 4: {
        TupleType type = opr->type;
        unsigned short size = (unsigned short)(type.bits & 0xfff);
        if (size != 8 && KindOf(t) != 0x11) {
            opr->type = g_103fa7b8;
            Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
            Tuple::MakeUnary(0x13b, g_103fa7b8, tmp, opr, Tuple::InsertBefore, t);
            opr = Tuple::ReplaceSrc(t, opr, Tuple::MakeReg(0x4fb, type, SymMakeEquiv(tmp->sym, type, size, 0), 0));
            break;
        }
        if (KindOf(t) == 0x11 || KindOf(t) == 0xe || Read_opcode(t) == 0x13b)
            break;
        Tuple *tmp = LoMakeTmpVarReg(g_103fa7b8);
        Tuple::MakeUnary(0x13b, g_103fa7b8, tmp, opr, Tuple::InsertBefore, t);
        opr = Tuple::ReplaceSrc(t, opr, tmp);
        break;
    }
    case 6:
        if (Read_opcode(t) < 0x15e || Read_opcode(t) > 0x15f) {
            unsigned align = (unsigned)(1i64 << (unsigned char)(opr->alignment - 1));
            if (align < (unsigned short)(opr->type.bits & 0xfff) && (tlsContext.module->flags_394 & 0x10000000))
                opr = AlignedAccess(t, opr, align, replace);
        }
        break;
    case 7:
        if ((unsigned short)(opr->type.bits & 0xfff) > 4 && (opr->value > 0x7fffffff || opr->value < -0x7fffffffi64 - 1)) {
            if (Read_opcode(t) == 0x13b && t->dst->kind == 1)
                break;
            opr = LoMdLoadOprToReg(t, opr);
        }
        break;
    case 8: {
        tagSYM *sym = MscFloatConst(opr, true);
        opr = Tuple::ReplaceSrc(t, opr, Tuple::MakeSym(0x4fd, opr->type, sym));
        sym->fl5 |= 4;
        break;
    }
    }
    return opr;
}
