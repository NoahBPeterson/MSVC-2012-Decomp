// SSA core peepholes and late size optimisations.
// The tuple layout is read off 17.00.61030; it repeats what ssa.h has, plus the members these functions call.

#include "accessors.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagSYM;
struct tagBLOCK;
struct tagFUNC;

class TupleType {
public:
    unsigned bits;                  // 0x10 of a Tuple: bits 12..16 are the base type

    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}   // not trivial: the original copies the argument in place

    __forceinline int BaseType() const { return (bits >> 12) & 0x1f; }
    static bool __fastcall EquivType(const TupleType &a, const TupleType &b);
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned opcode;                // 0x08
    unsigned char kind;             // 0x0c
    unsigned char flags;            // 0x0d
    unsigned char field_e;          // 0x0e
    unsigned char condition;        // 0x0f
    TupleType type;                 // 0x10
    int field_14;                   // 0x14  a def number with a tag, or a pointer to a definition
    Tuple *prev;                    // 0x18  ud_link: the definition of a use, the phi of a phi def
    void *block;                    // 0x1c
    unsigned short line;            // 0x20
    unsigned short field_22;        // 0x22
    union {
        struct {
            unsigned char field_24;         // 0x24  visited bit
            unsigned char secondary_opcode; // 0x25
            unsigned char field_26;         // 0x26
            unsigned char field_27;         // 0x27
        };
        tagSYM *sym;                // 0x24  the symbol of a leaf
    };
    int field_28;                   // 0x28
    int field_2c;                   // 0x2c
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    int field_38;                   // 0x38
    int field_3c;                   // 0x3c

    static void __fastcall Remove(Tuple *t, int how);
    static unsigned char __fastcall QuerySideEffectHelper(Tuple *t, unsigned char flag);
    static void __fastcall InsertBefore(Tuple *where, Tuple *t);
    static int __fastcall HasVolatile(Tuple *t);
    static Tuple *__fastcall Volatilize(Tuple *t, int n);
    static Tuple *__fastcall ReplaceSrcVolatile(Tuple *t, Tuple *oldSrc, int n, Tuple *newSrc, int extra);
    static Tuple *__fastcall ReplaceSrc(Tuple *t, Tuple *oldSrc, Tuple *newSrc);
    static Tuple *__fastcall MakeTmpUnary(unsigned long opcode, TupleType type, Tuple *src,
                                         void (__fastcall *insert)(Tuple *, Tuple *), Tuple *where);
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    char field_4[0x18];             // 0x04
    Tuple *first;                   // 0x1c
    Tuple *last;                    // 0x20
};

struct tagFUNC {
    char field_0[8];                // 0x00
    tagBLOCK **blocks;              // 0x08
    char field_c[0x3c];            // 0x0c
    int lineBase;                   // 0x48
};

struct tagSYM {
    char field_0[8];                // 0x00
    unsigned char kind;             // 0x08
    char field_9[3];                // 0x09
    tagSYM *field_c;                // 0x0c
    tagSYM *field_10;               // 0x10
    char field_14[4];               // 0x14
    int field_18;                   // 0x18
    char field_1c[4];               // 0x1c
    unsigned field_20;              // 0x20
    int field_24;                   // 0x24
    int field_28;                   // 0x28
    char field_2c[8];               // 0x2c
    tagSYM *field_34;               // 0x34
    unsigned char field_38;         // 0x38
    unsigned char field_39;         // 0x39
    unsigned char field_3a;         // 0x3a
    unsigned char field_3b;         // 0x3b
};

struct tagSYMLIST {
    tagSYMLIST *next;               // 0x00
    Tuple *field_4;                 // 0x04
};

enum tagMEMPOOL { MEMPOOL_PHI = 0x19 };

extern const unsigned int RegAttrib[];
extern __declspec(thread) int tls_0;

// The compiler's thread state: the SSA part starts 8 bytes in; 0x114c0 is the field this pass reads.
struct SsaTls {
    char field_0[0x114c0];
    int field_114c0;
};
struct ThreadBlock {
    char field_0[8];
    SsaTls ssa;
};
#define TLS ((ThreadBlock *)(&tls_0))

void __fastcall SsaClearPhiVisited(tagFUNC *func);
void __fastcall SsaRemoveAllUses(Tuple *t);
void __fastcall freemem(tagMEMPOOL pool);
template<class T> T *__fastcall MscListNew(int pool, T **freeList);
template tagSYMLIST *__fastcall MscListNew<tagSYMLIST>(int, tagSYMLIST **);

// ---------------------------------------------------------------------------------------------------------------
// Late size optimisation

// The thread state this pass touches.
struct LineTls {
    char field_0[0xdcb0];
    int field_dcb0;                 // 0xdcb0: the line of the tuple being made plus the function's base
    char field_dcb4[8];
    int field_dcbc;                 // 0xdcbc: that line
    char field_dcc0[0xc];
    tagFUNC *function;              // 0xdccc: the function being compiled
};
#define LINETLS ((LineTls *)&tls_0)

extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;

int __fastcall SzoInstrHiZero(Tuple *t);
int __fastcall SzoInstrHiSignExtensionOfLo32(Tuple *t);
int __fastcall SzoInstrHiSignExtensionOfLo16(Tuple *t);
int __fastcall SzoInstrHiSignExtensionOfLo8(Tuple *t);
int __fastcall SzoResizeCmp(Tuple *a, Tuple *b);
int __fastcall SzoUnnecessaryConvert(Tuple *t);
int __fastcall SzoRemoveOpImp(Tuple *t, int a, TupleType *type);

// Whether the kind is one of those in the mask. The mask is kept in a local: the original tests it with an `and`.
static __forceinline int KindIn(unsigned char kind, int kinds)
{
    int mask = (1 << kind) & kinds;
    if (!mask)
        return 0;
    return mask;
}

CHECKED_READ(opcode)
CHECKED_READ(kind)
CHECKED_READ(sym)
CHECKED_READ(line)

// The original loads this byte before it compares it.
static __forceinline unsigned char KindByte(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// Read again for each comparison, as in the original.
static __forceinline unsigned char KindOf(tagSYM *sym) { return *(const volatile unsigned char *)&sym->kind; }

static __forceinline unsigned short SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

// A leaf whose symbol has parts of its own.
static __forceinline int HasParts(Tuple *leaf)
{
    return KindIn(leaf->kind, 6) && leaf->sym->field_18;
}

// Whether the pass can look at the tuple's operands at all.
static __forceinline int SzoIsCandidate(Tuple *t)
{
    unsigned char kind = t->kind;
    if (kind == 0xe) {
        if (!t->dst)
            return 0;
    } else if (kind == 0xf || kind == 0xd) {
        return 0;
    } else if (kind > 0x11) {
        if (kind <= 0x1b)
            return 0;
    } else if (kind == 0x11) {
        if (t->flags & 8)
            return 0;
        return 1;
    }
    if (t->type.BaseType() == 5 || t->type.BaseType() == 0xf)
        return 0;
    if (t->type.BaseType() == 0xc && SizeOf(t) <= 0x10)
        return 0;
    if (t->type.BaseType() == 0xd && SizeOf(t) <= 0x10)
        return 0;
    if (t->type.BaseType() == 0xe && SizeOf(t) <= 0x10)
        return 0;
    if (SizeOf(t) > 8)
        return 0;
    Tuple *src = t->src;
    if (src) {
        if (SizeOf(src) > 8)
            return 0;
        if ((src->type.bits & 0x1f000) == 0x5000)
            return 0;
    }
    return 1;
}

// Whether the tuple needs its source copied into a temporary first.
static __forceinline int SzoNeedsCopy(Tuple *t)
{
    if (Read_opcode(t) == 0x510) {
        Tuple *dst = t->dst;
        if (KindIn(dst->kind, 6)) {
            tagSYM *sym = dst->sym;
            if ((KindOf(sym) == 3 || KindOf(sym) == 4 || KindOf(sym) == 5 || KindOf(sym) == 6)
                && !HasParts(dst) && KindIn(t->src->kind, 0x60) && SizeOf(t) < 8)
                return 1;
        }
    }
    if (Read_opcode(t) == 0x531 || Read_opcode(t) == 0x537) {
        if (!HasParts(t->src) && HasParts(t->dst))
            return 1;
    }
    return 0;
}

// @ 0x10143220 forced 0,1,2,5,6,7,10,4,13,14,15,17,19,21,22,23,24,12,25,26,27,37,42,52,53,61,62,63,64,65,66,67,68,69,70,71,73,75,77,80,81,82,8,9,43,44,45,48,49,50,51~,11~,28,36,39,40,41,3~,29,30,54,55,56,57,58,60,78,72,46,47,38,76,20,74,18,16/31,32,33,34,35,59,79; conv ?ReplaceSrcVolatile@Tuple@@SIPAV1@PAV1@0H0H@Z dead=4
int __fastcall SzoHiZero(tagBLOCK *block)
{
    int changed = 0;
    Tuple *last = block->last;
    Tuple *next;
    for (Tuple *t = block->first->next; t != last; t = next) {
        next = t->next;
        if (!SzoIsCandidate(t))
            continue;

        // The line of the tuple, for the diagnostics that follow it.
        LINETLS->field_dcbc = Read_line(t);
        if (Read_line(t))
            LINETLS->field_dcb0 = t->line + LINETLS->function->lineBase;

        Tuple *compared = 0;
        if (t->kind == 0x11) {
            if (t->field_3c == 0) {
                unsigned op = t->opcode;
                if (op != 0x54d) {
                    if (op <= 0x5bb)
                        continue;
                    _ReadWriteBarrier();    // keeps the two halves of the range test apart, as the original has them
                    if (op >= 0x71d)
                        continue;
                    if (op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af)
                        continue;
                }
            }
            compared = t->src->next;
        } else if (t->kind == 0x10) {
            compared = t->src;
        }
        if (compared) {
            if (SzoResizeCmp(t, compared))
                changed = 1;
            continue;
        }

        if (SzoNeedsCopy(t)) {
            next = Tuple::MakeTmpUnary(0x510, t->type, t->src, Tuple::InsertBefore, t);
            if (Tuple::HasVolatile(t->src)) {
                Tuple::Volatilize(next, 0);
                Tuple::ReplaceSrcVolatile(t, t->src, 1, next->dst, 0);
            } else {
                Tuple::ReplaceSrc(t, t->src, next->dst);
            }
            continue;
        }

        Tuple *dst = t->dst;
        if (HasParts(dst)) {
            int hi = SzoInstrHiZero(t);
            for (tagSYM *part = dst->sym->field_c; part; part = part->field_10) {
                int above = SizeOf(t->dst) - part->field_24;
                if (part->field_28 == 0 && above >= 0) {
                    int left = hi - above * 8;
                    part->field_38 = (unsigned char)(left > 0 ? left : 0);
                }
            }
            if (SzoInstrHiSignExtensionOfLo32(t))
                t->dst->sym->field_3a |= 4;
            if (SzoInstrHiSignExtensionOfLo16(t))
                t->dst->sym->field_3a |= 2;
            if (SzoInstrHiSignExtensionOfLo8(t))
                t->dst->sym->field_3a |= 1;
        }
        if (t->opcode == 0x514 && SzoUnnecessaryConvert(t)) {
            SzoRemoveOpImp(t, 1, 0);
            changed = 1;
        }
    }
    return changed;
}

// ---------------------------------------------------------------------------------------------------------------
// SSA peephole candidates that stand for an indirect access

struct tagTUPLIST {
    tagTUPLIST *next;               // 0x00
    Tuple *tuple;                   // 0x04
};

// The thread state this pass reads: the "indirects touched" flag and the free list of tuple list nodes.
struct CollectTls {
    char field_0[0x11cc4];
    int field_11cc4;                // 0x11cc4
    tagTUPLIST *freeList;           // 0x11cc8
};
#define CTLS ((CollectTls *)&tls_0)

extern TupleType g_103e7370;
extern TupleType g_103e736c;
extern TupleType g_103e7368;

char *__fastcall getmem(unsigned pool, unsigned size);
bool __fastcall IsDeadStoreableOperation(Tuple *t);
int __fastcall PpSsaIsTrackedIndir(Tuple *t);
int __fastcall PpSsaIndir1Covers2(Tuple *a, Tuple *b);
void __fastcall PpSsaTupRemove(Tuple *t);
int __fastcall ItfPartialInterf(Tuple *a, Tuple *b);
int __fastcall ItfInterferenceOffset(Tuple *a, Tuple *b, long *offset);

// Whether a tuple's type may be stored late.
static __forceinline int SsaTypeFits(TupleType &type)
{
    if (TupleType::EquivType(type, g_103e7370) || TupleType::EquivType(type, g_103e736c) || TupleType::EquivType(type, g_103e7368))
        return 1;
    if (type.BaseType() == 0xc && ((unsigned short)type.bits & 0xfff) <= 0x10)
        return 1;
    if (type.BaseType() == 0xd && ((unsigned short)type.bits & 0xfff) <= 0x10)
        return 1;
    if (type.BaseType() == 0xe && ((unsigned short)type.bits & 0xfff) <= 0x10)
        return 1;
    return 0;
}

static __forceinline TupleType &TypeOf(Tuple *t) { __assume(t != 0); return t->type; }

// Whether the tuple is a plain store of a register through a pointer.
static __forceinline int IsRegisterStore(Tuple *t)
{
    switch (t->opcode) {
    case 0x13b: case 0x13c: case 0x13d: case 0x142: case 0x143: case 0x15e: case 0x15f:
    case 0x326: case 0x327: case 0x32a: case 0x344: case 0x345:
        break;
    case 0x32b:
        _ReadWriteBarrier();    // a case of its own: the original compares with 0x32a and 0x32b one by one
        break;
    case 0x151: case 0x33c:
        if (!SsaTypeFits(TypeOf(t->src)) || !SsaTypeFits(TypeOf(t->dst)))
            return 0;
        // fall through
    case 0x154: case 0x159: case 0x33e: case 0x342:
        if (SizeOf(t) >= 0x10)
            return 0;
        break;
    default:
        return 0;
    }
    if (KindByte(t->src) != 1)
        return 0;
    unsigned char kind = t->dst->kind;
    if (kind != 6 && kind != 2)
        return 0;
    _ReadWriteBarrier();    // two tests of the kind, one after the other
    if (kind != 6)
        return 0;
    return 1;
}

// Whether the tuple ends the life of a candidate store: it touches the same memory, or stores over all of it.
static __forceinline int EndsCandidate(Tuple *t, Tuple *cand)
{
    Tuple *def = cand->dst;
    for (Tuple *src = t->src; src; src = src->next) {
        if (src->kind == 6 || src->kind == 2 || src->kind == 0xb) {
            if (ItfPartialInterf(src, def))
                return 1;
            long offset;
            if (ItfInterferenceOffset(src, def, &offset))
                cand->field_24 = 0;
        }
    }
    if (PpSsaIsTrackedIndir(def)) {
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (dst->kind == 6 && PpSsaIndir1Covers2(dst, def)) {
                PpSsaTupRemove(cand);
                return 1;
            }
        }
    }
    return 0;
}

static __forceinline void Unlink(tagTUPLIST **link, tagTUPLIST *node)
{
    *link = node->next;
    node->next = CTLS->freeList;
    CTLS->freeList = node;
}

// @ 0x1007cf10 forced 0,1,2,84,3,4,26,27,28,37,70,82,83,29,65,64,66,67,68,69,71,72,73,74,78,80,81,30,31,32,33,34,35,36~,85,91,92,93,5,13,6,7,8,12,14,15,19,20,23,24,25,16,18,17,21,22,9,10,11,61,62,60,63~,86,88,89,90,79,87,38,39,40,41,44,45,47,48,49,50,51,52,55,56,58,59~/42,43,46,53,54,57,75,76,77; slot _list -16; slot _link$1 -12; slot _def$1 -20; reg t777 ecx
tagTUPLIST *__fastcall PpSsaStCollectCandidates(tagFUNC *func)
{
    tagTUPLIST *list = 0;
    for (tagBLOCK *block = *func->blocks; block; block = block->next) {
        tagTUPLIST *before = list;
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (!(t->flags & 1))
                continue;

            // Look at the candidates added since the block started: interference can make them go.
            tagTUPLIST **link = &list;
            while (*link != before) {
                tagTUPLIST *node = *link;
                if (EndsCandidate(t, node->tuple))
                    Unlink(link, node);
                else
                    link = &node->next;
            }

            if (!IsRegisterStore(t) && !IsDeadStoreableOperation(t))
                continue;

            // t is a candidate: its dst must be a tracked indirect with no side effect worth keeping.
            Tuple *dst = t->dst;
            if (!PpSsaIsTrackedIndir(dst))
                continue;
            int saved = dst->field_28;
            if (Tuple::QuerySideEffectHelper(dst, 1))
                continue;
            if (saved == 3)
                continue;
            if (CTLS->field_11cc4 == 0) {
                Tuple *base = dst->src;
                if (base->kind == 1 && base->field_28 && ((tagSYM *)base->field_28)->kind == 1)
                    continue;
            }
            tagTUPLIST *node = CTLS->freeList;
            if (node)
                CTLS->freeList = node->next;
            else
                node = (tagTUPLIST *)getmem(8, 8);
            t->field_24 = 1;
            node->next = list;
            node->tuple = t;
            list = node;
        }

        // Drop the candidates this block marked as dead.
        tagTUPLIST **link = &list;
        while (*link != before) {
            tagTUPLIST *node = *link;
            if (node->tuple->field_24 == 0)
                Unlink(link, node);
            else
                link = &node->next;
        }
    }
    return list;
}
