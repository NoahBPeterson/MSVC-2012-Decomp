// build: /O2
// Vectoriser: finish processing a function after a loop has been transformed.
#include "flowblocks.h"
#include "accessors.h"

enum tagMEMPOOL { VectorizerPool = 0x21 };

class VectorizerDiagnosticManager {
public:
    static VectorizerDiagnosticManager *__fastcall Init();
    void EmitAllDiagnostics();
    void QueueAbandonedPragmaDiagnostic(Tuple *t);
};

// TupleType as an argument by value. The calls below lie in code that the profile saw rarely, and there c2 does not
// inline a plain constructor; the original has the copy in line.
class TypeArg {
    unsigned bits;
public:
    __forceinline TypeArg(const TupleType &type) : bits(type.bits) {}
    __forceinline TypeArg(const TypeArg &other) : bits(other.bits) {}
};

struct tagSYM {
    TupleType type;                 // 0x00
    char pad_4[0x14];
    Tuple *def;                     // 0x18
    char pad_1c[8];
    unsigned long offset;           // 0x24
};

struct PoolItem {
    char pad_0[8];
    unsigned char kind;             // 0x08
    char pad_9[0x23];
    int field_2c;
    int field_30;
    int field_34;
    char pad_38[0x18];
    int field_50;
    char pad_54[8];
    int field_5c;
    int field_60;
};                                  // 0x64

struct PoolChunk {
    PoolChunk *next;                // 0x00
    PoolItem *end;                  // 0x04
    int field_8;
    PoolItem items[1];              // 0x0c
};

struct PoolHeader {
    char pad_0[0x10];
    PoolChunk *chunks;              // 0x10
};

struct GlobalOptions {
    char pad_0[0x398];
    unsigned flags;                 // 0x398
};

struct ThreadState {
    char pad_0[0x850];
    GlobalOptions *options;         // 0x00850
    char pad_854[0xf5b0 - 0x854];
    VectorizerDiagnosticManager *diagnostics;   // 0x0f5b0
    bool finished;                  // 0x0f5b4
    char pad_f5b5[0x11534 - 0xf5b5];
    PoolHeader *symbols;            // 0x11534
};
extern __declspec(thread) ThreadState tls_0;

void __fastcall freemem(tagMEMPOOL pool);
void __fastcall VNF_SimpleDeadStores(tagFUNC *func);
void __fastcall GoptLocalCopyPropagation(tagFUNC *func);
void __fastcall OptFuncExpr(tagFUNC *func, int enabled);
void __fastcall GoptSimpleConstantFoldFunc(tagFUNC *func);
void __fastcall GoptCanonicalize(tagFUNC *func, unsigned char);
void __fastcall GoptListTerm();
unsigned long __fastcall MapOpcode(unsigned long op);
tagSYM *__fastcall sub_10148340(tagSYM *sym, TypeArg type, unsigned long offset, long size);  // SymMakeEquiv
Tuple *__fastcall sub_100995a0(Tuple *user, Tuple *use, Tuple **ref);     // Tuple::FindMemRef
Tuple *__fastcall sub_10146cd0(Tuple *leaf, TypeArg type);              // Tuple::ChangeLeafType

CHECKED_READ(kind)
CHECKED_READ(flags)
CHECKED_READ(src)

static __forceinline unsigned char BaseOf(Tuple *t)
{
    unsigned char base = t->condition & 0x1f;
    __assume(t != 0);
    return base;
}
static __forceinline bool IsInt(Tuple *t) { return Read_kind(t) == 7 && BaseOf(t) == 0x1f; }
static __forceinline bool IsAddress(Tuple *t) { return Read_kind(t) == 7 && BaseOf(t) == 0x1e; }
static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}
static __forceinline int InMask(int bit, int mask)
{
    mask &= bit;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline __int64 IntValue(Tuple *t) { return *(__int64 *)&t->field_28; }

static __forceinline bool IsVectorPragma(Tuple *t)
{
    return t->opcode == 0x5b0 || t->opcode == 0x5b1 || t->opcode == 0x5b2
        || t->opcode == 0x5b3 || t->opcode == 0x5b4 || t->opcode == 0x5b5;
}

// @ 0x1009b380 forced 0,1,2,3,4,5,6,7,8,9,10,20,21,22,23,24,25,26,27,28,29,30,35,36,37,38,39,40,11,12,13,14,15,16,17,18,19,31,32,33,34,45,42,43,44,46,47,48,49,50,41/51,52,53,54,55,56,57,58,59; counts entry=1000000 L6#1=1/9 L8#1=9/1 L8#2=1/0 L22#1=1/9 L24#1=1/1 L28#1=1/9 L30#1=1/1 L33#1=1/1 L33#2=1/1 L37#1=1/9 L37#2=9/1 L41#1=1/0 L60#1=9/1 L64#1=1/9 L65#1=1/9 L68#1=1/9 L69#1=1/9 L69#2=9/1 L81#1=1/1 L82#1=1/9 L83#1=1/9 fill; reg _func$1#1 ebx; reg _t$1#3 edi; reg _user$1 ecx; frame align pad; prio t907 first; reg t907 esi; slot _use -12; slot _user$1 -16; slot _end$2 -20; slot _func$1 -24
void __fastcall Vectorize_Finish(tagFUNC *func)
{
    VectorizerDiagnosticManager::Init();

    Tuple *next;
    Tuple *end = func->graph->last->last;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (t->kind == 0x16 && IsVectorPragma(t)) {
            if ((Read_flags(tls_0.options) & 0x8000) || (Read_flags(tls_0.options) & 0x400000))
                tls_0.diagnostics->QueueAbandonedPragmaDiagnostic(t);
            Tuple::RemoveEx(t);
        }
    }

    tls_0.diagnostics->EmitAllDiagnostics();
    tls_0.diagnostics = 0;
    freemem(VectorizerPool);
    tls_0.finished = true;

    // x = y + 0 becomes a plain copy, folded into the use of x.
    end = func->graph->last->last;
    for (Tuple *t = func->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        bool folded = false;
        Tuple *nextSrc;
        for (Tuple *src = t->src; src; src = nextSrc) {
            nextSrc = src->next;
            if (!IsAddress(src))
                continue;
            Tuple *leaf = t->src;
            if (IntValue(src) != 0 || leaf->kind != 2)
                continue;
            Tuple::RemoveSrc(t, src);
            t->opcode = MapOpcode(0x510);
            if (!InMask(1 << t->dst->get_kind(), 6) || !t->dst->get_sym()->def)
                continue;
            Tuple *use;
            Tuple *user = Tuple::FindUse(t, &use);
            if (KindOf(leaf) == 3 && (use->operandFlags & 0x80)) {
                Tuple *ref;
                Tuple *mem = sub_100995a0(user, use, &ref);
                Tuple::ChangeToExtract(leaf);
                sub_10146cd0(leaf, mem->type);
                if (mem->field_38) {
                    tagSYM *sym = leaf->sym;
                    leaf->sym = sub_10148340(sym, sym->type, sym->offset, mem->field_38);
                }
                if (ref == Read_src(user))
                    Tuple::ReplaceSrc(user, mem, leaf);
                else
                    Tuple::ReplaceDst(user, mem, leaf);
            } else {
                sub_10146cd0(leaf, use->type);
                Tuple::ReplaceSrc(user, use, leaf);
            }
            folded = true;
        }
        if (folded)
            Tuple::RemoveEx(t);
    }

    for (Tuple *t = func->graph->first->marker; t; t = t->next) {
        if (t->flags & 1) {
            t->field_2c = 0;
            *(unsigned char *)&t->field_24 = 0;
            for (Tuple *src = t->src; src; src = src->next)
                if (IsInt(src) || IsAddress(src))
                    src->condition &= 0xe0;
        }
    }

    VNF_SimpleDeadStores(func);
    GoptLocalCopyPropagation(func);
    OptFuncExpr(func, 1);
    GoptSimpleConstantFoldFunc(func);
    GoptCanonicalize(func, 0);
    GoptListTerm();

    for (PoolChunk *chunk = tls_0.symbols->chunks; chunk; chunk = chunk->next) {
        for (PoolItem *item = chunk->items; item < chunk->end; item++) {
            if (item->kind != 0x10) {
                item->field_34 = 0;
                item->field_5c = 0;
                item->field_60 = 0;
                item->field_2c = 0;
                item->field_50 = 0;
            }
        }
    }
}
