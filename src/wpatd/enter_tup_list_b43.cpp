// build: ltcg
// Whole-program analysis of tuple lists (wpatd.obj).
#include "tuple.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

enum WPA_PHASE { WPA_PHASE_0 };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                                 // 0x20
    char field_24[0x10];
    unsigned char kind;                             // 0x34
    unsigned char field_35;
    unsigned char flags36;                          // 0x36
    char field_37[4];
    unsigned attributes;                            // 0x3b
};
#pragma pack(pop)

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    char field_9[3];
    tagSYM *base;                                   // 0x0c
    tagSYM *next;                                   // 0x10
    int field_14;                                   // 0x14
    int field_18;                                   // 0x18
    int field_1c;                                   // 0x1c
    unsigned field_20;                              // 0x20
    int field_24;                                   // 0x24
    int field_28;                                   // 0x28
    char field_2c[0x14];
    void *field_40;                                 // 0x40
};

struct tagBESYMLIST {
    tagBESYMLIST *next;
    tagSYM *sym;
};

struct tagFUNC {
    char field_0[0x3c];
    Tuple *field_3c;                                // 0x3c
    char field_40[0xe4 - 0x40];
    unsigned field_e4;                              // 0xe4
};

char *getmem(unsigned pool, unsigned size);
void WpaTDMakeAsmConserv(Tuple *p);
Tuple *EhFuncletTuples(Tuple *t);
unsigned SSSetIsWpaNoRestrict(tagSYMBOL *, unsigned);

// The real bodies of the callees in wpautl.obj: the caller relies on the registers they leave alone.
__declspec(noinline) int WpaSymIsGlobal(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->base->symbol;
    return symbol && (symbol->flags36 & 0x20);
}

__declspec(noinline) int WpaSymIsSafe(tagSYM *sym)
{
    tagSYMBOL *symbol = sym->base->symbol;
    return symbol && symbol->kind == 1 && (symbol->attributes & 0x1e0) != 0x40 && !(symbol->flags & 0x2000);
}

__declspec(noinline) int WpaSymIsUnaliasedScalar(tagSYM *sym)
{
    return WpaSymIsSafe(sym) && !sym->base->next;
}

__declspec(noinline) int WpaSymIsListMember(tagBESYMLIST *list, tagSYM *sym)
{
    for (; list; list = list->next)
        if (list->sym == sym)
            return 1;
    return 0;
}

__declspec(noinline) void WpaSetSymNoRestrict(tagSYM *sym, WPA_PHASE)
{
    tagSYMBOL *symbol = sym->base->symbol;
    if (symbol->kind == 1)
        SSSetIsWpaNoRestrict(symbol, 1);
}

// The base symbol is read again at each use.
static __forceinline tagSYM *BaseOf(tagSYM *sym)
{
    _ReadWriteBarrier();
    return sym->base;
}

static __forceinline unsigned TypeBits(tagSYM *sym)
{
    return BaseOf(sym)->type.bits & 0x1f000;
}

static __forceinline void AddSym(tagBESYMLIST **list, tagSYM *sym)
{
    tagBESYMLIST *head = *list;
    tagBESYMLIST *item = (tagBESYMLIST *)getmem(0, sizeof(tagBESYMLIST));
    item->next = head;
    item->sym = sym;
    *list = item;
}

static __forceinline int IsOnList(tagBESYMLIST *list, tagSYM *sym)
{
    for (; list; list = list->next)
        if (list->sym == sym)
            return 1;
    return 0;
}

// @ 0x100ce7e0 forced 0,23,39,40,51,52,1,2,3,4,5,6,19,20,21,22,24,25,26,27,28,29,30,31,32,34,37,35,36,7,8,9,10,11,12,16,18,53,38,17,13,42/14,15,33,41,43,44,45,46,47,48,49,50; frame align pad
void __fastcall WpaTDEnterTupList(tagFUNC *func, Tuple *t, tagBESYMLIST **list)
{
    for (; t; t = t->next) {
        switch (t->opcode) {
        case 0x555:
            for (Tuple *p = t->dst; p; p = p->next) {
                if (p->kind != 2)
                    continue;
                tagSYM *sym = p->sym;
                if (sym && sym->base->symbol && !WpaSymIsGlobal(sym))
                    WpaSetSymNoRestrict(sym, WPA_PHASE_0);
            }
            WpaTDMakeAsmConserv(t->condSetterList);
            break;
        case 0x579:
            WpaTDEnterTupList(func, EhFuncletTuples(t), list);
            break;
        default:
            if (!(t->flags & TUPLE_IS_INSTR))
                break;
            for (Tuple *p = t->dst; p; p = p->next) {
                if (p->kind != 2)
                    continue;
                tagSYM *sym = p->sym;
                if (TypeBits(sym) == 0x6000 || TypeBits(sym) == 0x7000)
                    continue;
                sym = BaseOf(sym);
                if (!WpaSymIsUnaliasedScalar(sym))
                    continue;
                if (WpaSymIsGlobal(sym) ||
                    ((func->field_e4 & 0x800) &&
                     (sym->kind == 4 || sym->kind == 5 || sym->kind == 3 || sym->kind == 6))) {
                    if (!WpaSymIsListMember(*list, sym))
                        AddSym(list, sym);
                }
            }
            for (Tuple *p = t->src; p; p = p->next) {
                if (p->kind != 2)
                    continue;
                tagSYM *sym = p->sym->base;
                unsigned type = sym->type.BaseType();
                if (type == 6 || type == 7)
                    continue;
                if (!WpaSymIsSafe(sym))
                    continue;
                if (sym->base->next)
                    continue;
                if ((sym->base->symbol && (sym->base->symbol->flags36 & 0x20)) || sym->kind == 4 ||
                    ((func->field_e4 & 0x800) && (sym->kind == 5 || sym->kind == 6))) {
                    if (!IsOnList(*list, sym))
                        AddSym(list, sym);
                }
            }
        }
    }
}
