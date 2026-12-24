// build: ltcg
// Merge entering register sets at a join, inserting an airlock on critical edges.
#include "tuple.h"
#include "accessors.h"

CHECKED_READ(kind)

enum tagMEMPOOL { MP_9 = 9 };
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};
struct RegInfo {
    unsigned long index;
};
struct tagSYM {
    unsigned type;
    tagSYM *source;
    char pad_8[0x18];
    unsigned long number;
    char pad_24[0x14];
    RegInfo *info;
};
struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    tagBLOCK *from;
    tagBLOCK *to;
};
struct tagBLOCK {
    tagBLOCK *prev;
    tagBLOCK *next;
    tagARC *incoming;
    tagARC *outgoing;
    char pad_10[8];
    unsigned flags;
    Tuple *first;
    Tuple *end;
    char pad_24[0x1c];
    tagBV *field_40;
    tagBV *field_44;
    tagBV *liveIn;
    tagBV *liveOut;
    tagBV *field_50;
    tagBV *field_54;
    char pad_58[0x54];
    unsigned field_ac;
    char pad_b0[0xe];
    unsigned short field_be;
};

struct ThreadState {
    char field_0[0x450];
    tagSBV *firstNode[47];      // 0x450
    tagSBV *lastNode[47];       // 0x50c
    char field_5c8[0xdf34 - 0x5c8];
    tagSYM field_df34;
    char field_df70[0xdf9c - 0xdf34 - sizeof(tagSYM)];
    tagSYM **field_df9c;
};
__declspec(thread) ThreadState tls_0;                // the thread's block

tagBV *__fastcall BvAllocPbv(tagMEMPOOL);
void __fastcall BvFreePbv(tagBV *);
void __fastcall SbvFree(tagBV *);
void __fastcall SbvCopy(tagBV *, tagBV *);
void __fastcall SbvMinus(tagBV *, tagBV *);
void __fastcall SbvSetBit(tagBV *, unsigned long);
unsigned long __fastcall SbvNext(tagBV *);
void __fastcall SbvAnd(tagBV *, tagBV *);
void __fastcall SbvOr(tagBV *, tagBV *);
tagBV *__fastcall SbvCreateFrom(tagBV *);
unsigned char __fastcall SbvCmp(tagBV *, tagBV *);
tagBLOCK *__fastcall FgInsertAirlockBlock(tagFUNC *, tagARC *, tagBLOCK *, tagBLOCK *);
tagSYMBOL *__fastcall newlabel();
Tuple *__fastcall FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
void __fastcall FgChangeSink(tagARC *, tagBLOCK *, tagFUNC *);
Tuple *__fastcall GetEnterInsertPoint(tagBLOCK *, tagSYM *, tagFUNC *);
Tuple *__fastcall CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);
tagSYM *__fastcall ColGetGlobreg(unsigned long);

// As in bitvect/storage.cpp. The linked compiler sees that it leaves the vector's register alone.
__declspec(noinline) void __fastcall SbvFreeList(tagBV *bv)
{
    if (bv->head) {
        int pool = bv->pool;
        if (tls_0.firstNode[pool])
            tls_0.lastNode[pool]->next = bv->head;
        else
            tls_0.firstNode[pool] = bv->head;
        for (tagSBV *node = bv->head; node; node = node->next) {
            if (!node->next) {
                tls_0.lastNode[pool] = node;
                break;
            }
        }
        bv->head = 0;
    }
}

// As in fg/transfer_t192.cpp.
__declspec(noinline) Tuple *__fastcall FgIsTransferTarget(Tuple *t, Tuple *target)
{
    switch (t->kind) {
    case 0x11: {
        Tuple *src = t->src;
        int label = src->kind == 4 ? src->field_24 : 0;
        return label == target->field_2c ? t : nullptr;
    }
    case 0x13: {
        if (target == t->condSetterList)
            return t;
        for (Tuple *p = (Tuple *)t->field_40; p; p = p->next) {
            if (target == p->prev)
                return p;
        }
        return nullptr;
    }
    }
    return nullptr;
}

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(MP_9);
    set->pool = 9;
    return set;
}

// The kinds 0x11 and 0x13. The mask is kept in a local: that is what keeps the "and" the original has.
static __forceinline int IsBranch(Tuple *t)
{
    int mask = (1 << t->kind) & 0xa0000;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline Tuple *FirstLabel(tagBLOCK *block)
{
    Tuple *t = block->first->next;
    while (Read_kind(t) == 0x1b)
        t = t->next;
    return t;
}

// @ 0x100cdf60 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,30,31,32,33,34,35,36,37,38,39,40,27,28,29,26,41,42,43,46,45,47,44,48/49,50,51; speed off; prio _t$1#1 34; prio _set$1#3 36; counts entry=36727000 fill @5=7167000 @6=24382000 @25=74000 @26=17065000 @33=42000 @34=0 @37=28000 @38=4000 @45=4000 @46=14000 @47=0 @48=4000 @49=12000 @50=6000 @53=6000 @54=100 @79=0 @80=2000 @85=2000 @86=100 @109=2000 @110=100 @149=30000 @150=0 @189=0 @190=102000 @217=72000 @218=0; lines docs/forced/100cdf60.txt
void __fastcall GrgAirlockEnterloads(tagFUNC *func, tagBLOCK *block, int useGlobregs)
{
    Tuple *transfer = 0;
    tagARC *arc = block->incoming;
    if (!arc || !arc->nextIn)
        return;
    tagBLOCK *airlock = 0;
    tagBV *needed = NewSet();

    tagARC *next;
    for (; arc; arc = next) {
        next = arc->nextIn;
        SbvCopy(needed, block->liveIn);
        SbvMinus(needed, arc->from->liveOut);
        if (!needed->head)
            continue;
        tagBLOCK *where = arc->from;
        if (where->outgoing->nextOut || (where->flags & 0x1000000)) {
            if (airlock) {
                // Redirect to the last airlock only if its enter operations cover this set exactly.
                tagBV *entries = NewSet();
                for (Tuple *t = airlock->first; t != airlock->end; t = t->next) {
                    if (t->opcode == 0x518) {
                        unsigned long bit = useGlobregs ? t->dst->reg->number : t->dst->sym->info->index;
                        SbvSetBit(entries, bit);
                    }
                }
                if (SbvCmp(needed, entries)) {
                    SbvFree(entries);
                    Tuple *target = FirstLabel(block);
                    for (Tuple *p = where->end->prev; p; p = p->prev) {
                        if (!IsBranch(p)) {
                            if (p->kind != 0x1b)
                                break;
                        } else {
                            transfer = FgIsTransferTarget(p, target);
                            if (transfer)
                                break;
                        }
                    }
                    Tuple *label = FirstLabel(airlock);
                    if (Read_kind(label) != KIND_LABEL)
                        label = FgMakeLabelInBlock(newlabel(), airlock);
                    Tuple::ReplaceBranchTarget(transfer, label, 1);
                    FgChangeSink(arc, airlock, func);
                    continue;
                }
                SbvFree(entries);
            }

            airlock = FgInsertAirlockBlock(func, arc, where, block);
            airlock->liveIn = SbvCreateFrom(block->liveIn);
            SbvAnd(airlock->liveIn, where->liveOut);
            airlock->liveOut = SbvCreateFrom(airlock->liveIn);
            airlock->field_be = block->field_be;
            airlock->field_ac = block->field_ac;
            airlock->flags |= 0x200;
            if (useGlobregs) {
                airlock->field_50 = SbvCreateFrom(airlock->liveIn);
                airlock->field_40 = SbvCreateFrom(block->field_40);
                SbvAnd(airlock->field_40, where->field_44);
                airlock->field_44 = SbvCreateFrom(airlock->field_40);
                airlock->field_54 = NewSet();
                SbvCopy(airlock->field_54, airlock->field_40);
            }
            where = airlock;
        }

        for (unsigned long bit = SbvNext(needed); bit != ~0ul; bit = SbvNext(0)) {
            Tuple *enter;
            if (!useGlobregs) {
                Tuple *point = GetEnterInsertPoint(where, tls_0.field_df9c[bit], func);
                enter = CmdInsertEnter(tls_0.field_df9c[bit], &tls_0.field_df34, point);
            } else {
                tagSYM *reg = ColGetGlobreg(bit);
                Tuple *point = GetEnterInsertPoint(where, reg->source, func);
                enter = CmdInsertEnter(reg->source, reg, point);
            }
            enter->dst->operandFlags |= 0x20000;
        }
        SbvOr(where->liveOut, needed);
        if (useGlobregs)
            SbvOr(where->field_50, needed);
    }
    SbvFreeList(needed);
    BvFreePbv(needed);
}
