// build: /GS
// Global-optimisation and hash-table helpers. Every structure is a local view
// with the offsets read off the code of 17.00.61030.
#pragma pack(push, 1)

struct tagSYM;
struct tagBV;
struct tagPAS;
struct tagPASBVPAIR;
struct tagGOPTLIST;
struct tagLOOP;
struct tagBLOCK;
struct tagSBVNEXTPOS { int bytes[3]; };

class TupleType {
public:
    union {
        unsigned bits;
        struct {
            unsigned size : 12;
            unsigned base : 5;
        };
    };
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_8 = 8, MEMPOOL_12 = 12 };

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14
    Tuple *prev;                    // 0x18
    unsigned operandFlags;          // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union { tagSYM *sym; int field_24; };                      // 0x24
    union {
        __int64 value;
        struct { int field_28; int field_2c; };
        struct { int low; int high; };
    };                                                        // 0x28
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    char pad_38[0x28];              // 0x38..0x5f

    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeHshSym(unsigned long op, TupleType type, Tuple *a, Tuple *b);
    static Tuple *__fastcall ReplaceDst(Tuple *t, Tuple *a, Tuple *b);
    static __int64 __fastcall FixIval(__int64 v, TupleType type);
};

struct tagSBV {
    unsigned firstBit;              // 0x00
    unsigned low;                   // 0x04
    unsigned high;                  // 0x08
    tagSBV *next;                   // 0x0c
};

struct tagBV {
    tagSBV *head;                   // 0x00
    unsigned char pool;             // 0x04
    unsigned char field_5[3];
};

struct HshNode {
    HshNode *field_0;               // 0x00
    HshNode *field_4;               // 0x04
    tagSYM *sym;                    // 0x08
    tagSYM *owner;                  // 0x0c
};

struct tagSYM {
    char pad_0[0xc];
    void *field_c;                  // 0x0c
    void *field_10;                 // 0x10
    char pad_14[8];
    void *field_1c;                 // 0x1c
    unsigned field_20;              // 0x20
    char pad_24[4];
    void *field_28;                 // 0x28
    char pad_2c[8];
    char pad_34[3];
    void *field_37;                 // 0x37
    HshNode *field_3c;              // 0x3c
    HshNode *field_40;              // 0x40
    char pad_44[4];
    tagBV *field_48;                // 0x48
    char pad_4c[0x14];
    tagGOPTLIST *field_60;          // 0x60
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char pad_4[0x18];
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
    char pad_24[0x10];
    Tuple *field_34;                // 0x34
    char pad_38[0xac - 0x38];
    tagLOOP *owner;                 // 0xac
};

struct tagLOOP {
    char pad_0[0x14];
    tagBLOCK *field_14;             // 0x14 first block
    tagBLOCK *field_18;             // 0x18 last block
};

// A set of memory locations, a tree of nodes each holding a leaf list.
struct PasLeaf {
    char pad_0[8];
    unsigned char tag;              // 0x08: 0xc when +0x38 is the child node list
    char pad_9[7];
    PasLeaf *next;                  // 0x10
    char pad_14[0x10];
    void *field_24;                 // 0x24
    char pad_28[0x10];
    tagPAS *children;               // 0x38
};

struct tagPAS {
    tagPAS *next;                   // 0x00
    PasLeaf *leaves;                // 0x04
};

// A symbol's list of the definitions of its operands.
struct DepList {
    char pad_0[0xc];
    Tuple *first;                   // 0x0c
};

// One entry of a hash bucket: a chain of entries, each standing for a symbol.
struct HshEntry {
    HshEntry *next;                 // 0x00
    char pad_4[0xc];
    tagSYM *sym;                    // 0x10
};

// The compiler's thread state: a table of hash buckets at 0xe0f0 and the
// massive-data pairs at 0xeab4.
struct HshState {
    char pad_0[0xe0e8];
    void *table[103];               // 0xe0e8: the scan reads the entry two words on
    char pad_1a4[0xeab4 - 0xe284];
    tagPASBVPAIR *pairs;            // 0xeab4
    int field_eab8;                // 0xeab8
};

// What a symbol points at from +0x37, and the block at +0x28 of that.
struct SymAux {
    char pad_0[0x28];
    tagBLOCK *field_28;             // 0x28
};

// A sparse bit-vector chunk, as the hash module sees it.
struct SbvChunk {
    unsigned firstBit;              // 0x00
    unsigned low;                   // 0x04
    unsigned high;                  // 0x08
    SbvChunk *next;                 // 0x0c
};

#pragma pack(pop)

extern __declspec(thread) int tls_dd88;
extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) HshState tls_0;
extern __declspec(thread) void *tls_de54;
extern __declspec(thread) tagBV *tls_dd94;
extern __declspec(thread) tagBV *tls_de28;

extern const unsigned __int64 BIT_masks[];
extern const unsigned g_100013b4[];

unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall SymKeyToSym(unsigned long key);
int __fastcall GoptListCount(tagGOPTLIST *list);
void __fastcall SbvClrBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

char *__fastcall getmem(unsigned pool, unsigned size);
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagSBV *__fastcall SbvGetOrAddNode(tagBV *bv, unsigned long bit);
tagPAS *__fastcall ItfGetPas(unsigned pas);
void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *kill);
void __fastcall HshUpdateKillVectors(tagSYM *sym);
void __fastcall HshInjectMassiveData(tagPASBVPAIR *pairs);
void __fastcall ItfFreePasBvPairs(tagPASBVPAIR **pairs);
void __fastcall HshRebuildAllAliasIndirKillVector();

int __fastcall LoptIsInductionVariable(Tuple *t);
Tuple *__fastcall LoptGetIVInitialValue(Tuple *t, tagLOOP *loop);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall LoptIsTreeRegionConstant(Tuple *t);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op);
int __fastcall GoptIntCmpEval(__int64 a, __int64 b, int isUnsigned, unsigned size, unsigned char cc);
extern "C" __int64 _allrem(__int64 a, __int64 b);

unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall HshLookUp(unsigned long key, TupleType type, Tuple *a, Tuple *b);
void __fastcall SymFree(tagSYM *sym);
void __fastcall SduMoveTreeBefore(Tuple *a, Tuple *b);
void __fastcall GoptRehashLexicalRange(Tuple *a, Tuple *b, unsigned char c, unsigned char d);

// The symbol in `op` is an equivalent of `sym`: pick the class representative by
// use count. Returns whether a representative had to be chosen.
static __forceinline int __fastcall CheckEquivClassVar(tagSYM *sym, Tuple *op, unsigned long key)
{
    if (op->kind != 2 || !op->sym)
        return 0;
    tagSYM *other = op->sym;
    if (sym->field_c != other->field_c)
        return 0;
    if (sym == other)
        return 0;
    if (sym->field_28 != other->field_28)
        return 0;
    if (tls_dd88 == -1 || tls_dd88 == (int)key) {
        tls_dd88 = (int)key;
        return 0;
    }
    int rep = GoptListCount(SymKeyToSym(tls_dd88)->field_60);
    int n = GoptListCount(sym->field_60);
    if (n > rep) {
        SbvClrBit(tls_dd8c, tls_dd88);
        tls_dd88 = (int)key;
    } else {
        SbvClrBit(tls_dd8c, key);
    }
    return 1;
}

// @ 0x1015c110 open 78% regalloc: the equivalence helper is inlined twice but the loop state lands in other registers and both loops are rotated
int __fastcall LoptCheckEquivClassVars(tagLOOP *loop)
{
    tagSBVNEXTPOS pos;
    tagSYM *sym;
    tagBLOCK *block;
    Tuple *t;
    unsigned long key;
    int result;

    tls_dd88 = -1;
    result = 0;
    key = SbvNextEx(tls_dd8c, &pos);
    while (key != (unsigned long)-1) {
        sym = SymKeyToSym(key);
        for (block = loop->field_14; block != loop->field_18->next; block = block->next) {
            for (t = block->first->next; t != block->last; t = t->next) {
                if (!(t->flags & 1))
                    continue;
                for (Tuple *s = t->src; s; s = s->next)
                    result = result || CheckEquivClassVar(sym, s, key);
                for (Tuple *d = t->dst; d; d = d->next)
                    result = result || CheckEquivClassVar(sym, d, key);
            }
        }
        key = SbvNextEx(0, &pos);
    }
    return result;
}

// @ 0x10138c60 open 88% schedule: the TLS prologue loads fs:[0x2c] before tls_index and the bucket walk keeps its offset in a register
void __fastcall HshBuildKillLists()
{
    HshState *st = &tls_0;
    st->pairs = 0;
    st->field_eab8 = 1;

    for (unsigned off = 0xe0e8; off < 0xe27c; off += 4) {
        for (HshEntry *entry = *(HshEntry **)((char *)st + off + 8); entry; entry = entry->next) {
            tagSYM *sym = entry->sym;
            for (Tuple *t = ((DepList *)sym->field_1c)->first; t; t = t->next) {
                unsigned char kind = (unsigned char)t->kind;
                unsigned mask = 1u << kind;
                if (mask & 6) {
                    tagSYM *s1 = t->sym;
                    HshNode *node = s1->field_3c;
                    while (node && node->sym != sym)
                        node = node->field_0;
                    if (node)
                        continue;
                    node = (HshNode *)getmem(0xc, 0x10);
                    node->sym = sym;
                    node->field_0 = s1->field_3c;
                    s1->field_3c = node;
                    node->owner = s1;
                    node->field_4 = sym->field_40;
                    sym->field_40 = node;

                    // The bit is put in sym's set; the chunk search is written out.
                    if (!sym->field_48) {
                        tagBV *bv = BvAllocPbv(MEMPOOL_12);
                        bv->pool = 0xc;
                        unsigned bit = sym->field_20;
                        unsigned base = bit & ~0x3fU;
                        sym->field_48 = bv;
                        tagSBV **link = &bv->head;
                        tagSBV *chunk = bv->head;
                        while (chunk && chunk->firstBit < base) {
                            link = &chunk->next;
                            chunk = chunk->next;
                        }
                        if (!chunk || chunk->firstBit != base) {
                            chunk = SbvAlloc(bv);
                            chunk->firstBit = base;
                            chunk->next = *link;
                            *link = chunk;
                        }
                        chunk->low |= (unsigned)BIT_masks[bit & 0x3f];
                        chunk->high |= g_100013b4[bit & 0x3f];
                    }
                    if (!s1->field_48) {
                        tagBV *bv = BvAllocPbv(MEMPOOL_12);
                        bv->pool = 0xc;
                        unsigned bit = s1->field_20;
                        s1->field_48 = bv;
                        tagSBV *chunk = SbvGetOrAddNode(bv, bit);
                        chunk->low |= (unsigned)BIT_masks[bit & 0x3f];
                        chunk->high |= g_100013b4[bit & 0x3f];
                    }

                    HshUpdateKillVectors(sym);
                    if (!st->field_eab8)
                        HshRebuildAllAliasIndirKillVector();
                } else if (mask & 0x60) {
                    HshAddToKillList(t->sym, sym);
                } else if (kind == 0xb) {
                    tagPAS *pas = ItfGetPas((unsigned)t->field_24);
                    tagPAS *parent = 0;
                    while (pas) {
                        PasLeaf *leaf = pas->leaves;
                        if (leaf->tag == 0xc) {
                            parent = pas;
                            pas = leaf->children;
                            if (!pas) {
                                pas = parent->next;
                                continue;
                            }
                            leaf = pas->leaves;
                        }
                        for (; leaf; leaf = leaf->next)
                            HshAddToKillList((tagSYM *)leaf, sym);
                        pas = pas->next;
                        if (!pas) {
                            if (!parent)
                                break;
                            pas = parent->next;
                            parent = 0;
                        }
                    }
                }
            }
        }
    }
    st->field_eab8 = 0;
    HshInjectMassiveData(st->pairs);
    ItfFreePasBvPairs(&st->pairs);
    HshRebuildAllAliasIndirKillVector();
}

// @ 0x10159e10 open 90% regalloc: the condition chain and the copy/ReplaceDst block are arranged differently, with a 4-byte frame instead of 0xc
Tuple *__fastcall LoptDiffToConst(Tuple *a, Tuple *b, unsigned char c1, unsigned char c2)
{
    Tuple *x = LoptCalcBinary(a, b, 0x52d);
    unsigned long op = (unsigned long)x->opcode;
    unsigned long other = 0x52c;

    if (op == 0x510) {
        Tuple *s = x->src;
        if (LoptIsRegionConstant(s))
            return s;
    } else if (op == 0x52d || op == 0x52c) {
        if ((c1 || LoptIsRegionConstant(x->src)) &&
            (c2 || LoptIsRegionConstant(x->src->next))) {
            if (op == 0x52d) {
                Tuple *n = x->src->next;
                other = 0x52d;
                if (n->kind == 7) {
                    x->opcode = MapOpcode(0x52c);
                    n->value = Tuple::FixIval(-n->value, x->type);
                    other = 0x52c;
                }
            }
            if (c1 || c2) {
                if (HshLookUp(other, x->type, x->src, x->src->next))
                    return 0;
            }
            Tuple *copy = Tuple::Copy(x, MEMPOOL_0);
            Tuple *sym = Tuple::MakeHshSym(other, copy->type, copy->dst, copy->src->next);
            SymFree(copy->dst->sym);
            Tuple *res = Tuple::ReplaceDst(copy, copy->dst, sym);
            char *base = (char *)tls_de54;
            SduMoveTreeBefore((Tuple *)base, copy);
            tagSYM *k = res->sym;
            unsigned bit = k->field_20;
            *(unsigned short *)((char *)k + 0x3a) |= 6;
            SbvSetBit(tls_dd94, bit);
            SbvSetBit(tls_de28, bit);
            return res;
        }
    }

    for (Tuple *s = x->src; s; s = s->next)
        if (!LoptIsTreeRegionConstant(s))
            return 0;
    Tuple *copy = Tuple::Copy(x, MEMPOOL_0);
    char *p = (char *)*(void **)((char *)tls_de54 + 0x18);
    SduMoveTreeBefore((Tuple *)tls_de54, copy);
    Tuple *t = *(Tuple **)(p + 4);
    GoptRehashLexicalRange(t, copy, 0, 0);
    Tuple *save = copy->dst;
    while (t != copy->next) {
        for (Tuple *d = t->dst; d; d = d->next) {
            unsigned mask = (1u << d->kind) & 6;
            if (!mask || !d->sym->field_1c)
                return copy->src;
            *(unsigned short *)((char *)d->sym + 0x3a) |= 6;
            unsigned bit = d->sym->field_20;
            SbvSetBit(tls_dd94, bit);
            SbvSetBit(tls_de28, bit);
        }
        t = t->next;
    }
    return save;
}
