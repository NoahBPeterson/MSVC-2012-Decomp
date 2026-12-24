// build: ltcg
// A reverse pass over each block, with register candidates represented
// by a distinguished placeholder symbol until assignment.
class TupleType {
public:
    unsigned bits;
    static bool EquivType(const TupleType &, const TupleType &);
    __forceinline unsigned BaseType() const { return (bits >> 12) & 31; }
    __forceinline unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
};
extern const TupleType g_103e793c, g_103e7940, g_103e7944;

typedef unsigned __int64 BitWord;
extern const BitWord BIT_masks[];
extern const BitWord BIT_clear_masks[];
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    BitWord bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
    signed char pool;
};

struct tagSYM;
struct tagPAS { tagPAS *next; tagSYM *sym; };
struct tagGRINFO {
    unsigned id;
    tagBV *aliases;
};
struct tagSYM {
    TupleType type;
    int field_4;
    unsigned char kind, flags;
    tagSYM *root, *nextEquiv;
    char field_14[0x10];
    int size, offset;
    char field_2c[0xc];
    union { tagGRINFO *info; tagPAS *members; };
    tagSYM *parent;
    char field_40[0x24];
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned opcode;
    unsigned char kind, flags;
    char field_e[0xa];
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    union { tagSYM *sym; unsigned pas; };
    union { tagSYM *reg; unsigned indirectPas; };
    int field_2c;
    Tuple *src, *dst;
    char field_38[4];
    unsigned char scopeEntryKill : 1;
    unsigned char securitySideEffect : 1;
    unsigned long get_opcode();
    unsigned char get_scopeEntryKill();
    unsigned char get_securitySideEffect();
    static Tuple *ChangeToReg(Tuple *, tagSYM *);
};
struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    Tuple *first, *last;
    char field_24[8];
    tagBV *exposed, *gen, *kill;
    char field_38[0x74];
    void *loop;
};
struct Blocks { tagBLOCK *first; };
struct tagFUNC { char field_0[8]; Blocks *blocks; };
struct ThreadState {
    char field_0[0xdd00];
    int optimize;
    char field_dd04[0xdf2c - 0xdd04];
    tagSYM placeholder;
    int field_df90;
    tagSYM **byId;
};
struct ThreadBlock {
    char field_0[8];
    ThreadState state;
};
__declspec(thread) ThreadBlock tls_0;

static __forceinline ThreadState *State()
{
    ThreadState *state = &tls_0.state;
    __assume(state != 0);
    return state;
}

// Tuple's accessors, called here; the linked build knows that they leave ecx alone.
__declspec(noinline) unsigned long Tuple::get_opcode() { return opcode; }
__declspec(noinline) unsigned char Tuple::get_scopeEntryKill() { return scopeEntryKill; }
__declspec(noinline) unsigned char Tuple::get_securitySideEffect() { return securitySideEffect; }

enum tagMEMPOOL { GlobalPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvCopy(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvSetAll(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
void CmdFlagOpeq(Tuple *);
int ItfPasDirection(Tuple *, Tuple *);
tagPAS *ItfGetPas(unsigned);
Tuple *GrgChangeRegToImmed(Tuple *, Tuple *, tagSYM *);
int MscCanReplaceMemWithReg(Tuple *, Tuple *, tagSYM *, int);

static __forceinline tagBV *NewSet()
{
    tagBV *set = BvAllocPbv(GlobalPool);
    set->pool = GlobalPool;
    return set;
}

static __forceinline void IncludeSet(tagBV *set, tagBV *other)
{
    if (!set->head) {
        SbvCopy(set, other);
        return;
    }
    tagSBV **slot = &set->head;
    tagSBV *entry = set->head;
    tagSBV *added = other->head;
    while (entry && added) {
        unsigned long wanted = added->firstBit;
        if (entry->firstBit >= wanted) {
            if (entry->firstBit > wanted) {
                tagSBV *copy = SbvAlloc(set);
                copy->next = entry;
                copy->firstBit = wanted;
                *slot = entry = copy;
            }
            entry->bits |= added->bits;
            added = added->next;
        }
        slot = &entry->next;
        entry = *slot;
    }
    while (added) {
        tagSBV *copy = SbvAlloc(set);
        copy->firstBit = added->firstBit;
        copy->bits = added->bits;
        *slot = copy;
        slot = &copy->next;
        added = added->next;
    }
}

static __forceinline bool IsSet(tagBV *set, unsigned bit)
{
    unsigned base = bit & ~63u;
    tagSBV *node = set->head;
    while (node && node->firstBit < base)
        node = node->next;
    return node && node->firstBit == base && (node->bits & BIT_masks[bit & 63]);
}

static __forceinline void RemoveBit(tagBV *set, unsigned bit)
{
    unsigned start = bit & ~63u;
    tagSBV *victim = set->head;
    while (victim && victim->firstBit < start)
        victim = victim->next;
    if (victim && victim->firstBit == start) {
        victim->bits &= BIT_clear_masks[bit & 63];
        if (!victim->bits)
            SbvFreeNode(set, victim);
    }
}

static __forceinline void AddBit(tagBV *set, unsigned bit)
{
    unsigned first = bit & ~63u;
    tagSBV **link = &set->head;
    tagSBV *node = *link;
    while (node && node->firstBit < first) {
        link = &node->next;
        node = *link;
    }
    if (!node || node->firstBit != first) {
        node = SbvAlloc(set);
        node->firstBit = first;
        node->next = *link;
        *link = node;
    }
    node->bits |= BIT_masks[bit & 63];
}

static __forceinline void ExcludeSet(tagBV *set, tagBV *other)
{
    tagSBV *kept = set->head, *removed = other->head;
    while (kept && removed) {
        unsigned long right = removed->firstBit;
        unsigned long left = kept->firstBit;
        if (left < right) {
            kept = kept->next;
        } else if (left > right) {
            removed = removed->next;
        } else {
            kept->bits &= ~removed->bits;
            removed = removed->next;
            if (!kept->bits) {
                tagSBV *emptied = kept;
                kept = kept->next;
                SbvFreeNode(set, emptied);
            } else {
                kept = kept->next;
            }
        }
    }
}

// A kind-12 entry names one subsidiary list. Resume its outer list
// once the individual symbols have contributed their alias sets.
static __forceinline void KillAliases(unsigned index, tagBV *gen, tagBV *kill)
{
    tagPAS *pas = ItfGetPas(index);
    tagPAS *outer = 0;
    while (pas) {
        tagSYM *aliased = pas->sym;
        if (aliased->kind == 12) {
            outer = pas;
            pas = aliased->members;
            if (!pas) {
                pas = outer->next;
                continue;
            }
            aliased = pas->sym;
        }
        if (aliased->info && aliased->info->aliases) {
            IncludeSet(kill, aliased->info->aliases);
            ExcludeSet(gen, aliased->info->aliases);
        }
        pas = pas->next;
        if (!pas && outer) {
            pas = outer->next;
            outer = 0;
        }
    }
}

// Only a symbol with other members on its equivalence list needs the walk.
static __forceinline bool HasOverlaps(tagSYM *sym)
{
    return sym->root->nextEquiv != 0;
}

// Writes invalidate the other members whose storage overlaps the write.
static __forceinline void KillOverlaps(tagSYM *sym, tagSYM *member, tagBV *gen, tagBV *kill)
{
    for (; member; member = member->nextEquiv) {
        if (sym != member && sym->offset < member->offset + member->size &&
            member->offset < sym->offset + sym->size && member->info && member->info->id) {
            SbvSetBit(kill, member->info->id);
            SbvClrBit(gen, member->info->id);
        }
    }
}

static __forceinline bool WideType(const TupleType &type)
{
    return TupleType::EquivType(type, g_103e793c) ||
           TupleType::EquivType(type, g_103e7940) ||
           TupleType::EquivType(type, g_103e7944) ||
           (type.BaseType() == 12 && type.Size() <= 16) ||
           (type.BaseType() == 13 && type.Size() <= 16) ||
           (type.BaseType() == 14 && type.Size() <= 16);
}

// A symbol operand of kind 2 may have become a register (kind 1) by the time its bits are set; tuple kinds are
// below 32, which the __assume states.
// @ 0x100d1e80 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,154,20,126,21,22,23,24,25,26,27,28,29,30,31,32,33,41,34,35,36,37,38,39,40,44,45,110,111,82,83,84,85,86,87,88,89,92,93,160,94,101,102,103,104,105,115,61,78,90,91,95,96,99,100,97,98,168,112,113,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,139,140,116,117,118,119,114,125~,161,79,80,121,122,129,130,62,127,128,43,107,108,109,136,137,149,150,106,124,123,81,46,47,48,49,50,51,52,53,54,55,166,56,57,167,58,59,60~,134,135,151,152,162,120,131,132,133,155,138,159~,42,141,142,143,144,145,146,147,148,153~,156,163,164,165~,169,170,157,158,171,172,173,174,175,176,177,178,179,180/181,182,183,184,185; prio _entry$1#1 2; prio _added$1#1 4; prio _index$1#1 14; prio _first$1#1 8; prio _written$1#1 13; prio _opcode$1#1 1; prio _memId$1#1 25; prio _src$1#1 14; prio _first$1#2 22; prio _parent$1#1 17; prio _t$1#1 27; prio _set$1#3 36; reg _aliased$1#1 esi; prio _dst$1#1 12; prio _used$1#1 37; prio t1752#1 8; prio t1691#1 first; prio s1982#1 14; prio _wanted$1 14; reg _link$1 eax; prio t1754#1 1; reg _pas$1 eax; tailmerge L55,L78 off; slot _slot$1 -32; slot _outer$1 -36; counts entry=5178 fill vflags@2=2 v@2=2:77070,4:11222,5:4507,6:8399,8:4710 v@1=2:20,3:20,13:5348,14:300,15:370 @1=5178 @2=31549 @3=1 @4=5177 @17=34854 @18=97206 @19=1873 @20=34854 @21=100387 @22=31673 @25=6046 @26=94341 @29=12 @30=94329 @33=94328 @34=1 @49=84712 @50=21196 @51=15675 @52=84712 @57=15362 @58=61708 @61=16094 @62=45614 @65=16093 @66=1 @73=499 @74=15595 @97=1 @98=11221 @101=1 @102=11220 @105=204 @106=11016 @109=1 @110=11015 @113=11014 @114=1 @137=10982 @138=32 @145=1 @146=31 @153=10981 @154=32 @161=1 @162=31 @169=1 @170=10984 @173=1 @174=10983 @193=204 @194=10812 @197=10780 @198=32 @229=27316 @230=12905 @241=100386 @242=1 @245=94752 @246=73435 @247=5635 @248=94752 @249=52514 @250=115673 @253=100245 @254=15428 @257=62768 @258=37477 @261=62559 @262=209 @265=53258 @266=9510 @269=6229 @270=3281 @273=2979 @274=302 @277=75 @278=227 @289=3625 @290=55937 @301=51969 @302=545 @309=544 @310=1 @313=544 @314=1 @345=1 @346=421 @349=367 @350=55 @93=350 @94=15744 @217=232 @218=10785; lines docs/forced/100d1e80.txt
void ReachingOccurGenKill(tagFUNC *func, int lastId)
{
    for (tagBLOCK *block = func->blocks->first; block; block = block->next) {
        tagBV *exposed = NewSet();
        tagBV *gen = NewSet();
        tagBV *kill = NewSet();
        for (Tuple *t = block->last->prev; t != block->first; t = t->prev) {
            if (!(t->flags & 1))
                continue;
            if (t->kind == 0x14 || t->opcode == 0x548 || t->opcode == 0x54a) {
                switch (t->opcode) {
                case 0x548: case 0x56f: case 0x571: case 0x573: case 0x575:
                case 0x576: case 0x57e: case 0x586: case 0x587: case 0x589:
                    SbvSetAll(kill, lastId + 1);
                    SbvFreeList(gen);
                    break;
                }
            }

            // Process writes before reads when walking backwards. A first
            // register occurrence in this block also goes into exposed.
            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                tagSYM *written = 0;
                tagSYM *member;
                unsigned index = 0;
                switch (dst->kind) {
                case 1: {
                    dst->operandFlags &= ~15u;
                    if (!dst->reg || dst->reg != &tls_0.state.placeholder)
                        continue;
                    written = dst->sym;
                    if (written->parent)
                        written = written->parent;
                    unsigned regId = written->info->id;
                    tls_0.state.byId[regId] = written;
                    if (!SbvTestBit(kill, regId)) {
                        AddBit(exposed, regId);
                        AddBit(kill, regId);
                    }
                    RemoveBit(gen, regId);
                    if (!HasOverlaps(written))
                        continue;
                    member = written->root;
                    break;
                }
                case 2:
                    written = dst->sym;
                    if (written->info && written->info->id) {
                        unsigned opcode;
                        if ((dst->operandFlags & 0x100) || (opcode = t->opcode) == 0xad || opcode == 0xae) {
                            SbvSetBit(kill, written->info->id);
                            SbvClrBit(gen, written->info->id);
                            if (!HasOverlaps(written))
                                continue;
                            member = written->root;
                            break;
                        } else {
                            if (!(t->get_opcode() == 0x577 && t->get_scopeEntryKill()) &&
                                !(t->get_opcode() == 0x577 && t->get_securitySideEffect()) &&
                                MscCanReplaceMemWithReg(t, dst, written, 0) && opcode != 0x577) {
                                Tuple::ChangeToReg(dst, &State()->placeholder);
                                dst->operandFlags &= ~15u;
                            }
                            unsigned memId = written->info->id;
                            State()->byId[memId] = written;
                            if (!SbvTestBit(kill, memId)) {
                                unsigned char kind = dst->kind;
                                __assume(kind < 32);
                                if (kind == 1)
                                    SbvSetBit(exposed, memId);
                                SbvSetBit(kill, memId);
                            }
                            SbvClrBit(gen, memId);
                        }
                    }
                    if (!HasOverlaps(written))
                        continue;
                    member = written->root;
                    break;
                case 6:
                    index = dst->indirectPas;
                    break;
                case 11:
                    index = dst->pas;
                    if (ItfPasDirection(t, dst) == -1)
                        continue;
                    break;
                default:
                    continue;
                }
                if (!written)
                    KillAliases(index, gen, kill);
                else
                    KillOverlaps(written, member, gen, kill);
            }
            if (t->opcode == 0x518)
                continue;
            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind == 1) {
                    if (!src->reg)
                        continue;
                    src->operandFlags &= ~15u;
                    if (src->reg != &tls_0.state.placeholder)
                        continue;
                    tagSYM *read = src->sym;
                    if (read->parent)
                        read = read->parent;
                    unsigned readId = read->info->id;
                    tls_0.state.byId[readId] = read;
                    if (read->kind == 13 && !(read->flags & 0x10) && (!block->loop || !tls_0.state.optimize)) {
                        src = GrgChangeRegToImmed(t, src, read);
                        continue;
                    }
                    if (!IsSet(kill, readId))
                        AddBit(exposed, readId);
                    AddBit(gen, readId);
                } else if (src->kind == 2) {
                    tagSYM *used = src->sym;
                    if (!MscCanReplaceMemWithReg(t, src, used, 0))
                        continue;
                    tagSYM *parent = used->parent;
                    if (parent && parent->size >= 16 && WideType(parent->type) &&
                        parent->offset <= used->offset && parent->offset + parent->size >= used->offset + used->size &&
                        used->offset == parent->offset)
                        used = parent;
                    if (!used->info || !used->info->id || (src->operandFlags & 0x100))
                        continue;
                    Tuple::ChangeToReg(src, &tls_0.state.placeholder);
                    src->operandFlags &= ~15u;
                    unsigned usedId = used->info->id;
                    tls_0.state.byId[usedId] = used;
                    if (!SbvTestBit(kill, usedId))
                        SbvSetBit(exposed, usedId);
                    SbvSetBit(gen, usedId);
                }
            }
            CmdFlagOpeq(t);
        }
        block->exposed = exposed;
        block->gen = gen;
        block->kill = kill;
    }
}
