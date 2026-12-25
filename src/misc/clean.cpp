// MscClean (misc.obj): register/memory/immediate copy propagation, redundant-copy removal,
// load-immediate shortening, and simple branch cleanup across a function's tuple stream.
#pragma warning(disable: 4996)

struct tagSYM;
struct tagSYMBOL;
struct tagBV;
enum tagMEMPOOL { MEMPOOL_ZERO = 0 };

class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned short Size() const { return (unsigned short)bits & 0xfff; }
};

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    unsigned long opcode;               // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;                // 0x0d
    unsigned char field_e;              // 0x0e
    unsigned char condition;            // 0x0f
    TupleType type;                     // 0x10
    int field_14;                       // 0x14
    union { Tuple *prev; Tuple *ud_link; }; // 0x18
    unsigned operandFlags;              // 0x1c
    unsigned short line;                // 0x20
    unsigned short field_22;            // 0x22
    union { int field_24; tagSYM *sym; tagSYMBOL *labelSym; tagBV *bv; }; // 0x24
    union { int field_28; tagSYM *reg; };           // 0x28
    union { int field_2c; tagSYM *indirectSym; };   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    Tuple *condSetterList;                          // 0x3c

    __forceinline __int64 GetValue() const { return *(const __int64 *)&field_28; }

    unsigned char get_kind();
    TupleType &get_tupleType();

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindNextInstr(Tuple *t);
    static Tuple *FindSrcRegInterf(Tuple *t, tagSYM *reg);
    static Tuple *FindDstRegInterf(Tuple *t, tagSYM *reg);
    static int HasBranchLabel(Tuple *t);
    static void InvertCBranch(Tuple *t);
    static void ReplaceBranchTarget(Tuple *t, Tuple *target, int);
    static void RemoveBranch(Tuple *t);
    static void Remove(Tuple *t, int how);
    static Tuple *MakeReg(unsigned long op, TupleType type, tagSYM *a, tagSYM *b);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *oldOpnd, Tuple *newOpnd);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *Copy(Tuple *t, tagMEMPOOL pool);
};

struct tagSYMBOL {
    char field_0[0x37];
    Tuple *label;                       // 0x37
};

struct tagSYM {
    char field_0[0x08];
    unsigned char kind;                 // 0x08
    char field_9[3];
    tagSYM *base;                       // 0x0c (also variable id for memory symbols)
    char field_10[0x10];
    unsigned number;                    // 0x20
    int offset;                         // 0x24 (bitSize for register symbols)
    int size;                           // 0x28 (byteSize / regSize)
    char field_2c[8];
    tagSYM *nextMember;                 // 0x34
    tagSYM *nextGroup;                  // 0x38
    Tuple *uses;                        // 0x3c
    char field_40[0x64 - 0x40];
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
};

struct tagFGRAPH {
    tagBLOCK *first;                    // 0x00
};

struct tagFUNC {
    char field_0[8];
    tagFGRAPH *graph;                   // 0x08
    char field_c[0x3c];
    int firstLine;                      // 0x48
};

struct ThreadState {
    char field_0[0xdcb0];
    unsigned line;                      // 0xdcb0
    char field_dcb4[8];
    unsigned relativeLine;              // 0xdcbc
    char field_dcc0[0xdd08 - 0xdcc0];
    int favorSpeed;                     // 0xdd08
    char field_dd0c[0x113f4 - 0xdd0c];
    tagSYM *registers;                  // 0x113f4
};

extern __declspec(thread) ThreadState tls_0;
extern const unsigned char Opcode_numdsts[];
extern const TupleType g_103e7370, g_103e736c, g_103e7368;

void __fastcall MdmInitClean();
void __fastcall MdmEndClean();
int __fastcall MdmOptimizeVMInstr(Tuple *t);
int __fastcall MdmOptimizeRedundantMoveZero(Tuple *t);
tagSYM *__fastcall MscFindGroup(tagSYM *sym, tagSYM *groups);
unsigned __fastcall PpSsaRegEncodingCost(unsigned long reg);
int __fastcall MdmCanReplaceOperandWithReg(Tuple *t, Tuple *opnd, tagSYM *reg);
unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall SymCmpSym(tagSYM *a, tagSYM *b);
int __fastcall MscCanReplaceMemWithReg(Tuple *t, Tuple *use, tagSYM *reg, int isReg);
tagSYM *__fastcall RegGetSubReg(tagSYM *reg, int regSizeBits, int offset);
void __fastcall MdmFixOpcodeForMemToReg(Tuple *t, Tuple *src);
int __fastcall MdmReplaceImmedWithReg(Tuple *t, Tuple *imm, tagSYM *reg);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
Tuple *__fastcall MdmRemoveOrModifyDef(Tuple *t, tagSYM *sym);
int __fastcall MemOpndNotValid(Tuple *operand, Tuple *written);
int __fastcall MdmCanShortenLoadImmedWithReg(Tuple *t, Tuple *other, tagSYM *reg);
int __fastcall MdmShortenLoadImmedWithReg(Tuple *t, Tuple *known, tagSYM *reg);
Tuple *__fastcall MdmGetLoadedImmed(Tuple *t, tagSYM **outReg);
tagSYM *__fastcall AddToGroups(tagSYM *groups, tagSYM *sym, Tuple *use);

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline bool IsCondBranch(Tuple *t)
{
    if (t->condSetterList)
        return true;
    unsigned op = t->opcode;
    return op == 0x54d || (op > 0x5bb && !IsExtendedBranch(op));
}

static __forceinline Tuple *BranchTarget(Tuple *t)
{
    return t->src->labelSym->label;
}

static __forceinline bool IsVectorType(const TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) ||
        TupleType::EquivType(type, g_103e736c) ||
        TupleType::EquivType(type, g_103e7368))
        return true;
    return (((type.bits >> 12) & 0x1f) == 12 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (((type.bits >> 12) & 0x1f) == 13 && ((unsigned short)type.bits & 0xfff) <= 16) ||
           (((type.bits >> 12) & 0x1f) == 14 && ((unsigned short)type.bits & 0xfff) <= 16);
}

static __forceinline bool IsTupCopy(Tuple *t)
{
    switch ((unsigned)t->opcode) {
    case 0x13c: case 0x13d: case 0x142: case 0x143:
    case 0x15e: case 0x15f: case 0x326: case 0x327: case 0x32a:
    case 0x344: case 0x345:
        return true;
    case 0x32b:
        return true;
    case 0x151: case 0x33c:
        if (!IsVectorType(t->src->type) || !IsVectorType(t->dst->type))
            return false;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (t->type.Size() < 16)
            return true;
        break;
    }
    return false;
}

static __forceinline bool TryInvertBranchPair(Tuple *cond, Tuple *uncond, Tuple **outNext)
{
    if (uncond->next && uncond->next->kind == 0x1a &&
        BranchTarget(cond) == uncond->next) {
        Tuple::InvertCBranch(cond);
        Tuple::ReplaceBranchTarget(cond, BranchTarget(uncond), 0);
        Tuple::RemoveBranch(uncond);
        *outNext = cond->next;
        return true;
    }
    return false;
}

static __forceinline bool TypesCompatibleForMemToReg(const TupleType &srcType, const TupleType &defType)
{
    unsigned srcBase = srcType.BaseType();
    unsigned defBase = defType.BaseType();
    if ((srcBase == 5) != (defBase == 5))
        return false;
    if ((srcBase == 0xf) != (defBase == 0xf))
        return false;
    if (IsVectorType(srcType) || IsVectorType(defType))
        return false;
    if ((defType.bits & 0x1f000) == 0x5000 && srcType.Size() > 8)
        return false;
    return true;
}

static __forceinline bool MemOpndsMatch(Tuple *src, Tuple *def)
{
    if (src->get_kind() == 2) {
        if (def->kind != 2)
            return false;
        return src->sym->base == def->sym->base && src->sym->size == def->sym->size;
    }
    if (def->kind != 6)
        return false;
    if (src->field_38 != def->field_38)
        return false;
    if (((src->operandFlags ^ def->operandFlags) & 0xf) != 0)
        return false;
    if (SymCmpSym(src->indirectSym, def->indirectSym) != 0)
        return false;
    if (Tuple::CmpLeafs(src->src, def->src) != 0)
        return false;
    if (Tuple::CmpLeafs(src->dst, def->dst) != 0)
        return false;
    return true;
}

static __forceinline bool IsSameMemRefDefKilled(Tuple *def, Tuple *dst)
{
    if (dst->kind == 1) {
        if (def->kind == 6) {
            tagSYM *base = dst->reg->base;
            if (def->src && def->src->kind == 1 && def->src->reg->base == base)
                return true;
            if (def->dst && def->dst->reg->base == base)
                return true;
        }
        return false;
    }
    return ItfPartialInterf(dst, def) != 0;
}

// @ 0x1013fa90 open 83% (whole hot+cold body; 35/37 calls exact, AddToGroups 3->1 and FindNext 2->1 merged by /O1; remaining diffs: PGO hot/cold split, 0x32a..0x345 jtbl, push/pop vs mov imm)
void __fastcall MscClean(tagFUNC *func)
{
    tagSYM *groups = 0;
    int mergeGroups = 0;
    tagSYM *srcGroup;
    tagSYM *srcReg;
    tagSYM *dstReg;
    int inRegion = 0;

    for (Tuple *pragma = Tuple::FindNext(func->graph->first->first, 0x16);
         pragma;
         pragma = Tuple::FindNext(pragma, 0x16)) {
        if (pragma->opcode == 0x595) {
            inRegion = 1;
            break;
        }
    }

    MdmInitClean();

    for (Tuple *t = func->graph->first->first; t; ) {
        tls_0.relativeLine = t->line;
        if (t->line != 0)
            tls_0.line = t->line + func->firstLine;

        Tuple *next = t->next;
        if (!(t->flags & 1)) {
            if (t->kind == 0x1a)
                groups = 0;
            if (t->kind == 0x16 && t->opcode == 0x595)
                inRegion = 0;
            t = next;
            continue;
        }

        MdmOptimizeVMInstr(t);

        if ((t->opcode == 0x154 || t->opcode == 0x159 || t->opcode == 0x342 || t->opcode == 0x33e) &&
            t->dst->kind == 1 && t->src->kind == 1 &&
            t->dst->reg->base == t->src->reg->base) {
            Tuple::Remove(t, 0);
            t = next;
            continue;
        }

        if (MdmOptimizeRedundantMoveZero(t)) {
            t = next;
            continue;
        }

        if (t->kind == 0x11) {
            if (!IsCondBranch(t) && Tuple::HasBranchLabel(t) && !(t->flags & 8) &&
                BranchTarget(t) == t->next) {
                Tuple::RemoveBranch(t);
                t = next;
                continue;
            }
            if (IsCondBranch(t) && t->opcode != 0x54d && t->next) {
                Tuple *fall = t->next;
                Tuple *nextAfterInvert;
                if (fall->kind == 0x11 && !IsCondBranch(fall) &&
                    !(fall->flags & 8) && Tuple::HasBranchLabel(fall) &&
                    TryInvertBranchPair(t, fall, &nextAfterInvert)) {
                    t = nextAfterInvert;
                    continue;
                }
            }
        }

        if ((t->opcode == 0x13b || IsTupCopy(t)) && t->dst->kind == 1 && t->src->kind == 1) {
            srcReg = t->src->reg;
            srcGroup = MscFindGroup(srcReg, groups);
            dstReg = t->dst->reg;
            if (srcGroup == MscFindGroup(dstReg, groups) && srcGroup) {
                Tuple::Remove(t, 0);
                t = next;
                continue;
            }
            mergeGroups = 1;
        }

        // Replace source operands with better equivalent registers from active groups.
        bool restarted = false;
        if (groups) {
            for (Tuple *src = t->src; src && !restarted; src = src->next) {
                switch (src->kind) {
                case 1: {
                    tagSYM *opReg = src->reg;
                    for (tagSYM *g = groups; g; g = g->nextGroup) {
                        bool found = false;
                        for (tagSYM *m = g; m; m = m->nextMember) {
                            if (m == opReg) {
                                found = true;
                                break;
                            }
                        }
                        if (found) {
                            if (opReg != g && g->base->number != 5 &&
                                PpSsaRegEncodingCost(opReg->base->number) >= PpSsaRegEncodingCost(g->base->number) &&
                                MdmCanReplaceOperandWithReg(t, src, g)) {
                                Tuple *newReg = Tuple::MakeReg(0x4fb, src->type, g, g);
                                Tuple::ReplaceSrc(t, src, newReg);
                                if (t->opcode == 0x13b &&
                                    t->type.Size() == 8 &&
                                    opReg->offset == 0x40 &&
                                    g->offset == 0x80 &&
                                    g->base->number >= 0x90 && g->base->number <= 0xbf) {
                                    t->src->type.bits = (t->src->type.bits & 0xfffff010) | 0x10;
                                    t->opcode = MapOpcode(0x151);
                                }
                                next = t;
                                restarted = true;
                            }
                            break;
                        }
                    }
                    break;
                }
                case 2:
                case 6:
                    if (!(src->operandFlags & 0x100) && t->opcode != 0x13e) {
                        for (tagSYM *g = groups; g && !restarted; g = g->nextGroup) {
                            for (Tuple *def = g->uses; def; def = def->ud_link) {
                                if (MemOpndsMatch(src, def) &&
                                    MscCanReplaceMemWithReg(t, src, g, 1)) {
                                    unsigned short defSize = def->type.Size();
                                    unsigned short srcSize = src->type.Size();
                                    if (srcSize <= defSize) {
                                        bool sizeOk = true;
                                        if (srcSize != defSize) {
                                            unsigned sbase = src->type.BaseType();
                                            unsigned dbase = def->type.BaseType();
                                            sizeOk = ((1u << sbase) & 0x1e) != 0 &&
                                                     ((1u << dbase) & 0x1e) != 0;
                                        }
                                        if (sizeOk && TypesCompatibleForMemToReg(src->get_tupleType(), def->type)) {
                                            tagSYM *sub = RegGetSubReg(g, srcSize << 3, (g->size / 8) * 8);
                                            Tuple *newReg = Tuple::MakeReg(0x4fb, src->type, sub, sub);
                                            Tuple::ReplaceSrc(t, src, newReg);
                                            Tuple *prev = t->prev;
                                            MdmFixOpcodeForMemToReg(t, src);
                                            next = prev->next;
                                            restarted = true;
                                            break;
                                        }
                                    }
                                }
                            }
                        }
                    }
                    break;
                case 3:
                    for (tagSYM *g = groups; g && !restarted; g = g->nextGroup) {
                        for (Tuple *def = g->uses; def; def = def->ud_link) {
                            if (def->kind == 3 && def->field_24 == src->field_24) {
                                Tuple *newReg = Tuple::MakeReg(0x4fb, src->type, g, g);
                                Tuple::ReplaceSrc(t, src, newReg);
                                next = t;
                                restarted = true;
                                break;
                            }
                        }
                    }
                    break;
                case 7:
                    for (tagSYM *g = groups; g && !restarted; g = g->nextGroup) {
                        bool matched = false;
                        for (Tuple *def = g->uses; def; def = def->ud_link) {
                            if (def->kind == 7 && def->GetValue() == src->GetValue()) {
                                matched = true;
                                if (MdmReplaceImmedWithReg(t, src, g)) {
                                    next = t;
                                    restarted = true;
                                }
                                break;
                            }
                        }
                        if (matched)
                            break;
                    }
                    break;
                }
            }
        }

        if (restarted) {
            t = next;
            continue;
        }

        // Kill uses and registers invalidated by t's destinations.
        tagSYM *prevGroup = 0;
        for (tagSYM *g = groups; g && !restarted; ) {
            Tuple *prevDef = 0;
            for (Tuple *def = g->uses; def; ) {
                Tuple *nextDef = def->ud_link;
                bool defKilled = false;
                if (def->kind != 7 && def->kind != 3) {
                    for (Tuple *dst = t->dst; dst; dst = dst->next) {
                        if (IsSameMemRefDefKilled(def, dst)) {
                            defKilled = true;
                            break;
                        }
                    }
                }
                if (defKilled) {
                    if (prevDef) {
                        prevDef->ud_link = nextDef;
                    } else {
                        for (tagSYM *m = g; m; m = m->nextMember)
                            m->uses = nextDef;
                    }
                } else {
                    prevDef = def;
                }
                def = nextDef;
            }

            tagSYM *nextGroup = g->nextGroup;
            tagSYM *prevMember = 0;
            bool groupEmptied = false;
            for (tagSYM *m = g; m; ) {
                tagSYM *nextMember = m->nextMember;
                int numDsts = (t->opcode == 0 || (unsigned)t->opcode >= 0x4f5) ? 0x64 : Opcode_numdsts[t->opcode];
                bool memberKilled = false;
                Tuple *dst = t->dst;
                for (int i = 0; dst && i < numDsts; dst = dst->next, ++i) {
                    bool hit = false;
                    if (dst->kind == 1 && dst->reg->base == m->base) {
                        if (dst->reg == m ||
                            (dst->reg->offset < m->offset + m->size &&
                             m->offset < dst->reg->offset + dst->reg->size)) {
                            hit = true;
                        }
                    } else if (dst->kind == 0xa) {
                        if (SbvTestBit(dst->bv, m->base->number))
                            hit = true;
                    }
                    if (hit) {
                        if (dst == t->dst) {
                            Tuple *r = MdmRemoveOrModifyDef(t, m);
                            if (r) {
                                next = r;
                                Tuple *nextAfterInvert;
                                if (r->kind == 0x11 && !IsCondBranch(r) &&
                                    Tuple::HasBranchLabel(r) && !(r->flags & 8) &&
                                    r->prev && r->prev->kind == 0x11 &&
                                    IsCondBranch(r->prev) && r->prev->opcode != 0x54d &&
                                    TryInvertBranchPair(r->prev, r, &nextAfterInvert)) {
                                    next = nextAfterInvert;
                                }
                                restarted = true;
                                break;
                            }
                        }
                        memberKilled = true;
                        break;
                    }
                }
                if (restarted)
                    break;

                if (memberKilled) {
                    if (prevMember) {
                        prevMember->nextMember = nextMember;
                    } else if (nextMember) {
                        if (prevGroup)
                            prevGroup->nextGroup = nextMember;
                        else
                            groups = nextMember;
                        nextMember->nextGroup = nextGroup;
                        g = nextMember;
                    } else {
                        if (prevGroup)
                            prevGroup->nextGroup = nextGroup;
                        else
                            groups = nextGroup;
                        groupEmptied = true;
                    }
                } else {
                    prevMember = m;
                }
                m = nextMember;
            }

            if (restarted)
                break;

            if (groupEmptied) {
                g = nextGroup;
                continue;
            }
            if (!g->uses && !g->nextMember) {
                if (prevGroup)
                    prevGroup->nextGroup = nextGroup;
                else
                    groups = nextGroup;
                if (mergeGroups && srcGroup == g)
                    srcGroup = 0;
                g = nextGroup;
                continue;
            }
            prevGroup = g;
            g = nextGroup;
        }

        if (restarted) {
            t = next;
            continue;
        }

        // Record new equivalences created by t.
        if (mergeGroups) {
            mergeGroups = 0;
            if (srcGroup) {
                dstReg->nextMember = srcReg->nextMember;
                srcReg->nextMember = dstReg;
                dstReg->uses = srcReg->uses;
            } else {
                srcReg->nextGroup = groups;
                srcReg->nextMember = dstReg;
                dstReg->nextMember = 0;
                srcReg->uses = 0;
                dstReg->uses = 0;
                groups = srcReg;
            }
            t = next;
            continue;
        }

        if ((t->opcode == 0x13b || IsTupCopy(t)) && t->dst->kind == 1 && (t->src->kind == 2 || t->src->kind == 6)) {
            if (!(t->src->operandFlags & 0x100) && !MemOpndNotValid(t->src, t->dst)) {
                tagSYM *dreg = t->dst->reg;
                dreg->nextGroup = groups;
                dreg->nextMember = 0;
                t->src->ud_link = 0;
                dreg->uses = t->src;
                groups = dreg;
            }
            t = next;
            continue;
        }

        Tuple *immLeaf = 0;
        tagSYM *immReg = 0;
        bool triedShorten = false;
        if (t->opcode == 0x13b && t->src->kind == 7 && t->dst->kind == 1 &&
            t->dst->reg && t->dst->reg->kind == 1 &&
            t->type.Size() >= 4 &&
            t->src->GetValue() == (__int64)(int)t->src->GetValue()) {
            Tuple *src = t->src;
            tagSYM *dreg = t->dst->reg;
            bool blocked = false;
            if (tls_0.favorSpeed) {
                Tuple *scan = t;
                for (int i = 0; i < 4; ++i) {
                    scan = Tuple::FindNextInstr(scan);
                    if (!scan || scan->kind == 0xe || scan->kind == 0x11)
                        break;
                    if (Tuple::FindSrcRegInterf(scan, dreg)) {
                        blocked = true;
                        break;
                    }
                }
            }
            if (!blocked) {
                triedShorten = true;
                immLeaf = src;
                immReg = dreg;
                if (!inRegion || !(t->opcode == 0x13b && t->dst->kind == 1 &&
                                   Tuple::FindDstRegInterf(t, &tls_0.registers[1]))) {
                    int bestScore = 0;
                    Tuple *bestDef = 0;
                    tagSYM *bestGroup = 0;
                    for (tagSYM *g = groups; g; g = g->nextGroup) {
                        for (Tuple *def = g->uses; def; def = def->ud_link) {
                            if (def->kind == 7) {
                                int score = MdmCanShortenLoadImmedWithReg(t, def, g);
                                if (score >= bestScore) {
                                    bestScore = score;
                                    bestDef = def;
                                    bestGroup = g;
                                }
                            }
                        }
                    }
                    if (bestScore > 0)
                        MdmShortenLoadImmedWithReg(t, bestDef, bestGroup);
                }
            }
        }

        if (!triedShorten)
            immLeaf = MdmGetLoadedImmed(t, &immReg);

        if (immLeaf) {
            if (!(immLeaf->operandFlags & 0x40)) {
                Tuple *found = 0;
                for (tagSYM *g = groups; g; g = g->nextGroup) {
                    for (Tuple *def = g->uses; def; def = def->ud_link) {
                        if (def == immLeaf) {
                            found = def;
                            break;
                        }
                    }
                    if (found)
                        break;
                }
                if (found) {
                    Tuple *copy = Tuple::Copy(immLeaf, MEMPOOL_ZERO);
                    copy->next = immLeaf->next;
                    immLeaf->next = copy;
                    immLeaf = copy;
                }
            }
            groups = AddToGroups(groups, immReg, immLeaf);
            t = next;
            continue;
        }

        if ((t->opcode == 0x13b || IsTupCopy(t)) && t->src->kind == 1 && (t->dst->kind == 2 || t->dst->kind == 6) &&
            !(t->dst->operandFlags & 0x100)) {
            groups = AddToGroups(groups, t->src->reg, t->dst);
        }

        t = next;
    }

    MdmEndClean();
}
