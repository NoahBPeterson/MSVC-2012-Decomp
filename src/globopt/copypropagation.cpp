// build: ltcg /O2 /Ob1
// Copy propagation on one instruction (globopt.obj): replace each source operand that GoptFindCopyValue has a
// value for with that value, turn a store-value whose operand allows it back into an assignment, and do the
// bookkeeping a changed instruction needs.

class Tuple;
struct tagSYM;
struct tagGOPTLIST;
struct tagSBVNEXTPOS;

#include "accessors.h"

class TupleType {
public:
    unsigned bits;                                  // bits 0..11: the size, bits 12..16: the base type
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    __forceinline unsigned Size() const { return bits & 0xfff; }
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

#pragma pack(push, 1)
struct tagSYMBOL {
    int field_0;
    void *field_4;                                  // 0x04
    char field_8[0x2c];
    unsigned char field_34;                         // 0x34
    char field_35[6];
    union {
        unsigned field_3b;                          // 0x3b
        struct {
            unsigned field_3b_0 : 10;
            unsigned field_3b_10 : 1;
            unsigned field_3b_11 : 1;
        };
        struct {
            char field_3b_pad[4];
            unsigned char field_3b_pad3;            // 0x3f: bits 1..3 a class
        };
    };
    __forceinline int Class3f() const
    {
        int value = (field_3b_pad3 >> 1) & 7;
        __assume(value < 8);
        return value;
    }
    __forceinline unsigned IsImported() const
    {
        unsigned value = field_3b_10;
        __assume(value < 2);
        return value;
    }
    __forceinline unsigned HasHelper() const
    {
        unsigned value = field_3b_11;
        __assume(value < 2);
        return value;
    }
};
#pragma pack(pop)

struct tagHSHENTRY {
    void *field_0;
    int opcode;
    void *field_8;
    Tuple *target;                                  // 0x0c
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char storage;                          // 0x08: 3: a temporary
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *root;                                   // 0x0c
    tagSYM *nextEquiv;                              // 0x10
    int field_14;
    Tuple *definition;                              // 0x18
    tagHSHENTRY *value;                             // 0x1c
    unsigned long number;                           // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

#pragma pack(push, 1)
class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags : 7;                        // 0x0d
    unsigned char isGcPtrRef : 1;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;                                 // 0x10
    int field_14;
    Tuple *prev;                                    // 0x18
    union {
        unsigned operandFlags;                      // 0x1c
        struct {
            unsigned operandFlags_0 : 8;
            unsigned flag_8 : 1;
            unsigned operandFlags_9 : 4;
            unsigned flag_13 : 1;
        };
    };
    int line;                                       // 0x20
    union {                                         // 0x24
        tagSYM *sym;
        tagSYMBOL *feSym;                           //   of an address operand (kind 4)
    };
    int field_28;
    int field_2c;
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34

    unsigned char get_kind();
    void set_isGcPtrRef(unsigned char v);
    static unsigned char QuerySideEffectHelper(Tuple *t, unsigned char);
    static Tuple *UseLeaf(Tuple *t);
    static void Free(Tuple *t);
    static Tuple *ReplaceSrc(Tuple *t, Tuple *old, Tuple *nw);
    static Tuple *ReplaceDst(Tuple *t, Tuple *old, Tuple *nw);
    static void RemoveDst(Tuple *t, Tuple *dst);
    static void ReplaceMemRefReg(Tuple *t, Tuple *old, Tuple *nw);
    static void UnlinkMemRefRegs(Tuple *t, Tuple *src);
    static void AppendSrcMemRefRegs(Tuple *t, Tuple *src);
    static Tuple *FindMemRef(Tuple *t, Tuple *leaf, Tuple **list);
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static void ChangeToExtract(Tuple *t);
    static Tuple *MakeUserVar(tagSYMBOL *sym);
};
#pragma pack(pop)

struct tagGOPTLIST {
    tagGOPTLIST *next;
    Tuple *tuple;
};

struct tagBV;

// The module's settings.
struct CopyPropModule {
    char field_0[0x398];
    unsigned flags_398;                             // 0x398
};

struct CopyPropTls {
    char pad_0[0x850];
    CopyPropModule *module;                         // 0x850
    char pad_854[0xde20 - 0x854];
    tagBV *liveOut;                                 // 0xde20
    int trackLiveOut;                               // 0xde24
    char pad_de28[0x1c];
    tagGOPTLIST *condUses;                          // 0xde44
    char pad_de48[0x1f];
    unsigned char field_de67;                       // 0xde67
};
__declspec(thread) CopyPropTls tls_0;

CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(root)
CHECKED_READ(symbol)

Tuple *__fastcall GoptFindCopyValue(Tuple *t, Tuple *src);
unsigned char __fastcall MscAvoidGlobalRefetchingSym(tagSYM *sym);
Tuple *__fastcall GoptConvertConstant(TupleType type, Tuple *t);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);
tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void __fastcall GoptRehashMemRefs(Tuple *t);
unsigned long __fastcall MapOpcode(unsigned long opcode);
void __fastcall HshAddToKillList(tagSYM *sym, tagSYM *other);
void __fastcall GoptRehashLexicalHelper(Tuple *t, unsigned char, unsigned char, unsigned char, unsigned char);
tagGOPTLIST *__fastcall GoptListPush(tagGOPTLIST *list, void *item);

// The kinds that name a symbol (1, 2), any operand kind (1..11), the two memory kinds (5, 6) and the constants (7, 8).
static __forceinline int IsSymRef(Tuple *t)
{
    int isRef = (1 << Read_kind(t)) & 6;
    if (!isRef)
        return 0;
    return isRef;
}

static __forceinline int IsOperand(Tuple *t)
{
    int isOperand = (1 << Read_kind(t)) & 0xffe;
    if (!isOperand)
        return 0;
    return isOperand;
}

static __forceinline int IsMemory(Tuple *t)
{
    int isMemory = (1 << Read_kind(t)) & 0x60;
    if (!isMemory)
        return 0;
    return isMemory;
}

static __forceinline int IsConstant(Tuple *t)
{
    int isConstant = (1 << Read_kind(t)) & 0x180;
    if (!isConstant)
        return 0;
    return isConstant;
}

// Whether the symbol that replaces this operand has to be marked (tagSYM::field_b bit 2).
static __forceinline int NeedsMark(Tuple *t)
{
    return (IsSymRef(t) && Read_symbol(Read_root(Read_sym(t))) &&
            Read_symbol(Read_root(Read_sym(t)))->field_34 == 1 &&
            Read_symbol(Read_root(Read_sym(t)))->Class3f() == 1 && !Read_symbol(Read_root(Read_sym(t)))->field_4) ||
           (IsSymRef(t) && t->sym->storage == 3 && !t->sym->definition && (t->sym->root->field_b & 4));
}

static __forceinline void InsertLeafAfter(Tuple *instr, Tuple *after, Tuple *leaf)
{
    leaf->next = after->next;
    after->next = leaf;
    if (IsOperand(after) && (after->operandFlags & 0x80))
        Tuple::ReplaceMemRefReg(instr, after, leaf);
}

static __forceinline void UnlinkSrcLeaf(Tuple *instr, Tuple *leaf)
{
    Tuple *prev = 0;
    for (Tuple *s = instr->src; s && s != leaf; s = s->next)
        prev = s;
    if (prev)
        prev->next = leaf->next;
    else
        instr->src = leaf->next;
    leaf->next = 0;
    if (IsOperand(leaf))
        leaf->operandFlags &= ~0x40;
    if (IsMemory(leaf))
        Tuple::UnlinkMemRefRegs(instr, leaf);
}

struct tagIMPORT {
    tagIMPORT *next;                                // 0x00
    tagSYMBOL *importsym;                           // 0x04
    tagSYMBOL *sym;                                 // 0x08
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagIMPORT *, ValidateNoWorkerWrite> g_103ea490;

// p2symtab/init.cpp and fgopt/deadcode.cpp: the link sees their bodies, so the caller knows which registers and what memory they
// leave alone.
__declspec(noinline) tagSYMBOL *__fastcall get_import_helper(tagSYMBOL *sym, int)
{
    tagIMPORT *p = g_103ea490.value;
    do {
        if (p->sym == sym)
            return p->importsym;
        p = p->next;
    } while (p);
    return 0;
}

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

// @ 0x1005aca0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,61,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,35,36,46,47,48,49,50,51,52,62,63,74,75,76,77,78,79,80,81,94,38,39,40,41,42,43,90,91,92,102,56,57,65,66,18,53,54,55,58,59,84,85,86,87,93,67,64,60,72,73,95,96,103,104,105,106,107,108,88,89,82,83,34,100,101,97,98,99,37,44,45,68,69,70,71,109/110,111,112,113,114,115,116,117,118,119,120,121,122,123,124,125; lines docs/forced/1005aca0.txt
unsigned char __fastcall GoptCopyPropagation(Tuple *t)
{
    unsigned char changed = 0;
    Tuple *src;
    Tuple *nextSrc;

    for (src = t->src; src; src = nextSrc) {
        nextSrc = src->next;
        Tuple *val = GoptFindCopyValue(t, src);
        if (!val)
            continue;

        if ((src->operandFlags & 0x80) && val->kind == 3) {
            // The operand is a register of a memory reference: rewrite the reference's operand.
            Tuple *list;
            Tuple *ref = Tuple::FindMemRef(t, src, &list);
            TupleType type = ref->type;
            unsigned char flag8 = ref->flag_8;
            unsigned char flag13 = ref->flag_13;
            if (Read_kind(ref) == 6) {
                Tuple::ChangeToExtract(val);
                tagSYM *root = val->sym->root;
                long offset = val->sym->offset - root->offset;
                unsigned long size = type.Size();
                if (!size)
                    size = root->size - offset;
                val->sym = SymMakeEquiv(root, type, size, offset);
            }
            val->flag_8 = flag8;
            val->flag_13 = flag13;
            val->type = type;
            Tuple *first = t->src;
            if (list == first) {
                Tuple::ReplaceSrc(t, ref, val);
                nextSrc = t->src;
            } else {
                Tuple::ReplaceDst(t, ref, val);
            }
            changed = 1;
        } else {
            unsigned char kind = val->kind;
            if (kind == 6 && IsSymRef(val->src) && val->src->sym->definition)
                continue;
            if (tls_0.module->flags_398 & 0x4000) {
                if (kind == 2) {
                    if (MscAvoidGlobalRefetchingSym(val->sym))
                        continue;
                } else if (kind == 6) {
                    continue;
                }
            }
            if (tls_0.module->flags_398 & 0x78000000) {
                if (t->opcode == 0x545 && src == t->src && val->kind == 4 && val->feSym &&
                    val->feSym->IsImported() && val->feSym->HasHelper()) {
                    tagSYMBOL *helper = get_import_helper(val->feSym, 0);
                    if (helper)
                        val = Tuple::MakeUserVar(helper);
                }
            }

            int mark = NeedsMark(src);
            TupleType type = src->type;
            if (val->kind == 7)
                val = GoptConvertConstant(type, val);
            if (tls_0.trackLiveOut && val->kind == 2 && src->kind == 2) {
                unsigned long number = src->sym->number;
                unsigned long newNumber = val->sym->number;
                if (SbvTestBit(tls_0.liveOut, number))
                    SbvSetBit(tls_0.liveOut, newNumber);
            }
            int isGcPtr = 0;
            if (src->kind == 6 && val->kind == 6 && src->isGcPtrRef)
                isGcPtr = 1;

            if (IsOperand(val))
                val = Tuple::UseLeaf(val);
            InsertLeafAfter(t, src, val);
            UnlinkSrcLeaf(t, src);
            if (IsOperand(val) && IsMemory(val) && !(val->operandFlags & 0x8000))
                Tuple::AppendSrcMemRefRegs(t, val);
            if (isGcPtr)
                val->set_isGcPtrRef(1);
            Tuple::Free(src);

            val->type = type;
            if (IsSymRef(val)) {
                tagSYM *sym = val->sym;
                if (mark && sym->storage == 3 && !sym->definition)
                    sym->root->field_b |= 4;
            }
            changed = 1;
            if (val->operandFlags & 0x80) {
                GoptRehashMemRefs(t);
                nextSrc = t->src;
            } else {
                nextSrc = val->next;
            }
        }

        if (t->opcode == 0x512) {
            Tuple *first = t->src;
            if (first->get_kind() == 6)
                continue;
            if (!IsConstant(first) && (first->operandFlags & 0x100))
                continue;
            t->opcode = MapOpcode(0x510);
            if ((1 << first->kind) & 6) {
                tagSYM *sym = first->sym;
                tagSYM *dstSym = t->dst->sym;
                if (dstSym != sym && dstSym->value && dstSym->value->target->kind == 6) {
                    HshAddToKillList(sym, dstSym->value->target->sym);
                    if (sym->field_9 & 2)
                        tls_0.field_de67 = 1;
                }
            }
        }
    }

    if (changed && t->opcode != 0x53d) {
        if (t->opcode == 0x50d || t->opcode == 0x524) {
            Tuple *out;
            Tuple *use = Tuple::FindUse(t, &out);
            if (use->kind == 0x12) {
                tagGOPTLIST *list = tls_0.condUses;
                if (!list || list->tuple != use)
                    tls_0.condUses = GoptListPush(list, use);
            }
        } else if (t->opcode == 0x545) {
            if (!Tuple::QuerySideEffectHelper(t, 1)) {
                Tuple *nextDst;
                for (Tuple *d = t->dst; d; d = nextDst) {
                    nextDst = d->next;
                    if (d->kind == 0xb)
                        Tuple::RemoveDst(t, d);
                }
            }
        } else if (t->opcode == 0x52d) {
            if (t->dst->type.BaseType() == 1 && t->src->next->kind == 7)
                GoptRehashLexicalHelper(t, 1, 0, 0, 0);
        }
    }
    return changed;
}
