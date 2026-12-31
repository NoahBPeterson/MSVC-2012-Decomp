// build: /Zc:wchar_t-
// MscTypeIntrinArgs from misc.obj: gives the arguments of an intrinsic call the types that the intrinsic takes.
#include "tuple.h"
enum TyBaseType {};
enum TyFEAlign {};
struct tagSYM {
    TupleType type;                                 // 0x00
    char field_4[0x18 - 4];
    Tuple *definition;                              // 0x18
    char field_1c[0x24 - 0x1c];
    unsigned size;                                  // 0x24
};

struct tagINTR_INFO {
    __int64 flags;                                  // 0x20: the types of the arguments are listed one by one
    TupleType type;
    int field_c;
    int field_10;
    int field_14;
};
extern const tagINTR_INFO Intrin_attrs[];
extern TupleType g_103e8180;

TupleType *MscGetIntrinArgType(int number);
Tuple *RdrAddCvts(Tuple **src, TupleType type, Tuple **where);
__declspec(noreturn) void assert(const unsigned short *file, int line);

static __forceinline bool SameType(const TupleType &a, const TupleType &b)
{
    return a.bits == b.bits;
}

// @ 0x1018e100 forced 0,1,2,3,4,5,7,10,13,14,15,17,11,12/6,8,9,16; frame align pad; conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio t330 last; order 3 2 < 3 < 4 < 5 < 6 < 7
void __fastcall MscTypeIntrinArgs(Tuple *t)
{
    int number = t->intrinNum;
    switch (number) {
    case 0xb1:
    case 0xdb:
    case 0x220:
        return;
    }
    TupleType *type = MscGetIntrinArgType(number);
    int i = 0;
    Tuple *next;
    for (Tuple *leaf = t->src; leaf; leaf = next, i++, type++) {
        next = leaf->next;
        Tuple *def = leaf->sym->definition;
        if (def->opcode != 0x50d) {
            TupleType tmpType;                      // assigned, not initialised: the original keeps a copy in a register
            tmpType = TupleType((TyBaseType)2, def->src->type.Size(), (TyFEAlign)0);
            Tuple::ChangeLeafType(def->src, tmpType);
            Tuple *tmp = Tuple::MakeTmpUnary(0x50d, tmpType, def->src, Tuple::InsertBefore, def);
            Tuple::Remove(def, 0);
            leaf = Tuple::ReplaceSrc(t, leaf, tmp->dst);
        }
        if (i >= 8) {
            if (Intrin_attrs[number].flags & 0x20)
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\misc.c", 0x1899);
            type--;
        }
        def = leaf->sym->definition;
        Tuple *src = def->src;
        if (!SameType(*type, g_103e8180) && !SameType(*type, src->type)) {
            Tuple *where = def->prev;
            Tuple::UnlinkSrc(def, src);
            RdrAddCvts(&src, *type, &where);
            Tuple::AppendSrc(def, src);
            def->type = *type;
            def->dst->type = *type;
            leaf->type = *type;
            leaf->sym->type = *type;
            leaf->sym->size = leaf->sym->type.Size();
        }
    }
}
