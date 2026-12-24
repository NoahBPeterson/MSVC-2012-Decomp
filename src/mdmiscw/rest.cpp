// Remaining mdmiscw.obj lowering helpers.
#include <string.h>
#include "accessors.h"

struct tagSYM;
struct tagSYMBOL;
struct tagWVMUNDOINFO;
struct tagMOD;
struct tagBV;
struct tagFLOWGRAPH;
struct tagCALLGRAPHNODE;
struct tagCALLGRAPHEDGE;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };

// A type signature: its length and that many bytes of ECMA-335 element types.
struct tagCORSIG {
    int length;
    char bytes[2];
};
enum { ELEMENT_TYPE_VOID = 1, ELEMENT_TYPE_PTR = 0xf };

#pragma pack(push, 1)
struct SymbolModule {
    char field_0[4];
    int field_4;
};
struct SymbolScope {
    char field_0[0x14];
    unsigned char field_14;
};
struct FunctionInfo {
    char field_0[0xf3];
    unsigned char directSubst;                       // +0xf3, one bit for each parameter
};
struct tagSYMBOL {
    char field_0[4];
    int field_4;
    union { unsigned char field_8; tagMOD *module; };
    char field_c[0x1c - 0xc];
    unsigned long size;                              // +0x1c
    unsigned flags;                                  // +0x20
    char field_24[0x35 - 0x24];
    unsigned char field_35;
    char field_36[0x3b - 0x36];
    unsigned baseType : 5;                           // +0x3b
    unsigned storage : 4;
    unsigned field_3c_1 : 1;
    unsigned field_3c_2 : 1;
    unsigned field_3c_3 : 4;
    unsigned managed : 1;                            // bit 15
    unsigned field_3d_0 : 1;
    unsigned field_3d_1 : 1;
    unsigned field_3d_2 : 14;
    unsigned char field_3f_0 : 6;
    unsigned char field_3f_6 : 1;
    unsigned char field_3f_7 : 1;
    char field_40[0x54 - 0x40];
    union {
        struct { char field_54; tagCORSIG *corsig; };    // +0x55
        struct { SymbolScope *scope; union { FunctionInfo *info; tagCALLGRAPHNODE *node; }; } function;
        struct { char field_54[5]; tagSYMBOL *typeSig; } data;
    };
    char field_5d[0x8c - 0x5d];
    unsigned char field_8c_0 : 4;
    unsigned char field_8c_4 : 1;
    unsigned char field_8c_5 : 3;
    char field_8d[0x9a - 0x8d];
    tagSYMBOL *nativeEntry;                          // +0x9a
    char field_9e[0xb2 - 0x9e];
    SymbolModule *field_b2;
};
#pragma pack(pop)
enum { SYMBOL_HAS_CORSIG = 0x2000000 };

class TupleType {
public:
    unsigned bits;                                   // bits 12..16: the base type
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};

// Only what this file calls (include/tuple.h does not declare MakeSymSimple).
enum { TUPLE_IS_INSTR = 1 };
class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e, condition;
    TupleType type;
    int field_14;
    union { Tuple *prev; Tuple *ud_link; };
    unsigned operandFlags;                           // +0x1c
    unsigned short line;
    unsigned short field_22;
    union {
        tagSYM *sym;                                 // +0x24
        unsigned char phiLive;                       // of an SSA phi: something uses its value
    };
    int field_28;
    Tuple *parameters;
    Tuple *src;
    Tuple *dst;

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static Tuple *FindUse(Tuple *t, Tuple **leaf);
    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertListAfter(Tuple *where, Tuple *list);
    static Tuple *MakeSymSimple(tagSYM *sym);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
    static Tuple *MakeUnary(unsigned long opcode, TupleType type, Tuple *dst, Tuple *src,
                            void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *replacement);
};

struct tagSYM {
    TupleType type;
    union { int field_4; tagSYMBOL *local; };
    unsigned char kind;                              // +8
    unsigned char field_9;
    unsigned char field_a;
    char field_b;
    union { tagSYM *field_c; tagSYMBOL *symbol; };
    int field_10;
    int field_14;
    Tuple *field_18;
    char field_1c[0x24 - 0x1c];
    int size;                                        // +0x24
    char field_28[0x34 - 0x28];
    tagSYM *nextInOverlay;                           // +0x34
    union { tagWVMUNDOINFO *undoInfo; tagBV *conflicts; };
    unsigned long index;                             // +0x3c
    char field_40[0x64 - 0x40];
};
struct tagWVMOVERLAY {
    tagWVMOVERLAY *next;
    tagSYM *first;
    tagSYM *field_8;
    tagBV *members;
};
struct tagWVMUNDOINFO {
    char field_0[0x1c];
    unsigned field_1c;
    int field_20;
    char field_24[0x2c - 0x24];
    unsigned flags;                                  // +0x2c
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                                    // +0x1c
    Tuple *last;
};
struct tagFLOWGRAPH {
    tagBLOCK *firstBlock;
    tagBLOCK *lastBlock;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    tagFLOWGRAPH *graph;                             // +8
    char field_c[0x48 - 0xc];
    unsigned firstLine;                              // +0x48
    char field_4c[0xe8 - 0x4c];
    unsigned char field_e8;
};

enum { OP_LEA = 0x114, OP_CAST = 0x510, OP_PHI = 0x529 };

CHECKED_READ(offset_44)
CHECKED_READ(phiLive)

// The original shifts and masks these bit-fields before it tests them. An assertion between the read and its use keeps that.
static __forceinline unsigned StorageOf(tagSYMBOL *s) { unsigned v = s->storage; __assume(s != 0); return v; }
static __forceinline unsigned Bit3f_6Of(tagSYMBOL *s) { unsigned v = s->field_3f_6; __assume(s != 0); return v; }

typedef void (__fastcall *RpCallback)(tagBLOCK *, Tuple *, unsigned char);

char *getmem(unsigned pool, unsigned size);
void freemem(tagMEMPOOL pool);
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFree(tagBV *bv);
unsigned char SbvTestAndSetBit(tagBV *bv, unsigned long bit);
int WvmTupIsRPCandidate(Tuple *t, unsigned long *index);
int iltype(TupleType type);
tagSYMBOL *newname(unsigned type, long size, unsigned short, tagMEMPOOL pool, int, unsigned long);
tagCORSIG *ModGetCorSig(tagSYMBOL *sym, int);
TupleType p2type(unsigned type, unsigned long size, unsigned short, unsigned short);
int WvmWriteCEEType(unsigned char *buf, int, TupleType type);
tagSYMBOL *WvmGetTypeSigHash(char *sig, unsigned length);
void FgBuildFlowGraph(tagFUNC *f, int);
int FgNumberBlocksHelper(tagFLOWGRAPH *g, tagSYMBOL *sym, int);
void FgFindDominatorsGraph(tagFLOWGRAPH *g);
void SsaOptimize(tagFUNC *f, int, int, int);
void SsaOptimizeEnd(tagFUNC *f);
void WvmUndoCanonAssigns(tagFUNC *f);
void WvmUndoRemoveDeadPhis(tagFUNC *f);
void WvmRenameLifetimes(tagFUNC *f);
void WvmUndoGetInfo(tagFUNC *f);
void WvmUndoAddrCSEs(tagFUNC *f);
void WvmUndoRecalcs(tagFUNC *f);
void WvmUndoBreakupLEA(Tuple *t);
void MscVolatileCleanup(tagFUNC *f);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);
unsigned char SbvAnyCommon(tagBV *a, tagBV *b);
void SbvOr(tagBV *dst, tagBV *src);
void SbvSetBit(tagBV *bv, unsigned long bit);
tagBV *WvmGetDefLifetime(tagSYM *sym, unsigned def);
void WvmRemoveLifetime(tagSYM *sym, tagBV *lifetime);
tagWVMUNDOINFO *WvmUndoGetUndoInfo(tagSYM *sym, Tuple *t);
void WvmUndoAttemptUndo(tagSYM *sym, Tuple *t, tagWVMUNDOINFO *undo, int);
tagSYMBOL *CiGetFormalDescrSym(tagSYMBOL *sym, int);
tagSYMBOL *get_nonimport(tagSYMBOL *sym);
unsigned short *und_namew(tagSYMBOL *sym, int);
void __cdecl warning(unsigned level, int number, ...);
bool CgRemoveCallee(tagCALLGRAPHNODE *node, tagSYMBOL *callee);
tagCALLGRAPHEDGE *CgAddCallee(tagCALLGRAPHNODE *node, tagSYMBOL *callee, unsigned);
void WvmMdMakeUnmanagedThunkNativeEntry(tagSYMBOL *sym);
int WvmGetUnsupportedMSIL(tagFUNC *f);
int WvmGetUnsupportedNativeFromMSIL(tagFUNC *f);

static __forceinline unsigned Bit3c_2Of(tagSYMBOL *s) { unsigned v = s->field_3c_2; __assume(s != 0); return v; }
static __forceinline tagSYMBOL *NativeEntryOf(tagSYMBOL *s) { tagSYMBOL *v = s->nativeEntry; __assume(s != 0); return v; }
static __forceinline unsigned char KindOf(Tuple *t) { unsigned char v = t->kind; __assume(t != 0); return v; }
static __forceinline unsigned IsManaged(tagSYMBOL *s) { unsigned v = s->managed; __assume(s != 0); return v; }
static __forceinline unsigned Bit3d_1Of(tagSYMBOL *s) { unsigned v = s->field_3d_1; __assume(s != 0); return v; }
static __forceinline unsigned char Bit8c_4Of(tagSYMBOL *s) { unsigned char v = s->field_8c_4; __assume(s != 0); return v; }

static __forceinline tagCORSIG *CorSigOf(tagSYM *sym)
{
    if (sym->local && (sym->local->flags & SYMBOL_HAS_CORSIG))
        return sym->local->corsig;
    return 0;
}

static __forceinline int SameCorSig(tagCORSIG *a, tagCORSIG *b)
{
    if (a) { if (b && a->length == b->length && !memcmp(a->bytes, b->bytes, a->length)) return 1; return 0; }
 if (b) return 0; return 1;
}

// A test for one of two kinds that keeps its mask in a local (docs/codegen.md).
static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101f62c0 forced conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4; conv ?WvmWriteCEEType@@YIHPAEHVTupleType@@@Z dead=1
void WvmAttachTypeSigSym(tagSYMBOL *sym)
{
    if (!sym)
        return;
    if (sym->field_35 != 0 && !(sym->field_35 == 0x26 && Bit3f_6Of(sym)))
        return;
    char buf;
    char *bytes;
    int length;
    if (sym->flags & SYMBOL_HAS_CORSIG) {
        tagCORSIG *sig = ModGetCorSig(sym, 0);
        bytes = sig->bytes;
        length = sig->length;
    } else {
        bytes = &buf;
        TupleType type;
        type = p2type(sym->baseType, sym->size, 0, 0);
        __assume(sym != 0); // An assertion here keeps the copy of the result apart from the argument below.
        length = WvmWriteCEEType((unsigned char *)bytes, 0, type);
    }
    sym->data.typeSig = WvmGetTypeSigHash(bytes, length);
}

struct BreakupOverlay {
    BreakupOverlay *next_0;
    void *head_4;
};
struct BreakupNode {
    char field_0[0x34];
    BreakupNode *candidate_34;
    char field_38[0x44 - 0x38];
    unsigned offset_44;
};

// @ 0x101f6330 exact
tagWVMOVERLAY *WvmBreakupOneOverlay(tagWVMOVERLAY *ov)
{
    BreakupOverlay *best, *prev; // Left uninitialized, as in the original.
    unsigned best_size = 0;
    for (BreakupOverlay *cur = (BreakupOverlay *)ov; cur; cur = cur->next_0) {
        BreakupNode *node = (BreakupNode *)cur->head_4;
        BreakupNode *next = node->candidate_34;
        for (; next; next = next->candidate_34) {
            unsigned size = node->offset_44 - next->offset_44;
            if (size > best_size) {
                best_size = size;
                prev = (BreakupOverlay *)next;
                best = (BreakupOverlay *)node;
            }
            node = next;
        }
    }
    BreakupOverlay *result = (BreakupOverlay *)getmem(8, 16);
    result->next_0 = (BreakupOverlay *)ov;
    result->head_4 = prev;
    ((BreakupNode *)best)->candidate_34 = 0;
    return (tagWVMOVERLAY *)result;
}

// The symbol records, allocated in chunks.
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    char field_8[4];
    tagSYM syms[1];                                  // +0xc
};
struct SymPool {
    char field_0[0x10];
    SymChunk *chunks;
};

// The compiler state consulted for inlining and liveness queries.
struct MdTls {
    char field_0[0x850];
    void *field_850;
    char field_854[0xdcb0 - 0x854];
    unsigned field_dcb0;
    char field_dcb4[0xdcbc - 0xdcb4];
    unsigned field_dcbc;
    char field_dcc0[0xdcf4 - 0xdcbc - 4];
    int flag_dcf4;
    char field_dcf8[0x11534 - 0xdcf8];
    SymPool *symPool;                                // +0x11534
    char field_11538[0x123f4 - 0x11538];
    int flag_123f4;
    char field_123f8[0x12418 - 0x123f8];
    unsigned flags_12418;
};
extern __declspec(thread) MdTls tls_0;

// @ 0x101f64c0 exact
int WvmCanInlineFunc(tagFUNC *func)
{
    tagSYMBOL *sym = func->symbol;
    tls_0.flags_12418 |= WvmGetUnsupportedMSIL(func);
    unsigned flags = tls_0.flags_12418;
    int msil_clear = (flags & 0x2c7e9) == 0;
    if (!tls_0.flag_123f4) {
        if (!(*(unsigned char *)((char *)tls_0.field_850 + 0x398) & 1)) {
            if (msil_clear)
                return 0;
            if (!(*(unsigned *)((char *)sym + 0x5c) & 0x10000))
                return 1;
            flags &= 0xfffd3816;
            tls_0.flags_12418 = flags;
            unsigned all = WvmGetUnsupportedNativeFromMSIL(func) | flags;
            tls_0.flags_12418 = all;
            return (all & 0x50810) == 0;
        }
    }
    return msil_clear;
}

// @ 0x101f6870 exact
void WvmCastArgumentFromVoidPtr(Tuple **list, tagSYMBOL *symbol, tagSYM *from, tagSYM *to)
{
    tagCORSIG *sig = (tagCORSIG *)getmem(0, 6);
    sig->bytes[0] = ELEMENT_TYPE_PTR;
    sig->bytes[1] = ELEMENT_TYPE_VOID;
    sig->length = 2;
    symbol->flags |= SYMBOL_HAS_CORSIG;
    symbol->corsig = sig;
    Tuple *src = Tuple::MakeSymSimple(from);
    if (!*list)
        *list = Tuple::MakeUnary(OP_CAST, to->type, Tuple::MakeSymSimple(to), src, 0, 0);
    else
        Tuple::MakeUnary(OP_CAST, to->type, Tuple::MakeSymSimple(to), src, Tuple::InsertListAfter, *list);
}

// @ 0x101f6a80 exact
void WvmCollectDirectSubstCandidates(tagFUNC *func)
{
    FunctionInfo *info = func->symbol->function.info;
    info->directSubst = 0xff;
    Tuple *entry = Tuple::FindNext(func->graph->firstBlock->first, 0x17);
    int n = func->field_4 != 0;
    for (Tuple *p = entry->parameters; n++, p; p = p->next) {
        if (p->sym->field_c->field_9 & 2)
            info->directSubst &= ~(1 << (unsigned char)(n - 1));
        if (n == 8)
            break;
    }
    for (Tuple *t = func->graph->firstBlock->first; t; t = t->next) {
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (dst->kind != 2)
                continue;
            tagSYM *base = dst->sym->field_c;
            if (base->kind != 5)
                continue;
            int i = 0;
            if (base->field_4 == func->field_4)
                i++;
            else {
                i = func->field_4 != 0;
                i++; for (Tuple *p = entry->parameters; p; p = p->next, i++) {
                    if (base == p->sym->field_c)
                        break;
                    if (i == 8)
                        break;
                }
            }
            if (i <= 8)
                info->directSubst &= ~(1 << (i - 1));
        }
    }
}

// @ 0x101f6d10 forced shrinkwrap off
unsigned char WvmComputeMaxLifeTimes(tagFUNC *func)
{
    unsigned char count = 0;
    tagBV *seen = BvAllocPbv((tagMEMPOOL)8);
    ((unsigned char *)seen)[4] = 8;
    for (Tuple *t = func->graph->firstBlock->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            Tuple *leaf = t->dst;
            int pass = 0;
            for (;; leaf = leaf->next) {
                if (!leaf) {
                    if (pass++)
                        break;
                    leaf = t->src;
                    if (!leaf)
                        break;
                }
                unsigned long index;
                if (WvmTupIsRPCandidate(leaf, &index) && !SbvTestAndSetBit(seen, index)) {
                    count++;
                    if (count == 0xff)
                        break;
                }
            }
            if (count == 0xff)
                break;
        }
    }
    SbvFree(seen);
    return count;
}

struct RpState {
    char field_0[0xdcec];
    int flag_dcec;
    char field_dcf0[0xdd28 - 0xdcf0];
    int flag_dd28;
};
extern __declspec(thread) RpState tls_8;
void WvmRPComputeLocalLiveness(tagFUNC *f, void *buf);
unsigned char WvmRPComputeHighWaterMarks(tagFUNC *f, void *buf, RpCallback cb, unsigned char n);

// What the target supports of native code called from managed code.
extern __declspec(thread) int tls_12404, tls_12408;

// @ 0x101f74e0 forced frame align on
void WvmGetRelatedDefs(tagSYM *sym, tagBV *defs, Tuple *t)
{
    if (t->kind == 0x17)
        return;
    for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
        if (IsSymOrReg(leaf) && leaf->sym->field_18) {
            if (!(leaf->operandFlags & 0x80) || t->opcode == OP_LEA)
                WvmGetRelatedDefs(sym, defs, leaf->sym->field_18);
        } else if (leaf->kind == 2 && leaf->sym == sym && (!(leaf->operandFlags & 0x80) || t->opcode == OP_LEA)) {
            Tuple *def = leaf->ud_link;
            if (!def)
                continue;
            unsigned number = (unsigned)def->field_14 >> 2;
            if (SbvTestBit(defs, number))
                continue;
            tagBV *lifetime = WvmGetDefLifetime(sym, number);
            if (!lifetime) {
                SbvSetBit(defs, number);
                WvmGetRelatedDefs(sym, defs, def->ud_link);
            } else {
                SbvOr(defs, lifetime);
                WvmRemoveLifetime(sym, lifetime);
            }
        }
    }
}

// @ 0x101f7790 exact
int WvmGetUnsupportedNativeFromMSIL(tagFUNC *func)
{
    int flags = 0;
    tagSYMBOL *sym = func->symbol;
    if (StorageOf(sym) == 3 && (!sym->field_b2 || sym->field_b2->field_4 == 0))
        flags = 0x10;
    if (tls_12404)
        flags |= 0x800;
    if (tls_12408)
        flags |= 0x10000;
    if (func->field_e8 & 2)
        flags |= 0x800;
    if (sym->flags & 0x400000)
        flags |= 0x40000;
    return flags;
}

// The arguments are kept in the stack and read back once each, as in the original.
// @ 0x101f7b20 forced conv ?CiGetFormalDescrSym@@YIPAUtagSYMBOL@@PAU1@H@Z dead=1; reg _scope$1 esi; reg _sym$2 ebx; reg t295 eax; reg t293 eax; reg _func$2 esi; order 0 3 < 5
tagSYMBOL *WvmMdMapSsrEntry(tagSYMBOL *sym, tagFUNC *func)
{
    tagFUNC *volatile savedFunc = func;
    tagSYMBOL *volatile saved = sym;
    tagSYMBOL *formal = CiGetFormalDescrSym(sym, 0);
    auto scope = sym->function.scope;
    sym = saved;
    if (scope->field_14 == 7) {
        RpState *state = &tls_8;
        __assume(state != 0); // Keeps the address of the state apart from its use, as in the original.
        if (!state->flag_dd28)
            warning(3, 0x318, und_namew(Bit3c_2Of(sym) ? get_nonimport(sym) : sym, 0));
    }
    func = savedFunc;
    if (func->symbol->function.node && IsManaged(formal) && CgRemoveCallee(func->symbol->function.node, sym))
        CgAddCallee(func->symbol->function.node, formal, 0);
    if (IsManaged(formal) && Bit3d_1Of(formal) && Bit8c_4Of(formal)) {
        tagSYMBOL *entry = NativeEntryOf(formal);
        if (!entry) {
            WvmMdMakeUnmanagedThunkNativeEntry(formal);
            entry = NativeEntryOf(formal);
        }
        formal = entry;
    }
    return formal;
}

// The local's signature stays in its stack slot: the cast keeps it out of a register, as in the original.
// @ 0x101f7e60 forced reg t307 ecx; reg t314 eax
int WvmOverlayOneLocal(tagWVMOVERLAY *overlay, tagSYM *local)
{
    tagCORSIG *sig = CorSigOf(local);
    if (overlay) {
        unsigned type = local->type.bits;
        do {
            tagSYM *first = overlay->first;
            if (first->type.bits == type) {
                if (first->size == local->size && !SbvTestBit(first->conflicts, local->index)
                    && !SbvAnyCommon(overlay->members, local->conflicts) && SameCorSig(*(tagCORSIG *volatile *)&sig, CorSigOf(first))) {
                    SbvOr(first->conflicts, local->conflicts);
                    SbvSetBit(overlay->members, local->index);
                    while (first->nextInOverlay)
                        first = first->nextInOverlay;
                    first->nextInOverlay = local;
                    return 1;
                }
                type = local->type.bits;
            }
            overlay = overlay->next;
        } while (overlay);
    }
    return 0;
}

// The nodes of the two use lists walked when symbols are renumbered.
struct ReplaceSymNode {
    void *field_0;
    ReplaceSymNode *next_4;
    char field_8[0xc - 8];
    unsigned char kind_c;
    char field_d[0x14 - 0xd];
    unsigned index_14;
    ReplaceSymNode *field_18;
    char field_1c[0x24 - 0x1c];
    void *field_24;                    // points at a node whose field_38 is a flag
    char field_28[0x38 - 0x28];
    void *field_38;
};
struct ReplaceUse {
    void *field_0;
    ReplaceUse *next_4;
    char field_8[0xd - 8];
    unsigned char flags_d;
    char field_e[0x1c - 0xe];
    void *field_1c;
    char field_20[0x30 - 0x20];
    ReplaceSymNode *field_30;
    ReplaceSymNode *field_34;
};
struct ReplaceUseList {
    char field_0[0x1c];
    ReplaceUse *head_1c;
};

// @ 0x101f6900 exact
void WvmCastArgumentToVoidPtr(Tuple *t)
{
    Tuple *src = t->src;
    if (src->sym && (src->sym->field_a & 0x40)) {
        tagCORSIG *sig = (tagCORSIG *)getmem(0, 6);
        tagSYMBOL *name = newname(iltype(src->type), 8, 1, MEMPOOL_DEFAULT, 4, 0);
        Tuple *var = Tuple::MakeUserVar(name);
        Tuple::MakeUnary(OP_CAST, src->type, var, src, Tuple::InsertBefore, t);
        Tuple::ReplaceSrc(t, src, var);
        sig->bytes[0] = ELEMENT_TYPE_PTR;
    sig->bytes[1] = ELEMENT_TYPE_VOID;
        sig->length = 2;
        name->flags |= SYMBOL_HAS_CORSIG;
        name->corsig = sig;
    }
}

// @ 0x101f85c0 exact
void WvmReplaceSyms(tagFUNC *func, tagSYM **syms)
{
    ReplaceUseList *list = **(ReplaceUseList ***)((char *)func + 8);
    for (ReplaceUse *u = list->head_1c; u; u = u->next_4) {
        if (!(u->flags_d & 1))
            continue;
        ReplaceSymNode *s = u->field_34;
        if (s && s->kind_c == 2 && *(void **)((char *)s->field_24 + 0x38)) {
            tagSYM *repl = syms[s->index_14 >> 2];
            if (repl)
                s->field_24 = repl;
        }
        for (s = u->field_30; s; s = s->next_4) {
            if (s->kind_c == 2 && *(void **)((char *)s->field_24 + 0x38) && s->field_18) {
                tagSYM *repl = syms[s->field_18->index_14 >> 2];
                if (repl)
                    s->field_24 = repl;
            }
        }
    }
}

// @ 0x101f8e40 forced conv ?FgBuildFlowGraph@@YIXPAUtagFUNC@@H@Z dead=1; conv ?SsaOptimize@@YIXPAUtagFUNC@@HHH@Z dead=1
void WvmUndoCSEs(tagFUNC *func)
{
    freemem((tagMEMPOOL)8);
    FgBuildFlowGraph(func, 0);
    FgNumberBlocksHelper(func->graph, func->symbol, 1);
    FgFindDominatorsGraph(func->graph);
    WvmUndoCanonAssigns(func);
    SsaOptimize(func, 0, 0, 0);
    WvmUndoRemoveDeadPhis(func);
    WvmRenameLifetimes(func);

    for (SymChunk *chunk = tls_0.symPool->chunks; chunk; chunk = chunk->next)
        for (tagSYM *sym = chunk->syms; sym < chunk->end; sym++)
            if (sym->kind != 0x10)
                sym->undoInfo = 0;

    WvmUndoGetInfo(func);
    WvmUndoAddrCSEs(func);
    WvmUndoRecalcs(func);
    SsaOptimizeEnd(func);

    Tuple *next;
    for (Tuple *t = func->graph->firstBlock->first; t; t = next) {
        next = t->next;
        if (t->opcode == OP_LEA) {
            tls_0.field_dcbc = t->line;
            if (t->line)
                tls_0.field_dcb0 = t->line + func->firstLine;
            WvmUndoBreakupLEA(t);
        }
    }
    MscVolatileCleanup(func);
    freemem((tagMEMPOOL)8);
}

// @ 0x101f95b0 exact
__declspec(noinline) void WvmUndoRemoveDeadPhis(tagFUNC *func)
{
    for (Tuple *t = func->graph->firstBlock->first; t; t = t->next)
        if (t->opcode == OP_PHI)
            t->phiLive = 0;

    int changed;
    do {
        changed = 0;
        for (Tuple *t = func->graph->lastBlock->last; t; t = t->prev) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if (t->opcode == OP_PHI && !Read_phiLive(t))
                continue;
            for (Tuple *leaf = t->src; leaf; leaf = leaf->next) {
                if (leaf->kind == 2 && leaf->ud_link) {
                    Tuple *def = leaf->ud_link->ud_link;
                    if (def->opcode == OP_PHI && !Read_phiLive(def))
                        changed = 1;
                    def->phiLive = 1;
                }
            }
        }
    } while (changed);
}
