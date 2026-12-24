enum tagMEMPOOL { };
// tuple.h declares Tuple::Copy with an int; the public name has tagMEMPOOL there.
#define Copy(tuple, pool) Copy(Tuple *t, tagMEMPOOL memoryPool)
#include "tuple.h"
#undef Copy

// ---------------------------------------------------------------------------
// Views of the compiler's structures: only the fields these functions read are named.
// ---------------------------------------------------------------------------

// A symbol, as the SDSU code sees it: the definition at 0x18 and the equivalence fields.
struct tagSYM {
    TupleType field_0;                  // 0x00 the symbol's type
    char field_4[4];                    // 0x04
    unsigned char field_8;              // 0x08
    char field_9[3];                    // 0x09
    tagSYM *field_c;                    // 0x0c
    char field_10[8];                   // 0x10
    Tuple *definition;                  // 0x18 the instruction that defines it
    char field_1c[4];                   // 0x1c
    unsigned long field_20;             // 0x20
    unsigned long field_24;             // 0x24 compared with a type's size in MscIsCopyConstructorForRVO
    long field_28;                      // 0x28
    char field_2c[8];                   // 0x2c
};

// The instruction-level summary of a function. Its ip flags stand at +0x50 of the call graph node;
// src/globopt/savant_b2.cpp has the same layout.
struct BottomUpInformation {
    int field_0;                        // 0x00 (0x50 in the node)
    int field_4;                        // 0x04 (0x54)
    int field_8;                        // 0x08 (0x58)
    int field_c;                        // 0x0c (0x5c)
    bool CanWriteRealValue();
    void set_ipNoUnknownKills(bool);
    void set_ipNoUnknownRefs(bool);
    void set_ipSafeGlobalNotKilled(bool);
    void set_ipSafeGlobalNotRefd(bool);
    void set_ipNoGlobalStateMods(bool);
    void set_ipNoGlobalStateRefs(bool);
    void set_ipHasOnlyCanCseIntrinsics(bool);
};

struct tagBV {
    char field_0[4];                    // 0x00
    unsigned char field_4;              // 0x04 the pool it was made in
};

struct tagCALLGRAPHNODE {
    char field_0[4];                    // 0x00
    void *field_4;                      // 0x04 the symbol it belongs to
    char field_8[0x48];                  // 0x08
    BottomUpInformation ip;             // 0x50
    char field_60[0xc];                 // 0x60
    tagBV *field_6c;                    // 0x6c
    tagBV *field_70;                    // 0x70
};

// A symbol as the symbol table code sees it. Packed: the flags dword at 0x3b is unaligned.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[4];                    // 0x00
    char *field_4;                      // 0x04 its name
    char field_8[0x18];                  // 0x08
    unsigned long field_20;             // 0x20
    char field_24[0x10];                // 0x24
    unsigned char kind;                 // 0x34
    char field_35;                      // 0x35
    unsigned char field_36;             // 0x36
    char field_37[4];                   // 0x37
    unsigned long field_3b;             // 0x3b
    char field_3f;                      // 0x3f
    char field_40[0x18];                // 0x40
    tagCALLGRAPHNODE *field_58;         // 0x58
    unsigned long field_5c;             // 0x5c
};
#pragma pack(pop)

struct tagSYMTAB {
    char field_0[0x18];                 // 0x00
};

// What the symbol table globals are wrapped in (the writer of this session's thread is checked).
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };

enum tagSSR_TYPE { };
enum PutSymFlags { };

extern char g_10018730[];
extern tagSYMTAB Symtab0;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> MscInitializerDummyFuncSymbol;

// ---------------------------------------------------------------------------
// Callees, with the types of their public names.
// ---------------------------------------------------------------------------

tagSYM *__fastcall SymMakeTmpReg(TupleType type);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
tagSYMBOL *__fastcall newsym(tagSSR_TYPE type, tagMEMPOOL pool);
tagCALLGRAPHNODE *__fastcall CgAllocNode();
unsigned long __fastcall newkey();
unsigned long __fastcall SSSetKey(tagSYMBOL *sym, unsigned long key);
char *__fastcall pstrdup(const char *s, tagMEMPOOL pool);
int __fastcall SSMarkIsInstantiate(tagSYMBOL *sym);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSYMBOL *__fastcall putsym(tagSYMTAB *table, tagSYMBOL *sym, PutSymFlags flags);

// The mask kept in a local, returned by value: that keeps the original's `and eax, 6` (docs/codegen.md).
static __forceinline int RegOrMemMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned short SizeOf(TupleType *t)
{
    unsigned short size = (unsigned short)t->bits & 0xfff;
    __assume(t != 0);
    return size;
}

// ---------------------------------------------------------------------------
// Functions
// ---------------------------------------------------------------------------

// @ 0x1008cdc0 forced 0,1,2,3,5,6,7,14,8,9,10,11,13,15,4,12; frame align on; prio _b$1 first; reg _b$1 ebx; reg t392 ecx; reg _next$1 edi; reg _src$1 esi; prio _next$1 1; reg _r$1#1 eax; reg _r$1#2 eax; slot _old$1$3579 -12
Tuple *__fastcall SduReplicatePureTree(tagSYM *sym, Tuple **a, Tuple **b)
{
    Tuple *t = Tuple::Copy(sym->definition, (tagMEMPOOL)0);
    Tuple *src = t->src;
    *a = t;
    *b = t;
    while (src) {
        Tuple *next = src->next;
        if (RegOrMemMask(src) && src->sym->definition) {
            Tuple *first;
            Tuple *last;
            Tuple *r = SduReplicatePureTree(src->sym, &first, &last);
            TupleType type = src->type;
            if (type.bits != r->type.bits) {
                r->type.bits = type.bits;
                r->sym = SymMakeEquiv(r->sym, type, type.bits & 0xfff, 0);
            }
            Tuple::ReplaceAndUnlinkSrc(*b, src, r);
            Tuple::Free(src);
            Tuple::InsertListAfter(last, *a, 0);
            *a = first;
        }
        src = next;
    }
    Tuple *result = 0;
    for (Tuple *dst = (*b)->dst; dst; dst = dst->next) {
        if (RegOrMemMask(dst) && dst->sym->definition) {
            tagSYM *old = dst->sym;
            tagSYM *tmp = SymMakeTmpReg(dst->type);
            Tuple *definition = *b;
            dst->sym = tmp;
            dst->reg = tmp;
            tmp->definition = definition;
            if (old->field_c == sym->field_c) {
                Tuple *copy = Tuple::Copy(dst, (tagMEMPOOL)0);
                result = copy;
                if (copy->type.bits != sym->field_0.bits) {
                    copy->type.bits = sym->field_0.bits;
                    copy->sym = SymMakeEquiv(copy->sym, sym->field_0, SizeOf(&sym->field_0), 0);
                }
            }
        }
    }
    return result;
}
// @ 0x10197b00 forced 0,12,11,31,13,14,15,16,18,19,21,30,22,23,25,26,27,28,29,1,2,3,4,5,7,9,10,8,24,20,6~,17; shrinkwrap off
int __fastcall MscIsCopyConstructorForRVO(Tuple *call, tagSYM *result, tagSYM **out)
{
    *out = 0;
    if (call->opcode == 0x525) {
        Tuple *dst = call->dst;
        if (dst->kind == 6) {
            Tuple *p = dst->src;
            if (p->kind != 2 || p->sym != result)
                return 0;
            Tuple *q = call->src;
            if (q->kind == 2) {
                tagSYM *sym = q->sym;
                if (sym->field_8 == 4 || sym->field_8 == 3) {
                    if (sym->field_28)
                        return 1;
                    tagSYM *s2 = sym->field_c;
                    if (s2->field_24 == ((unsigned short)call->type.bits & 0xfff))
                        *out = s2;
                }
            }
            return 1;
        }
    }
    if (call->kind != 0xe)
        return 0;
    tagSYM *mem = 0;
    int found = 0;
    Tuple *src = call->src;
    while (src) {
        if (((1 << src->kind) & 6) && src->sym->definition) {
            Tuple *def = src->sym->definition;
            if (def->opcode == 0x50d || def->opcode == 0x524) {
                Tuple *s = def->src;
                if (s->kind == 2 && result == s->sym) {
                    found = 1;
                } else {
                    if (s->kind != 3)
                        return found;
                    if (mem)
                        return found;
                    mem = s->sym;
                    if (mem->field_8 != 4 && mem->field_8 != 3)
                        return found;
                    if (mem->field_28)
                        return found;
                }
            }
        }
        src = src->next;
    }
    if (found && mem)
        *out = mem->field_c;
    return found;
}
