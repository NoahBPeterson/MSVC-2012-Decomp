// Functions of globlopt.obj reconstructed from the disassembly of 17.00.61030.
// Layouts and helper declarations here are local to this file; the offsets are read off the original code.

struct tagLOOP;
struct tagFUNC;
struct _induct;
struct tagBLOCK;
struct tagGOPTLIST;
struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagGRAPHNODE;

enum TyBaseType { TY_BASE };
enum TyFEAlign { TY_ALIGN };

#pragma pack(push, 1)

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

enum tagMEMPOOL { MEMPOOL_HEAP };

struct tagSYM;
struct DepNode;

class Tuple {
public:
    void *vtable;                 // 0x00
    Tuple *next;                  // 0x04
    int opcode;                   // 0x08
    unsigned char kind;           // 0x0c
    unsigned char flags;          // 0x0d
    unsigned char field_e;        // 0x0e
    unsigned char condition;      // 0x0f
    TupleType type;               // 0x10
    int field_14;                 // 0x14
    Tuple *prev;                  // 0x18
    unsigned field_1c;            // 0x1c
    int field_20;                 // 0x20
    union {
        int field_24;             // 0x24
        tagSYM *sym;
        struct {
            unsigned char byte_24;    // 0x24
            unsigned char useKind;    // 0x25
            unsigned short field_26;  // 0x26
        };
    };
    union {
        __int64 constValue;       // 0x28
        struct {
            int field_28;         // 0x28
            int field_2c;         // 0x2c
        };
    };
    Tuple *src;                   // 0x30
    Tuple *dst;                   // 0x34
    static Tuple *__fastcall Copy(Tuple *t, tagMEMPOOL pool);
    static Tuple *__fastcall MakeSym(unsigned long op, TupleType type, tagSYM *sym);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall RemoveBranch(Tuple *branch);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindNextInstrBB(Tuple *t);
    static int __fastcall CmpLeafs(Tuple *a, Tuple *b);
    static Tuple *__fastcall ChangeLeafType(Tuple *t, TupleType type);
    static Tuple *__fastcall MakeTmpBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall RemoveSrc(Tuple *t, Tuple *src);
    static Tuple *__fastcall MakeUnary(unsigned long op, TupleType type, Tuple *a, Tuple *b,
                                         void (__fastcall *insert)(Tuple *, Tuple *), Tuple *c);
    static void __fastcall ChangeSDSUtoSDMU(Tuple *t);
    static void __fastcall MoveBefore(Tuple *where, Tuple *t);
};

// A node of a symbol's list of dependent induction variables.
struct DepNode {
    DepNode *next;                // 0x00
    void *field_4;                // 0x04
    tagSYM *sym;                  // 0x08
};

// What a symbol's field_1c points at: an opcode at +4.
struct HashEntry {
    void *field_0;                // 0x00
    unsigned long opcode;         // 0x04
};

struct tagGOPTLIST {
    void *field_0;                // 0x00
    tagGOPTLIST *field_4;         // 0x04
};

struct tagBV {
    int field_0;                  // 0x00
};

struct tagSYM {
    TupleType type;               // 0x00
    void *field_4;                // 0x04
    unsigned short field_8;       // 0x08
    unsigned char field_a;        // 0x0a
    unsigned char field_b;        // 0x0b
    void *field_c;                // 0x0c
    void *field_10;               // 0x10
    void *field_14;               // 0x14
    void *field_18;               // 0x18
    HashEntry *hash;              // 0x1c
    unsigned field_20;            // 0x20
    void *field_24;               // 0x24
    void *field_28;               // 0x28
    void *field_2c;               // 0x2c
    void *field_30;               // 0x30
    void *field_34;               // 0x34
    void *field_38;               // 0x38
    DepNode *induc;               // 0x3c
    unsigned char field_40[7];    // 0x40
    unsigned short field_47;      // 0x47
    unsigned char field_49[0x13]; // 0x49
    tagGOPTLIST *field_5c;         // 0x5c
    tagGOPTLIST *field_60;         // 0x60
};

struct tagLOOP {
    unsigned char field_0[0x10];   // 0x00
    void *field_10;               // 0x10
    tagBLOCK *field_14;           // 0x14 first block
    tagBLOCK *field_18;           // 0x18 last block
    unsigned char field_1c[0xc];   // 0x1c
    void *field_28;               // 0x28
    void *field_2c;               // 0x2c
    void *field_30;               // 0x30
};

struct tagFUNC {
    unsigned char field_0[8];      // 0x00
    tagGRAPH *field_8;            // 0x08
};

struct tagBLOCK {
    tagBLOCK *field_0;            // 0x00 next block
    unsigned char field_4[0x18];   // 0x04
    Tuple *field_1c;              // 0x1c first instruction
    Tuple *field_20;              // 0x20 last instruction
};
#pragma pack(pop)

extern __declspec(thread) int tls_index;
extern __declspec(thread) tagBV *tls_dd8c;
extern __declspec(thread) Tuple *tls_ddfc;
extern __declspec(thread) unsigned char tls_de50;
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) Tuple *tls_dde4;
extern __declspec(thread) Tuple *tls_dde8;

int __fastcall LoptIsDependentInduc(tagSYM *dep, tagSYM *sym);
unsigned long __fastcall LoptTranslateOpcode(unsigned long op);
Tuple *__fastcall LoptTupConstK(tagSYM *a, tagSYM *b);
int __fastcall LoptDerivationDepth(tagSYM *sym, tagSYM *same, int depth);
unsigned char __fastcall LoptRegionConstRequiresReg(Tuple *t);
unsigned char __fastcall LoptBoundOk(TupleType bound, unsigned long flags, Tuple *lhs, Tuple *rhs,
                                     tagLOOP *loop);
Tuple *__fastcall LoptCalcRegionConstantValue(Tuple *t, tagLOOP *loop);
Tuple *__fastcall LoptCalcBinary(Tuple *a, Tuple *b, unsigned long op);
_induct *__fastcall LoptGetInduc(tagSYM *sym, Tuple *t, unsigned long a, tagSYM *b);
Tuple *__fastcall LoptGetIVInitialValue(Tuple *t, tagLOOP *loop);
unsigned char __fastcall LoptIsRegionConstant(Tuple *t);
unsigned char __fastcall LoptIsLoopLiveOut(Tuple *t);
unsigned char __fastcall LoptIsInductionVariable(Tuple *t);
tagGRAPHEDGE *__fastcall GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b);
void __fastcall GrDeleteEdge(tagGRAPH *graph, tagGRAPHEDGE *edge);
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *item);
Tuple *__fastcall GoptGetUse(tagSYM *sym);
Tuple *__fastcall GoptGetDef(tagSYM *sym);
Tuple *__fastcall SduRemoveNoEffectDef(Tuple *t);
void __fastcall PogoTupCondToUncondBranch(Tuple *t, int a);
void __fastcall LoptCalcClear();
void __fastcall SduReplicatePureTree(tagSYM *sym, Tuple **a, Tuple **b);
void __fastcall DisamRemoveConvert(Tuple *t);
Tuple *__fastcall OptInstrExpr(Tuple *t);
int __fastcall LurIsUnrenamableIV(Tuple *t, tagLOOP *loop);
void __fastcall SymSetSyDef(tagSYM *sym, Tuple *t);
tagSYM *__fastcall SymMakeEquiv(tagSYM *a, TupleType type, unsigned long value, long b);
unsigned long __fastcall MapOpcode(unsigned long op);

// @ 0x1008b100 open 85% layout: the profile's cold piece holds the constant-type path that the build keeps in line, and the list-masking loops are restructured
Tuple *__fastcall DisamCalcBinary(Tuple *a, Tuple *b, unsigned long op, tagLOOP *loop)
{
    LoptCalcClear();
    TupleType type = a->type;
    Tuple *where = tls_dde8;
    Tuple *x = Tuple::Copy(a, MEMPOOL_HEAP);
    Tuple *y = Tuple::Copy(b, MEMPOOL_HEAP);
    Tuple::ChangeLeafType(y, type);
    Tuple *bin = Tuple::MakeTmpBinary(0x52d, type, x, y, Tuple::InsertBefore, where);
    Tuple *dst = bin->dst;
    Tuple *list;
    SduReplicatePureTree((tagSYM *)dst->sym, &list, &x);
    LoptCalcClear();
    for (Tuple *p = list; p; p = p->next)
        Tuple::InsertBefore(where, p);
    for (Tuple *p = list; p != x; p = p->next) {
        for (Tuple *s = p->src; s; s = s->next) {
            if (s->kind != 2)
                continue;
            if (((1 << s->kind) & 6) == 0 || ((tagSYM *)s->sym)->field_18 == 0) {
                if (LurIsUnrenamableIV(s, loop))
                    s->field_1c |= 0x100;
            }
        }
        Tuple *leaf = p->src;
        for (int pass = 0;; pass++) {
            for (; leaf; leaf = leaf->next) {
                if (leaf->kind == 7) {
                    Tuple::ChangeLeafType(leaf, type);
                } else if ((leaf->type.bits & 0x1f000) != 0x5000) {
                    leaf->type.bits ^= (leaf->type.bits ^ type.bits) & 0x1ffff;
                }
            }
            if (pass)
                break;
            leaf = p->dst;
        }
        if ((p->type.bits & 0x1f000) != 0x5000)
            p->type.bits ^= (p->type.bits ^ type.bits) & 0x1ffff;
    }
    Tuple *q = where->prev;
    tagSYM *qsym = (tagSYM *)q->dst->sym;
    if (((tagSYM *)qsym->field_c)->field_10 != 0)
        SymSetSyDef(qsym, 0);
    DisamRemoveConvert(tls_dde4);
    OptInstrExpr(q);
    Tuple *r = where->prev;
    if (r->opcode == 0x52d) {
        Tuple *s = r->src;
        if (s->kind == 7 && s->next->kind == 3) {
            tagSYM *isym = (tagSYM *)s->next->sym;
            __int64 v = *(int *)((char *)isym + 0x28);
            if (v >= s->constValue) {
                __int64 diff = v - s->constValue;
                if ((int)diff == diff) {
                    TupleType tmp;
                    tmp.Init((TyBaseType)6, 0, (TyFEAlign)(int)(diff >> 32));
                    tagSYM *eq = SymMakeEquiv((tagSYM *)isym->field_c, tmp, (unsigned long)diff, 0);
                    Tuple *src = r->src;
                    Tuple::RemoveSrc(r, src);
                    r->opcode = (int)MapOpcode(0x516);
                    src->sym = eq;
                }
            }
        }
    }
    for (Tuple *s = tls_dde4; s; s = s->next) {
        if (!(s->flags & 1))
            continue;
        for (Tuple *u = s->src; u; u = u->next) {
            if (u->kind == 2)
                u->field_1c &= ~0x100u;
        }
    }
    return where->prev;
}

struct tagSBVNEXTPOS {
    int field_0;
};

extern __declspec(thread) tagGOPTLIST *tls_ddc0;
extern __declspec(thread) tagGOPTLIST *tls_ddc4;
extern __declspec(thread) tagGOPTLIST *tls_ddc8;
extern __declspec(thread) tagGOPTLIST *tls_ddcc;
extern __declspec(thread) Tuple *tls_ddd0;
extern __declspec(thread) Tuple *tls_ddd4;
extern __declspec(thread) Tuple *tls_de54;
extern __declspec(thread) Tuple *tls_ddfc;
extern __declspec(thread) unsigned tls_dd88;

unsigned __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);
tagSYM *__fastcall SymKeyToSym(unsigned key);
void __fastcall LoptOptimizeLandingPadPhase1(tagLOOP *loop, tagFUNC *func);
unsigned char __fastcall GoptIsOnList(tagGOPTLIST *list, Tuple *t);
Tuple *__fastcall LoptConvertLoopCount(tagLOOP *loop, TupleType type, tagFUNC *fn);
tagGOPTLIST *__fastcall GoptListRemove(tagGOPTLIST *list, void *item);
void __fastcall GoptRemove(Tuple *t);
unsigned char __fastcall GoptInstrDominates(Tuple *a, Tuple *b);
void __fastcall LoptChangeLeafType(Tuple *t, TupleType type);
void __fastcall MoveBefore(Tuple *where, Tuple *t);

// @ 0x10157220 open 84% regalloc: the build spills fewer values (frame 0x24 against the original's 0x2c)
void __fastcall LoptHoistFinalValues(tagLOOP *loop, tagFUNC *func)
{
    unsigned char changed = 0;
    if (loop->field_28 == 0)
        return;
    tls_ddc0 = 0;
    tls_ddc4 = 0;
    tls_ddc8 = 0;
    tls_ddcc = 0;
    tls_ddd0 = (Tuple *)-1;
    tls_ddd4 = (Tuple *)-1;
    tls_de54 = (Tuple *)((void **)loop->field_10)[8];
    tagSBVNEXTPOS pos;
    unsigned key = SbvNextEx(tls_dd8c, &pos);
    if (key == -1)
        return;
    for (;;) {
        tagSYM *sym = SymKeyToSym(key);
        if (sym->field_5c) {
            if (*((void **)sym->field_5c) == 0) {
                tagGOPTLIST *list = sym->field_60;
                if (list) {
                    if (list->field_0 == 0) {
                        Tuple *a = (Tuple *)((tagGOPTLIST *)sym->field_5c)->field_4;
                        Tuple *b = (Tuple *)list->field_4;
                        if ((a->useKind == 4 && b->useKind == 4)
                            && (a->opcode == 0x52c && b->opcode == 0x510)) {
                            Tuple *live = (Tuple *)b->dst;
                            if (LoptIsLoopLiveOut(live)
                                && GoptInstrDominates(b, (Tuple *)loop->field_2c)
                                && tls_dd88 != key) {
                                Tuple *src = (Tuple *)a->src;
                                Tuple *leaf = src->next;
                                TupleType type = b->type;
                                LoptChangeLeafType(leaf, type);
                                Tuple *count = LoptConvertLoopCount(loop, type, func);
                                Tuple *sum = Tuple::MakeTmpBinary(0x52e, type, count, leaf,
                                                                  Tuple::InsertBefore, tls_de54);
                                Tuple *mul = Tuple::MakeTmpBinary(a->opcode, type, live, sum->dst,
                                                                  Tuple::InsertBefore, tls_de54);
                                Tuple *res = Tuple::MakeUnary(b->opcode, type, live, mul->dst,
                                                              Tuple::InsertBefore, tls_de54);
                                sym->field_5c = GoptListRemove(sym->field_5c, loop);
                                Tuple *t = res;
                                if (LoptIsInductionVariable((Tuple *)t->src)) {
                                    tagSYM *isym = (tagSYM *)((Tuple *)t->src)->sym;
                                    isym->field_60 = GoptListRemove(isym->field_60, t);
                                }
                                Tuple *u = (Tuple *)t->src;
                                if ((1 << u->kind) & 6) {
                                    if (u->sym->field_18 != 0)
                                        Tuple::ChangeSDSUtoSDMU((Tuple *)u->sym->field_18);
                                }
                                GoptRemove(t);
                                ((Tuple *)t)->useKind = 0;
                                Tuple::MoveBefore(tls_de54, t);
                            }
                        }
                    } else {
                        Tuple *item = (Tuple *)list->field_0;
                        if (item && *((void **)item) == 0
                            && GoptIsOnList(list, (Tuple *)loop->field_2c)) {
                            Tuple *iv = (Tuple *)list->field_4;
                            Tuple *dv = (Tuple *)((tagGOPTLIST *)sym->field_5c)->field_4;
                            if (iv == (Tuple *)loop->field_2c)
                                iv = item->next;
                            if ((iv->useKind == 4 && dv->useKind == 4)
                                && (iv->opcode == 0x52c && dv->opcode == 0x510)) {
                                Tuple *live = (Tuple *)dv->dst;
                                if (LoptIsLoopLiveOut(live)
                                    && GoptInstrDominates(dv, (Tuple *)loop->field_2c)) {
                                    Tuple *src = (Tuple *)iv->src;
                                    Tuple *leaf = src->next;
                                    TupleType type = dv->type;
                                    LoptChangeLeafType(leaf, type);
                                    Tuple *count = LoptConvertLoopCount(loop, type, func);
                                    Tuple *sum = Tuple::MakeTmpBinary(0x52e, type, count, leaf,
                                                                      Tuple::InsertBefore, tls_de54);
                                    Tuple *mul = Tuple::MakeTmpBinary(iv->opcode, type, live, sum->dst,
                                                                      Tuple::InsertBefore, tls_de54);
                                    Tuple *res = Tuple::MakeUnary(dv->opcode, type, live, mul->dst,
                                                                  Tuple::InsertBefore, tls_de54);
                                    changed = 1;
                                    tls_ddfc = res;
                                }
                            }
                        }
                    }
                }
            }
        }
        key = SbvNextEx(0, &pos);
        if (key == -1)
            break;
    }
    if (changed)
        LoptOptimizeLandingPadPhase1(loop, func);
}
