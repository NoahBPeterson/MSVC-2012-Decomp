// Naming-state updates for reaching definitions.
#include "fleet/reachingname_s070.h"
#include "context.h"

// A node in the PAS list returned by ItfGetPas.
struct TagPasNode {
    TagPasNode *next;                           // +0
    tagSYM *sym;                                // +4
};

// @ 0x101e1900 exact
void ReachingName::ReachingNameAnalyzer::NamingStateUpdate(tagBV *a, tagBV *b, Tuple *t, unsigned bit, tagBV *d)
{
    NamingStateKill(b, t, bit);
    NamingStateGen(a, t, bit, d);
}

// @ 0x101e0e50 forced frame align pad
void ReachingName::ReachingNameAnalyzer::AnalyzeNamingDefAndCollectDefRanges()
{
    unsigned n = EnumerateRegisterAndNamedDefinitions();
    defs = (ReachingNamingDefInfo *)getmem(8, n * sizeof(ReachingNamingDefInfo));
    field_34 = n;
    ComputeGenKill();
    ComputeReachingNamingDefs();
    CollectDefRanges();
}

// @ 0x101e0e90 forced frame align pad
void ReachingName::ReachingNameAnalyzer::CollectAliasedSymDefs(tagSYM *sym, unsigned bit)
{
    tagSYM *pre = sym;
    tagBV *bv = sym->defs_38_bv;
    if (!bv) {
        pre = OptDbg::CDbgInfoGenerator::GetPreRenameSymbol(sym);
    if (!pre || !pre->defs_38_bv) {
        bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool_kind = 9;
        pre->defs_38_bv = bv;
    } else {
        bv = pre->defs_38_bv;
    }
        if (pre != sym)
            sym->defs_38_bv = bv;
    }
    SbvSetBit(bv, bit);
}

// @ 0x101e18b0 exact
void ReachingName::ReachingNameAnalyzer::NamingStateKill(tagBV *bv, Tuple *t, unsigned bit)
{
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(bv, &pos);
    while (idx != (unsigned)-1) {
        if (idx >= 2) {
            ReachingNamingDefInfo *info = &defs[idx];
            if (info->field_0) {
                dbg->CollectDefRange(info, symbol, t, bit);
                info->field_14 = 0;
            }
        }
        idx = SbvNextEx(0, &pos);
    }
}

// @ 0x101e17b0 exact
tagBV *ReachingName::ReachingNameAnalyzer::MustOwnershipGenSet(tagBV *bv)
{
    tagBV *result = BvAllocPbv((tagMEMPOOL)9);
    result->pool_kind = 9;
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(bv, &pos);
    while (idx != (unsigned)-1) {
        if (idx >= 2) {
            ReachingNamingDefInfo *info = &defs[idx];
            Tuple *def = (Tuple *)info->field_4;
            if (def->kind == KIND_REG && def->field_28 && ((SymInfo28 *)def->field_28)->field_8 == 1) {
                tagBV *b = ReachingToMustOwnership(info);
                SbvOr(result, b);
            }
        }
        idx = SbvNextEx(0, &pos);
    }
    return result;
}

// @ 0x101e1820 forced frame align pad
void ReachingName::ReachingNameAnalyzer::NamingStateGen(tagBV *bv, Tuple *t, unsigned n, tagBV *d)
{
    tagSBVNEXTPOS pos;
    unsigned idx = SbvNextEx(bv, &pos);
    while (idx != (unsigned)-1) {
        ReachingNamingDefInfo *info = &defs[idx];
        unsigned char flag = 0;
        Tuple *def = (Tuple *)info->field_4;
        if (d && def->kind == KIND_REG && def->field_28 && ((SymInfo28 *)def->field_28)->field_8 == 1
            && !SbvTestBit(d, (unsigned long)def->prev))
            flag = 1;
        // A range starts here when none is open, or when the open one was
        // collected because its ownership flag changes.
        bool startsRange = false;
        if (info->field_14 && info->field_c != flag) {
            dbg->CollectDefRange(info, symbol, t, n);
            startsRange = true;
        } else if (!info->field_14) {
            startsRange = true;
        }
        if (startsRange) {
            info->field_14 = (unsigned)t;
            info->field_10 = n;
            info->field_c = flag;
        }
        idx = SbvNextEx(0, &pos);
    }
}

// @ 0x101e1200 forced frame align pad
void ReachingName::ReachingNameAnalyzer::ComputeReachingNamingDefs()
{
    int changed;
    GrInitDFOWalk((tagGRAPH *)field_24->blocks);
    tagBLOCK *block = field_24->blocks->head;
    while (block) {
        tagBV *bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool_kind = 9;
        block->field_38 = bv;
        block->field_3c = SbvCreateFrom(block->bv);
        block = block->next;
    }
    tagBV *tmp = BvAllocPbv((tagMEMPOOL)9);
    tmp->pool_kind = 9;
    do {
        changed = 0;
        block = field_24->blocks->head;
        while (block) {
            SbvFreeList(tmp);
            for (ReachingEdge *edge = (ReachingEdge *)block->incoming; edge; edge = edge->next)
                SbvOr(tmp, edge->target->field_3c);
            if (!SbvCmp(tmp, block->field_38)) {
                SbvCopy(block->field_38, tmp);
                SbvUnionMinus(block->field_3c, tmp, block->field_34, block->bv);
                changed = 1;
            }
            block = block->next;
        }
    } while (changed == 1);
    SbvFree(tmp);
}

// The formal parameter list is attached to the entry block only.
// @ 0x101e1140 exact
void ReachingName::ReachingNameAnalyzer::ComputeGenKill()
{
    // Reading the head in both initializers lets c2 share the load
    // while keeping the first block distinct from the loop cursor.
    tagBLOCK *first = field_24->blocks->head;
    tagBLOCK *block = field_24->blocks->head;
    while (block) {
        tagBV *gen = BvAllocPbv((tagMEMPOOL)9);
        gen->pool_kind = 9;
        block->bv = gen;
        tagBV *kill = BvAllocPbv((tagMEMPOOL)9);
        kill->pool_kind = 9;
        block->field_34 = kill;
        if (block == first) {
            Tuple *start = Tuple::FindNext(field_24->blocks->head->tuples, 0x17);
            for (Tuple *p = (Tuple *)start->field_2c; p; p = p->next)
                RecordOneGenKill(block, start, p);
        }
        for (Tuple *t = block->tuples->next; t != block->end; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                for (Tuple *u = t->dst; u; u = u->next)
                    RecordOneGenKill(block, t, u);
            }
        }
        block = block->next;
    }
}

// A local view of symbol fields used by the definition walk. The
// chain and eligibility fields follow the slot at +0x40 here.
struct DefinitionSymbol {
    char field_0[0xc];
    DefinitionSymbol *base;
    char field_10[0x10];
    unsigned reg;
    int width;
    char field_28[0x10];
    tagBV *definitions;
    tagBV *aliases;
    int field_40;
    DefinitionSymbol *chain;
    int eligible;
};

struct DefinitionRegister {
    char field_0[0xc];
    DefinitionSymbol *base;
    char field_10[0x54];
};
// The compiler's per-thread state; it starts 8 bytes into the thread's block.
// The three PAS walks below call the unsigned-int overload in the public symbols.
tagPAS *__fastcall ItfGetPas(unsigned);

// Number a definition of a symbol among those of the variable it is a part of.
static __forceinline void AddSymbolDef(DefinitionSymbol *sym, unsigned bit)
{
    if (sym->chain)
        sym = sym->chain;
    tagBV *bv = sym->aliases;
    if (!bv) {
        bv = BvAllocPbv((tagMEMPOOL)9);
        bv->pool_kind = 9;
        sym->aliases = bv;
    }
    SbvSetBit(bv, bit);
}

// Give the definitions that one operand makes their numbers, from `next` on, and return the next free one. The operand
// keeps its first number; 0 and 1 stand for definitions that are not followed.
// @ 0x101e12d0 forced conv ?CollectAliasedSymDefs@ReachingNameAnalyzer@ReachingName@@AAEXPAUtagSYM@@I@Z dead=0; reg _t$1 edi
unsigned ReachingName::ReachingNameAnalyzer::EnumerateOneDefinition(Tuple *t, unsigned next)
{
    unsigned index = next;
    int n = 0;
    switch (t->kind) {
    case KIND_REG: {
        tagSYM *sym = OptDbg::CDbgInfoGenerator::GetNormalizedSym(t);
        if (!sym) {
            index = 1;
            break;
        }
        CollectAliasedSymDefs((tagSYM *)((DefinitionSymbol *)t->field_28)->base, index);
        int width = (unsigned short)t->type.bits & 0xfff;
        if (width >= ((DefinitionSymbol *)sym)->width)
            CollectAliasedSymDefs(sym, index);
        else
            CollectAliasedSymDefs((tagSYM *)t->field_24, index);
        n = 1;
        break;
    }
    case 2: {
        DefinitionSymbol *sym = ((DefinitionSymbol *)t->field_24)->base;
        if (sym->eligible) {
            AddSymbolDef(sym, index);
            n = 1;
        } else {
            index = 1;
        }
        break;
    }
    case 6:
    case KIND_PAS:
        if (t->kind == 6 ? t->field_28 : t->field_24) {
            TagPasNode *node = (TagPasNode *)ItfGetPas((unsigned)(t->kind == 6 ? t->field_28 : t->field_24));
            TagPasNode *outer = 0;
            while (node) {
                tagSYM *sym = node->sym;
                if (sym->kind == 0xc) {
                    outer = node;
                    node = (TagPasNode *)sym->defs_38_bv;
                    if (!node) {
                        node = outer->next;
                        continue;
                    }
                    sym = node->sym;
                }
                tagSYM *norm = OptDbg::CDbgInfoGenerator::GetNormalizedSym(sym);
                if (norm && ((DefinitionSymbol *)norm)->eligible) {
                    AddSymbolDef((DefinitionSymbol *)norm, index + n);
                    ++n;
                }
                node = node->next;
                if (!node && outer) {
                    node = outer->next;
                    outer = 0;
                }
            }
            if (!n)
                index = 0;
        } else {
            index = 0;
        }
        break;
    case 0xa:
        index = 1;
        break;
    default:
        index = 0;
        break;
    }
    t->prev = (Tuple *)(size_t)index;
    if (n)
        return index + n;
    return next;
}

// @ 0x101e14f0 exact
void ReachingName::ReachingNameAnalyzer::GetGenKillSet(tagBV *gen, tagBV *kill, Tuple *t)
{
    unsigned long index = (unsigned long)t->prev;
    int n = 0;
    if (t->kind == KIND_REG) {
        DefinitionSymbol *reg = (DefinitionSymbol *)t->field_28;
        tagBV *bv = reg->base->definitions;
        unsigned number = reg->reg;
        if (number >= 0x86 && number <= 0x8f)
            bv = 0;
        if (bv)
            SbvOr(kill, bv);
        DefinitionSymbol *sym = (DefinitionSymbol *)OptDbg::CDbgInfoGenerator::GetNormalizedSym(t);
        if (sym) {
            n = 1;
            int width = (unsigned short)t->type.bits & 0xfff;
            if (width >= sym->width)
                SbvOr(kill, sym->definitions);
            else
                SbvOr(kill, ((DefinitionSymbol *)t->field_24)->definitions);
        }
    } else if (t->kind == 0xa) {
        tagSBVNEXTPOS pos;
        unsigned long key = SbvNextEx((tagBV *)t->field_24, &pos);
        while (key != ~0ul) {
            CContext *state = &tlsContext;
            __assume(state != 0);
            tagBV *bv = ((DefinitionRegister *&)state->registers)[key].base->definitions;
            if (bv)
                SbvOr(kill, bv);
            key = SbvNextEx(0, &pos);
        }
    } else if (t->kind == 6 || t->kind == KIND_PAS) {
        TagPasNode *node = (TagPasNode *)ItfGetPas((unsigned)(t->kind == 6 ? t->field_28 : t->field_24));
        TagPasNode *outer = 0;
        while (node) {
            tagSYM *sym = node->sym;
            if (sym->kind == 0xc) {
                outer = node;
                node = (TagPasNode *)sym->defs_38_bv;
                if (!node) {
                    node = outer->next;
                    continue;
                }
                sym = node->sym;
            }
            tagSYM *norm = OptDbg::CDbgInfoGenerator::GetNormalizedSym(sym);
            if (norm && ((DefinitionSymbol *)norm)->eligible) {
                DefinitionSymbol *def = (DefinitionSymbol *)norm;
                if (def->definitions)
                    SbvOr(kill, def->definitions);
                if (def->chain)
                    def = def->chain;
                if (def->aliases)
                    SbvOr(kill, def->aliases);
                ++n;
            }
            node = node->next;
            if (!node && outer) {
                node = outer->next;
                outer = 0;
            }
        }
    } else {
        DefinitionSymbol *sym = (DefinitionSymbol *)t->field_24;
        DefinitionSymbol *base = sym->base;
        tagBV *defs = base->definitions ? base->definitions : sym->definitions;
        if (defs)
            SbvOr(kill, defs);
        if (base->chain)
            base = base->chain;
        if (base->aliases) {
            SbvOr(kill, base->aliases);
            n = 1;
        }
    }
    if (index >= 2) {
        for (int i = 0; i < n; ++i) {
            SbvClrBit(kill, index);
            SbvSetBit(gen, index);
            ++index;
        }
    }
}

// @ 0x101e1a40 forced frame align pad; conv ?GetGenKillSet@ReachingNameAnalyzer@ReachingName@@IAEXPAUtagBV@@0PAVTuple@@@Z dead=0
void ReachingName::ReachingNameAnalyzer::RecordOneGenKill(tagBLOCK *block, Tuple *a, Tuple *b)
{
    unsigned idx = (unsigned)(size_t)b->prev;   // +0x18 doubles as the definition index
    if (!idx)
        return;
    {
        tagBV *kill = BvAllocPbv((tagMEMPOOL)9);
        kill->pool_kind = 9;
        tagBV *gen = BvAllocPbv((tagMEMPOOL)9);
        gen->pool_kind = 9;
        GetGenKillSet(gen, kill, b);
        SbvMinus(block->bv, kill);
        SbvOr(block->field_34, kill);
        SbvOr(block->bv, gen);
        SbvFree(kill);
        SbvFree(gen);
    }
    if (idx < 2)
        return;
    if (b->kind != 6 && b->kind != KIND_PAS) {
        RecordOneGen(a, b, OptDbg::CDbgInfoGenerator::GetNormalizedSym(b), idx);
        return;
    }
    TagPasNode *node = (TagPasNode *)ItfGetPas((unsigned)(b->kind == 6 ? b->field_28 : b->field_24));
    TagPasNode *outer = 0;
    while (node) {
        tagSYM *sym = node->sym;
        if (sym->kind == 0xc) {
            outer = node;
            node = (TagPasNode *)sym->defs_38_bv;
            if (!node) {
                node = outer->next;
                continue;
            }
            sym = node->sym;
        }
        tagSYM *norm = OptDbg::CDbgInfoGenerator::GetNormalizedSym(sym);
        if (norm && ((DefinitionSymbol *)norm)->eligible) {
            RecordOneGen(a, b, norm, idx);
            ++idx;
        }
        node = node->next;
        if (!node && outer) {
            node = outer->next;
            outer = 0;
        }
    }
}

// @ 0x101e19e0 forced swap 20; swap 22; swap 28
void ReachingName::ReachingNameAnalyzer::RecordOneGen(Tuple *a, Tuple *b, tagSYM *sym, unsigned idx)
{
    ReachingNamingDefInfo *base = defs;
    unsigned i = idx;
    base[i].field_4 = b;
    defs[idx].field_0 = sym;
    defs[idx].field_8 = a;
    if (MscIsTupCopy(a, (int)base)) {
        if (a->dst->kind == 1 && a->src->kind == 2 && a->src->field_24 == (int)sym)
            defs[idx].field_d = 1;
    }
}

// @ 0x101e1470 forced frame align pad; conv ?EnumerateOneDefinition@ReachingNameAnalyzer@ReachingName@@AAEIPAVTuple@@I@Z dead=0
unsigned ReachingName::ReachingNameAnalyzer::EnumerateRegisterAndNamedDefinitions()
{
    count = 2;
    Tuple *p = (Tuple *)Tuple::FindNext(field_24->blocks->head->tuples, 0x17)->field_2c;
    while (p) {
        count = EnumerateOneDefinition(p, count);
        dbg->AddDefRangeForParamAtEntry(p);
        p = p->next;
    }
    unsigned result = count;
    for (Tuple *t = field_24->blocks->head->tuples; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            p = t->dst;
            while (p) {
                result = EnumerateOneDefinition(p, result);
                p = p->next;
            }
        }
    }
    return result;
}
