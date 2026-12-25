// RdrFinalCleanup: final reader pass over a function's tuple list, fixing up
// types, symbols, volatile accesses, managed static side effects, copy-init
// propagation, and reader intrinsics before optimization.
// build: /O2
// @ 0x100debc0 open 83% complete hot+cold body (5237B vs 4485B+1865B, 83/87 calls matched, 0 extra); remaining: cold split/jtbl, Remove/CanEnreg tail-merging, unlinked reloc penalty in closeness

enum TyBaseType {
    TYPE_INT = 1,
    TYPE_UINT = 2,
};

enum TyFEAlign {
    ALIGN_DEFAULT = 0,
};

class TupleType {
public:
    union {
        unsigned bits;
        struct {
            unsigned size : 12;
            unsigned base : 5;
        };
    };

    TupleType() : bits(0) {}
    TupleType(const TupleType &other) : bits(other.bits) {}
    TupleType(TyBaseType b, unsigned short sz, TyFEAlign align) { Init(b, sz, align); }

    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
    int CanEnreg() const;
    int IsCompatibleWith(TupleType other) const;
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);

private:
    void Init(TyBaseType b, unsigned short sz, TyFEAlign align);
};

struct tagMOD;
struct tagCORSIG;
struct tagSYMBOL;
struct tagFUNCINFO;
struct tagCALLGRAPHNODE;
struct tagSYM;
class Tuple;

struct tagSYMBOL_BITS3B {
    unsigned pad : 10;
    unsigned bit10 : 1;
    unsigned pad2 : 4;
    unsigned bit15 : 1;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    tagMOD *mod;                        // +0x08
    char field_c[0x14];
    unsigned flags_20;                  // +0x20
    char field_24[4];
    unsigned hash;                      // +0x28
    char field_2c[8];
    unsigned char kind;                 // +0x34
    unsigned char kind_35;              // +0x35
    char field_36[5];
    tagSYMBOL_BITS3B flags_3b;          // +0x3b
    char field_3f[0xe];
    unsigned token;                     // +0x4d
    char field_51[4];
    union {
        tagCORSIG *typeSig;             // +0x55
        struct {
            char pad_55[3];
            tagFUNCINFO *info;          // +0x58
        };
    };
};
#pragma pack(pop)

struct tagSYMBOL_LABEL {
    char field_0[0x10];
    void *annots;                       // +0x10
    char field_14[0x21];
    unsigned char kind_35;              // +0x35
};

struct tagFUNCINFO {
    char field_0[4];
    tagSYMBOL *sym;                     // +0x04
    char field_8[0x82];
    unsigned char flags_8a;             // +0x8a
};

struct tagSYMBASE {
    char field_0[4];
    tagSYMBOL *feSym;                   // +0x04
    char field_8[8];
    int field_10;                       // +0x10
};

struct tagSYM {
    TupleType type;                     // +0x00
    tagSYMBOL *feSym;                   // +0x04
    unsigned char kind_8;               // +0x08
    unsigned char flags_9;              // +0x09
    unsigned char flags_a;              // +0x0a
    unsigned char flags_b;              // +0x0b
    tagSYMBASE *parent;                 // +0x0c
    char field_10[8];
    Tuple *definition;                  // +0x18
    char field_1c[8];
    int size;                           // +0x24
    int offset;                         // +0x28
    char field_2c[4];
    unsigned char align;                // +0x30
    char field_31[7];
    unsigned char flags_38;             // +0x38
    char field_39[0x64 - 0x39];
};

struct tagSYMPOOL {
    tagSYMPOOL *next;                   // +0x00
    tagSYM *end;                        // +0x04
    int field_8;                        // +0x08
    tagSYM syms[1];                     // +0x0c
};

struct tagBESYMTAB {
    char field_0[0x10];
    tagSYMPOOL *pools;                  // +0x10
};

struct tagHASHENTRY {
    tagHASHENTRY *next;                 // +0x00
    tagSYMBOL *key;                     // +0x04
    int field_8;                        // +0x08
    unsigned char flags_c;              // +0x0c
};

struct tagANNOTNODE {
    tagANNOTNODE *next;                 // +0x00
    tagSYM *sym;                        // +0x04
};

struct ModuleOptions {
    char field_0[0x398];
    unsigned char flags_398;            // +0x398
};

struct tagFUNC {
    tagSYMBOL *symbol;                  // +0x00
    char field_4[0x44];
    int firstLine;                      // +0x48
    char field_4c[0x98];
    unsigned flags_e4;                  // +0xe4
    unsigned flags_e8;                  // +0xe8
};

class Tuple {
public:
    void *vtable;                       // +0x00
    Tuple *next;                        // +0x04
    unsigned long opcode;               // +0x08
    unsigned char kind;                 // +0x0c
    unsigned char flags;                // +0x0d
    unsigned char field_e;              // +0x0e
    unsigned char condition;            // +0x0f
    TupleType type;                     // +0x10
    int field_14;                       // +0x14
    Tuple *prev;                        // +0x18
    unsigned operandFlags;              // +0x1c
    unsigned short line;                // +0x20
    unsigned short field_22;            // +0x22
    union {
        tagSYM *sym;                    // +0x24
        tagSYMBOL *feSym;
    };
    union {
        int field_28;                   // +0x28
        tagSYMBOL *pragmaSym;
        __int64 ival;                   // +0x28..0x2f
        struct {
            int field_28_pad;
            Tuple *parameters;          // +0x2c (for kind 0x17)
        };
    };
    Tuple *src;                         // +0x30
    Tuple *dst;                         // +0x34
    int field_38;                       // +0x38
    union {
        Tuple *inlineList;              // +0x3c
        Tuple **inlineListPtr;
    };
    char field_40[2];
    unsigned char field_42;             // +0x42
    char field_43[5];
    unsigned short intrinNum;           // +0x48

    unsigned char get_kind();

    static void __fastcall RemoveBranch(Tuple *t);
    static void __fastcall FreeList(Tuple *t);
    static void __fastcall Free(Tuple *t);
    static void __fastcall Unlink(Tuple *t);
    static void __fastcall Remove(Tuple *t, int how);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static void __fastcall InsertAfter(Tuple *where, Tuple *t);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *__fastcall FindUse(Tuple *t, Tuple **out);
    static Tuple *__fastcall FindPrevOpcodeBB(Tuple *t, unsigned long opcode);
    static Tuple *__fastcall MakePragma(unsigned long opcode);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
    static Tuple *__fastcall MakeIntConst(TupleType type, __int64 value);
    static __int64 __fastcall FixIval(__int64 value, TupleType type);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                          void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpMbUnary(unsigned long opcode, TupleType type, Tuple *src, Tuple *aux,
                                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeTmpIntrinsic(unsigned long opcode, TupleType type,
                                              Tuple *a, Tuple *b, Tuple *c, Tuple *d,
                                              unsigned short intrin,
                                              void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *__fastcall MakeIntrinsic(unsigned long opcode, TupleType type,
                                           Tuple *a, Tuple *b, Tuple *c, Tuple *d, Tuple *e,
                                           unsigned short intrin,
                                           void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct ReaderState {
    char field_0[0x6e4];
    int field_6e4;                      // +0x6e4
    char field_6e8[0x848 - 0x6e8];
    ModuleOptions *options;             // +0x848
    int field_84c;                      // +0x84c
    tagHASHENTRY *table_850[0x400];     // +0x850..0x1850
    char field_1850[0xdca8 - 0x1850];
    int absLine;                        // +0xdca8
    char field_dcac[8];
    int tupleLine;                      // +0xdcb4
    char field_dcb8[0xdce8 - 0xdcb8];
    unsigned char field_dce8;           // +0xdce8
    char field_dce9[3];
    int field_dcec;                     // +0xdcec
    char field_dcf0[8];
    int field_dcf8;                     // +0xdcf8
    char field_dcfc[0x10774 - 0xdcfc];
    int field_10774;                    // +0x10774
    char field_10778[0x108d0 - 0x10778];
    int maxAlign;                       // +0x108d0 (thread offset 0x108d8)
    char field_108d4[0x1152c - 0x108d4];
    tagBESYMTAB *symtab;                // +0x1152c
    char field_11530[0x123ec - 0x11530];
    int managed;                        // +0x123ec
    char field_123f0[0x12410 - 0x123f0];
    int unsupportedIntrinsics;          // +0x12410
};

struct ThreadState {
    char field_0[8];
    ReaderState state;
};

__declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

extern TupleType g_103ea4b8;
extern TupleType g_103ea4bc;
extern TupleType g_103e8184, g_103e8188, g_103e818c;
extern TupleType g_103f3884, g_103f3888, g_103f388c;

unsigned char __fastcall MarkDerefed(Tuple *t, int *flag);
int __fastcall SduWalkTree2(Tuple *t, unsigned char (__fastcall *visit)(Tuple *, int *), int *flag);
Tuple *__fastcall SduMoveExpr(Tuple *t);
Tuple *__fastcall SduRemoveNoEffectDef(Tuple *t);
void __fastcall SduRemoveTree(Tuple *t);
void __fastcall MdmTransformArgs(tagFUNC *func, Tuple *call);
void __fastcall MdmAdjustTlsArrayBaseSafety(Tuple *t, int safe);
bool __fastcall CompilingDynamicInitializer();
Tuple *__fastcall GoptFindCopyInitValue(tagFUNC *func, tagSYM *sym, TupleType type, int flag);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long, long);
void __fastcall SymSetAddrTaken(tagSYM *sym);
Tuple *__fastcall RdrAddVolatileAssignment(Tuple *t, Tuple *op, int isSrc);
Tuple *__fastcall RdrConstStrcmpIntrinsic(tagFUNC *func, Tuple *call, unsigned width);
Tuple *__fastcall RdrConstMemcmpIntrinsic(tagFUNC *func, Tuple *call);
int __fastcall RdrIsVolatileAssignToken(Tuple *t);
void __fastcall RdrUnlinkAndFreeArgsOf_IV_ANNOTATION(Tuple *t);
void __fastcall MscUnlinkAndFreeArgs(Tuple *t);
int __fastcall WvmIsStaticWithSideEffects(tagMOD *mod, unsigned token);
int __fastcall WvmGetUnsupportedIntrinsicFromMSIL(Tuple *t);
tagCORSIG *__fastcall WvmGetTypeSigCallSrc(Tuple *t);
tagSYMBOL *__fastcall PogoOptCodesegIntrinsicSegName(Tuple *t);
tagSYMBOL *__fastcall funcnewlabel(tagFUNC *func);
char *__fastcall getmem(unsigned pool, unsigned bytes);
unsigned short *__fastcall und_namew(tagSYMBOL *sym, int);
void __cdecl warning(unsigned, unsigned, ...);

static __forceinline ReaderState *State()
{
    ReaderState *s = &tls_0.state;
    __assume(s != 0);
    return s;
}

static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int HasDef(Tuple *t)
{
    return IsSymOrReg(t) && t->sym->definition;
}

static __forceinline bool IsSimd16BaseAndSize(TupleType ty)
{
    unsigned base = ty.BaseType();
    if (base == 0xc && ty.Size() <= 0x10)
        return true;
    if (base == 0xd && ty.Size() <= 0x10)
        return true;
    if (base == 0xe && ty.Size() <= 0x10)
        return true;
    return false;
}

static __forceinline bool IsVec16Type(TupleType ty)
{
    if (TupleType::EquivType(ty, g_103f3884) ||
        TupleType::EquivType(ty, g_103f3888) ||
        TupleType::EquivType(ty, g_103f388c))
        return true;
    return IsSimd16BaseAndSize(ty);
}

static __forceinline bool IsVec32Type(TupleType ty)
{
    return ty.bits == g_103e8184.bits ||
           ty.bits == g_103e8188.bits ||
           ty.bits == g_103e818c.bits;
}

static __forceinline bool SymsOverlap(tagSYM *a, tagSYM *b)
{
    if (a == b)
        return true;
    if (a->parent != b->parent)
        return false;
    return a->offset < b->offset + b->size && b->offset < a->offset + a->size;
}

static __forceinline void UpdateMaxAlign(ReaderState *state, tagSYM *sym)
{
    if (!(sym->flags_b & 0x10))
        return;
    unsigned char k = sym->kind_8;
    if (k == 4 || k == 3 || k == 5 || k == 6) {
        unsigned __int64 align = 1ULL << (sym->align - 1);
        state->maxAlign = ((unsigned __int64)state->maxAlign > align) ? state->maxAlign : (int)align;
    }
}

static __forceinline bool IsPureNoThrowCall(ReaderState *state, Tuple *call)
{
    if (!CGnodes.value || state->field_dcf8)
        return false;
    Tuple *callee = call->src;
    tagSYMBOL *sym = 0;
    if (callee->kind == 4) {
        sym = callee->feSym;
    } else if ((1 << callee->kind) & 0x1e) {
        tagSYMBOL *indirect = callee->sym->parent->feSym;
        if (!indirect || !indirect->flags_3b.bit10)
            return false;
        sym = indirect;
    } else {
        return false;
    }
    if (!sym || sym->kind != 4 || !sym->flags_3b.bit15)
        return false;
    tagFUNCINFO *info = sym->info;
    if (state->field_dcf8)
        return false;
    if (state && state->field_6e4 && !CompilingDynamicInitializer()) {
        tagSYMBOL *key = info->sym;
        tagHASHENTRY *entry = state->table_850[key->hash & 0x3ff];
        while (entry && entry->key != key)
            entry = entry->next;
        if (!entry || !((entry->flags_c >> 1) & 1))
            return false;
    }
    return (info->flags_8a >> 7) != 0;
}

static __forceinline Tuple *WrapStaticSideEffectValue(Tuple *instr, Tuple *val, TupleType type)
{
    unsigned base = type.BaseType();
    if (base == 6 || base == 7) {
        Tuple *sz = Tuple::MakeIntConst(g_103ea4bc, type.Size());
        return Tuple::MakeTmpMbUnary(0x524, type, val, sz, Tuple::InsertBefore, instr);
    }
    return Tuple::MakeTmpUnary(0x50d, type, val, Tuple::InsertBefore, instr);
}

static __forceinline bool TypesEquivForSym(ReaderState *state, TupleType symType, TupleType opType)
{
    unsigned sb = symType.BaseType();
    unsigned ob = opType.BaseType();
    if ((1 << sb) & 0x1e) {
        if ((1 << ob) & 0x1e)
            return symType.Size() == opType.Size();
        if (!state->managed && (ob == 6 || ob == 7) && opType.CanEnreg())
            return symType.Size() == opType.Size();
        return false;
    }
    if (sb == 6 || sb == 7) {
        if (ob == 6 || ob == 7)
            return symType.Size() == opType.Size();
        if (((1 << ob) & 0x1e) && !state->managed && symType.CanEnreg())
            return symType.Size() == opType.Size();
        return false;
    }
    return IsVec16Type(symType) && IsVec16Type(opType);
}

static __forceinline void ClearOrSetFlag20(tagSYM *sym)
{
    if (sym->flags_38 & 1)
        sym->flags_b &= ~0x20;
    else
        sym->flags_b |= 0x20;
}

void __fastcall RdrFinalCleanup(tagFUNC *func, Tuple *t, int *pFlag, int depth)
{
    int isNested = depth > 0;
    int movePending = 0;
    int defUseBalance = 0;

    while (t) {
        Tuple *next = t->next;
        if (t->flags & 1) {
            ReaderState *state = State();
            state->tupleLine = t->line;
            if (t->line)
                state->absLine = func->firstLine + t->line;
            TupleType defaultType;
            defaultType.bits = 0x1004;

            if (!state->managed) {
                for (Tuple *src = t->src; src; src = src->next) {
                    if (HasDef(src))
                        defUseBalance--;
                }
                int hasDefDst = 0;
                for (Tuple *dst = t->dst; dst; dst = dst->next) {
                    if (HasDef(dst)) {
                        defUseBalance++;
                        hasDefDst = 1;
                    }
                }
                if (!hasDefDst) {
                    if (movePending) {
                        Tuple *expr = t;
                        if (t->kind == 0x11) {
                            Tuple *s2 = t->src->next;
                            expr = (s2 && HasDef(s2)) ? s2->sym->definition : 0;
                        }
                        if (expr)
                            SduMoveExpr(expr);
                        if (!defUseBalance)
                            movePending = 0;
                    } else if (defUseBalance > 0) {
                        movePending = 1;
                    }
                }
            }

            if (t->type.BaseType() == 5 || (t->kind == 0x0e && !IsPureNoThrowCall(state, t)))
                *pFlag = 0;

            switch (t->opcode) {
            case 0x53d:
                defaultType.bits = 0x2004;
                break;
            case 0x545:
                if (!state->managed)
                    MdmTransformArgs(func, t);
                break;
            case 0x54e:
                if (isNested) {
                    next = t->next;
                    Tuple::FreeList(t->inlineList);
                    t->inlineList = 0;
                    Tuple::Unlink(t);
                    Tuple::Free(t);
                    t = 0;
                }
                if (next) {
                    if (next->opcode == 0x546 && t->prev->opcode == 0x53d) {
                        SduRemoveNoEffectDef(t->prev->dst);
                        Tuple::RemoveBranch(next);
                        next = t->next;
                    } else if (next->kind == 0x0f && t->prev->kind == 0x0e &&
                               t->prev->dst && HasDef(t->prev->dst)) {
                        SduRemoveNoEffectDef(t->prev->dst);
                        Tuple::Remove(next, 0);
                        next = t->next;
                    }
                }
                break;
            case 0x555:
            case 0x58d:
                RdrFinalCleanup(func, t->inlineList, pFlag, depth + 1);
                break;
            case 0x579:
                RdrFinalCleanup(func, *t->inlineListPtr, pFlag, depth + 1);
                break;
            case 0x57e: {
                Tuple *prev = Tuple::FindPrevOpcodeBB(t, 0x598);
                if (prev) {
                    Tuple::Unlink(prev);
                    Tuple::InsertAfter(t, prev);
                }
                break;
            }
            }

            if (t) {
                unsigned base = t->type.BaseType();
                if (base == 4)
                    defaultType = TupleType(TYPE_UINT, 4, ALIGN_DEFAULT);
                if (base == 3 || base == 4) {
                    unsigned sz = t->type.Size();
                    t->type.size = sz;
                    t->type.base = defaultType.BaseType();
                } else if (base == 5 && !isNested)
                    state->field_dce8 = 1;

                bool handledIntrinsic = false;
                for (int pass = 0; pass < 2; pass++) {
                    for (Tuple *op = pass == 0 ? t->src : t->dst; op; ) {
                        Tuple *nextOp = op->next;
                        unsigned opBase = op->type.BaseType();
                        if (opBase == 3 || opBase == 4) {
                            unsigned char tk = t->get_kind();
                            TupleType targetType = defaultType;
                            if ((tk == 0x0e || tk == 0x12 || t->opcode == 0x514) && op != t->dst)
                                targetType.bits = 0x1004;
                            if (opBase == 4) {
                                targetType = TupleType(TYPE_UINT, defaultType.Size(), ALIGN_DEFAULT);
                                if (op->kind == 7) {
                                    TupleType fixTy(TYPE_UINT, op->type.Size(), ALIGN_DEFAULT);
                                    op->ival = Tuple::FixIval(op->ival, fixTy);
                                }
                            }
                            tagSYM *needEquiv = 0;
                            if (op->operandFlags & 0x80) {
                                if (op->type.BaseType() == 4) {
                                    op->type = TupleType(TYPE_UINT, op->type.Size(), ALIGN_DEFAULT);
                                } else {
                                    unsigned sz = op->type.Size();
                                    op->type.size = sz;
                                    op->type.base = TYPE_INT;
                                }
                                if (IsSymOrReg(op)) {
                                    tagSYM *sym = op->sym;
                                    sym->flags_a |= 8;
                                    Tuple *def = sym->definition;
                                    if (def && (def->flags & 1)) {
                                        int flag = 0;
                                        if (!MarkDerefed(def, &flag)) {
                                            for (Tuple *s = def->src; s; s = s->next) {
                                                if (HasDef(s) && SduWalkTree2(s->sym->definition, MarkDerefed, &flag))
                                                    break;
                                            }
                                        }
                                    }
                                    unsigned sb = sym->type.BaseType();
                                    if (sb == 3 || sb == 4) {
                                        sym->type = op->type;
                                        ClearOrSetFlag20(sym);
                                    } else if (!sym->type.IsCompatibleWith(op->type)) {
                                        needEquiv = sym;
                                    }
                                }
                            } else if (op->type.bits == g_103ea4b8.bits && op->kind == 7) {
                                op->type.size = targetType.size;
                                op->type.base = targetType.base;
                            } else {
                                unsigned sz = op->type.Size();
                                op->type.size = sz;
                                op->type.base = targetType.BaseType();
                                if (IsSymOrReg(op)) {
                                    tagSYM *sym = op->sym;
                                    sym->flags_a |= 8;
                                    Tuple *def = sym->definition;
                                    if (def && (def->flags & 1)) {
                                        for (Tuple *s = def->src; s; s = s->next) {
                                            if (s->kind == 2)
                                                s->sym->flags_a |= 8;
                                        }
                                        int flag = 0;
                                        for (Tuple *s = def->src; s; s = s->next) {
                                            if (HasDef(s) && SduWalkTree2(s->sym->definition, MarkDerefed, &flag))
                                                break;
                                        }
                                    }
                                    unsigned sb = sym->type.BaseType();
                                    if (sb == 3 || sb == 4) {
                                        sym->type = op->type;
                                        ClearOrSetFlag20(sym);
                                    } else if (sym->type.bits != op->type.bits) {
                                        if (!TypesEquivForSym(state, sym->type, op->type))
                                            needEquiv = sym;
                                    }
                                }
                            }
                            if (needEquiv)
                                op->sym = SymMakeEquiv(needEquiv, op->type, 0, 0);
                            if (op->kind == 6) {
                                if ((op->flags & 0x80) || !op->src || !(op->src->operandFlags & 0x40000))
                                    op->field_28 = 1;
                            }
                        } else if (opBase == 5) {
                            func->flags_e4 |= 0x80;
                            if (op->kind == 6 && (!op->src || !(op->src->operandFlags & 0x40000)))
                                op->field_28 = 2;
                        } else if (IsSimd16BaseAndSize(op->type)) {
                            func->flags_e8 |= 0x10;
                        } else if (IsVec32Type(op->type)) {
                            func->flags_e8 |= 0x20;
                        }

                        if (op->kind == 2 || op->kind == 3)
                            UpdateMaxAlign(state, op->sym);

                        if (state->field_dcec && pass == 0 && !isNested && !FWvmSafe.value &&
                            op->kind == 2 && !(op->operandFlags & 0x100) && (op->sym->flags_b & 0x80)) {
                            Tuple *val = GoptFindCopyInitValue(func, op->sym, op->type, 1);
                            if (val) {
                                if (val->kind == 4 && PogoMasterFlag.value) {
                                    Tuple::Free(val);
                                } else {
                                    if (op->operandFlags & 0x80)
                                        val = Tuple::MakeTmpUnary(0x510, op->type, val, Tuple::InsertBefore, t)->dst;
                                    if (!op->type.IsCompatibleWith(val->type))
                                        val = Tuple::MakeTmpUnary(0x514, op->type, val, Tuple::InsertBefore, t)->dst;
                                    Tuple::ReplaceSrc(t, op, val);
                                }
                            }
                        }

                        op = nextOp;
                    }
                }

                if (t->opcode == 0x553) {
                    unsigned intrin = t->intrinNum;
                    if (intrin == 0x222) {
                        tagANNOTNODE *head = 0;
                        tagANNOTNODE *tail = 0;
                        int sawDef = 0;
                        for (Tuple *src = t->src; src; src = src->next) {
                            Tuple *arg = src->sym->definition->src;
                            if (HasDef(arg)) {
                                sawDef = 1;
                                arg = arg->sym->definition->src;
                            }
                            tagANNOTNODE *node = (tagANNOTNODE *)getmem(0, 8);
                            node->sym = arg->sym;
                            if (!head)
                                head = node;
                            else
                                tail->next = node;
                            tail = node;
                        }
                        tagSYMBOL_LABEL *lbl = (tagSYMBOL_LABEL *)funcnewlabel(func);
                        lbl->kind_35 = 0x5a;
                        lbl->annots = head;
                        Tuple::InsertBefore(t, Tuple::MakeLabel((tagSYMBOL *)lbl));
                        if (sawDef)
                            RdrUnlinkAndFreeArgsOf_IV_ANNOTATION(t);
                        else
                            MscUnlinkAndFreeArgs(t);
                        Tuple::Remove(t, 0);
                        handledIntrinsic = true;
                    } else if (intrin > 0x65a && intrin <= 0x65c) {
                        Tuple::Remove(t, 0);
                        handledIntrinsic = true;
                    } else if (intrin == 0x921) {
                        if (PogoMasterFlag.value == 2 && !NoCodeGenPass.value && state->field_dcec && !FWvmSafe.value) {
                            tagSYMBOL *seg = PogoOptCodesegIntrinsicSegName(t);
                            if (seg) {
                                Tuple *p = Tuple::MakePragma(0x5a0);
                                p->pragmaSym = seg;
                                p->line = t->line;
                                Tuple::InsertBefore(t, p);
                                state->field_10774 = 1;
                            } else {
                                warning(1, 0x3c6, und_namew(func->symbol, 0));
                            }
                        }
                        SduRemoveTree(t);
                        handledIntrinsic = true;
                    } else if (intrin == 0xb9f) {
                        MdmAdjustTlsArrayBaseSafety(t, !((func->flags_e4 >> 8) & 1));
                        handledIntrinsic = true;
                    }
                }

                if (!handledIntrinsic) {
                    if (t->opcode == 0x553 && state->field_dcec && !FWvmSafe.value &&
                        !state->managed && !PogoMasterFlag.value) {
                        switch (t->intrinNum) {
                        case 0xa5:
                            t = RdrConstStrcmpIntrinsic(func, t, 1);
                            break;
                        case 0xaa:
                            t = RdrConstMemcmpIntrinsic(func, t);
                            break;
                        case 0x34d:
                            t = RdrConstStrcmpIntrinsic(func, t, 2);
                            break;
                        }
                    }

                    if (state->options->flags_398 & 2) {
                        if (t->opcode == 0x553) {
                            int f = WvmGetUnsupportedIntrinsicFromMSIL(t);
                            if (f)
                                state->unsupportedIntrinsics |= f;
                        } else if (t->kind == 0x0e && t->dst) {
                            tagSYMBOL *fe = t->dst->sym->feSym;
                            if (fe && !(fe->flags_20 & 0x2000000)) {
                                fe->typeSig = WvmGetTypeSigCallSrc(t);
                                fe->flags_20 |= 0x2000000;
                            }
                        }
                    }

                    for (Tuple *src = t->src; src; src = src->next) {
                        if (src->kind == 3 && t->opcode != 0x53d) {
                            tagSYM *s = src->sym;
                            if (s->parent->field_10)
                                SymSetAddrTaken(s);
                            else
                                s->flags_9 |= 2;
                        }
                    }

                    bool replacedBySideEffect = false;
                    for (Tuple *dst = t->dst; dst; dst = dst->next) {
                        if (state->managed && dst->kind == 2 && dst->sym->parent->feSym) {
                            tagSYMBOL *fe = dst->sym->feSym;
                            if (fe && fe->kind == 1 && (fe->flags_20 & 0x200000) &&
                                WvmIsStaticWithSideEffects(fe->mod, fe->token)) {
                                TupleType ty = dst->type;
                                unsigned base2 = ty.BaseType();
                                Tuple *lhs, *rhs;
                                if (base2 == 6 || base2 == 7) {
                                    Tuple *sz = Tuple::MakeIntConst(g_103ea4bc, ty.Size());
                                    sz->operandFlags |= 0x40;
                                    lhs = Tuple::MakeTmpMbUnary(0x524, ty, dst, sz, Tuple::InsertBefore, t);
                                    sz->operandFlags &= ~0x40;
                                    rhs = Tuple::MakeTmpMbUnary(0x524, ty, t->src, sz, Tuple::InsertBefore, t);
                                } else {
                                    lhs = Tuple::MakeTmpUnary(0x50d, ty, dst, Tuple::InsertBefore, t);
                                    rhs = Tuple::MakeTmpUnary(0x50d, ty, t->src, Tuple::InsertBefore, t);
                                }
                                Tuple::MakeIntrinsic(0x553, ty, lhs->dst, rhs->dst, 0, 0, 0, 0xbb4,
                                                     Tuple::InsertBefore, t);
                                Tuple::Remove(t, 0);
                                replacedBySideEffect = true;
                                break;
                            }
                        }
                        if ((dst->kind == 2 || dst->kind == 5 || dst->kind == 6) && (dst->operandFlags & 0x100))
                            dst = RdrAddVolatileAssignment(t, dst, 0);
                    }

                    if (!replacedBySideEffect) {
                        int checkSrcVol = 1;
                        if (t->opcode == 0x50d || t->opcode == 0x524) {
                            tagSYM *dstSym = t->dst->sym;
                            for (Tuple *cur = t->next; cur; cur = cur->next) {
                                bool found = false;
                                if (cur->flags & 1) {
                                    for (Tuple *s = cur->src; s; s = s->next) {
                                        if (IsSymOrReg(s) && SymsOverlap(s->sym, dstSym)) {
                                            if (s->sym == dstSym) {
                                                if (cur->kind == 0x12 && cur->intrinNum >= 0xba5 && cur->intrinNum <= 0xba6)
                                                    checkSrcVol = 0;
                                                found = true;
                                            }
                                            break;
                                        }
                                    }
                                    if (found)
                                        break;
                                } else if (((1 << cur->kind) & 0xffe) && IsSymOrReg(cur) &&
                                           SymsOverlap(cur->sym, dstSym)) {
                                    break;
                                }
                            }
                        }

                        for (Tuple *src = t->src; src; src = src->next) {
                            if (checkSrcVol && state->managed && (src->kind == 2 || src->kind == 3)) {
                                if (src->kind != 2 || src->sym->parent->feSym) {
                                    tagSYMBOL *fe = src->sym->feSym;
                                    if (fe && fe->kind == 1 && (fe->flags_20 & 0x200000) &&
                                        WvmIsStaticWithSideEffects(fe->mod, fe->token)) {
                                        TupleType ty = src->type;
                                        Tuple *tmp = WrapStaticSideEffectValue(t, src, ty);
                                        Tuple *intr = Tuple::MakeTmpIntrinsic(0x553, ty, tmp->dst, 0, 0, 0,
                                                                              0xbb3, Tuple::InsertBefore, t);
                                        src = Tuple::ReplaceSrc(t, src, intr->dst);
                                    }
                                }
                            }
                            if ((src->kind == 2 || src->kind == 5 || src->kind == 6) && (src->operandFlags & 0x100))
                                src = RdrAddVolatileAssignment(t, src, 1);
                        }

                        if (state->managed && RdrIsVolatileAssignToken(t)) {
                            Tuple *s = t->src;
                            s->operandFlags &= ~0x100;
                            Tuple *use = Tuple::FindUse(t, 0);
                            Tuple::ReplaceSrc(use, use->src, s);
                            Tuple::Remove(t, 0);
                            Tuple::FindUse(use, 0)->field_42 = 1;
                        }
                    }
                }
            }
        } else if (t->kind == 0x17) {
            ReaderState *state = State();
            for (Tuple *p = t->parameters; p; p = p->next) {
                unsigned base = p->type.BaseType();
                if (base == 3 || base == 4) {
                    tagSYM *sym = p->sym;
                    ClearOrSetFlag20(sym);
                    sym->flags_a |= 8;
                    if (base == 4)
                        p->type = TupleType(TYPE_UINT, p->type.Size(), ALIGN_DEFAULT);
                    else
                        p->type.base = TYPE_INT;
                } else if (IsSimd16BaseAndSize(p->type)) {
                    func->flags_e8 |= 0x10;
                } else if (IsVec32Type(p->type)) {
                    func->flags_e8 |= 0x20;
                }
                UpdateMaxAlign(state, p->sym);
            }
        }
        t = next;
    }

    if (!isNested) {
        for (tagSYMPOOL *pool = State()->symtab->pools; pool; pool = pool->next) {
            for (tagSYM *sym = pool->syms; sym < pool->end; sym++) {
                if (sym->kind_8 == 0x10)
                    continue;
                unsigned base = sym->type.BaseType();
                if (base == 3 || base == 4) {
                    sym->type.size = (unsigned short)sym->size;
                    sym->type.base = TYPE_UINT;
                    if (sym->flags_38 & 1)
                        sym->flags_b &= ~0x20;
                    else {
                        sym->flags_b |= 0x20;
                        sym->flags_a |= 8;
                    }
                }
            }
        }
    }
}
