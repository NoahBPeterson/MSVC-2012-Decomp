// build: /O2
// The renaming passes of ssa_alias.obj: the walks over the blocks, the rename stacks and the hash values of the leaves.
#include "decls.h"

CHECKED_READ(sym)

// Whether nothing but its own name can touch the operand: a register, or a scalar whose address nobody takes.
static __forceinline bool IsUnaliased(Tuple *t)
{
    if (!NoCodeGenPass) {
        if (t->kind == 1)
            return true;
        if (t->kind == 2) {
            tagSYM *sym = t->sym;
            if (!sym->base->field_10 && (sym->kind == 4 || sym->kind == 3 || sym->kind == 5 || sym->kind == 6) &&
                (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && (t->sym->field_44 & 4))
            return true;
    }
    return false;
}

static __forceinline bool IsRenamedClass(tagSYM *sym)
{
    return Read_kind(sym) == 3 || Read_kind(sym) == 4 || Read_kind(sym) == 5 || Read_kind(sym) == 6;
}

// The same with the class of the symbol read again for every test, and the symbol once.
static __forceinline bool IsUnaliasedKind(unsigned char kind, Tuple *t)
{
    if (!NoCodeGenPass) {
        if (kind == 1)
            return true;
        if (kind == 2) {
            tagSYM *sym = t->sym;
            if (!sym->base->field_10 &&
                (Read_kind(sym) == 4 || Read_kind(sym) == 3 || Read_kind(sym) == 5 || Read_kind(sym) == 6) &&
                (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        if (kind == 1)
            return true;
        if (kind == 2 && (t->sym->field_44 & 4))
            return true;
    }
    return false;
}

// The same with the class of the symbol read again for every test.
static __forceinline bool IsUnaliasedLeaf(Tuple *t)
{
    if (!NoCodeGenPass) {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && !t->sym->base->field_10) {
            tagSYM *sym = Read_sym(t);
            if (IsRenamedClass(sym) && (!(sym->field_9 & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && (t->sym->field_44 & 4))
            return true;
    }
    return false;
}

// Where the symbol ends in its base.
static __forceinline int EndOf(tagSYM *sym)
{
    int end = sym->offset + sym->size;
    int baseEnd = sym->base->size;
    return end < baseEnd ? end : baseEnd;
}

static __forceinline bool Covers(tagSYM *whole, tagSYM *part)
{
    if (whole->offset <= part->offset && EndOf(whole) >= EndOf(part))
        return true;
    return whole->number <= 0x20 && whole->number >= 0x11 && whole->base == part;
}

static __forceinline bool Overlaps(tagSYM *a, tagSYM *b)
{
    return a == b || (a->offset < b->offset + b->size && b->offset < a->offset + a->size);
}

static __forceinline void ReturnList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_450.first[pool])
            tls_450.last[pool]->next = bv->head;
        else
            tls_450.first[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_450.last[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

static __forceinline tagSBV *AllocateNode(tagBV *bv)
{
    int pool = bv->pool;
    tagSBV *node = tls_450.first[pool];
    if (node) {
        tls_450.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_450.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_450.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->next = 0;
    node->bits = 0;
    return node;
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
    node = AllocateNode(bv);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

// The definition a phi argument is reached by is the one on top of its stack.
static __forceinline void WirePhiArg(Tuple *arg, int index, tagOPTRENAME *top)
{
    if (top && top->state != 3) {
        for (; index; --index)
            arg = arg->next;
        arg->ud_link = top->def;
        ++top->uses;
    }
}

// Whether the leaf is the flags register, which is not renamed over the end of a block.
static __forceinline bool IsFlagsReg(Tuple *t)
{
    if (Read_kind(t) != 1)
        return false;
    tagSYM *reg = t->reg;
    return reg && Read_kind(reg) == 1 && reg->base == (tagSYM *)(tls_113f4 + 0x89e4);
}

// @ 0x10169a70 open 91%
void SsaOptEnd(tagBLOCK *block, int arg, int, SSACLASS cls)
{
    if (!arg)
        return;
    tagSBVNEXTPOS pos;
    if (cls == SSACLASS_ONE) {
        for (unsigned long i = SbvNextEx(tls_11478, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagOPTRENAME *ren = tls_11460[i];
            if (ren) {
                if (ren->block == block) {
                    Tuple *def = ren->def;
                    if (!IsFlagsReg(def)) {
                        if (!((1 << def->kind) & 6) || !def->sym->def || (def->kind == 1 && def->reg->kind == 1)) {
                            if (def->kind == 6)
                                SsaInsertVirtualDominanceFrontier(ren, block, 1);
                            else
                                SsaInsertVirtualDominanceFrontier(ren, block, 2);
                        }
                    }
                }
                ren->state = 3;
            }
        }
    } else if (cls == SSACLASS_THREE) {
        tagSBV *node = pos.node;                        // only set here when there is no vector
        BitWord bits = pos.bits;
        for (unsigned long i = NextBit(tls_11474, node, bits); i != ~0UL; i = NextBit(0, node, bits)) {
            tagOPTRENAME *ren = tls_11464[i];
            Tuple *def = ren->def;
            if (def && def->ssaKind != 1 && ren->block == block) {
                if (!IsFlagsReg(def)) {
                    if (!IsKind(def, 6) || !def->sym->def || (Read_kind(def) == 1 && Read_kind(def->reg) == 1))
                        SsaInsertVirtualDominanceFrontier(ren, block, 4);
                }
            }
            ren->state = 3;
        }
    } else {
        for (unsigned long i = SbvNextEx(tls_1147c, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagOPTRENAME *ren = tls_11468[i];
            if (ren) {
                if (ren->block == block) {
                    Tuple *def = ren->def;
                    if (!IsFlagsReg(def)) {
                        if (!((1 << def->kind) & 6) || !def->sym->def || (def->kind == 1 && def->reg->kind == 1))
                            SsaInsertVirtualDominanceFrontier(ren, block, 3);
                    }
                }
                ren->state = 3;
            }
        }
    }
}

// @ 0x1005d5c0 open 86%
void SsaGoptRenamePhis(tagARC *arc, SSACLASS cls)
{
    tagBLOCK *block = arc->destination;
    int index = 0;
    for (tagARC *p = block->incoming; p; p = p->nextIn) {
        if (p == arc)
            break;
        ++index;
    }
    if (cls == SSACLASS_THREE) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->opcode == 0x529) {
                Tuple *leaf = t->src;
                tagOPTRENAME *top;
                if (leaf->kind == 7) {
                    int hash = leaf->hash;
                    top = t->flags & 8 ? tls_11460[hash] : tls_11468[hash];
                } else {
                    int hash = SsaOptHshLeaf(leaf);
                    if (IsUnaliased(leaf))
                        top = tls_11464[hash];
                    else if ((leaf->flags & 1) || leaf->kind == 5)
                        top = tls_11468[hash];
                    else
                        top = tls_11460[hash];
                }
                WirePhiArg(leaf, index, top);
            } else if (t->kind != 0x1a) {
                return;
            }
        }
        return;
    }
    Tuple *t = block->first->next;
    if (cls == SSACLASS_ONE) {
        for (; t != block->last; t = t->next) {
            if (t->opcode == 0x529 && !IsUnaliasedLeaf(t->dst)) {
                Tuple *leaf = t->src;
                tagOPTRENAME *top;
                if (leaf->kind == 7) {
                    int hash = leaf->hash;
                    top = t->flags & 8 ? tls_11460[hash] : tls_11468[hash];
                } else {
                    top = SsaOptTos(SsaOptHshLeaf(leaf), leaf);
                }
                WirePhiArg(leaf, index, top);
            } else if (t->kind != 0x1a) {
                return;
            }
        }
    } else {
        for (; t != block->last; t = t->next) {
            if (t->opcode == 0x529 && t->dst->kind == 7 && !(t->flags & 8))
                SsaOptRenamePhiArg(t, index);
            else if (t->kind != 0x1a)
                return;
        }
    }
}

// @ 0x1005e290 open 85%
tagOPTRENAME *SsaOptCheckAssociateDef(tagOPTRENAME *ren, Tuple *leaf, Tuple *t, tagBLOCK *block, int hash)
{
    tagSYM *sym = UnaliasedScalarSym(leaf);
    tagOPTRENAME *top = ren;
    if (top) {
        do {
            tagSYM *defSym = UnaliasedScalarSym(top->def);
            if (Covers(defSym, sym))
                break;
            if (IsWholeReg(defSym))
                break;
            if (Overlaps(defSym, sym)) {
                if (t->opcode != 0x52a) {
                    SsaOptInsertRho(leaf, t, ren, block);
                    top = SsaOptTos(hash, leaf);
                    break;
                }
                tagOPTRENAME *part = top->parts;
                if (part) {
                    Tuple *def = part->def;
                    do {
                        if (Covers(SsaOptUnaliasedScalarSym(def), sym))
                            return top->parts;
                        part = part->parts;
                    } while (part);
                }
            }
            top = top->covering;
        } while (top);
        _ReadWriteBarrier();                            // keeps the breaks from skipping the next test
        if (!top && t->opcode != 0x52a) {
            SsaOptInsertRho(leaf, t, ren, ren->block);
            top = SsaOptTos(hash, leaf);
        }
    }
    return top;
}

static __forceinline unsigned Capacity()
{
    unsigned *capacity = &tls_114a8;
    __assume(capacity != 0);
    return *capacity;
}

// SsaOptPushDef (0x10158480), inlined.
static __forceinline void PushDef(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash)
{
    if (context == SSA_CONTEXT_ONE && !(leaf->flags & 1) && t->kind != 0x17) {
        Tuple *def = leaf->ud_link;
        if (def && (def->ssaKind != 2 || def->ud_link->opcode != 0x529))
            leaf->ud_link = 0;
    }
    if (!leaf->ssaKind) {
        ++tls_114dc;
        leaf->set_ssa_DefNo(tls_114dc);
        leaf->ssaKind = context;
        if (context == SSA_CONTEXT_TWO)
            leaf->ud_link = t;
        if (tls_114dc >= tls_114a8)
            SsaRealloc(Capacity(), 1);
    }
    tls_11488[leaf->defNo] = hash;
}

inline void Tuple::set_ssa_DefNo(unsigned value)
{
    defNo = value;
}

// @ 0x1005dbf0 open 81%
tagOPTRENAME *SsaOptPushDefRename(Tuple *t, SSA_CONTEXT context, Tuple *leaf, int hash, tagBLOCK *block)
{
    PushDef(t, context, leaf, hash);
    tagBV *inUse;
    tagOPTRENAME **stack = &SsaObtainStackAndBv(t, leaf, &inUse)[hash];
    tagOPTRENAME *old = *stack;
    tagOPTRENAME *ren = (tagOPTRENAME *)PoolAlloc(MEMPOOL_18, sizeof(tagOPTRENAME));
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
    return ren;
}

// SsaOptHshRegOrUnaliasedSym (0x101e5ce0), inlined.
static __forceinline int HshRegOrUnaliasedSym(tagSYM *sym)
{
    unsigned bucket = sym->base->number % 0xd3;
    for (SymHshEntry *e = tls_11490[bucket]; e; e = e->next) {
        if (tls_114b8) {
            if (sym->base->number == e->sym->number && sym->base->kind == e->sym->kind)
                return e->value;
        } else {
            if (sym->number == e->sym->number && sym->kind == e->sym->kind)
                return e->value;
        }
    }
    SymHshEntry *e = (SymHshEntry *)PoolAlloc(MEMPOOL_17, sizeof(SymHshEntry));
    ++tls_114a0;
    e->value = tls_114a0;
    e->sym = tls_114b8 ? sym->base : sym;
    e->next = tls_11490[bucket];
    tls_11490[bucket] = e;
    return tls_114a0;
}

static __forceinline int HshAliasedSym(Tuple *t)
{
    unsigned bucket = t->sym->base->number % 0xd3;
    for (HshEntry *e = tls_1148c[bucket]; e; e = e->next) {
        if (e->tuple->kind == 2 && t->sym->number == e->tuple->sym->number && t->sym->kind == e->tuple->sym->kind)
            return e->value;
    }
    HshEntry *e = (HshEntry *)getmem(MEMPOOL_17, sizeof(HshEntry));
    ++tls_1149c;
    e->value = tls_1149c;
    e->tuple = t;
    e->next = tls_1148c[bucket];
    tls_1148c[bucket] = e;
    return tls_1149c;
}

// @ 0x1005d820 open 81%
int SsaOptHshLeaf(Tuple *t)
{
    int value;
    unsigned char kind = t->kind;
    if (IsUnaliasedKind(t->kind, t))
        value = HshRegOrUnaliasedSym(UnaliasedScalarSym(t));
    else if (kind == 2)
        value = HshAliasedSym(t);
    else if ((1 << kind) & 0x18)
        value = SsaOptHshSymAddr(t);
    else if (kind == 6)
        value = SsaOptHshIndir(t);
    else if (kind == 5)
        value = SsaOptHshConst(t);
    else
        value = SsaOptHshEa(t);
    if (value >= tls_11498)
        SsaIncreaseCurrentVarLimit();
    return value;
}

// Whether the instruction is one whose operands are renamed.
static __forceinline int IsRenamedInstr(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 0;
    if (t->opcode != 0x577) {
        if (t->opcode == 0x547 || t->opcode == 0x54e || t->opcode == 0x54d || t->opcode == 0x54c)
            return 0;
        if (t->kind == 0x14 && t->opcode != 0x574 && t->opcode != 0x58f && t->opcode != 0x583 &&
            t->opcode != 0x571 && t->opcode != 0x56f && t->opcode != 0x573)
            return 0;
    }
    if (tls_114c8 && t->state == 0x12)
        return 0;
    return 1;
}

// The same with the tests in the order the second call has them.
static __forceinline int IsRenamedInstr2(Tuple *t)
{
    if (!(t->flags & 1))
        return 0;
    if (t->kind == 0x15 && t->opcode == 0x555)
        return 0;
    if (t->opcode != 0x577) {
        if (t->opcode == 0x54e || t->opcode == 0x54c || t->opcode == 0x547 || t->opcode == 0x54d)
            return 0;
        if (t->kind == 0x14 && t->opcode != 0x574 && t->opcode != 0x58f && t->opcode != 0x583 &&
            t->opcode != 0x571 && t->opcode != 0x56f && t->opcode != 0x573)
            return 0;
    }
    if (tls_114c8 && t->state == 0x12)
        return 0;
    return 1;
}

// Renames the operands of one instruction that other names can touch.
static __forceinline void RenameInstrAliased(Tuple *t, tagBLOCK *block, int isInstr)
{
    if (isInstr && t->opcode != 0x529) {
        for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
            if (SsaOptIsAliasedRenameCandidate(leaf))
                SsaLoptRenameRval(leaf, t, block, SSACLASS_ONE);
        }
        if (t->kind == 0xc || t->kind == 0xe)
            SsaOptKillReaching(t, block, SSACLASS_ONE);
    }
    for (Tuple *leaf = t->dst; leaf; leaf = leaf->next) {
        if (SsaOptIsAliasedRenameCandidate(leaf) || (t->opcode == 0x529 && leaf->kind == 7))
            SsaLoptRenameLval(leaf, t, block, isInstr);
    }
}

// @ 0x1005bb60 open 86%
void SsaLoptRename(tagFUNC *func, int arg, SSACLASS cls)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->kind == 0x17)
                SsaLoptPushEntryTup(t, block, cls);
            if (IsRenamedInstr(t) || (t->kind == 0x15 && t->opcode == 0x555)) {
                int isInstr = IsRenamedInstr2(t);
                if (cls == SSACLASS_ONE)
                    RenameInstrAliased(t, block, isInstr);
                else if (cls == SSACLASS_THREE)
                    SsaLoptRenameInstrUnaliased(t, block, isInstr);
                else
                    SsaLoptRenameInstrOperation(t, block, isInstr);
            }
        }
        if (tls_114b8 && cls == SSACLASS_THREE)
            SsaLoptTerminatePartials(block);
        SsaOptEnd(block, arg, 0, cls);
        if (cls == SSACLASS_THREE) {
            ReturnList(tls_11474);
        } else if (cls == SSACLASS_ONE) {
            ReturnList(tls_11478);
        } else {
            SbvFreeList(tls_11474);
            SbvFreeList(tls_11478);
            SbvFreeList(tls_1147c);
        }
    }
    if (cls == SSACLASS_THREE && tls_1146c) {
        tagSBVNEXTPOS pos;
        for (unsigned long i = SbvNextEx(tls_1146c, &pos); i != ~0UL; i = SbvNextEx(0, &pos)) {
            tagSYM *sym = SymKeyToSym(i);
            sym->field_9 |= 2;
            sym->field_a |= 0x80;
        }
    }
    freemem(MEMPOOL_19);
}
