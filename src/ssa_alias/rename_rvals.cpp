// build: ltcg /O2
// SsaGoptRenameRvals: the global renaming walk renames the operands that an instruction reads.
#include "decls.h"

// The end of a block's record, which only the global walk reads.
struct FlowBlock : tagBLOCK {
    int field_24[30];                                   // 0x24
    tagBV *dominators;                                  // 0x9c, by block number
    int field_a0[6];                                    // 0xa0
    unsigned number;                                    // 0xb8
};

// The compiler's state, which starts at offset 8 of the thread's block.
struct CompilerState {
    char field_0[0x11458];
    tagOPTRENAME **others;                              // 0x11458, the rename stacks by hash value: of other operands,
    tagOPTRENAME **unaliased;                           // 0x1145c, of operands that only their own name can touch,
    tagOPTRENAME **instructions;                        // 0x11460, of instructions and operands of kind 5
    tagBV *fixedSyms;                                   // 0x11464, symbols that are not renamed
    char field_11468[0x114b0 - 0x11468];
    int renamesParts;                                   // 0x114b0, parts of a symbol are renamed with it
};
struct ThreadBlock { char field_0[8]; CompilerState state; };
__declspec(thread) ThreadBlock tls_0;                   // defined here, so that the link knows the offsets in it

extern const unsigned long RegAttrib[];                 // bit 2: a register the compiler does not follow

unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
int SsaIgnoreSrcMd(Tuple *t, Tuple *leaf);
tagOPTRENAME *SsaOptCheckAssociateDef(tagOPTRENAME *ren, Tuple *leaf, Tuple *t, tagBLOCK *block, int hash);
void SsaGoptRenameRval(tagBLOCK *block, Tuple *t, Tuple *leaf, int unused);

// Read through a reference: c2 then loads the field again at each use, as the original does.
static __forceinline CompilerState *State() { CompilerState *const &state = &tls_0.state; return state; }
static __forceinline Tuple *NextOf(Tuple *leaf) { Tuple *const &next = leaf->next; return next; }
static __forceinline tagSYM *RegOf(Tuple *leaf) { tagSYM *const &reg = leaf->reg; return reg; }

// Checked reads: the assertion keeps a value that was read before from standing in for this one.
static __forceinline tagBV *FixedSyms()
{
    CompilerState *state = &tls_0.state;
    __assume(state != 0);
    return state->fixedSyms;
}

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

static __forceinline unsigned NumberOf(tagSYM *reg)
{
    unsigned number = reg->number;
    __assume(reg != 0);
    return number;
}

static __forceinline unsigned short BytesOf(Tuple *t) { return (unsigned short)(t->type.bits & 0xfff); }

// ---- which operands are renamed ----

// `Site` numbers the places where a helper is inlined: each copy has its own branch counts in docs/forced/1005c900.txt.

// The mask is kept in a local for the original's `and` (docs/codegen.md).
static __forceinline int KindMask(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

template<int Site> static __forceinline bool IsFixedReg(Tuple *leaf, unsigned char kind)
{
    return kind == 1 && leaf->reg && leaf->reg->kind == 1 && (RegAttrib[leaf->reg->number] & 4);
}

// Whether nothing but its own name can touch the operand.
template<int Site> static __forceinline bool IsUnaliased(Tuple *leaf, unsigned char kind)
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
    return (Read_kind(sym) == 4 || Read_kind(sym) == 3 || Read_kind(sym) == 5 || Read_kind(sym) == 6)
        && (!(sym->field_9 & 2) || !(sym->field_a & 0x80));
}

template<int Site> static __forceinline bool HasValue(Tuple *leaf, int low, int high)
{
    __assume(leaf != 0);
    return leaf->hash == low && leaf->field_2c == high;
}

template<int Site> static __forceinline bool IsReg(Tuple *leaf)
{
    if (KindOf(leaf) != 1)
        return false;
    tagSYM *reg = leaf->reg;
    return reg && reg->kind == 1;
}

// SsaIgnoreSrcMd (0x1008f170), inlined: an `and` with all ones, or an instruction on one register twice.
template<int Site> static __forceinline int IgnoreSrc(Tuple *t, Tuple *leaf)
{
    switch (t->opcode) {
    case 0x16d: {
        Tuple *src = t->src;
        if (KindOf(NextOf(src)) != 7 || leaf != src)
            return 0;
        if (HasValue<3 * Site>(NextOf(src), -1, -1))
            return 1;
        // The size is worked out twice: with one local c2 knows in the second test that a size of 4 is not 2.
        if (4 == BytesOf(t) && HasValue<3 * Site + 1>(NextOf(src), -1, 0))
            return 1;
        if (2 == BytesOf(t) && HasValue<3 * Site + 2>(NextOf(src), 0xffff, 0))
            return 1;
        return 0;
    }
    case 0x1ff:
    case 0x21b:
    case 0x2b5:
    case 0x2b6:
    case 0x2b7:
    case 0x3cc:
    case 0x3e8:
    case 0x3e9: {
        Tuple *src = t->src;
        if (IsReg<2 * Site>(src) && IsReg<2 * Site + 1>(NextOf(src))
            && NumberOf(RegOf(src)) == NumberOf(RegOf(NextOf(src)))
            && (leaf == src || leaf == NextOf(src)))
            return 1;
        return 0;
    }
    }
    return 0;
}

// ---- the definition an operand reads ----

// SsaOptTos (0x1005e7c0), inlined.
static __forceinline tagOPTRENAME *Tos(int hash, Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    tagOPTRENAME **stacks;
    if (IsUnaliased<1>(leaf, kind))
        stacks = State()->unaliased;
    else if ((leaf->flags & 1) || kind == 5)
        stacks = State()->instructions;
    else
        stacks = State()->others;
    tagOPTRENAME *top = stacks[hash];
    __assume(stacks != 0);                              // keeps the load behind the three ways
    return top;
}

static __forceinline BitWord TestBit(tagBV *bv, unsigned bit)
{
    return ((BitWord *)bv->head)[bit >> 6] & BIT_masks[bit & 63];
}

static __forceinline bool Dominates(tagOPTRENAME *ren, tagBLOCK *block)
{
    return TestBit(static_cast<FlowBlock *>(block)->dominators, static_cast<FlowBlock *>(ren->block)->number) != 0;
}

// @ 0x1005c900 forced 0,1,2,3,4,5,6,164,7,8,31,32,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,83,27,28,29,30,35,36,117,118,52,53,37,38,39,40,41,42,43,44,45,147,46,143,47,48,50,51,64,65,66,67,68,69,74,75,76,77,78,79,80,81,82~,49,54,33,34,57,58,62,63,87,88,59,60,61,90,91,100,101,102,96,97,98,99,55,56,70,71,72,73,93,89,106,107,108,109,110,111,84,85,86,112,165,166,113,114,167,168,115,116,132,133,163~/119,120,121,122,126,127,128,144,145,129,130,131,146~,155,156,157,134,135,136,137,138,139,140,141,142~,123,124,125,92~,94,104,105,95,103,148,154,149,150,151,152,158,159,160,161,169,170,162,171,153~; lines docs/forced/1005c900.txt
void SsaGoptRenameRvals(tagBLOCK *block, Tuple *t, SSACLASS cls)
{
    Tuple *leaf = t->src;
    if (cls == SSACLASS_ONE) {
        for (; leaf; leaf = leaf->next) {
            unsigned char kind = leaf->kind;
            if (KindMask(kind, 6) && leaf->sym->def && kind != 1)
                continue;
            if (!IgnoreSrc<0>(t, leaf) && SsaOptIsAliasedRenameCandidate(leaf))
                SsaGoptRenameRval(block, t, leaf, 1);
        }
    } else if (cls == SSACLASS_THREE) {
        for (; leaf; leaf = leaf->next) {
            if (leaf->opcode == 0x4fc && FixedSyms() && SbvTestBit(FixedSyms(), leaf->sym->number)) {
                leaf->ud_link = 0;
                leaf->set_ssa_DefNo(0);
                leaf->ssaKind = 0;
                continue;
            }
            unsigned char kind = leaf->kind;
            if (KindMask(KindOf(leaf), 6) && leaf->sym->def && kind != 1)
                continue;
            if (IgnoreSrc<1>(t, leaf))
                continue;
            if (!KindMask(KindOf(leaf), 6) && !KindMask(KindOf(leaf), 0x60) || IsFixedReg<0>(leaf, kind))
                continue;
            if (!IsUnaliased<0>(leaf, kind))
                continue;
            int hash = SsaOptHshLeaf(leaf);
            tagOPTRENAME *top = Tos(hash, leaf);
            if (!top || top->state == 3 || !Dominates(top, block))
                continue;
            if (State()->renamesParts)
                top = SsaOptCheckAssociateDef(top, leaf, t, block, hash);
            if (top && Dominates(top, block) && leaf->ud_link != top->def) {
                leaf->ud_link = top->def;
                ++top->uses;
            }
            leaf->ssaKind = 0;
            leaf->defNo = 0;
        }
    } else {
        for (; leaf; leaf = leaf->next) {
            unsigned char kind = leaf->kind;
            int mask = 1 << kind;
            if ((mask & 6) && leaf->sym->def && kind != 1)
                continue;
            if (SsaIgnoreSrcMd(t, leaf))
                continue;
            if (((mask & 6) || (mask & 0x60)) && !IsFixedReg<1>(leaf, kind))
                SsaGoptRenameRval(block, t, leaf, 1);
        }
    }
}
