// @ 0x1018f920 open 94% regalloc: with speed off, counts entry=1000 L38#1=1/0 L63#1=1/0 L70#1=1/0 L89#2=1/0 L105#2=1/0 L105#5=1/0 L111#1=1/0 L51#2=1/0 fill, reg _cur$1 esi, reg _flag$1 ebx, prio _flag$1 and _local$1 first, spill _n$1, about 45 instructions differ (150 before) and the cold area is close. Left: used in the original lives in eax and its slot (ours esi), n in esi (ours eax and a slot), and the constant 0 of the kind tests
// build: ltcg
// build: /GS
// gz.obj: insert the /RTCu runtime checks into a function: a flag per tracked local,
// cleared at its scope pragma, set before every definition and tested before every use
// that no definition reaches.
#include <malloc.h>
#include "accessors.h"

struct tagSYMBOL;
struct tagBLOCK;
struct tagBV;
enum tagMEMPOOL { MEMPOOL_0 = 0, MEMPOOL_8 = 8 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
    static bool EquivType(const TupleType &a, const TupleType &b);
    __forceinline unsigned BaseType() const { return (bits >> 12) & 0x1f; }
};

class Tuple {
public:
    void *vtable;                                   // 0x00
    Tuple *next;                                    // 0x04
    int opcode;                                     // 0x08
    unsigned char kind;                             // 0x0c
    unsigned char flags;                            // 0x0d
    unsigned char field_e;                          // 0x0e
    unsigned char condition;                        // 0x0f
    TupleType type;                                 // 0x10
    int field_14;                                   // 0x14
    Tuple *prev;                                    // 0x18
    unsigned field_1c;                              // 0x1c
    unsigned short line;                            // 0x20
    unsigned short field_22;                        // 0x22
    union { int field_24; struct tagSYM *sym; };    // 0x24
    struct SCOPELOCAL *locals;                      // 0x28
    int field_2c;                                   // 0x2c
    Tuple *src;                                     // 0x30
    Tuple *dst;                                     // 0x34
    int field_38;                                   // 0x38
    Tuple *field_3c;                                // 0x3c
    unsigned char get_kind();
    unsigned long get_opcode();
    static void InsertBefore(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeIntConst(TupleType, __int64);
    static Tuple *MakeUnary(unsigned long, TupleType, Tuple *, Tuple *,
                            void (__fastcall *)(Tuple *, Tuple *), Tuple *);
    static Tuple *MakeUserVar(tagSYMBOL *);
    static Tuple *FindDstSym(Tuple *, struct tagSYM *);
};

struct tagSYM {
    TupleType type;                                 // 0x00
    tagSYMBOL *symbol;                              // 0x04
    unsigned char kind;                             // 0x08
    unsigned char field_9;
    unsigned char field_a;
    unsigned char field_b;
    tagSYM *base;                                   // 0x0c
    tagSYM *equivNext;                              // 0x10
    int field_14;                                   // 0x14
    Tuple *def;                                     // 0x18
    int field_1c;                                   // 0x1c
    unsigned key;                                   // 0x20
    int size;                                       // 0x24
    int offset;                                     // 0x28
};

struct tagFUNC {
    tagSYMBOL *symbol;                              // 0x00
    char field_4[4];
    struct tagFLOWGRAPH *graph;                      // 0x08
    char field_c[0x3c];
    int baseLine;                                   // 0x48
};
struct tagFLOWGRAPH {
    tagBLOCK *first;
    tagBLOCK *last;
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;                                  // 0x1c
    Tuple *last;                                    // 0x20
};

struct SCOPELOCAL {
    SCOPELOCAL *next;                               // 0x00
    tagSYMBOL *symbol;                              // 0x04
};

struct RTCUNINIT {
    tagSYM *sym;                                    // 0x00
    unsigned idx;                                   // 0x04
    RTCUNINIT *next;                                // 0x08
};

// The thread's state; members are named after their offsets in it. The link of this file puts the variable at 0x100.
struct TlsBlock {
    char field_0[0xdcb0 - 0x100];
    int lineNumber;                                 // 0xdcb0
    char field_dcb4[8];
    int lineOffset;                                 // 0xdcbc
    char field_dcc0[0xe0b4 - 0xdcc0];
    RTCUNINIT *rtcSymList;                          // 0xe0b4
    unsigned rtcCount;                              // 0xe0b8
    unsigned rtcMaxKey;                             // 0xe0bc
    Tuple **rtcFlags;                               // 0xe0c0
};

extern __declspec(thread) TlsBlock tls_100;
extern TupleType g_103e79c4, g_103e79c8;

extern tagBV *FbvCreate(tagMEMPOOL, unsigned long);
extern void FbvSetBit(tagBV *, unsigned long);
extern unsigned char FbvTestBit(tagBV *, unsigned long);
extern void BvFreePbv(tagBV *);
extern char *getmem(unsigned, unsigned);
extern tagSYMBOL *newname(unsigned, long, unsigned short, tagMEMPOOL, int, unsigned long);
extern tagSYM *SSGetBESym(tagSYMBOL *);
extern void __fastcall RtcUninitUse(Tuple *, int, tagSYM *);
extern void __fastcall RtcUninitDef(Tuple *, int, tagSYM *);

CHECKED_READ(rtcCount)
CHECKED_READ(line)

__declspec(noinline) bool TupleType::EquivType(const TupleType &a, const TupleType &b)
{
    unsigned x = a.bits, y = b.bits, i;
    for (i = 0; i < 32; i++)
        if (((x >> i) ^ (y >> i)) & 1)
            return false;
    return true;
}

__declspec(noinline) unsigned char Tuple::get_kind()
{
    return kind;
}

__declspec(noinline) unsigned long Tuple::get_opcode()
{
    return opcode;
}

struct tagBV {
    char field_0[8];
    unsigned __int64 words[1];
};
extern const unsigned __int64 BIT_masks[64];
__declspec(noinline) unsigned char FbvTestBit(tagBV *bv, unsigned long bit)
{
    if (!(bv->words[bit >> 6] & BIT_masks[bit & 63]))
        return 0;
    return 1;
}

__declspec(noinline) void __fastcall RtcUninitDef(Tuple *t, int idx, tagSYM *)
{
    Tuple::MakeUnary(0x510, g_103e79c4, tls_100.rtcFlags[idx], Tuple::MakeIntConst(g_103e79c4, 1), Tuple::InsertBefore, t);
}

// A second caller, as the original has many: with one, the link builds g_103e79c8 into EquivType.
int IsFlagType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e79c4);
}

// The operand kinds that name a symbol. The mask is a value of its own here.
static __forceinline int IsSymbolKind(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// Two of the types that need no check at a use: g_103e79c8, and one byte of base type 6 or 7.
static __forceinline int IsUncheckedType(Tuple *t)
{
    int same = TupleType::EquivType(t->type, g_103e79c8);
    if (same)
        return same;
    return 0;
}

static __forceinline unsigned short SizeOf(Tuple *t)
{
    return (unsigned short)t->type.bits & 0xfff;
}

void __fastcall RtcUninitMakeChecks(tagFUNC *f)
{
    int depth = 0;
    if (Read_rtcCount(&tls_100) == 0)
        return;
    tagBV *tracked = FbvCreate(MEMPOOL_8, Read_rtcCount(&tls_100));
    int *indexOf = (int *)_alloca((tls_100.rtcMaxKey + 1) * sizeof(int));
    tls_100.rtcFlags = (Tuple **)getmem(8, tls_100.rtcCount * sizeof(Tuple *));
    for (unsigned i = 0; i <= tls_100.rtcMaxKey; i++)
        indexOf[i] = -1;
    for (RTCUNINIT *n = tls_100.rtcSymList; n; n = n->next) {
        FbvSetBit(tracked, n->idx);
        indexOf[n->sym->key] = n->idx;
    }
    for (unsigned i = 0; i < tls_100.rtcCount; i++)
        tls_100.rtcFlags[i] = Tuple::MakeUserVar(newname(2, 1, 1, MEMPOOL_0, 4, 0));

    Tuple *end = f->graph->last->last;
    Tuple *next;
    for (Tuple *cur = f->graph->first->marker->next; cur != end; cur = next) {
        next = cur->next;
        tls_100.lineOffset = Read_line(cur);
        if (Read_line(cur) != 0)
            tls_100.lineNumber = Read_line(cur) + f->baseLine;
        if (cur->kind == 0x16 && cur->opcode == 0x598) {
            // the pragma that opens a scope: clear the flags of its locals
            for (SCOPELOCAL *local = cur->locals; local; local = local->next) {
                for (tagSYM *member = SSGetBESym(local->symbol); member; member = member->equivNext) {
                    if (member->key <= tls_100.rtcMaxKey) {
                        int flag = indexOf[member->key];
                        if (flag != -1 && FbvTestBit(tracked, flag))
                            Tuple::MakeUnary(0x510, g_103e79c4, tls_100.rtcFlags[flag],
                                             Tuple::MakeIntConst(g_103e79c4, 0), Tuple::InsertAfter, cur);
                    }
                }
            }
        } else if (cur->flags & 1) {
            Tuple *inner;
            if (cur->kind == 0x15 && cur->opcode == 0x555)
                inner = cur->field_3c;
            else
                inner = cur;
            do {
                if (inner->flags & 1) {
                    Tuple *leaf;
                    for (leaf = inner->src; leaf; leaf = leaf->next) {
                        unsigned char kind = leaf->kind;
                        if (kind == 2) {
                            tagSYM *used = leaf->sym;
                            tagSYM *base = used->base;
                            if (base == used && (IsUncheckedType(leaf) ||
                                  ((leaf->type.BaseType() == 6 || leaf->type.BaseType() == 7) && SizeOf(leaf) == 1))) {
                                if (IsSymbolKind(leaf) && used->def)
                                    depth--;
                                continue;
                            } else {
                                if (used->key <= tls_100.rtcMaxKey) {
                                    int index = indexOf[used->key];
                                    if (index != -1 && FbvTestBit(tracked, index)) {
                                        Tuple *q = inner->src;
                                        int found = 0;
                                        int count = depth;
                                        for (; q; q = q->next) {
                                            if (q == leaf)
                                                break;
                                            if (IsSymbolKind(q) && q->sym->def)
                                                count++;
                                        }
                                        Tuple *p;
                                        for (p = cur->prev; p && count; p = p->prev) {
                                            if (Tuple::FindDstSym(p, base))
                                                found = 1;
                                            if (p->flags & 1) {
                                                for (q = p->src; q; q = q->next)
                                                    if (IsSymbolKind(q) && q->sym->def)
                                                        count++;
                                                for (q = p->dst; q; q = q->next)
                                                    if (IsSymbolKind(q) && q->sym->def)
                                                        count--;
                                            }
                                        }
                                        if (!found)
                                            RtcUninitUse(p->next, index, leaf->sym);
                                    }
                                }
                            }
                        } else if (kind == 3) {
                            for (tagSYM *part = leaf->sym->base; part; part = part->equivNext) {
                                if (part->key <= tls_100.rtcMaxKey && indexOf[part->key] != -1
                                    && FbvTestBit(tracked, indexOf[part->key]))
                                    RtcUninitDef(cur, indexOf[part->key], part);
                            }
                        }
                        if (IsSymbolKind(leaf) && leaf->sym->def)
                            depth--;
                    }
                    for (leaf = inner->dst; leaf; leaf = leaf->next) {
                        if (((1 << leaf->kind) & 6) && leaf->sym->def)
                            depth++;
                        if (leaf->kind == 2) {
                            tagSYM *defined = leaf->sym;
                            for (tagSYM *other = defined->base; other; other = other->equivNext) {
                                if (other->key <= tls_100.rtcMaxKey
                                    && (defined == other || (defined->offset < other->size + other->offset
                                                         && other->offset < defined->size + defined->offset))
                                    && indexOf[other->key] != -1 && FbvTestBit(tracked, indexOf[other->key]))
                                    RtcUninitDef(cur, indexOf[other->key], defined);
                            }
                        }
                    }
                }
            } while (cur->get_kind() == 0x15 && cur->get_opcode() == 0x555 && (inner = inner->next) != 0);
        }
    }
    BvFreePbv(tracked);
    tls_100.rtcSymList = 0;
    tls_100.rtcCount = 0;
    tls_100.rtcMaxKey = 0;
}
