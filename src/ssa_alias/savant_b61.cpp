// build: ltcg /O2
// SsaGoptRenameLvals: a new definition on the rename stacks for each destination of an instruction.
#include "decls.h"

// The thread's block from its start: the code addresses every field from there.
struct ThreadState {
    char field_0[0x1e8];
    pool_header renames;                                // 0x1e8, MEMPOOL_18
    char field_1fc[0x1146c - 0x1fc];
    tagBV *activeSymbols;                               // 0x1146c
    char field_11470[0x11484 - 0x11470];
    tagOPTRENAME **renameOfDef;                         // 0x11484, by definition number
    int *hashOfDef;                                     // 0x11488
    char field_1148c[0x114a8 - 0x1148c];
    unsigned defCapacity;                               // 0x114a8
    char field_114ac[0x114b8 - 0x114ac];
    int associateSets;                                  // 0x114b8, parts of a symbol are renamed with it
    char field_114bc[0x114dc - 0x114bc];
    unsigned defCount;                                  // 0x114dc, the last definition number
};
__declspec(thread) ThreadState tls_0;                   // defined here, so that the link knows the offsets in it

extern const unsigned long RegAttrib[];                 // bit 2: a register the compiler does not follow

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
tagSBV *SbvAlloc(tagBV *bv);

CHECKED_READ(defCapacity)
CHECKED_READ(activeSymbols)
CHECKED_READ(spareLeft)
CHECKED_READ(blocks)

// Checked reads: the assertion keeps a value that was read before from standing in for this one, and this one where it is.
static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}
static __forceinline tagSYM *SymOf(Tuple *leaf)
{
    tagSYM *sym = leaf->sym;
    __assume(leaf != 0);
    return sym;
}

// ---- a new definition on a rename stack ----

// getmem (0x10128440), in line here, for one entry of a rename stack. The entry is handed out twice, in `fresh` and as the
// result: with a copy on each of the three ways c2 keeps the two apart, as the original does (it joins a single copy).
static __forceinline tagOPTRENAME *NewRename(tagOPTRENAME *&fresh)
{
    pool_header *h = &tls_0.renames;
    if (Read_spareLeft(&tls_0.renames) >= sizeof(tagOPTRENAME)) {
        fresh = (tagOPTRENAME *)h->spare;
        h->spareLeft -= sizeof(tagOPTRENAME);
        h->spare = (char *)(fresh + 1);
        return fresh;
    }
    unsigned left = h->left;
    if (left >= sizeof(tagOPTRENAME)) {
        fresh = (tagOPTRENAME *)h->next;
        h->next = (char *)(fresh + 1);
        h->left = left - sizeof(tagOPTRENAME);
        return fresh;
    }
    pool *page = MEMALLO::GetPool();
    fresh = (tagOPTRENAME *)(page + 1);
    if (h->left > 0xff8 - sizeof(tagOPTRENAME)) {
        page->next = Read_blocks(h)->next;
        Read_blocks(h)->next = page;
        h->spareLeft = page->size - sizeof(tagOPTRENAME);
        memset(fresh, 0, page->size & ~3u);
        h->spare = (char *)(fresh + 1);
    } else {
        page->next = h->blocks;
        h->spare = h->next;
        h->blocks = page;
        h->spareLeft = h->left;
        h->next = (char *)fresh;
        h->left = page->size - sizeof(tagOPTRENAME);
        memset(fresh, 0, page->size & ~3u);
        h->next += sizeof(tagOPTRENAME);
    }
    return fresh;
}

static __forceinline tagSBV *GetOrAddNode(tagBV *bv, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &bv->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

static __forceinline void SetBit(tagBV *bv, unsigned long bit)
{
    GetOrAddNode(bv, bit)->bits |= BIT_masks[bit & 63];
}

// SsaOptPushDefRename (0x1005dbf0), in line here, for a destination that nothing else can reach.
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
    tagOPTRENAME *fresh;
    tagOPTRENAME *ren = NewRename(fresh);
    fresh->block = block;
    fresh->prev = old;
    fresh->state = 1;
    fresh->def = leaf;
    fresh->hash = hash;
    fresh->uses = 0;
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

// ---- which destinations are renamed ----

// The mask in a local, returned by value, keeps the `and`s of the original (docs/codegen.md).
static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

// Whether definitions of the leaf are renamed: a register or in memory, but not a register that is not followed.
static __forceinline bool IsTracked(Tuple *leaf)
{
    return (KindMask(KindOf(leaf), 6) || KindMask(KindOf(leaf), 0x60))
        && !(leaf->kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4));
}

// Whether the leaf is a temporary or a variable nothing else can reach.
static __forceinline bool IsUnaliased(Tuple *leaf, unsigned char kind)
{
    if (NoCodeGenPass)
        return kind == 1 || kind == 2 && (leaf->sym->field_44 & 4);
    if (kind == 1)
        return true;
    if (kind != 2)
        return false;
    tagSYM *sym = leaf->sym;
    if (sym->base->field_10)
        return false;
    return (Read_kind(sym) == 3 || Read_kind(sym) == 4 || Read_kind(sym) == 5 || Read_kind(sym) == 6)
        && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

// Whether the leaf's variable has one definition of its own already, so that it needs no rename stack.
static __forceinline bool HasOwnDef(Tuple *leaf)
{
    return KindMask(KindOf(leaf), 6) && leaf->sym->def && leaf->kind != 1;
}

// The same, with the kind tested first.
static __forceinline bool HasOwnDefByKind(Tuple *leaf)
{
    if (!KindMask(KindOf(leaf), 6))
        return false;
    tagSYM *sym = SymOf(leaf);
    return leaf->kind != 1 && sym->def;
}

// @ 0x1005c4a0 forced 0,1,2,3,4,5,6,7,8,9,11,12,13,14,15,16,17,18,19,44,45,46,20,21,22,56,23,24,33,34,25,26,27,28,29,30,31,32,35,36,37,38,39,55~,41,42,43,49,10~,40,47,48,65,66,67,68,51,52,60,61,62,53,54,64,57,58,59,63,50,69/70,71,72,73,74,75,76,77,78,79,80,81,82,83,84,85,86,90,87,88,89; lines docs/forced/1005c4a0.txt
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
            if (IsTracked(leaf) && IsUnaliased(leaf, leaf->kind))
                PushRename(t, leaf, block);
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
