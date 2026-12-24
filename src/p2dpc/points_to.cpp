// build: ltcg /Zc:wchar_t-
// PointsToAnalysis: the preprocessing pass, and the propagation of known addresses through the data-parallel code, so
// that loads and stores through a pointer become plain uses of the symbol it points to.
#include "tuple.h"
#include "pool.h"
#include "accessors.h"
#include <map>
#include <string.h>

struct tagSYM {
    TupleType type;
    unsigned field_4;
    unsigned char kind;
    tagSYM *base;                                   // 0xc: the symbol this one is a part of, or itself
    tagSYM *equiv;                                  // 0x10: the next part
    int field_14;
    Tuple *def;                                     // 0x18: the only definition, if there is one
    int field_1c;
    unsigned key;                                   // 0x20
    unsigned long size;                             // 0x24
    long offset;                                    // 0x28
    char field_2c[0xc];
    unsigned tag;                                   // 0x38
    unsigned index;                                 // 0x3c
    unsigned addrKey;                               // 0x40: the address a symbol with one definition holds
    long addrOffset;                                // 0x44
    char field_48[8];
    unsigned char flags;                            // 0x50
    char field_51[0x13];
};

struct tagEDGE {
    void *field_0;
    tagEDGE *next;
    tagBLOCK *block;
};
struct tagBLOCK {
    tagBLOCK *next;
    void *field_4;
    tagEDGE *preds;                                 // 0x8
    char field_c[0x10];
    Tuple *first, *last;                            // 0x1c
    char field_24[0x94];
    unsigned index;                                 // 0xb8
};
struct BlockRange { tagBLOCK *first, *last; };
struct tagFUNC {
    char field_0[8];
    BlockRange *blocks;                             // 0x8
    char field_c[0x3c];
    unsigned lineBase;                              // 0x48
};

struct SymChunk {
    SymChunk *next;
    tagSYM *end;
    unsigned field_8;
    tagSYM items[1];
};
struct SymTable { char field_0[0x10]; SymChunk *head; };

struct ptrInfo {
    int field_0[8];
    tagSYM *sym;                                    // 0x20
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagInfoMap;

// The original calls both, and knows that they do not keep the iterators' addresses: noalias.
template<> __declspec(noinline) __declspec(noalias)
bool std::_Tree_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned, ptrInfo> > > >::
    operator!=(const _Myiter &right) const
{
    return _Ptr != right._Ptr;
}
template<> __declspec(noalias)
std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned, ptrInfo> > >> &
    std::_Tree_unchecked_const_iterator<std::_Tree_val<std::_Tree_simple_types<std::pair<const unsigned, ptrInfo> > >>::
    operator++();

struct DPCState {
    char field_0[0x38];
    int field_38;
    char field_3c[0x10];
    int field_4c;
};

// The thread's block, whole: this file is linked by itself, and the offsets have to come out right.
struct PointsToTls {
    char pad_0[0xdcb0];
    unsigned currentLine;        // 0xdcb0
    char pad_1[0xdcbc - 0xdcb4];
    unsigned lineOffset;         // 0xdcbc
    char pad_2[0xdccc - 0xdcc0];
    tagFUNC *func;               // 0xdccc
    char pad_3[0xdcf4 - 0xdcd0];
    int globopt;                 // 0xdcf4
    char pad_4[0x11534 - 0xdcf8];
    SymTable *symTable;          // 0x11534
};
__declspec(thread) PointsToTls tls_0;
extern TupleType g_103fa594, g_103fa59c, g_103fa5a0;
extern const unsigned long SymExtractOpcode[];

enum tagMEMPOOL { Permanent, Scratch = 8 };
typedef void (__fastcall *Insert)(Tuple *, Tuple *);
template<int Pool, class T> T *AllocateArray(unsigned);
void freemem(tagMEMPOOL);
__declspec(noreturn) void assert(const unsigned short *, int);
int IsDPDebugCodegen();
void GenMayNeedSideEffectFlag(tagFUNC *);
void SymSetSyDef(tagSYM *, Tuple *);
tagSYM *SymKeyToSym(unsigned long);
tagSYM *SymMakeEquiv(tagSYM *, TupleType, unsigned long, long);
tagSYM *SymFindEquiv(tagSYM *, TupleType, unsigned long, long, tagSYM **);
extern "C" {
DPCState *sub_102342d0();
__declspec(noalias) unsigned sub_10234380(Tuple *instr, Tuple *src, Tuple **def);           // the constant an operand holds; noalias as for FindDefSym
int sub_10234870(unsigned short intrinsic);
int sub_102348c0(unsigned short intrinsic);
int sub_102348f0(unsigned short intrinsic);
int sub_10234a20(tagSYM *);                                             // can it hold an address?
int sub_10234a50(Tuple *);
Tuple *sub_10235210(Tuple *instr, Tuple *dst, Tuple *src, Insert, Tuple *where);
Tuple *sub_102352a0(Tuple *instr, Tuple *src, Insert, Tuple *where);    // copies src into a new variable
void sub_10236580(unsigned short intrinsic, unsigned block, unsigned blockCount);
void sub_10236600(Tuple *);
void sub_10236d30(unsigned short intrinsic);
}

#define ASSERT_AT(line, condition) \
    if (!(condition)) \
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", line)

class PointsToAnalysis {
public:
    union AddrOf {
        struct { unsigned key; long offset; };      // key ~0: more than one address
        unsigned __int64 bits;
        AddrOf() {}
        AddrOf(unsigned k, long o) : key(k), offset(o) {}
    };
    void Preprocess();
    void AddressOfPropagation();
private:
    tagFUNC *func;
    unsigned count;                                 // 0x4: symbols numbered
    tagSYM **symbols;
    TagInfoMap *tags;                               // 0xc
    unsigned nextTag, firstTag;                     // 0x10

    void AddressOfPropagationPhase1();
    void PrepareForAddrOfAnalysis();
    void ComputeSymToAddrMeet(AddrOf *, const AddrOf *);
    int IsSymToAddrArrsDifferent(const AddrOf *, const AddrOf *);
    void ProcessInstrForAddrOfPropagation(Tuple *, AddrOf *);
    void ReplaceDerefInInstr(Tuple *, AddrOf *);
    void InvalidateAddrOf(AddrOf *);
    void InvaidateMBSym(tagSYM *, AddrOf *);
    static void CalcOffset(unsigned long &, unsigned long, Tuple *, Tuple *);
    static AddrOf GetAddrOf(tagSYM *, const AddrOf *) throw();
    static void SetAddrOf(tagSYM *, AddrOf *, AddrOf);
    static void PropagateAddrOfForMBSyms(tagSYM *, tagSYM *, AddrOf *);
    static void ReplaceMemsetMemcpy(Tuple *);
    static void ReplaceLGOpmbarg(Tuple *);
};

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
CHECKED_READ(line)
CHECKED_READ(sym)
CHECKED_READ(lineBase)
CHECKED_READ(src)
CHECKED_READ(next)

static __forceinline unsigned char KindOf(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(leaf != 0);
    return kind;
}

static __forceinline unsigned short SizeOf(Tuple *t)
{
    unsigned short size = (unsigned short)t->type.bits & 0xfff;
    __assume(size <= 0xfff);
    return size;
}

// The barrier keeps the two reads of the line apart, as they are in the original.
static __forceinline void SetCurrentLine(Tuple *t)
{
    tls_0.lineOffset = Read_line(t);
    _ReadWriteBarrier();
    if (Read_line(t))
        tls_0.currentLine = t->line + Read_lineBase(tls_0.func);
}

// The leaf's kind, if it is one that names a symbol. The local keeps the `and`, which the original has.
static __forceinline int SymbolKind(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline int HasDef(Tuple *leaf)
{
    return SymbolKind(leaf) && leaf->sym->def;
}

// Also written as 0x101137a0 in src/sym/setdef.cpp, which counts: the link sees here that it leaves edx alone.
__declspec(noinline) void SymSetSyDef(tagSYM *sym, Tuple *def)
{
    for (tagSYM *s = sym->base; s; s = s->equiv)
        if (s == sym || (s->offset < (long)(sym->size + sym->offset) && sym->offset < (long)(s->size + s->offset)))
            s->def = def;
}

static __forceinline void SetDef(Tuple *leaf, Tuple *def)
{
    if (!leaf->sym->base->equiv)
        leaf->sym->def = def;
    else
        SymSetSyDef(leaf->sym, def);
}

// The leaf's kind tested once more, as the original does before it looks at a definition.
static __forceinline int IsSymbolAgain(Tuple *leaf)
{
    unsigned char kind = leaf->kind;
    __assume(kind <= 0x7f);
    int found = 1 << kind & 6;
    if (found)
        found = 1;
    return found;
}

// @ 0x1022acc0 forced frame align on; conv _memcpy align; conv ?ReplaceDerefInInstr@PointsToAnalysis@@AAEXPAVTuple@@PATAddrOf@1@@Z dead=0
void PointsToAnalysis::AddressOfPropagation()
{
    AddressOfPropagationPhase1();
    PrepareForAddrOfAnalysis();
    unsigned blockCount = func->blocks->last->index + 1;
    AddrOf **in = AllocateArray<8, AddrOf *>(blockCount);
    AddrOf **out = AllocateArray<8, AddrOf *>(blockCount);
    AddrOf *meet = AllocateArray<8, AddrOf>(count);
    for (unsigned i = 0; i < blockCount; i++) {
        in[i] = 0;
        out[i] = AllocateArray<8, AddrOf>(count);
        for (unsigned j = 0; j < count; j++) {
            AddrOf &a = out[i][j];
            a.key = 0;
            a.offset = 0;
        }
    }

    int first = 1;
    int changed;
    do {
        changed = 0;
        for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
            unsigned index = block->index;
            AddrOf *merged = 0;
            int firstPred = 1;
            for (tagEDGE *edge = block->preds; edge; edge = edge->next) {
                tagBLOCK *pred = edge->block;
                if (firstPred) {
                    merged = meet;
                    memcpy(meet, out[pred->index], count * sizeof(AddrOf));
                    firstPred = 0;
                } else {
                    ComputeSymToAddrMeet(merged, out[pred->index]);
                }
            }
            if ((!merged && first) || IsSymToAddrArrsDifferent(merged, in[index])) {
                if (!in[index] && merged)
                    in[index] = AllocateArray<8, AddrOf>(count);
                if (merged) {
                    memcpy(in[index], merged, count * sizeof(AddrOf));
                    memcpy(out[index], in[index], count * sizeof(AddrOf));
                }
                for (Tuple *t = block->first->next; t != block->last; t = t->next)
                    if (t->flags & TUPLE_IS_INSTR)
                        ProcessInstrForAddrOfPropagation(t, out[index]);
                changed = 1;
            }
        }
        first = 0;
    } while (changed);

    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        unsigned index = block->index;
        if (!in[index]) {
            in[index] = AllocateArray<8, AddrOf>(count);
            for (unsigned j = 0; j < count; j++) {
                AddrOf &a = in[index][j];
                a.key = 0;
                a.offset = 0;
            }
        }
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->flags & TUPLE_IS_INSTR) {
                // SetCurrentLine once more; with a volatile first read the thread's block is loaded before the line.
                tls_0.lineOffset = *(volatile unsigned short *)&t->line;
                if (Read_line(t))
                    tls_0.currentLine = t->line + Read_lineBase(tls_0.func);
                ProcessInstrForAddrOfPropagation(t, in[index]);
                ReplaceDerefInInstr(t, in[index]);
            }
        }
    }
    freemem(Scratch);
}

// Finds the one operand of an address computation that is an address, and what it is the address of.
static __forceinline int FindAddress(Tuple *src, unsigned &key, long &offset, Tuple *&address)
{
    address = 0;
    int several = 0;
    for (Tuple *p = src; p; p = p->next) {
        Tuple *found = address;
        address = 0;
        unsigned char kind = p->kind;
        if (kind != 7 && kind != 6 && !(p->operandFlags & 0x80)) {
            tagSYM *sym = p->sym;
            if (kind == 3) {
                key = sym->base->key;
                offset = sym->offset;
            } else {
                if (!SymbolKind(p) || !sym->def)
                    return 0;
                key = sym->addrKey;
                if (!key)
                    return 0;
                offset = sym->addrOffset;
            }
            address = p;
        }
        if (found) {
            if (address)
                several = 1;
            else
                address = found;
        }
    }
    return address && !several;
}

// Replaces what is read or written through a pointer to one known symbol by that symbol.
static __forceinline void ReplaceDerefs(Tuple *t)
{
    Tuple *leaf = t->src;
    int pass = 0;
    for (;;) {
        if (!leaf) {
            if (pass++)
                break;
            leaf = t->dst;
            if (!leaf)
                break;
        }
        Tuple *next = leaf->next;
        if (leaf->kind == 6) {
            Tuple *address = leaf->src;
            if (HasDef(address)) {
                unsigned key = address->sym->addrKey;
                long offset = address->sym->addrOffset;
                if (key) {
                    tagSYM *sym = SymKeyToSym(key);
                    if (!(sym->flags & 2)) {
                        tagSYM *equiv = SymMakeEquiv(sym, t->type, SizeOf(t), offset);
                        Tuple *value = Tuple::MakeSym(SymExtractOpcode[sym->kind], t->type, equiv);
                        if (leaf == t->dst)
                            Tuple::ReplaceAndUnlinkDst(t, leaf, value);
                        else
                            Tuple::ReplaceAndUnlinkSrc(t, leaf, value);
                        sub_10236600(address->sym->def);
                    }
                }
            }
        }
        leaf = next;
    }
}

static __forceinline __int64 ValueOf(Tuple *leaf)
{
    __int64 value = leaf->field_28;
    __assume(leaf != 0);
    return value;
}

// @ 0x1022afd0 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad; prio _op$1 first; reg _op$1 esi; reg t943 eax; reg s1130 edx; reg s1128 esi; reg _other$1 ecx; reg _p$1 edx; reg _address$1#1 ecx; prio _src$1 last; reg s1131 ecx; reg t947 ecx; reg t944 eax; reg _src$1#1 edx; copyprop L36#4 off
void PointsToAnalysis::AddressOfPropagationPhase1()
{
    Tuple *end = func->blocks->last->last;
    Tuple *next;
    for (Tuple *t = func->blocks->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        SetCurrentLine(t);
        unsigned long op = t->opcode;
        if (op == 0x514) {
            if (KindOf(t->src) == 7 && sub_10234a50(t->dst) && HasDef(t->dst)) {
                Tuple *value = Tuple::MakeIntConst(t->type, t->src->field_28);
                Tuple *operand;
                Tuple *use = Tuple::FindUse(t, &operand);
                Tuple::ReplaceSrc(use, operand, value);
                Tuple::Remove(t, 0);
                continue;
            }
        } else if (op == 0x52e) {
            if (t->src->kind == 7 && KindOf(Read_next(Read_src(t))) == 7 && HasDef(t->dst)) {
                // The original reads the operand anew for its second value: volatile.
                Tuple *value = Tuple::MakeIntConst(t->type, ValueOf(Read_src(t)) * ValueOf((*(Tuple *volatile *)&t->src)->next));
                Tuple *operand;
                Tuple *use = Tuple::FindUse(t, &operand);
                Tuple::ReplaceSrc(use, operand, value);
                Tuple::Remove(t, 0);
                continue;
            }
        } else if (op == 0x510 || op == 0x52c || op == 0x52d) {
            if (HasDef(t->dst) && sub_10234a50(t->dst)) {
                Tuple *dst = t->dst;
                Tuple *src = t->src;
                unsigned key = 0;
                long offset = 0;
                Tuple *address;
                if (FindAddress(src, key, offset, address)) {
                    Tuple *other = address == src ? src->next : src;
                    if (src->next && other->kind == 7)
                        CalcOffset((unsigned long &)offset, op, src, other);
                    long o = offset;
                    tagSYM *sym = dst->sym;
                    sym->addrKey = key;
                    sym->addrOffset = o;
                    continue;
                }
            }
        }
        ReplaceDerefs(t);
    }
}

static __forceinline bool IsKnown(unsigned __int64 bits)
{
    return bits != 0 && bits != 0xffffffff;
}

static __forceinline tagSYM *MakePart(tagSYM *sym, Tuple *leaf, long offset)
{
    tagSYM *part = SymMakeEquiv(sym, leaf->type, SizeOf(leaf), offset);
    if ((sym->flags & 8) && sym != sym->base)
        sym->base->flags |= 8;
    return part;
}

// @ 0x10235be0 forced conv ?InvaidateMBSym@PointsToAnalysis@@AAEXPAUtagSYM@@PATAddrOf@1@@Z dead=0; frame align pad; reg _op$1 ecx; reg _p$1 edx; reg t782 eax; reg t794 eax; reg t809 eax; reg _offset$1 eax; reg _address$1 eax; reg _other$1 edx; prio _sym$1#3 first; reg _sym$1#1 esi; reg _a$6 ecx; reg _a$3 esi; reg _key$1 ebx
void PointsToAnalysis::ProcessInstrForAddrOfPropagation(Tuple *t, AddrOf *list)
{
    unsigned long op = t->opcode;
    if (op != 0x525 && !((op == 0x510 || op == 0x52c || op == 0x52d) && sub_10234a50(t->dst)))
        return;
    Tuple *dst = t->dst;
    Tuple *src = t->src;
    Tuple *second = src->next;
    AddrOf a;       // one stack slot for all of them: the calls below build their result in it (placement new)
    if (src->kind == 6) {
        new ((void *)&a) AddrOf(GetAddrOf(src->src->sym, list));
        if (IsKnown(a.bits)) {
            tagSYM *sym = SymKeyToSym(a.key)->base;
            if (op == 0x525) {
                PropagateAddrOfForMBSyms(dst->sym, MakePart(sym, src, a.offset), list);
            } else {
                tagSYM *part = SymFindEquiv(sym, src->type, SizeOf(src), a.offset, 0);
                if (part && (part->def || part->index)) {
                    new ((void *)&a) AddrOf(GetAddrOf(part, list));
                    SetAddrOf(dst->sym, list, a);
                } else
                    SetAddrOf(dst->sym, list, AddrOf(~0u, 0));
            }
        } else if (op == 0x525) {
            InvaidateMBSym(dst->sym, list);
        } else {
            SetAddrOf(dst->sym, list, AddrOf(~0u, 0));
        }
    } else if (dst->kind == 6) {
        new ((void *)&a) AddrOf(GetAddrOf(dst->src->sym, list));
        if (IsKnown(a.bits)) {
            tagSYM *sym = SymKeyToSym(a.key)->base;
            if (op == 0x525) {
                PropagateAddrOfForMBSyms(MakePart(sym, src, a.offset), src->sym, list);
            } else if (SymbolKind(src) && sub_10234a20(src->sym)) {
                tagSYM *part = SymFindEquiv(sym, dst->type, SizeOf(dst), a.offset, 0);
                if (part && (part->def || part->index)) {
                    new ((void *)&a) AddrOf(GetAddrOf(src->sym, list));
                    SetAddrOf(part, list, a);
                }
            }
        } else {
            InvalidateAddrOf(list);
        }
    } else if (op == 0x525) {
        PropagateAddrOfForMBSyms(dst->sym, src->sym, list);
    } else if (op == 0x552) {
        SetAddrOf(dst->sym, list, AddrOf(~0u, 0));
    } else {
        Tuple *address = 0;
        int several = 0;
        a = AddrOf(0, 0);
        for (Tuple *p = t->src; p; p = p->next) {
            Tuple *found = address;
            if (p->kind != 7) {
                tagSYM *sym = p->sym;
                if (p->kind == 3) {
                    address = p;
                    // Both are read before either is stored; volatile keeps the two reads in this order.
                    unsigned key = sym->base->key;
                    long offset = *(volatile long *)&sym->offset;
                    a.key = key;
                    a.offset = offset;
                } else if (sub_10234a20(sym)) {
                    AddrOf known;
                    known = GetAddrOf(sym, list);
                    unsigned key = known.key;
                    long offset = known.offset;
                    a.key = key;
                    a.offset = offset;
                    if (IsKnown(a.bits))
                        address = p;
                }
                if (found && address == p)
                    several = 1;
            }
        }
        Tuple *other = address == src ? second : src;
        if (address && !several && (!other || other->kind == 7)) {
            if (second)
                CalcOffset((unsigned long &)a.offset, op, src, other);
            _ReadWriteBarrier();        // the key is passed from memory, not from the register it is also in
            SetAddrOf(dst->sym, list, a);
        } else {
            SetAddrOf(dst->sym, list, AddrOf(~0u, 0));
        }
    }
}

static __forceinline unsigned short CountOf(Tuple *t)
{
    unsigned short count = *(unsigned short *)&t->field_40;
    __assume(t != 0);
    return count;
}

// Writes a memset or memcpy intrinsic of a known size as single stores.
// @ 0x102368b0 forced 0,1,2,3,4,7,9,10,11,12,13,14,15,16,17,18,19,20,22,23,24,25,26,27,21,6,28,29,30,31,33,35,36,37,38,39,40,41,34,32,8,5; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; reg _def$1 edx; reg _def$3 edx
void PointsToAnalysis::ReplaceMemsetMemcpy(Tuple *t)
{
    unsigned short op = t->intrinNum;
    int isMemset = op == 0xad || op == 0x97;
    Tuple *second = t->src->next;
    Tuple *third = second->next;
    Tuple *operand;
    Tuple *def = Tuple::FindDefSym(t, t->src->sym, &operand);
    ASSERT_AT(0x6ad, def->opcode == 0x50d);
    ASSERT_AT(0x6ae, def->src->kind == 3);
    tagSYM *dstSym = def->src->sym->base;
    long dstOffset = def->src->sym->offset;
    Tuple::Remove(def, 0);
    operand = 0;
    unsigned size = sub_10234380(t, third, &operand);
    if (operand)
        Tuple::Remove(operand, 0);
    if (op == 0x97 || op == 0x96)
        size *= (short)CountOf(t);
    Tuple *extra = t->src->next->next->next;
    if (extra) {
        def = Tuple::FindDefSym(t, extra->sym, &operand);
        if (def)
            Tuple::Remove(def, 0);
    }
    operand = 0;
    if (isMemset) {
        unsigned value = sub_10234380(t, second, &operand);
        if (operand)
            Tuple::Remove(operand, 0);
        ASSERT_AT(0x6d9, value == 0);
        if (size == 1) {
            tagSYM *to = SymMakeEquiv(dstSym, g_103fa59c, 1, dstOffset);
            Tuple::MakeUnary(0x510, g_103fa59c, Tuple::MakeSym(0x4fc, g_103fa59c, to),
                             Tuple::MakeIntConst(g_103fa59c, 0), Tuple::InsertAfter, t);
        } else {
            Tuple *where = t;
            for (unsigned i = 0; i < size; i += 4) {
                tagSYM *to = SymMakeEquiv(dstSym, g_103fa594, 4, dstOffset + i);
                where = Tuple::MakeUnary(0x510, g_103fa594, Tuple::MakeSym(0x4fc, g_103fa594, to),
                                         Tuple::MakeIntConst(g_103fa594, 0), Tuple::InsertAfter, where);
            }
        }
    } else {
        extra = t->src->next->next->next->next;
        if (extra) {
            def = Tuple::FindDefSym(t, extra->sym, &operand);
            if (def)
                Tuple::Remove(def, 0);
        }
        def = Tuple::FindDefSym(t, second->sym, &operand);
        ASSERT_AT(0x6fc, def->opcode == 0x50d);
        ASSERT_AT(0x6fd, def->src->kind == 3);
        tagSYM *srcSym = def->src->sym->base;
        long srcOffset = def->src->sym->offset;
        Tuple::Remove(def, 0);
        if (size == 1) {
            tagSYM *to = SymMakeEquiv(dstSym, g_103fa59c, 1, dstOffset);
            tagSYM *from = SymMakeEquiv(srcSym, g_103fa59c, 1, srcOffset);
            Tuple::MakeUnary(0x510, g_103fa59c, Tuple::MakeSym(0x4fc, g_103fa59c, to),
                             Tuple::MakeSym(0x4fc, g_103fa59c, from), Tuple::InsertAfter, t);
        } else {
            Tuple *where = t;
            for (unsigned i = 0; i < size; i += 4) {
                tagSYM *to = SymMakeEquiv(dstSym, g_103fa594, 4, dstOffset + i);
                tagSYM *from = SymMakeEquiv(srcSym, g_103fa594, 4, srcOffset + i);
                where = Tuple::MakeUnary(0x510, g_103fa594, Tuple::MakeSym(0x4fc, g_103fa594, to),
                                         Tuple::MakeSym(0x4fc, g_103fa594, from), Tuple::InsertAfter, where);
            }
        }
    }
    Tuple::Remove(t, 0);
}

// The memory a symbol names, read or written through its address instead.
static __forceinline Tuple *MakeIndirect(Tuple *leaf, Tuple *t)
{
    Tuple *address = Tuple::MakeTmpUnary(0x510, g_103fa5a0, Tuple::MakeDataAddr(0x4fc, leaf->sym),
                                         Tuple::InsertBefore, t);
    Tuple *tmp = address->dst;
    // Both ways to set the definition read the symbol again.
    tagSYM *volatile &sym = tmp->sym;
    if (!tmp->sym->base->equiv)
        sym->def = address;
    else
        SymSetSyDef(sym, address);
    return Tuple::MakeIndir(0x4fe, leaf->type, 0, 0, address->dst, 0, 1, 0xff);
}

// Written as a function of its own with two returns: the loop then keeps its test at the top, as in the original.
static __forceinline bool More(TagInfoMap::iterator &it, TagInfoMap *tags)
{
    if (it != tags->end())
        return true;
    return false;
}

// @ 0x102356d0 open 96% frame: with conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1, conv @sub_10235210@20 dead=0, conv @sub_102352a0@16 dead=0,2 and reg _chunk$1 ecx, k0 edx, _nextLeaf$1 ecx, _nextDst$1 ecx, 22 bytes differ: the slots of `it` and the end() temporary are not reused after the tag loop (cjoin refused as live; noalias on the iterator calls changes nothing), and sym->base is stored from ecx, not from its copy in eax
void PointsToAnalysis::Preprocess()
{
    nextTag = firstTag;
    for (SymChunk *chunk = tls_0.symTable->head; chunk; chunk = chunk->next) {
        for (tagSYM *s = chunk->items; s < chunk->end; ++s) {
            if (s->kind != 0x10) {
                s->flags &= 0xd5;
                s->tag = 0;
                s->addrKey = 0;
                s->addrOffset = 0;
                s->index = 0;
            }
        }
    }
    for (TagInfoMap::iterator it = tags->begin(); ; ++it) {
        if (!More(it, tags))
            break;
        tagSYM *sym = it->second.sym;
        unsigned tag = it->first;
        tagSYM *base = sym->base;
        if (sym != base) {
            sym->flags &= ~2;
            sym->tag = 0;
            sym = base;
            it->second.sym = sym;
        }
        sym->flags |= 2;
        sym->tag = tag;
    }
    if (IsDPDebugCodegen())
        GenMayNeedSideEffectFlag(func);

    unsigned blockCount = func->blocks->last->index + 1;
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        Tuple *end = block->last;
        Tuple *next;
        for (Tuple *t = block->first->next; t != end; t = next) {
            next = t->next;
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            SetCurrentLine(t);
            unsigned long op = t->opcode;
            if (t->kind == 0x12) {
                unsigned short id = t->intrinNum;
                switch (id) {
                case 0x96: case 0x97: case 0xac: case 0xad:
                    ReplaceMemsetMemcpy(t);
                    continue;
                case 0xba0:
                    ReplaceLGOpmbarg(t);
                    continue;
                }
                if (sub_102348c0(id))
                    sub_102342d0()->field_38 = 1;
                if (sub_102348f0(id)) {
                    sub_10236d30(id);
                    sub_10236580(id, block->index, blockCount);
                }
                if (sub_10234870(id))
                    sub_102342d0()->field_4c = 1;
            } else if (op == 0x577) {
                Tuple::Remove(t, 0);
                continue;
            }

            if (tls_0.globopt) {
                Tuple *dst = t->dst;
                if (dst && SymbolKind(dst) && (dst->sym->base->flags & 2))
                    Tuple::ReplaceDst(t, dst, MakeIndirect(dst, t));
                Tuple *nextSrc;
                for (Tuple *src = t->src; src; src = nextSrc) {
                    nextSrc = src->next;
                    if (SymbolKind(src) && (src->sym->base->flags & 2))
                        Tuple::ReplaceSrc(t, src, MakeIndirect(src, t));
                }
            }

            if ((op == 0x510 || op == 0x525) && KindOf(t->dst) == 6 && t->src->kind == 6) {
                Tuple *copy = sub_102352a0(t, t->src, Tuple::InsertBefore, t);
                Tuple::ReplaceAndUnlinkSrc(t, t->src, copy->dst);
                continue;
            }
            Tuple *nextLeaf, *nextDst;
            for (Tuple *src = t->src; src; src = nextLeaf) {
                nextLeaf = src->next;
                if (src->kind == 6 && op != 0x510 && op != 0x525) {
                    Tuple *copy = sub_102352a0(t, src, Tuple::InsertBefore, t);
                    Tuple::ReplaceAndUnlinkSrc(t, src, copy->dst);
                }
            }
            for (Tuple *dst = t->dst; dst; dst = nextDst) {
                nextDst = dst->next;
                if (dst->kind == 6 && op != 0x510 && op != 0x525) {
                    Tuple *tmp = Tuple::MakeTmpVar(dst->type);
                    Tuple::ReplaceAndUnlinkDst(t, dst, tmp);
                    SetDef(tmp, t);
                    sub_10235210(t, dst, tmp, Tuple::InsertAfter, t);
                }
            }

            if (op == 0x510 || op == 0x525) {
                Tuple *src = t->src;
                Tuple *dst = t->dst;
                if (SymbolKind(src) && IsSymbolAgain(src) && Read_sym(src)->def && !(src->sym->flags & 0x20)) {
                    Tuple *def = src->sym->def;
                    if (dst->kind != 6 || ((def->opcode == 0x510 || def->opcode == 0x525) && KindOf(def->src) != 6)) {
                        Tuple::MoveBefore(t, def);
                        Tuple::ReplaceDst(def, def->dst, dst);
                        if (SymbolKind(dst) && IsSymbolAgain(dst) && dst->sym->def)
                            SetDef(dst, def);
                        def->line = t->line;
                        Tuple::Remove(t, 0);
                    }
                }
            }
        }
    }
}
