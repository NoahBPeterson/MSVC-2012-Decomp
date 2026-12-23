// build: ltcg /O2 /Oy
// The reverse sweep of the new allocator. Candidate bits 0..lastCandidate
// and offset physical-register bits share a live set until each block's
// input and output sets are split.
#include "tuple.h"
#include "accessors.h"
#include <intrin.h>
#pragma intrinsic(_BitScanForward)

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
extern const unsigned long RegAttrib[];

#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
struct tagSBVNEXTPOS {
    tagSBV *node;
    BitWord remaining;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};

struct tagSYM {
    char field_0[8];
    unsigned char kind, flags;
    tagSYM *root;
    char field_10[0x10];
    unsigned regnum;
    char field_24[0x14];
    unsigned index;
    char field_3c[0x28];
};
struct Edge {
    Edge *nextOut, *nextIn;
    tagBLOCK *from, *to;
};
struct tagBLOCK {
    char field_0[0xc];
    Edge *outgoing;
    char field_10[0x10];
    Tuple *last;
    char field_24[0x94];
    unsigned number;
};
struct Blocks { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    Blocks *blocks;
};
struct BlockData {
    tagBV *in, *out, *physIn, *physOut;
    tagBV *liveIn, *liveOut, *kill, *gen, *defs;
    char field_24[0x10];
};
struct Range {
    Range *next, *prev;
    unsigned first, last;
};
struct Position {
    Position *next;
    unsigned position;
};
struct tagNCOLLIFETIME {
    char field_0[0x10];
    Range *ranges;
    Position *defs, *uses, *references;
    char field_20[0x18];
    tagSYM *preferred;
    int field_3c;
    unsigned first, last;
    char field_48[8];
    unsigned operandFlags, preferredAt;
    int field_58;
};
struct Physical {
    tagSYM *reg;
    unsigned first, last;
};
struct Availability {
    int field_0, field_4;
    unsigned last;
};
struct PoolState {
    char field_8[0x450 - 8];
    tagSBV *first[47], *last[47];
    tagBV *vectors[47];
};
struct BuildState {
    char field_0[8];
    PoolState pools;
    char field_684[0xf640 - 0x684];
    tagNCOLLIFETIME *lifetimes;
    Physical *physical;
    BlockData *data;
    tagBLOCK **blocks;
    char field_f650[8];
    Availability **availability;
    char field_f65c[0xf698 - 0xf65c];
    int maxPressure;
    int *pressure;
    char field_f6a0[0x113f4 - 0xf6a0];
    tagSYM *registers;
};
__declspec(thread) BuildState tls_0;

enum tagMEMPOOL { AnalysisPool = 8 };
// The pools are reached through a pointer the compiler knows to be set.
static __forceinline PoolState *Pools() { PoolState *pools = &tls_0.pools; __assume(pools != 0); return pools; }
char *getmem(unsigned, unsigned);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void SbvOr(tagBV *, tagBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvAnd(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
void SbvSetAll(tagBV *, unsigned long);
unsigned long SbvCount(tagBV *);
// SbvNextEx (src/bitvect/iterate.cpp) as the whole program's build sees it: it does not keep `pos`.
__declspec(noinline) unsigned long SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos)
{
    if (bv) {
        pos->node = bv->head;
        if (pos->node)
            pos->remaining = pos->node->bits;
        else
            pos->remaining = 0;
    } else if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long base, word, bit;
    if (low) {
        word = low;
        base = 0;
    } else {
        word = (unsigned long)(pos->remaining >> 32);
        base = 32;
    }
    if (!_BitScanForward(&bit, word))
        return ~0UL;
    unsigned long index = pos->node->firstBit + bit + base;
    pos->remaining &= BIT_clear_masks[index & 63];
    return index;
}
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);

void NColInitializeAvailability(unsigned);
void NColCreateAvailabilityBlockMaps(unsigned);
void NColStartAvailability(tagBV *, tagBV *, Tuple *, unsigned);
void NColTerminateAvailability(tagBV *, unsigned);
// The bodies of three callees (the first from src/ncolormd/copy.cpp): the compiler then knows which registers they
// leave alone and which arguments they do not read.
// (built for size, as in its own file)
#pragma optimize("s", on)
__declspec(noinline) int __fastcall NColMdIsCopyInstr(Tuple *t)
{
    unsigned op = t->opcode;
    if (op <= 0x327) {
        if (op >= 0x326)
            return 1;
        if (op < 0x13b)
            return 0;
        if (op <= 0x13d)
            return 1;
        if (op <= 0x141)
            return 0;
        if (op <= 0x143)
            return 1;
        if (op != 0x154 && op != 0x159)
            return 0;
    } else {
        if (op < 0x32a)
            return 0;
        if (op <= 0x32b)
            return 1;
        if (op != 0x33e && op != 0x342)
            return 0;
    }
    return ((unsigned)t->type.bits & 0x1f000) == 0x5000;
}
#pragma optimize("s", off)
#pragma optimize("t", on)
int NColSymHasPrecedingDefInSameBlock(tagSYM *, Tuple *);

// As in singletonptr.cpp, some accesses inline the lazy initialization.
class rwlock {
public:
    void AcquireExclusive();
    void Release();
};
extern rwlock *global_symtab_lock;
class AutoWriteLock {
public:
    rwlock *m_lock;
    bool locked;
    AutoWriteLock(rwlock *, char *, int);
};
__declspec(noinline) AutoWriteLock::AutoWriteLock(rwlock *lock, char *, int) : m_lock(lock), locked(true)
{
    lock->AcquireExclusive();
}
// Other callers pass other locks, so the constructor has to read its argument.
void LockOther(rwlock *other)
{
    AutoWriteLock lock(other, 0, 0);
    if (lock.locked)
        lock.m_lock->Release();
}
class InitNColPhsyregOverlapsBvs {
public:
    static tagBV **create_new_value();
};
template<class T, rwlock *&Lock, class Init>
class SingletonPtr {
public:
    T volatile value;
    operator T();
};
extern SingletonPtr<tagBV **, global_symtab_lock, InitNColPhsyregOverlapsBvs> NColPhysregOverlapsBvs;
// It names its only object instead of using `this`: the original's callers do not pass one.
template<class T, rwlock *&Lock, class Init>
__declspec(noinline) SingletonPtr<T, Lock, Init>::operator T()
{
    if (!NColPhysregOverlapsBvs.value) {
        AutoWriteLock lock(Lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = Init::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}


template<int At> static __forceinline tagBV **Overlaps()
{
    if (!NColPhysregOverlapsBvs.value) {
        // The three lock objects all have 8-byte aligned stack slots.
        AutoWriteLock lock(global_symtab_lock, 0, 0);
        if (!NColPhysregOverlapsBvs.value)
            NColPhysregOverlapsBvs.value = InitNColPhsyregOverlapsBvs::create_new_value();
        if (lock.locked)
            lock.m_lock->Release();
    }
    return NColPhysregOverlapsBvs.value;
}

CHECKED_READ(regnum)
static __forceinline tagBV *OverlapsOf(tagSYM *reg) { return NColPhysregOverlapsBvs[reg->regnum]; }

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(AnalysisPool);
    set->pool = AnalysisPool;
    return set;
}

template<int At> static __forceinline void ReturnNodes(tagBV *set)
{
    if (set->head) {
        int pool = set->pool;
        if (Pools()->first[pool])
            Pools()->last[pool]->next = set->head;
        else
            Pools()->first[pool] = set->head;
        for (tagSBV *node = set->head; node; node = node->next) {
            if (!node->next) {
                Pools()->last[pool] = node;
                break;
            }
            p = next;
        }
        set->head = 0;
    }
}

static __forceinline void ReturnHeader(tagBV *set)
{
    set->nextFree = Pools()->vectors[set->pool];
    Pools()->vectors[set->pool] = set;
}

template<int At> static __forceinline void ReturnSet(tagBV *set, bool inlineNodes)
{
    if (set) {
        if (inlineNodes)
            ReturnNodes<At>(set);
        else
            SbvFreeList(set);
        set->nextFree = Pools()->vectors[set->pool];
        Pools()->vectors[set->pool] = set;
    }
}

static __forceinline tagSBV *NewNode(tagBV *set)
{
    int pool = set->pool;
    tagSBV *node = tls_0.pools.first[pool];
    if (node) {
        tls_0.pools.first[pool] = node->next;
    } else {
        node = (tagSBV *)getmem(pool, 10 * sizeof(tagSBV));
        tagSBV *item = node + 1;
        tagSBV *end = node + 9;
        tls_0.pools.first[pool] = item;
        while (item < end) {
            item->next = item + 1;
            ++item;
        }
        tls_0.pools.last[pool] = end;
        end->next = 0;
    }
    node->firstBit = 0;
    node->bits = 0;
    node->next = 0;
    return node;
}

static __forceinline void IncludeSet(tagBV *set, tagBV *other)
{
    if (!set->head) {
        SbvCopy(set, other);
        return;
    }
    tagSBV **link = &set->head;
    tagSBV *p = *link;
    tagSBV *q = other->head;
    do {
        if (!q)
            return;
        unsigned long base = q->firstBit;
        unsigned long current = p->firstBit;
        if (current >= base) {
            if (current > base) {
                tagSBV *added = SbvAlloc(set);
                added->next = p;
                added->firstBit = base;
                *link = added;
                p = added;
            }
            p->bits |= q->bits;
            q = q->next;
        }
        link = &p->next;
        p = *link;
    } while (p);
    while (q) {
        tagSBV *node = NewNode(set);
        node->firstBit = q->firstBit;
        node->bits = q->bits;
        *link = node;
        q = q->next;
        link = &node->next;
    }
}

// SbvGetNode (src/bitvect/operations.cpp): the node that holds the bit, or 0.
template<int At> static __forceinline tagSBV *GetNode(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    for (tagSBV *node = set->head; node; node = node->next)
        if (node->firstBit >= first) {
            if (node->firstBit != first)
                return 0;
            return node;
        }
    return 0;
}

template<int At> static __forceinline bool HasBit(tagSBV *node, unsigned bit)
{
    if (!node)
        return 0;
    return (node->bits & BIT_masks[bit & 63]) != 0;
}

template<int At> static __forceinline bool IsSet(tagBV *set, unsigned bit)
{
    return HasBit<At == 1 ? 1 : 2>(GetNode<At + 10>(set, bit), bit);
}

template<int At> static __forceinline void RemoveBit(tagBV *set, unsigned bit)
{
    tagSBV *node = GetNode<At>(set, bit);
    if (node) {
        node->bits &= BIT_clear_masks[bit & 63];
        if (!node->bits)
            SbvFreeNode(set, node);
    }
}

// SbvGetOrAddNode (src/bitvect/insert.cpp)
template<int At> static __forceinline tagSBV *GetOrAddNode(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV **link = &set->head;
    tagSBV *node = *link;
    while (node) {
        if (node->firstBit >= first) {
            if (node->firstBit == first)
                return node;
            break;
        }
        link = &node->next;
        node = *link;
    }
    node = SbvAlloc(set);
    node->firstBit = first;
    node->next = *link;
    *link = node;
    return node;
}

template<int At> static __forceinline void AddBit(tagBV *set, unsigned bit)
{
    tagSBV *node = GetOrAddNode<At>(set, bit);
    node->bits |= BIT_masks[bit & 63];
}

// The hot loops inline the continuation of SbvNextEx.
template<int At> static __forceinline unsigned long NextBit(tagSBVNEXTPOS *pos)
{
    if (!pos->remaining) {
        if (!pos->node)
            return ~0UL;
        pos->node = pos->node->next;
        if (!pos->node)
            return ~0UL;
        pos->remaining = pos->node->bits;
    }
    unsigned long low = (unsigned long)pos->remaining;
    unsigned long word, base;
    if (low) {
        base = 0;
        word = low;
    } else {
        base = 32;
        word = (unsigned long)(pos->remaining >> 32);
    }
    unsigned long bit, next;
    if (_BitScanForward(&bit, word)) {
        bit += base;
        next = pos->node->firstBit + bit;
        pos->remaining &= BIT_clear_masks[next & 63];
    } else {
        next = ~0UL;
    }
    return next;
}

static __forceinline tagNCOLLIFETIME *Life(unsigned index) { tagNCOLLIFETIME *life = tls_0.lifetimes + index; __assume(life != 0); return life; }
static __forceinline Range *Read_ranges(const tagNCOLLIFETIME *life) { return life->ranges; }
template<int At> static __forceinline void OpenRange(tagNCOLLIFETIME *life, unsigned position)
{
    Range *range = (Range *)getmem(AnalysisPool, sizeof(Range));
    range->first = position;
    range->last = position;
    Range *old = life->ranges;
    if (old) {
        range->next = old;
        old->prev = range;
    }
    life->ranges = range;
}

static __forceinline void EndAt(unsigned &last, unsigned position)
{
    if (!last)
        last = position;
}

static __forceinline void Record(Position *&list, unsigned position)
{
    Position *entry = (Position *)getmem(AnalysisPool, sizeof(Position));
    entry->position = position;
    entry->next = list;
    list = entry;
}

template<int At> static __forceinline void RecordReference(tagNCOLLIFETIME *life, unsigned position, bool isDef)
{
    if (!life->last)
        life->last = position;
    life->first = position;
    if (isDef)
        Record(life->defs, position);
    else
        Record(life->uses, position);
    Record(life->references, position);
}

static __forceinline bool TrackRegister(unsigned reg)
{
    return reg < 0x161 && (reg > 0x57 || reg < 0x53);
}
// Reads of a register's number and of an operand's kind. Each place reads again, as in the original.
static __forceinline unsigned RootOf(const tagSYM *reg) { const tagSYM *root = reg->root; __assume(root != 0); return Read_regnum(root); }
static __forceinline unsigned char KindOf(const Tuple *t) { unsigned char kind = t->kind; __assume(kind < 32); return kind; }
// The accessors check with an assertion what they are given.
static __forceinline tagSYM *RegOf(const Tuple *t)
{
    __assume(t->kind == KIND_REG);
    return t->reg;
}
static __forceinline tagBLOCK *BlockOf(const Tuple *t)
{
    __assume(t->kind == KIND_BLOCK);
    return (tagBLOCK *)t->reg;
}
#define IS_TRACKED(reg) (Read_regnum(reg) < 0x161 && (Read_regnum(reg) < 0x53 || Read_regnum(reg) > 0x57))

template<int At> static __forceinline void Terminate(tagBV *set, unsigned position)
{
    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(set, &pos); bit != ~0UL; bit = NextBit<At>(&pos)) {
        Availability *avail = tls_0.availability[bit];
        if (!avail->last)
            avail->last = position;
    }
}

// The physical registers among the bits of a block's set, as a set of register numbers.
template<int At> static __forceinline tagBV *RegistersOf(tagBV *bits, unsigned lastCandidate)
{
    tagBV *result = NewSet();
    tagSBVNEXTPOS pos;
    for (unsigned long bit = SbvNextEx(bits, &pos); bit != ~0UL; bit = SbvNextEx(0, &pos)) {
        tagSYM *reg = tls_0.physical[bit - lastCandidate].reg;
        SbvSetBit(result, reg->regnum);
    }
    return result;
}

// Along a real edge only changed live bits matter. Across a gap the
// caller has already split the candidate ranges, so only reconcile
// physical bits in the differences.
template<int At> static __forceinline void Reconcile(tagBV *out, tagBV *live, tagBV *scratch, tagBV *candidateBits,
                                    tagBV *changed, tagBV *busy, unsigned position,
                                    unsigned lastCandidate, bool connected)
{
    if (!SbvCmp(out, live)) {
        SbvCopy(scratch, out);
        if (!connected)
            SbvMinus(scratch, candidateBits);
        SbvMinus(scratch, live);
        tagSBVNEXTPOS entering;
        for (unsigned long bit = SbvNextEx(scratch, &entering); bit != ~0UL; bit = SbvNextEx(0, &entering)) {
            if (connected && bit <= lastCandidate) {
                OpenRange<At + 10>(tls_0.lifetimes + bit, position - 1);
            } else {
                tagSYM *reg = tls_0.physical[bit - lastCandidate].reg;
                NColTerminateAvailability(NColPhysregOverlapsBvs[reg->regnum], position);
                SbvSetBit(busy, reg->regnum);
            }
        }
        SbvCopy(scratch, live);
        if (!connected)
            SbvMinus(scratch, candidateBits);
        SbvMinus(scratch, out);
        tagSBVNEXTPOS leaving;
        for (unsigned long bit = SbvNextEx(scratch, &leaving); bit != ~0UL; bit = SbvNextEx(0, &leaving)) {
            if (connected && bit <= lastCandidate) {
                Life(bit)->ranges->first = position;
            } else {
                tagSYM *reg = tls_0.physical[bit - lastCandidate].reg;
                SbvOr(changed, NColPhysregOverlapsBvs[reg->regnum]);
                SbvClrBit(busy, reg->regnum);
            }
        }
    }
}

// Does control flow from one block straight into the other?
static __forceinline int Reaches(const tagBLOCK *from, const tagBLOCK *to)
{
    for (const Edge *edge = from->outgoing; edge; edge = edge->nextOut)
        if (edge->to == to)
            return 1;
    return 0;
}

// @ 0x100d7220 forced lines docs/forced/100d7220.txt
void NColBuildInfo(tagFUNC *func, unsigned position, unsigned lastCandidate)
{
    NColInitializeAvailability(position);
    unsigned block = func->blocks->last->number;
    tagBV *changed = NewSet();
    tagBV *live = NewSet();
    tagBV *busy = NewSet();
    tagBV *scratch = NewSet();
    tagBV *liveIn = NewSet();
    tagBV *candidateBits = NewSet();
    SbvSetAll(candidateBits, lastCandidate + 1);
    int pressure = 0;
    tls_0.maxPressure = 0;

    for (Tuple *t = func->blocks->last->last; t; t = t->prev, --position) {
        if (!(t->flags & TUPLE_IS_INSTR)) {
            // In a block marker the register slot holds the block itself.
            if (KindOf(t) != KIND_BLOCK || !BlockOf(t) || !block)
                continue;
            // Count each new source made live since the last boundary. A kill
            // removes its bit without decrementing this pressure counter.
            tls_0.pressure[block] = pressure;
            if (pressure > tls_0.maxPressure)
                tls_0.maxPressure = pressure;

            // The previous block can extend ranges through this marker only
            // if its successor list actually reaches the block we just scanned.
            --block;
            BlockData *data = tls_0.data + block;
            const tagBLOCK *next = BlockOf(t);
            int connected;
            for (const Edge *edge = tls_0.blocks[block]->outgoing; ; edge = edge->nextOut) {
                if (!edge) {
                    connected = 0;
                    break;
                }
                if (edge->to == next) {
                    connected = 1;
                    break;
                }
            }

            if (tagBV *kill = data->kill) {
                ReturnNodes<1>(kill);
                ReturnHeader(kill);
            }
            data->kill = 0;
            if (tagBV *gen = data->gen) {
                ReturnNodes<2>(gen);
                ReturnHeader(gen);
            }
            data->gen = 0;
            if (tagBV *defs = data->defs) {
                ReturnNodes<3>(defs);
                ReturnHeader(defs);
            }
            data->defs = 0;
            if (tagBV *set = data->liveIn) {
                SbvFreeList(set);
                ReturnHeader(set);
                data->liveIn = 0;
                if (tagBV *other = data->liveOut) {
                    SbvFreeList(other);
                    ReturnHeader(other);
                }
                data->liveOut = 0;
            }
            SbvCopy(liveIn, data->in);
            tagBV *out = data->out;
            if (connected) {
                Reconcile<2>(out, live, scratch, candidateBits, changed, busy, position, lastCandidate, true);
            } else {
                // Break all candidate ranges across the gap, including common
                // bits. Physical availability only changes at differences.
                SbvCopy(scratch, live);
                SbvAnd(scratch, candidateBits);
                tagSBVNEXTPOS closing;
                for (unsigned long bit = SbvNextEx(scratch, &closing); bit != ~0UL; bit = SbvNextEx(0, &closing))
                    Life(bit)->ranges->first = position;

                SbvCopy(scratch, out);
                SbvAnd(scratch, candidateBits);
                tagSBVNEXTPOS opening;
                for (unsigned long bit = SbvNextEx(scratch, &opening); bit != ~0UL; bit = SbvNextEx(0, &opening))
                    OpenRange<3>(tls_0.lifetimes + bit, position - 1);
                Reconcile<1>(out, live, scratch, candidateBits, changed, busy, position, lastCandidate, false);
            }
            if (changed->head) {
                NColStartAvailability(changed, busy, 0, position - 1);
                SbvFreeList(changed);
            }
            SbvCopy(live, out);
            pressure = SbvCount(live);
            SbvCopy(scratch, data->in);
            SbvAnd(data->in, candidateBits);
            SbvMinus(scratch, data->in);
            data->physIn = RegistersOf<1>(scratch, lastCandidate);
            SbvCopy(scratch, data->out);
            SbvAnd(data->out, candidateBits);
            SbvMinus(scratch, data->out);
            data->physOut = RegistersOf<1>(scratch, lastCandidate);
            continue;
        }

        // Visit definitions before uses. A read-modify-write keeps its
        // incoming value live, as can a definition of part of a symbol.
        for (Tuple *dst = t->dst; dst; dst = dst->next) {
            if (KindOf(dst) != KIND_REG) {
                if (KindOf(dst) == 10) {
                    // Kind 10 carries a register mask in the symbol slot.
                    tagBV *mask = (tagBV *)dst->sym;
                    tagSBVNEXTPOS pos;
                    for (unsigned long bit = SbvNextEx(mask, &pos); bit != ~0UL; bit = NextBit<9>(&pos)) {
                        if (!(RegAttrib[bit] & 2))
                            tls_0.registers[bit].flags |= 0x10;
                        unsigned number = Read_regnum(&tls_0.registers[bit]);
                        if (number < 0x161 && (number > 0x57 || number < 0x53))
                            IncludeSet(changed, Overlaps<2>()[bit]);
                    }
                }
                continue;
            }
            tagSYM *sym = dst->sym;
            unsigned index = sym->root->index;
            if (!RegOf(dst)) {
                tagNCOLLIFETIME *life = tls_0.lifetimes + index;
                if (life->operandFlags) {
                    unsigned &flags = t->src->operandFlags;
                    flags = (flags & ~0x1c00u) | ((life->operandFlags << 10) & 0x1c00);
                }
                if (!IsSet<1>(live, index)) {
                    SbvSetBit(live, index);
                    OpenRange<1>(life, position);
                }
                if (!Tuple::FindSrcSym(t, sym) && (sym->root == sym ||
                    (!SbvTestBit(liveIn, index) && !NColSymHasPrecedingDefInSameBlock(sym, t)))) {
                    RemoveBit<3>(live, index);
                    if (NColMdIsCopyInstr(t) && KindOf(t->src) == KIND_REG &&
                        t->src->reg && t->src->reg->kind == 1) {
                        life->preferred = t->src->reg->root;
                        life->preferredAt = position;
                    }
                }
                life->ranges->first = position;
                RecordReference<1>(life, position, true);
            } else {
                if (!IS_TRACKED(RegOf(dst)))
                    continue;
                if (!(RegAttrib[RootOf(RegOf(dst))] & 2)) {
                    tls_0.registers[RootOf(RegOf(dst))].flags |= 0x10;
                    tls_0.registers[Read_regnum(RegOf(dst))].flags |= 0x10;
                }
                tagBV *overlaps;
                if (sym->kind == 1) {
                    overlaps = OverlapsOf(RegOf(dst));
                } else {
                    tagSYM *reg = tls_0.physical[index].reg;
                    if (Tuple::FindSrcSym(t, sym) || (sym->root != sym &&
                        (SbvTestBit(liveIn, lastCandidate + index) || NColSymHasPrecedingDefInSameBlock(sym, t))))
                        continue;
                    RemoveBit<1>(live, lastCandidate + index);
                    RemoveBit<2>(busy, reg->regnum);
                    { tagBV **slot = &Overlaps<1>()[reg->regnum]; overlaps = *slot; }
                }
                SbvOr(changed, overlaps);
            }
        }
        if (changed->head) {
            Terminate<1>(changed, position + 1);
            NColStartAvailability(changed, busy, t, position);
            ReturnNodes<9>(changed);
        }

        for (Tuple *src = t->src; src; src = src->next) {
            if (KindOf(src) != KIND_REG)
                continue;
            tagSYM *sym = src->sym->root;
            unsigned index = sym->index;
            if (!RegOf(src)) {
                tagNCOLLIFETIME *life = tls_0.lifetimes + index;
                life->operandFlags = (src->operandFlags >> 10) & 7;
                src->operandFlags &= ~0x1c00u;
                src->ud_link = 0;
                if (IsSet<3>(live, sym->index)) {
                    life->ranges->first = position;
                } else {
                    AddBit<3>(live, sym->index);
                    ++pressure;
                    OpenRange<2>(life, position);
                    if (NColMdIsCopyInstr(t) && KindOf(t->dst) == KIND_REG &&
                        t->dst->reg && t->dst->reg->kind == 1) {
                        life->preferred = t->dst->reg->root;
                        life->preferredAt = position;
                    }
                }
                RecordReference<1>(life, position, false);
            } else {
                if (sym->kind == 1 || !IS_TRACKED(RegOf(src)))
                    continue;
                unsigned bit = lastCandidate + index;
                if (!IsSet<2>(live, bit)) {
                    AddBit<1>(live, bit);
                    ++pressure;
                    tagSYM *reg = tls_0.physical[index].reg;
                    Terminate<2>(Overlaps<2>()[reg->regnum], position);
                    AddBit<2>(busy, reg->regnum);
                }
            }
        }
    }

    // The original returns five headers here, leaving busy in the analysis pool.
    SbvFree(changed);
    SbvFree(live);
    SbvFree(scratch);
    SbvFree(liveIn);
    SbvFree(candidateBits);
    NColCreateAvailabilityBlockMaps(func->blocks->last->number);
}
