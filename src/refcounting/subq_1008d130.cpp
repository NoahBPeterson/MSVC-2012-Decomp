// refcounting.obj: finds the user variable a returned value is kept in.
#include "fesymbol.h"
#include "bottomup.h"
#include "symbol.h"
#include "tuple.h"




struct tagCALLGRAPHNODE {
    char field_0[0x50];
    BottomUpInformation bui;                            // 0x50
};

#pragma pack(push, 1)
#pragma pack(pop)

#pragma pack(push, 1)
#pragma pack(pop)


void __fastcall SymPromoteTmpvar(tagSYM *sym, int flag);

static __forceinline int KeepMask(int value, int mask)
{
    int masked = value & mask;
    if (!masked)
        return 0;
    return masked;
}

static __forceinline unsigned IsNoReturnCandidate(tagSYMBOL *s)
{
    unsigned bit = s->bit_15;
    __assume(s != 0);
    return bit;
}

static __forceinline BottomUpInformation *GetBottomUp(tagSYMBOL *s)
{
    tagCALLGRAPHNODE *node = s->node;
    __assume(node != 0);
    return &node->bui;
}

class RefCounting {
private:
    static Tuple *__fastcall FindReturnUserVar(Tuple *t, Tuple **out, bool n);
};

// @ 0x1008d130 forced 0,1,2,3,4,5,6,7,9,10,12,13,14,16,18,19,23,24,26,15,20,21,22,17,25/8,11~
Tuple *__fastcall RefCounting::FindReturnUserVar(Tuple *t, Tuple **out, bool n)
{
    tagSYMBOL *fe = Tuple::GetCallFeSym(t);
    *out = 0;
    Tuple *dst = t->dst;
    if (!dst || dst->kind == 0xb)
        return 0;
    if (fe) {
        if (fe->flags_u8 & 0x80)
            return 0;
        if (fe->storage == 4 && IsNoReturnCandidate(fe) && GetBottomUp(fe)->get_ipIsNoReturn())
            return 0;
    }
    Tuple *result = 0;
    bool found = false;
    if (dst->get_isRefPtr()) {
        found = true;
        result = dst;
        *out = t;
    }
    if (KeepMask(1 << dst->kind, 6) && !((dst->kind == 1 || dst->kind == 2) && dst->sym->root->field_4 != 0)) {
        Tuple *use = Tuple::FindUse(t, 0);
        if (!use)
            return 0;
        if (use->opcode == 0x510 || use->opcode == 0x511) {
            if (use->dst->get_isRefPtr() || found) {
                result = use->dst;
                found = true;
                *out = use;
            }
        }
        if (!found && fe && (fe->field_50 & 0x7f) == 4) {
            Tuple *src = use->src;
            Tuple::UnlinkSrc(use, src);
            result = Tuple::MakeTmpVar(t->type);
            SymPromoteTmpvar(result->sym, 0);
            *out = Tuple::MakeUnary(0x510, t->type, result, src, Tuple::InsertBefore, use);
            Tuple::AppendSrc(use, result);
            result->sym->flags_31 |= 1;
        }
    }
    return result;
}
