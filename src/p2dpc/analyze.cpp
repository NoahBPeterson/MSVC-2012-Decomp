// build: ltcg
// Points-to sets for the data-parallel code generator.
#include "pool.h"
#include <map>

enum tagMEMPOOL { Permanent, Scratch = 8 };
struct tagBV { void *head; signed char pool; };
struct tagSBVNEXTPOS { void *node; unsigned bits[2]; };
struct tagFBVNEXTPOS { unsigned field_0, field_4, field_8, field_c; tagBV *bv; };
tagBV *BvAllocPbv(tagMEMPOOL);
unsigned long SbvNextEx(tagBV *, tagSBVNEXTPOS *);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvCopy(tagBV *, tagBV *);
void SbvOr(tagBV *, tagBV *);
unsigned char SbvCmp(tagBV *, tagBV *);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
void FbvSetAll(tagBV *, unsigned long);
void FbvClrBit(tagBV *, unsigned long);
unsigned char FbvTestBit(tagBV *, unsigned long);
unsigned long FbvNextEx(tagBV *, tagFBVNEXTPOS *);
void freemem(tagMEMPOOL);

class Tuple;
struct SymInfo { char pad[0x20]; unsigned flags; };
struct tagSYM {
    unsigned type;
    SymInfo *info;                       // 0x4
    unsigned char kind;
    char pad_9[3];
    tagSYM *base;                        // 0xc
    tagSYM *next;                        // 0x10
    int field_14;
    Tuple *def;                          // 0x18
    int field_1c;
    unsigned key;                        // 0x20
    char pad_24[0x14];
    unsigned tag;                        // 0x38
    tagBV *pointsTo;                     // 0x3c
    tagBV *deps;                         // 0x40
    tagBV *loads;                        // 0x44
    tagBV *stores;                       // 0x48
    unsigned char access, read, written;  // 0x4c..0x4e
    char pad_4f;
    unsigned char flags;                 // 0x50
    char pad_51[0x13];

    // The same test as Aggregate, which TrackDep calls; Analyze has it inline.
    __forceinline bool IsAggregate() const {
        unsigned baseType = (type >> 12) & 31;
        return baseType == 6 || baseType == 7;
    }
    bool Aggregate() const {
        unsigned baseType = (type >> 12) & 31;
        return baseType == 6 || baseType == 7;
    }
};
struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    int field_8;
    tagSYM symbols[1];
};
struct SymTable { char pad[0x10]; SymChunk *chunks; };
// The standalone LTCG link places this part of the thread block at +0x110.
struct AnalyzeTls {
    char field_110[0x11534 - 0x110];
    SymTable *symbols;                   // 0x11534
};
extern __declspec(thread) AnalyzeTls tls_110;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char pad_e[0x16];
    tagSYM *sym;                         // 0x24
    char pad_28[8];
    Tuple *src, *dst;
    char pad_38[0x10];
    unsigned short intrinsic;            // 0x48
    // The mask is spelled out twice so that it stays a value (`and`, not `test`), as in most uses in the original.
    __forceinline int HasSymbol() const
    {
        if ((1 << kind) & 6)
            return (1 << kind) & 6;
        return 0;
    }
};
struct Block { char pad[0x1c]; Tuple *first; };
struct Blocks { Block *first; };
struct tagFUNC { char pad[8]; Blocks *blocks; };
struct ShaderState {
    char pad[0x40];
    unsigned count;
    char pad_44[0x18];
    int field_5c;                        // 0x5c
};
struct ptrInfo {
    int field_0;                         // 0x0
    int mode;                            // 0x4
    int field_8;
    int unused, readOnly;                // 0xc, 0x10
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<8, std::pair<unsigned, ptrInfo> > > TagMap;
tagSYM *SymKeyToSym(unsigned long);
extern "C" int sub_10234a50(Tuple *);
extern "C" int sub_10234a20(tagSYM *);
extern "C" ShaderState *sub_102342d0();

// The intrinsic's argument number `which` (1 or 2) for the two-pointer copies, else the pointer argument.
// @ 0x10234230 exact
extern "C" __declspec(noinline) Tuple *sub_10234230(Tuple *t, unsigned which)
{
    switch (t->intrinsic) {
    case 0x94e:
    case 0x96d: case 0x96e: case 0x96f: case 0x970: case 0x971: case 0x972:
    case 0xb7e: case 0xb7f: case 0xb80: case 0xb81:
        return t->src;
    case 0x9d1:
    case 0xa18:
        return t->src->next->next;
    case 0xb7c:
    case 0xb7d:
        if (which == 1)
            return t->src;
        return t->src->next;
    case 0x96c: case 0x982: case 0x98e: case 0x9b9: case 0x9c1: case 0x9c7:
    case 0x9d8: case 0xa00: case 0xa08: case 0xa0e: case 0xa1f:
        return t->src->next;
    }
    return 0;
}

// Intrinsics that read through their pointer argument.
// @ 0x102348c0 exact
extern "C" __declspec(noinline) int sub_102348c0(unsigned short id)
{
    switch (id) {
    case 0x96d: case 0x96e: case 0x96f: case 0x970: case 0x971: case 0x972:
    case 0xb7e: case 0xb7f: case 0xb80: case 0xb81:
        return 1;
    }
    return 0;
}

// @ 0x102348a0 exact
extern "C" __declspec(noinline) int sub_102348a0(tagSYM *s)
{
    SymInfo *info = s->base->info;
    if (info)
        return info->flags & 0x10000000;
    return 0;
}

class PointsToAnalysis {
    tagFUNC *func;
    char pad_4[8];
    TagMap *tags;
    int field_10;
    unsigned count;
    tagBV *tracked;
    void TrackSym(tagSYM *);
    int TrackMultiDep(tagSYM *, tagSYM *);
    int TrackDep(tagSYM *, tagSYM *);
    void WalkSDSU(tagSYM *, Tuple *, int, int);
    void WalkMBAssignSDSU(tagSYM *, tagSYM *);
    void WalkSrcs(tagSYM *, Tuple *, int, int);
    __forceinline void TrackAccess(tagSYM *sym) {
        TrackSym(sym);
        if (sym->def)
            WalkSDSU(sym, sym->def, 0, 0);
    }
public:
    void Analyze();
};

// The three dependency helpers never read `this`; the whole-program link knows it, so Analyze does not load ecx
// for them. Keeping TrackMultiDep here also lets WalkMBAssignSDSU reuse ecx for the definition.
__declspec(noinline) int PointsToAnalysis::TrackMultiDep(tagSYM *a, tagSYM *b)
{
    int changed = 0;
    if (!SbvTestBit(a->deps, b->key)) {
        SbvSetBit(a->deps, b->key);
        changed = 1;
    }
    if (!b->base->read) {
        b->base->read = 1;
        changed = 1;
    }
    if (!a->base->written) {
        a->base->written = 1;
        changed = 1;
    }
    return changed;
}

__declspec(noinline) int PointsToAnalysis::TrackDep(tagSYM *a, tagSYM *b)
{
    int aggregate = a->Aggregate();
    if (b->Aggregate() && aggregate)
        return TrackMultiDep(a, b);
    if (SbvTestBit(a->deps, b->key))
        return 0;
    SbvSetBit(a->deps, b->key);
    return 1;
}

// @ 0x10237990 forced 0,3,1,2,4,5; frame align on
__declspec(noinline) void PointsToAnalysis::WalkMBAssignSDSU(tagSYM *a, tagSYM *b)
{
    Tuple *def;
    while ((def = b->def) != 0) {
        if (def->src->kind == 6)
            return;
        b = def->src->sym->base;
    }
    TrackMultiDep(a, b);
}

static __forceinline tagBV *NewSet(tagMEMPOOL pool)
{
    tagBV *set = BvAllocPbv(pool);
    set->pool = (signed char)pool;
    return set;
}

static __forceinline int Merge(tagBV *&set, tagBV *other, tagBV *&scratch)
{
    SbvCopy(scratch, set);
    SbvOr(scratch, other);
    if (SbvCmp(set, scratch))
        return 0;
    tagBV *old = set;
    set = scratch;
    scratch = old;
    return 1;
}

// @ 0x1022b360 open 96% regalloc: the stack homes of this, the tuple and the set iterators, and the registers of the dependency and tag walks
void PointsToAnalysis::Analyze()
{
    for (SymChunk *chunk = tls_110.symbols->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->symbols; s < chunk->end; ++s) {
            if (s->kind == 0x10)
                continue;
            s->flags &= ~5;
            s->access &= ~3;
            s->pointsTo = 0;
            s->deps = 0;
            s->loads = 0;
            s->stores = 0;
            s->read = s->written = 0;
        }
    }
    tracked = NewSet(Scratch);
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0x12) {
            unsigned short id = t->intrinsic;
            if (id == 0xb7c || id == 0xb7d) {
                tagSYM *a = sub_10234230(t, 1)->sym;
                tagSYM *b = sub_10234230(t, 2)->sym;
                if (id == 0xb7c) {
                    a->access |= 1;
                    b->access |= 2;
                } else {
                    a->access |= 2;
                    b->access |= 1;
                }
                a->flags |= 1;
                b->flags |= 1;
                TrackAccess(a);
                TrackAccess(b);
            } else {
                Tuple *arg = sub_10234230(t, 1);
                if (arg) {
                    tagSYM *s = arg->sym;
                    s->access |= 2;
                    if (sub_102348c0(id))
                        s->access |= 1;
                    s->flags |= 1;
                    TrackAccess(s);
                }
            }
            continue;
        }
        Tuple *dst = t->dst;
        if (!dst)
            continue;
        unsigned op = t->opcode;
        if (dst->kind == 6) {
            tagSYM *address = dst->src->sym;
            address->flags |= 1;
            address->access |= 2;
            Tuple *src = t->src;
            TrackAccess(address);
            if (src->HasSymbol() && (sub_10234a50(src) || op == 0x525)) {
                tagSYM *value = src->sym;
                if (value->def)
                    WalkSDSU(address, value->def, 1, 0);
                else {
                    TrackSym(value);
                    SbvSetBit(address->stores, value->key);
                }
            }
        } else if (t->src->kind == 6) {
            tagSYM *address = t->src->src->sym;
            address->flags |= 1;
            address->access |= 1;
            TrackAccess(address);
            tagSYM *value = dst->sym;
            if (!value->def) {
                int pointer = sub_10234a20(value);
                if (op == 0x525) {
                    value = value->base;
                    pointer = 1;
                }
                if (pointer) {
                    TrackSym(value);
                    SbvSetBit(value->loads, address->key);
                }
            }
        } else if (op == 0x525 && (!dst->HasSymbol() || !dst->sym->def)) {
            tagSYM *base = dst->sym->base;
            if (!sub_102348a0(base)) {
                tagSYM *other = t->src->sym->base;
                TrackSym(base);
                WalkMBAssignSDSU(base, other);
            }
        } else if (sub_10234a50(dst) && (!dst->HasSymbol() || !dst->sym->def) &&
                   (op == 0x510 || op == 0x50d || op == 0x52c || op == 0x52d || op == 0x552)) {
            tagSYM *d = dst->sym;
            TrackSym(d);
            WalkSrcs(d, t, 0, 0);
        }
    }

    // Close the dependency relation and propagate indirect reads and writes.
    tagBV *scratch = NewSet(Scratch);
    tagBV *deps = NewSet(Scratch);
    tagSBVNEXTPOS symbols, targets;
    int changed;
    do {
        changed = 0;
        for (unsigned long key = SbvNextEx(tracked, &symbols); key != -1UL; key = SbvNextEx(0, &symbols)) {
            tagSYM *s = SymKeyToSym(key);
            if (s->pointsTo->head && !(s->flags & 1))
                s->flags |= 1;
            tagBV *old = s->deps;
            SbvCopy(deps, old);
            tagSBVNEXTPOS direct;
            for (unsigned long k = SbvNextEx(old, &direct); k != -1UL; k = SbvNextEx(0, &direct)) {
                tagSYM *d = SymKeyToSym(k);
                if (SbvTestBit(tracked, d->key) && Merge(deps, d->deps, scratch))
                    changed = 1;
            }
            s->deps = deps;
            deps = old;
            if (s->loads->head) {
                tagSBVNEXTPOS loads, from;
                for (unsigned long k = SbvNextEx(s->loads, &loads); k != -1UL; k = SbvNextEx(0, &loads)) {
                    tagSYM *addr = SymKeyToSym(k);
                    if (!SbvTestBit(tracked, addr->key))
                        continue;
                    for (unsigned long p = SbvNextEx(addr->pointsTo, &from); p != -1UL; p = SbvNextEx(0, &from)) {
                        tagSYM *value = SymKeyToSym(p);
                        if (!sub_102348a0(value->base) && !(value->base->flags & 2))
                            changed |= TrackDep(s, value);
                    }
                }
            }
            tagBV *stores = s->stores;
            if (stores->head) {
                tagSBVNEXTPOS to, values;
                for (unsigned long p = SbvNextEx(s->pointsTo, &to); p != -1UL; p = SbvNextEx(0, &to)) {
                    tagSYM *dest = SymKeyToSym(p);
                    TrackSym(dest);
                    if (!sub_102348a0(dest->base) && !(dest->base->flags & 2)) {
                        for (unsigned long k = SbvNextEx(stores, &values); k != -1UL; k = SbvNextEx(0, &values))
                            changed |= TrackDep(dest, SymKeyToSym(k));
                    }
                }
            }
            tagSBVNEXTPOS indirect;
            for (unsigned long k = SbvNextEx(s->deps, &indirect); k != -1UL; k = SbvNextEx(0, &indirect)) {
                tagSYM *d = SymKeyToSym(k);
                if (SbvTestBit(tracked, d->key) && Merge(s->pointsTo, d->pointsTo, scratch)) {
                    s->flags |= 1;
                    changed = 1;
                }
            }
            if (s->access & 1) {
                for (unsigned long k = SbvNextEx(s->pointsTo, &targets); k != -1UL; k = SbvNextEx(0, &targets)) {
                    tagSYM *d = SymKeyToSym(k);
                    if (!d->read) {
                        d->read = 1;
                        changed = 1;
                    }
                }
            }
            if (s->access & 2) {
                for (unsigned long k = SbvNextEx(s->pointsTo, &targets); k != -1UL; k = SbvNextEx(0, &targets)) {
                    tagSYM *d = SymKeyToSym(k);
                    if (!d->written) {
                        d->written = 1;
                        changed = 1;
                    }
                }
            }
            tagSYM *base = s->base;
            if ((s->flags & 1) && s != base && base->read) {
                TrackSym(base);
                SbvCopy(scratch, base->pointsTo);
                SbvOr(scratch, s->pointsTo);
                if (!SbvCmp(base->pointsTo, scratch)) {
                    SbvCopy(base->pointsTo, scratch);
                    base->flags |= 5;
                    changed = 1;
                }
            }
            if ((s->flags & 1) && s->written && s->base->next) {
                s->flags |= 4;
                for (tagSYM *member = s; member; member = member->next) {
                    if (!sub_10234a20(member))
                        continue;
                    TrackSym(member);
                    SbvCopy(scratch, member->pointsTo);
                    SbvOr(scratch, s->pointsTo);
                    if (!SbvCmp(member->pointsTo, scratch)) {
                        SbvCopy(member->pointsTo, scratch);
                        member->flags |= 1;
                        changed = 1;
                    }
                }
            }
        }
    } while (changed);

    tagBV *notWritten = FbvCreate(Scratch, count + 1);
    FbvSetAll(notWritten, count + 1);
    FbvClrBit(notWritten, 0);
    tagBV *notRead = FbvCreate(Scratch, count + 1);
    FbvSetAll(notRead, count + 1);
    FbvClrBit(notRead, 0);
    for (SymChunk *chunk = tls_110.symbols->chunks; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->symbols; s < chunk->end; ++s) {
            if (s->kind == 0x10)
                continue;
            if ((s->flags & 1) && (s->base->next || s->IsAggregate()))
                s->base->flags |= 4;
            if (!(s->access & 3))
                continue;
            tagBV *set = s->pointsTo;
            s->pointsTo = NewSet(Permanent);
            SbvCopy(s->pointsTo, set);
            if (s->access & 2) {
                for (unsigned long k = SbvNextEx(set, &symbols); k != -1UL; k = SbvNextEx(0, &symbols)) {
                    tagSYM *d = SymKeyToSym(k);
                    if (d->flags & 2)
                        FbvClrBit(notWritten, d->tag);
                }
            }
            if (s->access & 1) {
                for (unsigned long k = SbvNextEx(set, &targets); k != -1UL; k = SbvNextEx(0, &targets)) {
                    tagSYM *d = SymKeyToSym(k);
                    if (d->flags & 2)
                        FbvClrBit(notRead, d->tag);
                }
            }
        }
    }
    tagFBVNEXTPOS pos;
    unsigned tag;
    for (tag = FbvNextEx(notWritten, &pos); tag != -1U; tag = FbvNextEx(0, &pos)) {
        int unused = FbvTestBit(notRead, tag);
        FbvClrBit(notRead, tag);
        TagMap::iterator it = tags->find(tag);
        if (unused)
            it->second.unused = 1;
        else
            it->second.readOnly = 1;
        if (it->second.mode == 1 && sub_102342d0()->count < 128 && (!it->second.field_0 || unused)) {
            it->second.mode = 0;
            ++sub_102342d0()->count;
        }
    }
    for (tag = FbvNextEx(notRead, &pos); tag != -1U; tag = FbvNextEx(0, &pos)) {
        TagMap::iterator it = tags->find(tag);
        if (it->second.mode == 1)
            it->second.mode = 2;
    }

    // Transfer pointer flags to untracked definitions.
    for (Tuple *t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        Tuple *dst = t->dst;
        unsigned op = t->opcode;
        if (!dst || !dst->HasSymbol() || !dst->sym->def)
            continue;
        tagSYM *d = dst->sym;
        if ((op == 0x510 || op == 0x525) && t->src->kind == 6) {
            tagBV *set = t->src->src->sym->pointsTo;
            for (unsigned long k = SbvNextEx(set, &symbols); k != -1UL; k = SbvNextEx(0, &symbols)) {
                if (!(SymKeyToSym(k)->flags & 5))
                    continue;
                if (!SbvTestBit(tracked, d->key) && sub_10234a20(d) && !(d->flags & 1))
                    d->flags |= 1;
                else if (op == 0x525 && !SbvTestBit(tracked, d->key) && !(d->flags & 4))
                    d->flags |= 4;
            }
        } else if (op == 0x510 || op == 0x52c || op == 0x52d || op == 0x50d || op == 0x552) {
            int pointer = 0;
            for (Tuple *src = t->src; src; src = src->next)
                if (src->kind == 3 || (src->HasSymbol() && sub_10234a50(src) && (src->sym->flags & 1)))
                    pointer = 1;
            if (!SbvTestBit(tracked, dst->sym->key) && !(dst->sym->flags & 1) && pointer && sub_10234a50(dst))
                dst->sym->flags |= 1;
        } else if (op == 0x525 && t->src->HasSymbol()) {
            tagSYM *base = dst->sym->base;
            tagSYM *src = t->src->sym->base;
            if (!SbvTestBit(tracked, base->key) && (src->flags & 4) && !(base->flags & 4))
                base->flags |= 4;
        }
    }

    Tuple *t;
    for (t = func->blocks->first->first; t; t = t->next) {
        if (!(t->flags & 1))
            continue;
        if (t->opcode == 0x510 || t->opcode == 0x525) {
            Tuple *other = t->dst;
            Tuple *mem;
            if (other->kind == 6) {
                mem = other;
                other = t->src;
            } else {
                mem = t->src;
                if (mem->kind != 6)
                    continue;
            }
            if (!mem)
                continue;
            if (!mem->src->sym->pointsTo->head) {
                sub_102342d0()->field_5c = 0;
                if (mem == t->dst)
                    break;
            }
            if (other->HasSymbol() && (other->sym->flags & 1))
                sub_102342d0()->field_5c = 0;
        } else if (t->kind == 0x12) {
            unsigned short id = t->intrinsic;
            if (id == 0xb7c || id == 0xb7d) {
                Tuple *a = sub_10234230(t, 1);
                Tuple *b = sub_10234230(t, 2);
                if (!a->sym->pointsTo->head)
                    sub_102342d0()->field_5c = 0;
                if (!b->sym->pointsTo->head) {
                    sub_102342d0()->field_5c = 0;
                    if (id == 0xb7c)
                        break;
                }
            } else {
                Tuple *arg = sub_10234230(t, 1);
                if (arg && !arg->sym->pointsTo->head) {
                    sub_102342d0()->field_5c = 0;
                    break;
                }
            }
        }
    }
    if (t) {
        for (SymChunk *chunk = tls_110.symbols->chunks; chunk; chunk = chunk->next) {
            for (tagSYM *s = chunk->symbols; s < chunk->end; ++s) {
                if (s->kind == 0x10 || sub_102348a0(s))
                    continue;
                if (sub_10234a20(s))
                    s->flags |= 1;
                if (s == s->base && (s->next || s->IsAggregate()))
                    s->flags |= 4;
                if (s->access & 3)
                    s->pointsTo = 0;
            }
        }
    }
    freemem(Scratch);
}
