#include "symbol.h"
#include "tuple.h"

#pragma pack(push, 1)
#pragma pack(pop)

enum { KIND_RETURN = 0xf, KIND_BRANCH = 0x11, TK_CODEADDR = 4 };

// A call or another instruction the search must not cross.
static __forceinline int IsFence(Tuple *t)
{
    unsigned opcode = t->opcode;
    return opcode == 0x54b || opcode == 0x551 || opcode == 0x581 || opcode == 0x57a || opcode == 0x5d4;
}

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// For a temp with two defs ("a = c ? x : y" lowered as branch + two stores), returns the second def
// and, in *out, the tuple after which to leave a stub; 0 when the shape does not fit.
// @ 0x100f1d30 forced 0,1,4,7,8,9,10,11,12,13,15,17,2,3,5,6,16,18,19,20,24,25,35,26,27,28,29,30,31,32,33,37,38,41,42,43,44,45,46,47,48,49,50,51,36,57,52,53,54,55,56,40,58,14~,34,39/21,22,23; reg _br$1 edi; reg _lab$1 ebx; reg _target$1 ecx; reg t431 ecx
Tuple *__fastcall WvmGetQuestionOpDef(tagSYM *s, Tuple *def, Tuple **out)
{
    Tuple *t = def->next;
    Tuple *br = 0;
    Tuple *lab = 0;

    if (t == 0)
        return 0;
    for (; t != 0; t = t->next) {
        unsigned char kind = t->kind;
        if (kind == KIND_BRANCH) {
            if (br != 0)
                return 0;
            br = t;
        } else if (kind == KIND_LABEL) {
            if (lab != 0)
                return 0;
            lab = t;
        } else {
            if (kind == KIND_RETURN || IsFence(t))
                return 0;
            if (t->opcode == 0x5c8 && t->src->sym->base == s)
                return 0;
            if (t->opcode == 0x5ce && t->src->sym->base == s)
                break;
        }
    }
    if (br == 0 || KindOf(br->src) != TK_CODEADDR)
        return 0;
    if (br->opcode == 0x627 || br->opcode == 0x63f) {
        if (lab == 0)
            return 0;
    } else if (lab != 0) {
        return 0;
    }

    Tuple *p = t->next;
    for (;; p = p->next) {
        if (p == 0)
            return 0;
        unsigned char kind = p->kind;
        if (kind == KIND_BRANCH || kind == KIND_RETURN || IsFence(p))
            return 0;
        if (kind == KIND_LABEL)
            break;
    }
    if (p->indirectSym != br->src->sym)
        return 0;
    if (lab == 0) {
        *out = br;
        return t;
    }

    for (p = def->prev; p != 0; p = p->prev) {
        unsigned char kind = p->kind;
        if (kind == KIND_BRANCH) {
            Tuple *target = p->src;
            if (target->kind != TK_CODEADDR || target->sym->field_34_b != 3 || target->sym->label != lab ||
                lab->src->next != 0)
                return 0;
            *out = 0;
            return t;
        }
        if (kind == KIND_LABEL || kind == KIND_RETURN || IsFence(p))
            return 0;
    }
    return 0;
}
