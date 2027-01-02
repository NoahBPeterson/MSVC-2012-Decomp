// build: /O2
#define TUPLETYPE_COPY __forceinline    // the copy is in line in rarely run code too
#include "func.h"
#include "context.h"
#include "tuple.h"
#include "symbol.h"
enum TyBaseType { TY_BASE_1 = 1 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };
enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

struct tagSYMLINK { char field_0[0x10]; int field_10; };

Tuple *__fastcall SzoRetypeLeaf(Tuple *t, TupleType type, int);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *def);

static __forceinline bool IsFloat(const Tuple &t) { return (t.type.bits & 0x1f000) == 0x5000; }
static __forceinline bool FitsByte(const Tuple *leaf)
{
    int value = leaf->field_28;
    return (signed char)value == value;
}

// @ 0x10146a90 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; frame align pad; counts entry=1000 fill L18#1=20/1 L16#1=1/50 L7#1=1/99 L7#2=99/1 L9#2=1/99 L9#3=99/1 L5#1=1/3 L5#2=3/1 L5#4=10/1 L9#1=1/3 L49#1=1/0 L13#1=1/5 L5#7=0/1 L5#3=3/1 v@1=1:900,2:30,4:60,8:10; spill _next$1; reg _next$1#2 eax; slot _result$1$2876 -4; slot _reg$1$2882 -8; slot _t$1$2875 -12; slot $T2797 -16; slot _def$1$2883 -20; slot _next$1$2879 -24
// Widens the 2-byte immediates of an instruction: each goes into a 4-byte register first.
Tuple *__fastcall SmdWidenImmediate(Tuple *t)
{
    Tuple *result = 0;
    unsigned char kind = t->kind;
    if (kind >= 0xd && (kind >= 0x10 || kind < 0xe)
        && (kind == 0x11 || kind == 0xd || (kind >= 0x10 && kind <= 0x1b)))
        return 0;
    if (IsFloat(*t) || t->type.Size() > 8)
        return 0;
    if (t->src && (t->src->type.Size() > 8 || IsFloat(*t->src)))
        return 0;
    unsigned short line = t->line;
    ((unsigned &)tlsContext.line) = line;
    if (t->line)
        ((unsigned &)tlsContext.sourceLine) = t->line + tlsContext.func->firstLine_u;
    Tuple *next;
    for (Tuple *leaf = t->src; leaf; leaf = next) {
        next = leaf->next;
        if (leaf->kind != 7 || leaf->type.Size() != 2)
            continue;
        // An immediate that the instruction can hold as one byte stays.
        unsigned opcode = t->opcode;
        switch (opcode) {
        case 0x52c:
        case 0x52e:
        case 0x531:
        case 0x532:
        case 0x533:
            if (FitsByte(leaf))
                continue;
            break;
        case 0x52d:
        case 0x53d:
            if (leaf == t->src->next && FitsByte(leaf))
                continue;
            break;
        case 0x530:
        case 0x537:
            if (leaf == t->src->next)
                continue;
            break;
        }
        TupleType old = leaf->type;
        TupleType type;
        type = TupleType((TyBaseType)old.Base(), 4);
        Tuple *reg = Tuple::MakeTmpReg(type);
        SzoRetypeLeaf(leaf, type, 0);
        Tuple *def = Tuple::MakeUnary(0x510, type, reg, leaf, Tuple::InsertBefore, t);
        tagSYM *sym = reg->sym;
        if (sym->owner->field_10)
            SymSetSyDef(sym, def);
        else
            sym->def = def;
        Tuple *copy = Tuple::Copy(reg, MEMPOOL_DEFAULT);
        SzoRetypeLeaf(copy, old, 0);
        Tuple::ReplaceSrc(t, leaf, copy);
        if (!result)
            result = def;
    }
    return result;
}
