// More SSA peepholes, late rewrites and hash-table helpers.
#include "context.h"

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple;
struct tagBLOCK {
    tagBLOCK *next;
    int field_4;
    Tuple *field_8;
    char pad_c[0xc];
    int field_18;
    char pad_1c[0x80];
    struct tagBV *field_9c;
    char pad_a0[0x18];
    unsigned long field_b8;                         // its bit in a set of blocks
};
struct tagFUNC {
    int field_0;
    int field_4;
    Tuple **head;
    Tuple *first;
    int opcode;
};
enum tagMEMPOOL { MP_0 = 0, MP_2 = 2, MP_0x1a = 0x1a, MP_0x1b = 0x1b };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1, SSA_CONTEXT_TWO = 2 };

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; int field_18; };
    tagBLOCK *block;
    unsigned short line;
    unsigned short field_22;
    int field_24;
    int field_28;
    int field_2c;
    Tuple *src;
    Tuple *dst;
    char tail[0x64];                                // 0x38..0x9b, including field_3d at 0x3d
    int field_9c;                                   // 0x9c

    void set_ssa_DefNo(unsigned value);
    static Tuple *PrependDst(Tuple *t, Tuple *a);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceAndUnlinkDst(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *MakeUnary(unsigned opcode, TupleType type, Tuple *a, Tuple *b,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static Tuple *MakePhi(TupleType type);
    static Tuple *AppendSrc(Tuple *t, Tuple *a);
    static Tuple *AppendDst(Tuple *t, Tuple *a);
    static void Free(Tuple *t);
};

struct tagOPTRENAME {
    int state;                                      // 0x00; 3 means killed
    tagBLOCK *block;                                // 0x04: where it is defined
    int field_8;                                    // 0x08
    int field_c;                                    // 0x0c
    int field_10;                                   // 0x10
};

void __fastcall SsaOptPushDef(Tuple *t, SSA_CONTEXT ctx, Tuple *a, int hash);
Tuple *__fastcall SsaRewriteAliasedDef(Tuple *t, Tuple **out);
Tuple *__fastcall SsaRewriteAliasedUse(Tuple *t, Tuple *a, Tuple *b);
Tuple *__fastcall SsaRewriteAndStoreForward(Tuple *t, Tuple *a, Tuple *b, int arg, Tuple **out);
tagOPTRENAME *__fastcall SsaOptCheckAssociateDef(tagOPTRENAME *ren, Tuple *t, Tuple *a, tagBLOCK *block, int arg);
int __fastcall SsaOptHshLeaf(Tuple *t);
tagOPTRENAME *__fastcall SsaOptTos(int hash, Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall SsaDetermineIndirBucket(Tuple *t);
int __fastcall SsaOptLookupIndir(Tuple *t, int bucket);
char *__fastcall getmem(unsigned pool, unsigned size);
unsigned char __fastcall FbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall SsaBuildIndirBvs(tagFUNC *func);
bool __fastcall SsaIsIndirRangeChecked(Tuple *func, tagBLOCK *block, unsigned value, bool flag);
void __fastcall SsaAllocateForwardVects();
void __fastcall SsaFillForwardVects(tagFUNC *func);
void __fastcall InsertAfter(Tuple *where, Tuple *t);

// Return the phi's new definition after rewriting each incoming value.
// @ 0x10158720 forced frame align pad
Tuple *__fastcall SsaRewritePhiLval(Tuple *t, Tuple *a, Tuple *c, int d, Tuple **out)
{
    Tuple::PrependDst(t, c);
    SsaOptPushDef(t, SSA_CONTEXT_TWO, c, d);
    Tuple *p = t->src;
    while (p) {
        Tuple *next = p->next;
        Tuple *def = SsaRewriteAliasedDef(p->prev, out);
        SsaRewriteAliasedUse(t, p, def);
        p = next;
    }
    return c;
}

// Rewire an rvalue's use to a definition, using the profile's cold path when it has an associate.
// @ 0x1008f1a0 forced 0,2,3,4,5,6,7/1
void __fastcall SsaOptWireRvalUse(Tuple *t, Tuple *t2, int arg, tagBLOCK *block, tagOPTRENAME *ren)
{
    if (tlsContext.renamesParts)
        ren = SsaOptCheckAssociateDef(ren, t, t2, block, arg);
    if (ren) {
        if (FbvTestBit(block->field_9c, ren->block->field_b8)) {
            if (t->field_18 != ren->field_8) {
                t->field_18 = ren->field_8;
                ++ren->field_10;
            }
        }
    }
}

struct RangeEntry {
    RangeEntry *next;                               // 0x00
    Tuple *tuple;                                   // 0x04
    int field_8;                                    // 0x08
    int field_c;                                    // 0x0c
    bool field_10;                                  // 0x10
};

// Hash the leaves of the indirect range list, then decide for each whether it is range checked.
// @ 0x1017b7f0 forced conv ?SsaIsIndirRangeChecked@@YI_NPAVTuple@@PAUtagBLOCK@@I_N@Z dead=0
void __fastcall SsaOptRangeCheck(tagFUNC *func)
{
    RangeEntry *p = (RangeEntry *)((void *&)tlsContext.tls_114bc);
    while (p) {
        p->field_c = SsaOptHshLeaf(p->tuple);
        p = p->next;
    }
    SsaBuildIndirBvs(func);
    p = (RangeEntry *)((void *&)tlsContext.tls_114bc);
    while (p) {
        Tuple *tup = p->tuple;
        tup->tail[5] ^= (SsaIsIndirRangeChecked((Tuple *)func, (tagBLOCK *)p->field_8,
                                                p->field_c, p->field_10)
                         ^ tup->tail[5]) & 1;
        p = p->next;
    }
}

struct HshEntry {
    int field_0;
    int id;
    Tuple *tuple;
};

// Look up an indirect tuple, inserting a fresh entry with a new serial number when absent.
// @ 0x1017bc10 forced shrinkwrap off
int __fastcall SsaOptHshIndir(Tuple *t)
{
    int bucket = SsaDetermineIndirBucket(t);
    int found = SsaOptLookupIndir(t, bucket);
    if (found)
        return found;
    HshEntry *e = (HshEntry *)getmem(0x17, 0xc);
    e->tuple = t;
    e->field_0 = (int)tlsContext.tls_1148c[bucket];
    ++tlsContext.lastOperand;
    e->id = tlsContext.lastOperand;
    tlsContext.tls_1148c[bucket] = e;
    return tlsContext.lastOperand;
}

// Drop phi definitions that have no real uses, unlinking their source and destination lists.
// Rewrite an aliased use, changing the leaf type and opcode of the instruction that reads it.
// @ 0x1008d6f0 forced reg _copy$1 ebx; reg _t$1 edi; frame align pad
Tuple *__fastcall SsaRewriteAliasedUse(Tuple *t, Tuple *b, Tuple *c)
{
    TupleType type;
    Tuple *copy = Tuple::Copy(c, MP_0);
    copy->set_ssa_DefNo(0);
    copy->field_14 &= ~3;
    copy->prev = c;
    if (t->opcode != 0x529) {
        type = b->type;
        Tuple::ChangeLeafType(copy, type);
    }
    if (t->opcode == 0x512)
        t->opcode = MapOpcode(0x510);
    return Tuple::ReplaceSrc(t, b, copy);
}

// Blocks are held in a list with a sentinel head: next is the first field, the walk flag is at 0x18.
void __fastcall SsaComputeForwardVectSizes(tagBLOCK *first);

// Allocate the forward-edge vectors and fill them, clearing the low flag on each block on the way.
// @ 0x10168f10 forced frame align pad
void __fastcall SsaComputeForwardEdges(tagFUNC *func)
{
    int count = ((volatile int &)tlsContext.lastDefinition) + 2;
    ((volatile int &)tlsContext.defCapacity) = count;
    ((void *&)tlsContext.uses) = getmem(0x1a, (((volatile int &)tlsContext.lastDefinition) + 2) * 12);
    tagBLOCK *p = (tagBLOCK *)func->head;
    while ((p = p->next) != 0) {
        p->field_18 &= ~1;
    }
    SsaComputeForwardVectSizes(*(tagBLOCK **)func->head);
    SsaAllocateForwardVects();
    p = (tagBLOCK *)func->head;
    while ((p = p->next) != 0) {
        p->field_18 &= ~1;
    }
    SsaFillForwardVects(func);
}

// Rewrite a non-phi lvalue: first try the forward store, then push a definition and build a new unary.
