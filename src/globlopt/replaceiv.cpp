// build: ltcg
// Replacing an induction variable with an expression in another induction variable of the loop.
#include "context.h"
struct tagSYM;
struct tagGOPTLIST;
struct tagBV;

enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TY_INT = 2 };
enum TyFEAlign { TY_ALIGN_0 = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align)
    {
        Init(base, size, align);
    }
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    void *block;                // 0x1c
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union {
        tagSYM *sym;            // 0x24
        struct {
            unsigned char field_24;
            unsigned char cseState; // 0x25
            unsigned char field_26;
            unsigned char field_27;
        };
    };
    union {
        struct {
            unsigned field_28;  // 0x28
            unsigned field_2c;  // 0x2c
        };
        unsigned __int64 val64; // 0x28
    };
    Tuple *src;                 // 0x30
    Tuple *dst;                 // 0x34

    unsigned char get_kind();
    static Tuple *__fastcall FindSrcSym(Tuple *t, tagSYM *sym);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
};

__declspec(noinline) void TupleType::Init(TyBaseType base, unsigned short size, TyFEAlign /*align*/)
{
    bits = ((base & 0x1f) << 12) | (size & 0xfff);
}

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

__declspec(noinline) void __fastcall Tuple::Remove(Tuple *t, int /*how*/)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

struct tagSYM {
    char pad_0[0x1c];
    void *field_1c;             // 0x1c
    unsigned long number;       // 0x20
    char pad_24[0x16];
    unsigned char field_3a;     // 0x3a
    char pad_3b[0x25];
    tagGOPTLIST *list_60;       // 0x60
};

struct tagBLOCK {
    char pad_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

struct tagLOOP {
    char pad_0[0x10];
    tagBLOCK *header;           // 0x10
};

Tuple *__fastcall GoptGetUse(tagSYM *sym);
Tuple *__fastcall GoptGetDef(tagSYM *sym);
void __fastcall LoptChangeLeafType(Tuple *t, TupleType type);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b,
                                        unsigned char c, unsigned char d);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
Tuple *__fastcall ItfUseInRange(Tuple *first, Tuple *last, Tuple *leaf);

// @ 0x1015daa0 forced 0,1,2,6,7,11,16,12,13,14,22,28,24,26,27,3,8,9,10,20,21,5,15,4,17,18/19,23,25; counts entry=1000 bi@9.0=0:0:0 bi@37.0=0:0:0 bi@85.0=0:0:0 bi@189.0=0:0:0 fill; speed off
void __fastcall LoptReplaceInductionVariable(tagLOOP *loop, Tuple *t, Tuple *other, Tuple *diff, int *count)
{
    Tuple *dst = t->dst;
    Tuple *otherDst = other->dst;
    tagSYM *sym = dst->sym;
    tagSYM *otherSym = otherDst->sym;
    if (otherSym == sym)
        return;

    Tuple *use;
    while ((use = GoptGetUse(sym)) != 0) {
        if (use->cseState == 4) {
            Tuple::Remove(use, 0);
            continue;
        }
        if (diff->get_kind() == 7 && diff->val64 == 0) {
            Tuple *leaf;
            while ((leaf = Tuple::FindSrcSym(use, sym)) != 0) {
                TupleType type = leaf->type;
                Tuple *copy = Tuple::Copy(otherDst, MEMPOOL_0);
                LoptChangeLeafType(copy, type);
                Tuple::ReplaceSrc(use, leaf, copy);
                GoptRehashLexicalHelper(use, 0, 0, 0, 0);
                otherSym->list_60 = GoptListPush(otherSym->list_60, use);
                ++*count;
                if (use->opcode == 0x50d) {
                    Tuple *found = Tuple::FindUse(use, 0);
                    GoptRehashLexicalHelper(found, 0, 0, 0, 0);
                }
            }
            continue;
        }
        Tuple *leaf;
        while ((leaf = Tuple::FindSrcSym(use, sym)) != 0) {
            TupleType origType = leaf->type;
            TupleType calcType;
            unsigned base = (origType.bits >> 12) & 0x1f;
            if (base == 6 || base == 7)
                calcType = TupleType(TY_INT, (unsigned short)(origType.bits & 0xfff), TY_ALIGN_0);
            else
                calcType = origType;
            Tuple *c1 = Tuple::Copy(otherDst, MEMPOOL_0);
            LoptChangeLeafType(c1, calcType);
            Tuple *c2 = Tuple::Copy(diff, MEMPOOL_0);
            LoptChangeLeafType(c2, calcType);
            Tuple *add = Tuple::MakeHshBinary(0x52c, calcType, c1, c2, Tuple::InsertBefore, use);
            tagSYM *addSym = add->dst->sym;
            CContext *state = &tlsContext;
            __assume(state != 0);
            SbvSetBit(state->tls_dd8c, addSym->number);
            unsigned line = use->line;
            __assume(line != 0xffffffff);
            add->line = (unsigned short)line;
            Tuple *repl = Tuple::Copy(add->dst, MEMPOOL_0);
            if (repl->type.bits != origType.bits)
                LoptChangeLeafType(repl, origType);
            Tuple::ReplaceSrc(use, leaf, repl);
            GoptRehashLexicalHelper(use, 0, 0, 0, 0);
            otherSym->list_60 = GoptListPush(otherSym->list_60, add);
            ++*count;
            if (use->opcode == 0x50d) {
                Tuple *found = Tuple::FindUse(use, 0);
                GoptRehashLexicalHelper(found, 0, 0, 0, 0);
            }
        }
    }

    Tuple *def;
    while ((def = GoptGetDef(sym)) != 0)
        Tuple::Remove(def, 0);

    if (sym->field_1c && (sym->field_3a & 1)) {
        tagBLOCK *blk = loop->header;
        if (!ItfUseInRange(blk->first, blk->last, t->dst))
            Tuple::Remove(t, 0);
    }
}

TupleType LoptKeepInit(TyBaseType b, unsigned short s)
{
    return TupleType(b, s, TY_ALIGN_0);
}
