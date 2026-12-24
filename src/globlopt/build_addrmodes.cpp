// Turning the uses of a loop's induction variables into address modes and folded comparisons.
// First pass: each candidate's uses are rewritten; second pass: the instructions put on the scratch
// list have their memory operands rebuilt.
struct tagSYM;
struct tagBV;
struct tagLOOP;
struct tagGOPTLIST;

enum tagMEMPOOL { MEMPOOL_0 = 0 };
enum TyBaseType { TY_PTR = 1 };
enum TyFEAlign { TY_ALIGN_0 = 0 };

class TupleType {
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
public:
    unsigned bits;
    __forceinline TupleType() {}
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    __forceinline TupleType(TyBaseType base, unsigned short size, TyFEAlign align)
    {
        Init(base, size, align);
    }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;               // 0x00
    Tuple *next;                // 0x04
    int opcode;                 // 0x08
    unsigned char kind;         // 0x0c
    unsigned char flags;        // 0x0d
    unsigned char field_e;      // 0x0e
    unsigned char condition;    // 0x0f
    TupleType type;             // 0x10
    int field_14;               // 0x14
    Tuple *prev;                // 0x18
    unsigned operandFlags;      // 0x1c  (on an operand: 0x80 marks an address mode, the low bits its scale)
    unsigned short line;        // 0x20
    unsigned short field_22;    // 0x22
    union {
        tagSYM *sym;            // 0x24
        struct {
            unsigned char field_24;
            unsigned char cseState; // 0x25
        };
    };
    union {
        struct {
            unsigned field_28;  // 0x28
            Tuple *dataSym;     // 0x2c  (memory operand)
        };
        __int64 value;          // 0x28  (integer constant)
    };
    Tuple *src;                 // 0x30  (memory operand: base register)
    Tuple *dst;                 // 0x34  (memory operand: index register)
    int offset;                 // 0x38
    unsigned char field_3c;     // 0x3c

    unsigned char get_kind();
    TupleType &get_tupleType();
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static Tuple *__fastcall UseLeaf(Tuple *t);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindMemRef(Tuple *t, Tuple *leaf, Tuple **out);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static void __fastcall DetachInstrMemRefRegs(Tuple *t);
    static void __fastcall AttachInstrMemRefRegs(Tuple *t);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static Tuple *__fastcall MakeHshBinary(unsigned long opcode, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

// An operand that names a symbol (kinds 1 and 2), a value leaf (kinds 1 to 4), a memory operand (5 and 6).
// The mask is kept in a local: that is what keeps the "and" the original has (docs/codegen.md).
__forceinline int IsSymLeaf(Tuple *t) { int mask = (1 << t->kind) & 6; if (!mask) return 0; return mask; }
__forceinline int IsValueLeaf(Tuple *t) { int mask = (1 << t->kind) & 0x1e; if (!mask) return 0; return mask; }
__forceinline int IsMemOperand(Tuple *t) { int mask = (1 << t->kind) & 0x60; if (!mask) return 0; return mask; }
__forceinline int IsPointerType(const TupleType &t) { return t.BaseType() == 1; }

struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *item;
};

// The hash entry that describes how an induction variable is computed.
struct IVDef {
    void *field_0;
    unsigned long opcode;       // 0x04
    void *field_8;
    Tuple *operand;             // 0x0c
};

struct tagSYM {
    char field_0[0xc];
    void *field_c;              // 0x0c
    char field_10[8];
    Tuple *def;                 // 0x18
    IVDef *ivDef;               // 0x1c
    unsigned long number;       // 0x20
    char field_24[0x16];
    unsigned char flags3a;      // 0x3a
    char field_3b[0x21];
    tagGOPTLIST *list_5c;       // 0x5c
    tagGOPTLIST *uses;          // 0x60
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
    Tuple *last;                // 0x20
};

struct tagLOOP {
    char field_0[0x10];
    tagBLOCK *preheader;        // 0x10
};

extern __declspec(thread) int tls_ddc0;
extern __declspec(thread) int tls_ddc4;
extern __declspec(thread) int tls_ddc8;
extern __declspec(thread) int tls_ddcc;
extern __declspec(thread) int tls_ddd0;
extern __declspec(thread) int tls_ddd4;
extern __declspec(thread) tagBV *tls_de1c;

void __fastcall LoptCalcClear();
tagGOPTLIST *__fastcall LoptFindCandidates(tagLOOP *loop, int kind);
Tuple *__fastcall LoptGetCandidate();
Tuple *__fastcall LoptGetScratch();
void __fastcall LoptAddCandidate(Tuple *t);
void __fastcall LoptAddScratch(Tuple *t);
void __fastcall LoptDeadStores(tagLOOP *loop, int flags);
Tuple *__fastcall LoptGetRegionConstantValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
unsigned long __fastcall LoptTranslateOpcode(unsigned long op);
int __fastcall LoptGetCanonIV(tagLOOP *loop, tagSYM *sym, Tuple **iv, Tuple **step, Tuple **base);
unsigned char __fastcall LoptIsLoopLiveIn(Tuple *t);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
Tuple *__fastcall LoptReInitIV(Tuple *t, tagLOOP *loop);
void __fastcall LoptReInitRC(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptGenAddressModeExpression(Tuple *instr, Tuple *operand);
void __fastcall LoptRewriteAddAsLEA(Tuple *t, tagSYM *sym);
void __fastcall LoptRewriteUnfoldableCmp(Tuple *t, Tuple *a, tagGOPTLIST *node);
unsigned char __fastcall LoptFoldIntoAddressMode(Tuple *use, Tuple *memRef, Tuple *leaf, unsigned long op,
                                                 Tuple *iv, Tuple *rc, unsigned char isUse);
void __fastcall LoptCompareFold(Tuple *use, Tuple *value, Tuple *rc, unsigned long op, Tuple *iv);
int __fastcall LoptCompareFoldable(Tuple *use, Tuple *value, Tuple *rc, unsigned long op, unsigned char cc);
void __fastcall LoptUndoOplea(tagSYM *sym);
Tuple *__fastcall SduRemoveNoEffect(Tuple *t, int flags);
Tuple *__fastcall GoptGetUse(tagSYM *sym);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *item);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char a, unsigned char b,
                                        unsigned char c, unsigned char d);
unsigned long __fastcall MapOpcode(unsigned long op);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall assert(const unsigned short *file, int line);

// Replace the induction variables in a memory operand by one address-mode expression.
__forceinline void RewriteMemOperand(Tuple *instr, Tuple *mem)
{
    if ((mem->src && LoptIsInductionVariable(mem->src)) || (mem->dst && LoptIsInductionVariable(mem->dst))) {
        Tuple *expr = LoptGenAddressModeExpression(instr, mem);
        mem->opcode = MapOpcode(0x4fe);
        expr->operandFlags |= 0x80;
        mem->dataSym = 0;
        if (mem->src)
            Tuple::Free(mem->src);
        mem->src = Tuple::UseLeaf(expr);
        if (mem->dst)
            Tuple::Free(mem->dst);
        mem->dst = 0;
        mem->offset = 0;
        mem->operandFlags &= ~0xf;
    }
}

// @ 0x10161000 open 94% layout: the profile order (the canonical-IV checks in line, the live-in test and the cold blocks out of line); also a frame of 0x54 for 0x4c, registers, two LoptAddScratch tails that ours merges, and the arguments ltcg drops (Remove's second, LoptGetCanonIV's loop)
void __fastcall LoptBuildAddressModes(tagLOOP *loop)
{
    tls_ddc0 = 0;
    tls_ddc4 = 0;
    tls_ddc8 = 0;
    tls_ddcc = 0;
    tls_ddd0 = -1;
    tls_ddd4 = -1;
    LoptCalcClear();
    LoptFindCandidates(loop, 6);

    unsigned char reinited = 0;
    Tuple *cand;
    while ((cand = LoptGetCandidate()) != 0) {
        Tuple *candDst = cand->dst;
        tagSYM *sym = candDst->sym;
        IVDef *def = sym->ivDef;
        Tuple *iv = def->operand;
        tagSYM *ivSym = iv->sym;
        Tuple *rc = LoptGetRegionConstantValue(iv->next, loop);
        unsigned long op = LoptTranslateOpcode(def->opcode);
        unsigned char canReinit;

        if (!ivSym->uses || !LoptIsLoopLiveIn(iv)) {
            // the candidate must be a scaled canonical induction variable with a usable base
            Tuple *canon, *step, *base;
            canReinit = 1;
            if (!LoptGetCanonIV(loop, sym, &canon, &step, &base))
                continue;
            if (!LoptIsLoopLiveIn(canon) || !canon->sym->uses || step->kind != 7)
                continue;
            __int64 scale = step->value;
            if (scale != 1 && scale != 2 && scale != 4 && scale != 8)
                continue;
            base = LoptCalcRegionConstantValue(base, loop);
            if (base->kind != 3 && base->kind != 7 && IsSymLeaf(base) && base->sym->def) {
                Tuple *add = base->sym->def;
                if (add->opcode != 0x52c)
                    continue;
                Tuple *a = add->src;
                Tuple *b = a->next;
                if (!(IsValueLeaf(a) && b->kind == 7) && !(IsValueLeaf(b) && a->kind == 7))
                    continue;
            }
        } else {
            canReinit = 0;
        }

        Tuple *addUse = 0;
        Tuple *cmpUse = 0;
        unsigned char ok = 1;
        for (tagGOPTLIST *node = sym->uses; node && ok; node = node->next) {
            Tuple *use = node->item;
            if (use->cseState == 4)
                continue;
            if (use->opcode == 0x510 || use->opcode == 0x50d) {
                Tuple *src = use->src;
                if (IsSymLeaf(src) && src->sym == sym) {
                    if (addUse || (ivSym->flags3a & 1)) {
                        ok = 0;
                    } else {
                        Tuple *d = use->dst;
                        if (IsMemOperand(d) && d->dst && d->dst->sym == sym)
                            ok = 0;
                    }
                    addUse = use;
                    continue;
                }
            }
            if (use->opcode == 0x53d) {
                Tuple *src = use->src;
                if (LoptIsRegionConstant(src->next)) {
                    Tuple *value = LoptCalcRegionConstantValue(src->next, loop);
                    if (value->kind == 7 && rc->get_kind() == 7) {
                        Tuple *branch = Tuple::FindUse(use, 0);
                        unsigned char cc;
                        if (branch->kind == 0x11)
                            cc = branch->condition & 0x1f;
                        else
                            cc = branch->field_3c;
                        if (LoptCompareFoldable(use, value, rc, op, cc))
                            continue;
                    }
                    if (op == 0x52c && value->kind == 3 && rc->get_kind() == 3
                        && value->sym->field_c == rc->sym->field_c)
                        continue;
                }
                if (IsSymLeaf(src) && src->sym == sym) {
                    if (reinited && cmpUse) {
                        LoptRewriteUnfoldableCmp(use, candDst, node);
                    } else {
                        if (cmpUse || (ivSym->flags3a & 1))
                            ok = 0;
                        cmpUse = use;
                    }
                    continue;
                }
            }
            if (use->type.BaseType() == 6 || use->type.BaseType() == 7) {
                ok = 0;
                break;
            }
            LoptRewriteAddAsLEA(use, sym);
            for (Tuple *leaf = use->src; leaf; leaf = leaf->next) {
                if (IsSymLeaf(leaf) && leaf->sym == sym) {
                    if (leaf->operandFlags & 0x80) {
                        Tuple *found;
                        ok = LoptFoldIntoAddressMode(use, Tuple::FindMemRef(use, leaf, &found), leaf, op, iv, rc, 0)
                                 ? ok : 0;
                    } else {
                        ok = 0;
                    }
                }
            }
        }

        // a comparison that could not be folded is only kept if it directly follows the add
        if (cmpUse) {
            if (!addUse || cmpUse->prev != addUse || Tuple::CmpLeafs(addUse->src, cmpUse->src)) {
                if (!reinited) {
                    ok = 0;
                } else {
                    for (tagGOPTLIST *node = sym->uses; node; node = node->next) {
                        if (node->item == cmpUse) {
                            LoptRewriteUnfoldableCmp(cmpUse, candDst, node);
                            cmpUse = 0;
                            break;
                        }
                    }
                }
            }
        }

        if (!ok) {
            LoptUndoOplea(sym);
            continue;
        }

        Tuple *use;
        while ((use = GoptGetUse(sym)) != 0) {
            if (use->cseState == 4) {
                sym->list_5c = GoptListRemove(sym->list_5c, use->next);
                Tuple::Remove(use->next, 0);
                Tuple::Remove(use, 0);
                continue;
            }
            if (use->opcode == 0x510 || use->opcode == 0x50d) {
                Tuple *src = use->src;
                if (IsSymLeaf(src) && src->sym == sym) {
                    Tuple *sum = Tuple::MakeHshBinary(op, addUse->type, iv, rc, Tuple::InsertBefore, addUse);
                    Tuple::ReplaceSrc(addUse, src, sum->dst);
                    ivSym->uses = GoptListPush(ivSym->uses, sum);
                    LoptAddScratch(addUse);
                    continue;
                }
            }
            if (use->opcode == 0x53d) {
                Tuple *src = use->src;
                if (cmpUse == use) {
                    Tuple::ReplaceSrc(use, src, addUse->dst);
                    Tuple *sum = addUse->dst;
                    if (LoptIsInductionVariable(sum))
                        sum->sym->uses = GoptListPush(sum->sym->uses, use);
                    LoptAddScratch(use);
                } else {
                    Tuple *value = LoptCalcRegionConstantValue(src->next, loop);
                    Tuple *newIv = iv;
                    if (IsPointerType(use->type) != IsPointerType(iv->get_tupleType())) {
                        newIv = Tuple::Copy(iv, MEMPOOL_0);
                        newIv->type = TupleType((TyBaseType)use->type.BaseType(),
                                                (unsigned short)(iv->type.bits & 0xfff), TY_ALIGN_0);
                    }
                    LoptCompareFold(use, value, rc, op, newIv);
                }
                continue;
            }
            for (Tuple *leaf = use->src, *next; leaf; leaf = next) {
                next = leaf->next;
                if (IsSymLeaf(leaf) && leaf->sym == sym) {
                    Tuple *found;
                    LoptFoldIntoAddressMode(use, Tuple::FindMemRef(use, leaf, &found), leaf, op, iv, rc, 1);
                    LoptAddScratch(use);
                }
            }
        }

        // drop the candidate when the preheader does not read it
        {
            tagBLOCK *block = loop->preheader;
            Tuple *last = block->last;
            unsigned char unused = 1;
            for (Tuple *t = block->first->next; t != last && unused; t = t->next) {
                for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                    if (LoptIsInductionVariable(leaf) && leaf->sym == cand->dst->sym) {
                        unused = 0;
                        break;
                    }
                }
            }
            if (unused)
                SduRemoveNoEffect(cand, 1);
        }

        if (rc->kind == 2 && rc->sym
            && ((rc->sym->flags3a & 2) || SbvTestBit(tls_de1c, rc->sym->number)))
            LoptReInitRC(rc, loop);

        if (canReinit) {
            LoptAddCandidate(LoptReInitIV(iv, loop));
            reinited = 1;
        } else {
            reinited = 0;
        }
    }

    Tuple *instr;
    while ((instr = LoptGetScratch()) != 0) {
        Tuple::DetachInstrMemRefRegs(instr);
        switch (instr->opcode) {
        case 0x50d:
        case 0x510:
        case 0x511:
            if (IsMemOperand(instr->dst))
                RewriteMemOperand(instr, instr->dst);
            // fall through
        case 0x53d:
            if (!IsMemOperand(instr->src))
                break;
            // fall through
        case 0x512:
            RewriteMemOperand(instr, instr->src);
            break;
        case 0x51e:
            Tuple::ReplaceSrc(instr, instr->src, LoptGenAddressModeExpression(instr, instr->src));
            instr->opcode = MapOpcode(0x510);
            break;
        default:
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\globlopt.c", 13462);
        }
        Tuple::AttachInstrMemRefRegs(instr);
        GoptRehashLexicalHelper(instr, 0, 0, 0, 0);
    }

    LoptDeadStores(loop, 1);
    LoptCalcClear();
}
