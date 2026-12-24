// Batch 61: SsaGoptRenameLvals (ssa_alias.obj), SsaInsertVirtualDominanceFrontier (ssa_core.obj),
// SzoResizeCmp (sizeopt.obj).
//
// Tuple, tagSYM, tagBLOCK and tagOPTRENAME are the compiler's structures at the offsets 17.00.61030
// reads them at; only the members these three functions touch are named. The thread state is
// declared member by member as the separate thread-local variables the source sees.

struct tagSYM;
struct tagBLOCK;
struct tagOPTRENAME;
struct tagSBV;
struct tagBV;

class TupleType {
public:
    unsigned bits;                                              // 0x10 in Tuple
    unsigned size32() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                                               // 0x00
    Tuple *next;                                                // 0x04
    int opcode;                                                 // 0x08
    unsigned char kind;                                         // 0x0c
    unsigned char flags;                                        // 0x0d
    unsigned char field_e;                                      // 0x0e
    unsigned char condition;                                    // 0x0f
    TupleType type;                                             // 0x10
    union { unsigned field_14; struct { unsigned ssaKind : 2; unsigned defNo : 30; }; }; // 0x14
    union { Tuple *prev; Tuple *field_18; };                     // 0x18
    tagBLOCK *block;                                            // 0x1c
    unsigned short line;                                        // 0x20
    unsigned short field_22;                                    // 0x22
    union { int field_24; tagSYM *sym; };                        // 0x24
    int field_28;                                               // 0x28
    int field_2c;                                               // 0x2c
    Tuple *src;                                                 // 0x30
    Tuple *dst;                                                 // 0x34
    int field_38;                                               // 0x38
    int field_3c;                                               // 0x3c
    int field_40;                                               // 0x40
    int field_44;                                               // 0x44

    void set_ssa_DefNo(unsigned value);
};

struct tagSYM {
    int field_0;                                                // 0x00
    int field_4;                                                // 0x04
    unsigned char kind;                                         // 0x08
    unsigned char field_9;                                      // 0x09
    unsigned char field_a;                                      // 0x0a
    unsigned char field_b;                                      // 0x0b
    tagSYM *field_c;                                            // 0x0c
    int field_10;                                               // 0x10
    int field_14;                                               // 0x14
    Tuple *field_18;                                            // 0x18
    int field_1c;                                               // 0x1c
    unsigned field_20;                                          // 0x20
    int field_24;                                               // 0x24
    int field_28;                                               // 0x28
    int field_2c;                                               // 0x2c
    int field_30;                                               // 0x30
    int field_34;                                               // 0x34
    int field_38;                                               // 0x38
    int field_3c;                                               // 0x3c
    int field_40;                                               // 0x40
    int field_44;                                               // 0x44
};

// One node of a bit vector: the bit index of its first bit, two 32-bit words, the next node.
#pragma pack(push, 4)
struct tagSBV {
    unsigned index;                                             // 0x00
    union { unsigned __int64 bits; struct { unsigned bits0, bits1; }; };
    tagSBV *next;                                               // 0x0c
};
#pragma pack(pop)

struct tagBV {
    tagSBV *nodes;                                              // 0x00
    int field_4;                                                // 0x04
    char pad[0x14];
};

struct tagSBVNEXTPOS {
    tagSBV *node;
    unsigned bits0;
    unsigned bits1;
};

struct tagBLOCK {
    tagBLOCK *next;                                             // 0x00
    tagBLOCK *field_4;                                          // 0x04
    void *incoming;                                             // 0x08
    void *outgoing;                                             // 0x0c
    int field_10;                                               // 0x10
    int field_14;                                               // 0x14
    int flags;                                                  // 0x18
    Tuple *first;                                               // 0x1c
    Tuple *last;                                                // 0x20
    char pad[0x6c - 0x24];
    tagBV *domFrontier;                                         // 0x6c
    char pad2[0xb8 - 0x70];
    int number;                                                 // 0xb8
};

struct tagKillAct;
struct tagOPTRENAME {
    int state;                                          // 0x00, 3: killed
    tagBLOCK *block;                                    // 0x04
    Tuple *def;                                         // 0x08
    int hash;                                           // 0x0c
    int uses;                                           // 0x10
    tagKillAct *killActions;                            // 0x14
    tagOPTRENAME *prev;                                 // 0x18, the entry below
    tagOPTRENAME *covering;                             // 0x1c, the next definition of a part of the same symbol
    tagOPTRENAME *parts;                                // 0x20
    int field_24;                                       // 0x24
};

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2, SSACLASS_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1, SSA_CONTEXT_TWO = 2 };

// ---- thread-local state, by its offset in the thread block ----

extern __declspec(thread) int tls_123f4;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) void *tls_1146c;
extern __declspec(thread) void *tls_11464;
extern __declspec(thread) void *tls_11468;
extern __declspec(thread) tagOPTRENAME **tls_114ec;             // rename entries by block number
extern __declspec(thread) int tls_114f8;                        // inserted-entry counter
extern __declspec(thread) int *tls_11488;                        // definition number -> hash
extern __declspec(thread) tagOPTRENAME **tls_11484;             // def/no -> rename node
extern __declspec(thread) unsigned tls_114dc;                        // virtual-def counter
extern __declspec(thread) unsigned tls_114a8;                        // its capacity
extern __declspec(thread) int tls_114b8;
extern __declspec(thread) void *tls_114d8;

struct pool { pool *next; unsigned size; };
struct pool_header {
    pool *blocks;                                       // 0x00
    char *next;                                         // 0x04
    unsigned left;                                      // 0x08
    char *spare;                                        // 0x0c
    unsigned spareLeft;                                 // 0x10
};
class MEMALLO {
public:
    pool_header pools[47];
    static pool *GetPool();
};
extern __declspec(thread) MEMALLO tls_8;

// The original declares this as a class template instance, which changes its public name;
// mirror that so the reference in the build has the same name.
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const unsigned long RegAttrib[];
extern const unsigned __int64 BIT_masks[];
extern unsigned g_100011b4[];
extern unsigned BIT_clear_masks[];

extern "C" void *__fastcall getmem(int fixed, unsigned size);
extern "C" void *__cdecl memset(void *dst, int value, unsigned n);
void __fastcall SsaRealloc(int old, int newSize);

unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
tagSBV *__fastcall SbvAlloc(tagBV *bv);
tagOPTRENAME **__fastcall SsaObtainStackAndBv(Tuple *t, Tuple *t2, tagBV **bv);
tagOPTRENAME *__fastcall SsaOptMaintainAssociateSet(Tuple *t, Tuple *t2, int hash, tagOPTRENAME *a, tagOPTRENAME *b, tagBLOCK *block);
tagOPTRENAME *__fastcall SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
int __fastcall SsaOptIsAliasedRenameCandidate(Tuple *t);

// ---- SzoResizeCmp helpers ----

extern int __fastcall SzoLeafHiZero(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo8(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo16(Tuple *t);
extern int __fastcall SzoLeafHiSignExtensionOfLo32(Tuple *t);
extern int __fastcall SzoBaseLeafHiZeros(Tuple *t);
extern int __fastcall SzoUnsignedCC(Tuple *t);
extern int __fastcall SmdResizeWorthIt(Tuple *t, int n);
extern void __fastcall SzoResizeInstr(Tuple *t, int n);

// =====================================================================================
// SzoResizeCmp (sizeopt.obj)
// =====================================================================================

// @ 0x10142bc0 open 88% regalloc: the chain of width tests and the SzoLeafHi* decisions is
// reconstructed; the masks and thresholds sit in other registers than the original's (which keeps
// 0xfff in ebx and the width in esi) and the profiled cold pieces of the 0xc/0xd/0xe tests are in line.
int __fastcall SzoResizeCmp(Tuple *instr, Tuple *t)
{
    if (tls_123f4)
        return 0;
    Tuple *leaf = ((tagSYM *)t->field_24)->field_18;
    if (leaf->opcode != 0x53d)
        return 0;
    unsigned base = (leaf->type.bits >> 12) & 0x1f;
    if (base == 5 || base == 0xf)
        return 0;
    if (base == 0xc && leaf->type.size32() <= 0x10) return 0;
    if (base == 0xd && leaf->type.size32() <= 0x10) return 0;
    if (base == 0xe && leaf->type.size32() <= 0x10) return 0;
    if (leaf->type.size32() > 8) return 0;
    Tuple *src = leaf->src;
    if (src) {
        if (src->type.size32() > 8) return 0;
        if ((src->type.bits & 0x1f000) == 0x5000) return 0;
    }
    if (leaf->type.size32() > 1) {
        if ((int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 8) {
            if ((int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 8 &&
                SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 1)) {
                SzoResizeInstr(leaf, 1);
                return 1;
            }
        }
        if (SzoLeafHiSignExtensionOfLo8(src) ||
            (int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 7) {
            if (SzoLeafHiSignExtensionOfLo8(src->next) ||
                (int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 7) {
                if (SmdResizeWorthIt(leaf, 1)) {
                    SzoResizeInstr(leaf, 1);
                    return 1;
                }
            }
        }
    }
    if (leaf->type.size32() > 2) {
        if ((int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0x10) {
            if ((int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0x10 &&
                SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 2)) {
                SzoResizeInstr(leaf, 2);
                return 1;
            }
        }
        if (SzoLeafHiSignExtensionOfLo16(src) ||
            (int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0xf) {
            if (SzoLeafHiSignExtensionOfLo16(src->next) ||
                (int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0xf) {
                if (SmdResizeWorthIt(leaf, 2)) {
                    SzoResizeInstr(leaf, 2);
                    return 1;
                }
            }
        }
    }
    if (leaf->type.size32() > 4) {
        if ((int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0x20) {
            if ((int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0x20 &&
                SzoUnsignedCC(instr) && SmdResizeWorthIt(leaf, 4)) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
        }
        if (SzoLeafHiSignExtensionOfLo32(src) ||
            (int)src->type.size32() * 8 - SzoLeafHiZero(src) <= 0x1f) {
            if (SzoLeafHiSignExtensionOfLo32(src->next) ||
                (int)src->next->type.size32() * 8 - SzoLeafHiZero(src->next) <= 0x1f) {
                if (SmdResizeWorthIt(leaf, 4)) {
                    SzoResizeInstr(leaf, 4);
                    return 1;
                }
            }
        }
    }
    if (leaf->type.size32() == 2 && (leaf->type.bits & 0x1f000) == 0x2000) {
        int n = (8 - (int)leaf->type.size32()) * 8;
        if (SzoBaseLeafHiZeros(src) >= n) {
            if (SzoBaseLeafHiZeros(src->next) >= n || (tls_dd08 && src->next->kind == 7)) {
                SzoResizeInstr(leaf, 4);
                return 1;
            }
        }
    }
    return 0;
}

// =====================================================================================
// SsaGoptRenameLvals (ssa_alias.obj)
// =====================================================================================

// Fixed-size pool allocation inlined for one entry of the rename stack.
static __forceinline tagOPTRENAME *AllocateRenameNode()
{
    unsigned size = sizeof(tagOPTRENAME);
    MEMALLO *m = &tls_8;
    pool_header *h = &m->pools[0x18];
    size = (size + 7) & ~7u;
    if (size <= h->spareLeft) {
        char *p = h->spare;
        h->spare = p + size;
        h->spareLeft -= size;
        return (tagOPTRENAME *)p;
    }
    if (size <= h->left) {
        char *p = h->next;
        h->next = p + size;
        h->left -= size;
        return (tagOPTRENAME *)p;
    }
    pool *b = MEMALLO::GetPool();
    char *data = (char *)(b + 1);
    if (0xff8 - size < h->left) {
        b->next = h->blocks->next;
        h->blocks->next = b;
        h->spareLeft = b->size - size;
        memset(data, 0, b->size & ~3u);
        h->spare = data + size;
        return (tagOPTRENAME *)data;
    }
    b->next = h->blocks;
    h->spareLeft = h->left;
    h->spare = h->next;
    h->blocks = b;
    h->next = data;
    h->left = b->size - size;
    memset(data, 0, b->size & ~3u);
    h->next += size;
    return (tagOPTRENAME *)data;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->nodes;
    tagSBV *node = *link;
    while (node) {
        if (node->index >= first) {
            if (node->index == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->index = first;
    node->next = *link;
    *link = node;
    return node;
}

// SsaOptPushDefRename inlined for an unaliased destination.
static __forceinline void RenameLvalDef(tagBLOCK *block, Tuple *t, Tuple *leaf)
{
    int hash = tls_11488[leaf->defNo];
    if (!leaf->ssaKind) {
        leaf->set_ssa_DefNo(++tls_114dc);
        leaf->ssaKind = SSA_CONTEXT_TWO;
        leaf->field_18 = t;
        if (tls_114dc >= tls_114a8)
            SsaRealloc(tls_114a8, 1);
    }
    tls_11488[leaf->defNo] = hash;
    tagBV *inUse;
    tagOPTRENAME **stack = &SsaObtainStackAndBv(t, leaf, &inUse)[hash];
    tagOPTRENAME *old = *stack;
    tagOPTRENAME *ren = AllocateRenameNode();
    ren->def = leaf;
    ren->prev = old;
    ren->state = 1;
    ren->hash = hash;
    ren->block = block;
    ren->uses = 0;
    if (tls_114b8)
        ren = SsaOptMaintainAssociateSet(leaf, t, hash, ren, old, block);
    tagOPTRENAME *below = *stack;
    ren->prev = below;
    *stack = ren;
    GetOrAddNode(inUse, hash)->bits |= BIT_masks[hash & 63];
    if (t->opcode == 0x529)
        ren->killActions = below->killActions;
    tls_11484[leaf->defNo] = ren;
}

static __forceinline int HasKind(unsigned char kind, unsigned set)
{
    unsigned mask = (1u << kind) & set;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTrackedDest(Tuple *u)
{
    unsigned char kind = u->kind;
    if (!HasKind(kind, 6) && !HasKind(kind, 0x60))
        return false;
    if (kind != 1)
        return true;
    tagSYM *r = (tagSYM *)u->field_28;
    return !r || r->kind != 1 || !(RegAttrib[r->field_20] & 4);
}

// @ 0x1005c4a0 open 76% regalloc: needs an aligned frame and a cold split of the fallback class, definition allocation and pool refill
void __fastcall SsaGoptRenameLvals(tagBLOCK *block, Tuple *t, SSACLASS cls)
{
    Tuple *u = t->dst;
    if (cls == SSACLASS_ONE) {
        for (; u; u = u->next) {
            if (HasKind(u->kind, 6) && u->kind != 1 && u->sym->field_18)
                continue;
            if (SsaOptIsAliasedRenameCandidate(u))
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, u, tls_11488[u->defNo], block);
            else if (u->kind == 7) {
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, u, u->field_28, block);
                return;
            }
        }
        return;
    }
    if (cls != SSACLASS_THREE) {
        for (; u; u = u->next) {
            if (HasKind(u->kind, 6) && u->sym->field_18 && u->kind != 1)
                continue;
            if (IsTrackedDest(u))
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, u, tls_11488[u->defNo], block);
            else if (u->kind == 7) {
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, u, u->field_28, block);
                return;
            }
        }
        return;
    }
    for (; u; u = u->next) {
        if (u->opcode == 0x4fc) {
            tagBV *act = (tagBV *)tls_1146c;
            if (act && SbvTestBit(act, u->sym->field_20)) {
                u->field_18 = 0;
                u->set_ssa_DefNo(0);
                u->ssaKind = 0;
                continue;
            }
        }
        unsigned char kind = u->kind;
        if (HasKind(kind, 6) && u->sym->field_18 && kind != 1)
            continue;
        if (!IsTrackedDest(u))
            continue;
        int rename = 0;
        if (NoCodeGenPass) {
            if (kind == 1)
                rename = 1;
            else if (kind == 2 && (u->sym->field_44 & 4))
                rename = 1;
        } else if (kind == 1) {
            rename = 1;
        } else if (kind == 2) {
            tagSYM *sym = u->sym;
            tagSYM *base = sym->field_c;
            unsigned char sk = sym->kind;
            if (!base->field_10 && (sk == 3 || sk == 4 || sk == 5 || sk == 6) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                rename = 1;
        }
        if (rename)
            RenameLvalDef(block, t, u);
    }
}

// =====================================================================================
// SsaInsertVirtualDominanceFrontier (ssa_core.obj)
// =====================================================================================

#ifdef _MSC_VER
#include <intrin.h>
#endif

// The next set bit of a bit vector, with the position kept between calls.
static __forceinline int SbvNext(tagSBVNEXTPOS *pos)
{
    tagSBV *node = pos->node;
    unsigned bits0 = pos->bits0, bits1 = pos->bits1;
    for (;;) {
        unsigned long i;
        if (bits0) {
            _BitScanForward(&i, bits0);
        } else if (bits1) {
            _BitScanForward(&i, bits1);
            i += 0x20;
        } else {
            node = node->next;
            if (!node)
                return -1;
            bits0 = node->bits0;
            bits1 = node->bits1;
            continue;
        }
        int bit = node->index + (int)i;
        bits0 &= BIT_clear_masks[bit & 0x3f];
        bits1 &= g_100011b4[bit & 0x3f];
        pos->node = node;
        pos->bits0 = bits0;
        pos->bits1 = bits1;
        return bit;
    }
}

void __fastcall SsaInsertVirtualDominanceFrontier(tagOPTRENAME *p, tagBLOCK *block, int kind);
