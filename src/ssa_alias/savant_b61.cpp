// build: /O2
// SsaGoptRenameLvals: a new definition on the rename stacks for each destination of an instruction.
#include "accessors.h"
CHECKED_READ(kind)
CHECKED_READ(defCapacity)
CHECKED_READ(spareRemaining)
CHECKED_READ(pools)
CHECKED_READ(activeSymbols)

struct tagBLOCK;
class Tuple;
struct tagSYMBOL {
    char field_0[0x10];
    int field_10;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind;             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    char field_b;
    tagSYMBOL *symbol;              // 0x0c
    char field_10[8];
    Tuple *field_18;                // 0x18
    int field_1c;
    unsigned number;                // 0x20
    char field_24[0x20];
    unsigned char field_44;
};
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;             // 0x0c: 1 a register, 2 a symbol, 7 a hash of its own
    unsigned char flags;
    char field_e[6];
    unsigned ssaKind : 2;           // 0x14
    unsigned defNo : 30;
    Tuple *ud_link;                 // 0x18
    char field_1c[8];
    tagSYM *sym;                    // 0x24
    union { tagSYM *reg; int hash; };
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34

    void set_ssa_DefNo(unsigned value);
};

typedef unsigned __int64 BitWord;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    int pool;
};

struct tagKillAct;
struct tagOPTRENAME {
    int state;
    tagBLOCK *block;
    Tuple *def;
    int hash;
    int uses;                       // 0x10
    tagKillAct *killActions;
    tagOPTRENAME *prev;             // 0x18, the entry below
    tagOPTRENAME *covering;
    tagOPTRENAME *parts;            // 0x20
    int field_24;
};

enum SSACLASS { SSACLASS_ONE = 1, SSACLASS_TWO = 2, SSACLASS_THREE = 3 };
enum SSA_CONTEXT { SSA_CONTEXT_ONE = 1, SSA_CONTEXT_TWO = 2 };

struct pool { pool *next; unsigned size; };
struct RenamePool {
    pool *pools;
    char *cursor;
    unsigned remaining;
    char *spare;
    unsigned spareRemaining;
};
class MEMALLO {
public:
    static pool *GetPool();
};

// The thread's block from its start: the code addresses every field from there.
struct ThreadState {
    char field_0[0x1e8];
    RenamePool renames;             // 0x1e8
    char field_1fc[0x11464 - 0x1fc];
    tagBV *symbols;                 // 0x11464
    tagBV *filteredSymbols;
    tagBV *activeSymbols;           // 0x1146c
    char field_11470[0x11484 - 0x11470];
    tagOPTRENAME **renameOfDef;     // 0x11484
    int *hashOfDef;                 // 0x11488
    char field_1148c[0x114a8 - 0x1148c];
    unsigned defCapacity;           // 0x114a8
    char field_114ac[0x114b8 - 0x114ac];
    int associateSets;              // 0x114b8
    char field_114bc[0x114dc - 0x114bc];
    unsigned defCount;              // 0x114dc
};
extern __declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;

extern const unsigned long RegAttrib[];     // bit 2: a register the compiler does not follow
extern const BitWord BIT_masks[];

extern "C" void *__cdecl memset(void *dst, int value, unsigned n);
#pragma function(memset)
void SsaRealloc(int old, int newSize);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
tagSBV *SbvAlloc(tagBV *bv);
tagOPTRENAME **SsaObtainStackAndBv(Tuple *t, Tuple *t2, tagBV **bv);
tagOPTRENAME *SsaOptMaintainAssociateSet(Tuple *t, Tuple *t2, int hash, tagOPTRENAME *a, tagOPTRENAME *b, tagBLOCK *block);
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT ctx, Tuple *t2, int hash, tagBLOCK *block);
int SsaOptIsAliasedRenameCandidate(Tuple *t);

// Fixed-size pool allocation, inlined for one entry of the rename stack.
static __forceinline tagOPTRENAME *NewRename()
{
    const unsigned bytes = sizeof(tagOPTRENAME);
    if (Read_spareRemaining(&tls_0.renames) >= bytes) {
        char *p = tls_0.renames.spare;
        tls_0.renames.spareRemaining -= bytes;
        tls_0.renames.spare = p + bytes;
        return (tagOPTRENAME *)p;
    }
    unsigned space = tls_0.renames.remaining;
    if (space >= bytes) {
        char *p = tls_0.renames.cursor;
        tls_0.renames.cursor = p + bytes;
        tls_0.renames.remaining = space - bytes;
        return (tagOPTRENAME *)p;
    }
    pool *page = MEMALLO::GetPool();
    char *p = (char *)(page + 1);
    if (tls_0.renames.remaining > 4096 - sizeof(pool) - bytes) {
        page->next = Read_pools(&tls_0.renames)->next;
        Read_pools(&tls_0.renames)->next = page;
        tls_0.renames.spareRemaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        tls_0.renames.spare = p + bytes;
    } else {
        page->next = tls_0.renames.pools;
        tls_0.renames.spare = tls_0.renames.cursor;
        tls_0.renames.pools = page;
        tls_0.renames.spareRemaining = tls_0.renames.remaining;
        tls_0.renames.cursor = p;
        tls_0.renames.remaining = page->size - bytes;
        memset(p, 0, page->size & ~3u);
        tls_0.renames.cursor += bytes;
    }
    return (tagOPTRENAME *)p;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = SbvAlloc(bv);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

// SsaOptPushDefRename, inlined for a destination nothing else can reach.
static __forceinline void PushRename(Tuple *t, Tuple *leaf, tagBLOCK *block)
{
    int hash = tls_0.hashOfDef[leaf->defNo];
    if (!leaf->ssaKind) {
        ++tls_0.defCount;
        leaf->set_ssa_DefNo(tls_0.defCount);
        leaf->ssaKind = SSA_CONTEXT_TWO;
        leaf->ud_link = t;
        if (tls_0.defCount >= tls_0.defCapacity)
            SsaRealloc(Read_defCapacity(&tls_0), 1);
    }
    tls_0.hashOfDef[leaf->defNo] = hash;
    tagBV *inUse;
    tagOPTRENAME **stack = &SsaObtainStackAndBv(t, leaf, &inUse)[hash];
    tagOPTRENAME *old = *stack;
    tagOPTRENAME *fresh = NewRename();
    fresh->def = leaf;
    fresh->prev = old;
    fresh->state = 1;
    fresh->hash = hash;
    fresh->block = block;
    fresh->uses = 0;
    tagOPTRENAME *ren = fresh;
    if (tls_0.associateSets)
        ren = SsaOptMaintainAssociateSet(leaf, t, hash, fresh, old, block);
    tagOPTRENAME *below = *stack;
    ren->prev = below;
    *stack = ren;
    SetBit(inUse, hash);
    if (t->opcode == 0x529)
        ren->killActions = below->killActions;
    tls_0.renameOfDef[leaf->defNo] = ren;
}

// The mask in a local, returned by value, keeps the `and`s of the original (docs/codegen.md).
static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline bool IsTracked(Tuple *leaf)
{
    return (KindMask(Read_kind(leaf), 6) || KindMask(Read_kind(leaf), 0x60))
        && !(leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4));
}

// Whether the leaf is a temporary or a variable nothing else can reach.
static __forceinline bool IsUnaliasedDst(Tuple *leaf)
{
    if (NoCodeGenPass.value)
        return leaf->kind == 1 || leaf->kind == 2 && (leaf->sym->field_44 & 4);
    if (leaf->kind == 1)
        return true;
    if (leaf->kind != 2)
        return false;
    tagSYM *variable = leaf->sym;
    if (variable->symbol->field_10)
        return false;
    // volatile: the original compares the kind in memory each time.
    volatile unsigned char *kind = &variable->kind;
    return (*kind == 3 || *kind == 4 || *kind == 5 || *kind == 6) && (!(variable->field_9 & 2) || !(variable->field_a & 0x80));
}

static __forceinline bool HasOwnDef(Tuple *leaf)
{
    return KindMask(Read_kind(leaf), 6) && leaf->sym->field_18 && leaf->kind != 1;
}

static __forceinline bool HasOwnDefByKind(Tuple *leaf)
{
    if (!KindMask(Read_kind(leaf), 6))
        return false;
    tagSYM *sym = leaf->sym;
    return leaf->kind != 1 && sym->field_18;
}

// @ 0x1005c4a0 open 87% regalloc: the source looks whole; with frame align on and branch counts for it and its inlined helpers 4 instructions are missing and 4 too many, besides about 20 with other registers: the original keeps the new entry in edi, a copy of it in eax and on the stack, and the thread block in ebx to the end of the loop, where c2 joins the two copies and loads the thread block again; a volatile copy of the entry leaves one push that differs, and registers. The block order was not compared
void SsaGoptRenameLvals(tagBLOCK *block, Tuple *t, SSACLASS cls)
{
    Tuple *leaf = t->dst;
    if (cls == SSACLASS_ONE) {
        for (; leaf; leaf = leaf->next) {
            if (HasOwnDefByKind(leaf))
                continue;
            if (SsaOptIsAliasedRenameCandidate(leaf)) {
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, leaf, tls_0.hashOfDef[leaf->defNo], block);
            } else if (leaf->kind == 7) {
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, leaf, leaf->hash, block);
                return;
            }
        }
    } else if (cls == SSACLASS_THREE) {
        for (; leaf; leaf = leaf->next) {
            if (leaf->opcode == 0x4fc && tls_0.activeSymbols && SbvTestBit(Read_activeSymbols(&tls_0), leaf->sym->number)) {
                leaf->ud_link = 0;
                leaf->set_ssa_DefNo(0);
                leaf->ssaKind = 0;
                continue;
            }
            if (HasOwnDef(leaf))
                continue;
            if (IsTracked(leaf) && IsUnaliasedDst(leaf)) {
                PushRename(t, leaf, block);
            }
        }
    } else {
        for (; leaf; leaf = leaf->next) {
            if (HasOwnDef(leaf))
                continue;
            if (IsTracked(leaf)) {
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, leaf, tls_0.hashOfDef[leaf->defNo], block);
            } else if (leaf->kind == 7) {
                SsaOptPushDefRename(t, SSA_CONTEXT_TWO, leaf, leaf->hash, block);
                return;
            }
        }
    }
}
