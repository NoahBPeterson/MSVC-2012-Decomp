// build: /O2 /Oy-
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
    union {
        tagSBV *head;
        tagBV *nextFree;
    };
    int pool : 8;
    unsigned bitCount : 24;
};

tagSBV *SbvAlloc(tagBV *);
void SbvFreeNode(tagBV *, tagSBV *);
void SbvSetBit(tagBV *, unsigned long);
void SbvClrBit(tagBV *, unsigned long);
unsigned char SbvTestBit(tagBV *, unsigned long);
unsigned long SbvNext(tagBV *);

#include "tuple.h"

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[20];
    unsigned flags;
    Tuple *marker, *end;
    char field_24[12];
    tagBV *field_30, *field_34;
    tagBV *savedIn, *savedOut;
    tagBV *candidateIn, *candidateOut;
    tagBV *liveIn, *liveOut;
};
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;
    char field_c[60];
    int lineBase;
};

struct tagPAS { tagPAS *next; tagSYM *sym; };
tagPAS *ItfGetPas(unsigned);
struct tagGRINFO {
    unsigned long id;
    tagBV *aliases;
    int useCount, field_c;
    Tuple *firstUse;
};
struct tagSYM {
    char field_0[8];
    unsigned char kind, flags, flags_a, field_b;
    tagSYM *equiv, *nextEquiv;
    char field_14[12];
    unsigned long number;
    long size, offset;
    tagBLOCK *firstBlock, *lastBlock;
    int field_34;
    union { tagGRINFO *regInfo; tagPAS *members; };
    tagSYM *parent;
    char field_40[8];
    int position;
};

struct ThreadState {
    char field_0[0x448];
    tagSBV *first[47];
    tagSBV *last[47];
    tagBV *vectors[47];
};

struct ThreadBlock {
    char field_0[8];
    ThreadState state;
    char field_684[0xdcb0 - 8 - sizeof(ThreadState)];
    int absoluteLine;
    char field_dcb4[8];
    int line;
    char field_dcc0[0xdf34 - 0xdcc0];
    tagSYM noreg;
    char field_df80[0xdf9c - 0xdf34 - sizeof(tagSYM)];
    tagSYM **candidates;
};
extern __declspec(thread) ThreadBlock tls_0;

static __forceinline void setLine(tagFUNC *func, Tuple *instr)
{
    tls_0.line = instr->line;
    if (instr->line)
        tls_0.absoluteLine = instr->line + func->lineBase;
}

enum tagMEMPOOL { RegisterPool = 9 };
tagBV *BvAllocPbv(tagMEMPOOL);
void SbvCopy(tagBV *, tagBV *);
void SbvMinus(tagBV *, tagBV *);
void SbvFreeList(tagBV *);
void SbvFree(tagBV *);
void GrgAirlockEnterloads(tagFUNC *, tagBLOCK *, int);
void UndoRegCandidate(tagFUNC *, tagSYM *, Tuple *);
Tuple *CmdInsertEnter(tagSYM *, tagSYM *, Tuple *);
void ExtractSubreg(Tuple *, tagBV *, tagBV *);
int ItfPasDirection(Tuple *, Tuple *);

static __forceinline tagBV *newSet()
{
    tagBV *set = BvAllocPbv(RegisterPool);
    set->pool = RegisterPool;
    return set;
}

static __forceinline bool contains(tagBV *set, unsigned long bit)
{
    unsigned long base = bit & ~63UL;
    tagSBV *node = set->head;
    while (node && node->firstBit < base)
        node = node->next;
    return node && node->firstBit == base && (node->bits & BIT_masks[bit & 63]) != 0;
}

// Whether the set holds the symbol's own bit.
static __forceinline bool holds(tagBV *set, tagSYM *sym)
{
    tagSBV *node = set->head;
    unsigned long base = sym->regInfo->id & ~63UL;
    while (node && node->firstBit < base)
        node = node->next;
    return node && node->firstBit == base && (node->bits & BIT_masks[sym->regInfo->id & 63]) != 0;
}

static __forceinline void clearBit(tagBV *set, unsigned long bit)
{
    unsigned long start = bit & ~63UL;
    tagSBV *victim = set->head;
    while (victim && victim->firstBit < start)
        victim = victim->next;
    if (victim && victim->firstBit == start) {
        victim->bits &= BIT_clear_masks[bit & 63];
        if (!victim->bits)
            SbvFreeNode(set, victim);
    }
}

static __forceinline void setBit(tagBV *set, unsigned long bit)
{
    unsigned long first = bit & ~63UL;
    tagSBV **link = &set->head;
    tagSBV *entry = *link;
    while (entry && entry->firstBit < first) {
        link = &entry->next;
        entry = *link;
    }
    if (!entry || entry->firstBit != first) {
        entry = SbvAlloc(set);
        entry->firstBit = first;
        entry->next = *link;
        *link = entry;
    }
    entry->bits |= BIT_masks[bit & 63];
}

// Subtract the aliases in ascending word order, recycling each emptied node.
static __forceinline void subtract(tagBV *set, tagBV *aliases)
{
    tagSBV *kept = set->head, *removed = aliases->head;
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

static __forceinline void killAliases(tagBV *set, unsigned index)
{
    tagPAS *pas = ItfGetPas(index);
    // Group entries expand to their member lists before the outer scan resumes.
    tagPAS *group = 0;
    while (pas) {
        tagSYM *aliased = pas->sym;
        if (aliased->kind == 12) {
            group = pas;
            pas = aliased->members;
            if (!pas) {
                pas = group->next;
                continue;
            }
            aliased = pas->sym;
        }
        if (aliased->regInfo && aliased->regInfo->aliases)
            subtract(set, aliased->regInfo->aliases);
        pas = pas->next;
        if (!pas && group) {
            pas = group->next;
            group = 0;
        }
    }
}

static __forceinline bool hasOverlaps(tagSYM *sym)
{
    return sym->equiv->nextEquiv != 0;
}

// Invalidate on any overlap. The backward pass checks full coverage.
static __forceinline void killOverlaps(tagBV *available, tagSYM *written, tagSYM *member)
{
    for (; member; member = member->nextEquiv) {
        if (written != member && written->offset < member->offset + member->size &&
            member->offset < written->offset + written->size && member->regInfo && member->regInfo->id)
            SbvClrBit(available, member->regInfo->id);
    }
}

// @ 0x100cd7a0 forced 0,1,2,3,4,5,6,7,8,9,10,18,19,20,21,86,22,23,24,25,26,27,28,11,12,13,14,15,16,17,95,96,47,48,49,50,51,85,53,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,88,80,81,82,127,105,29,30,31,32,35,36,37,38,39,40,41,42,109,110,89,90,91,92,87,43,44,45,46,76,83,84,113,114,69,70,71,72,73,33,34,115,116,77,78,79,106,107,52,93,94,111,112,108,117,118,74,75,97,98,99,100,101,102,103,104,131,132,133,124,119,120,121,122,123,129,130,125,126,128; cse L42#1 off; prio _t$1#1 1; reg _t$1#1 edi; prio s473#1 2; prio _base$1#1 5; prio _enter$1#1 8; prio _kept$1#1 9; prio _removed$1#1 10; prio _entry$1#1 15; reg _entry$1#1 esi; prio _entry$1#2 16; reg _entry$1#2 esi; prio _base$1#2 17; prio t1357#1 18; prio t1322#1 19; prio t1359#1 20; prio _dst$1#1 21; reg _src$1#1 ebx; prio _written$1#1 23; prio _pas$1#1 24; reg _pas$1#1 edx; prio t1388#1 25; prio t1350#1 27; prio _i$1#1 28; prio t1387#1 29; reg t1387#1 edx; prio _t$2#1 30; reg _t$2#1 ecx; reg t1287#1 eax; reg t1293#1 eax; prio t1290#1 33; prio t1346#1 34; reg t1346#1 ecx; prio t1347#1 35; reg t1347#1 ecx; prio t1306#1 36; prio t1348#1 37; reg t1348#1 ecx; prio t1325#1 38; prio t1349#1 39; prio t1345#1 40; prio t1332#1 44; prio t1343#1 45; reg t1310#1 ecx; prio _first$1#1 48; prio _first$1#2 49; prio _link$1#1 50; prio _link$1#2 51; prio s474#1 52; prio _node$1#2 54; prio _group$1#1 56; prio _block$1#1 57; reg _block$1#1 edi; prio __tls_index$1#1 61; reg __tls_array$1#1 edx; reg __tls_index$1#2 ecx; reg __tls_array$1#2 edx; reg __tls_index$1#3 ecx; reg __tls_array$1#3 edx; prio _set$1#2 58; reg _set$1#2 esi; reg _set$1#12 ebx; order 40 6 < 3; counts entry=5178 fill bi@241.0=0:0:0 @11=1 @12=5177 @21=34958 @22=97532 @23=1769 @24=34958 @25=100817 @26=31673 @33=6046 @34=94771 @37=12 @38=94759 @41=94758 @42=1 @53=95182 @54=73435 @55=5635 @56=95182 @57=55783 @58=112834 @65=59720 @66=209 @73=2957 @74=56972 @85=2927 @86=30 @117=85142 @118=21196 @119=15675 @120=85142 @125=27508 @126=60976 @129=27507 @130=1 @137=27507 @138=1 @149=723 @150=26785 @161=27078 @162=430 @177=1 @178=236 @197=4506 @198=204 @201=27316 @202=12905 @217=34878 @218=1849 @241=1849 @242=1 @245=1 @246=0 vflags@2=2 v@2=2:88484,4:238,5:4507,6:8399,8:4710 v@1=2:20,3:20,13:5348,14:300,15:370 @169=350 @170=15744; lines docs/forced/100cd7a0.txt
void Enterloads(tagFUNC *func)
{
    // A pending definition can be undone if it is overwritten or dies at
    // the block boundary. Available tracks which registers already hold a value.
    tagBV *pending = newSet();
    tagBV *available = newSet();
    for (tagBLOCK *block = func->graph->first; block; block = block->next) {
        GrgAirlockEnterloads(func, block, 0);
        SbvCopy(available, block->liveIn);
        Tuple *t;
        for (t = block->marker->next; t != block->end; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            setLine(func, t);
            if (t->kind == 0x14 || t->opcode == 0x548 || t->opcode == 0x54a) {
                switch ((unsigned)t->opcode) {
                case 0x548: case 0x56f: case 0x571: case 0x573: case 0x575:
                case 0x576: case 0x57e: case 0x586: case 0x587: case 0x589:
                    SbvFreeList(available);
                    break;
                }
            }

            for (Tuple *src = t->src; src; src = src->next) {
                if (src->kind != KIND_REG || src->reg != &tls_0.noreg)
                    continue;
                tagSYM *read = src->sym;
                if (read->parent)
                    read = read->parent;
                unsigned long id = read->regInfo->id;
                if (contains(available, id)) {
                    clearBit(pending, read->regInfo->id);
                    continue;
                }
                if (SbvTestBit(pending, id)) {
                    UndoRegCandidate(func, read, t);
                    setLine(func, t);
                } else {
                    SbvSetBit(pending, id);
                }
                SbvClrBit(pending, read->regInfo->id);
                SbvSetBit(available, read->regInfo->id);
                Tuple *enter = CmdInsertEnter(read, &tls_0.noreg, t);
                ExtractSubreg(enter, available, pending);
                read->regInfo->firstUse = enter;
            }

            for (Tuple *dst = t->dst; dst; dst = dst->next) {
                tagSYM *written = 0;
                tagSYM *member;
                unsigned index = 0;
                switch (dst->kind) {
                case KIND_REG: {
                    if (dst->reg != &tls_0.noreg)
                        continue;
                    written = dst->sym;
                    if (written->parent)
                        written = written->parent;
                    if (holds(pending, written)) {
                        UndoRegCandidate(func, written, t);
                        setLine(func, t);
                    } else if (!(dst->operandFlags & 15)) {
                        setBit(pending, written->regInfo->id);
                    }
                    setBit(available, written->regInfo->id);
                    written->regInfo->firstUse = t;
                    if (t->opcode == 0x518)
                        continue;
                    ++written->regInfo->useCount;
                    if (!hasOverlaps(written))
                        continue;
                    member = written->equiv;
                    break;
                }
                case 2:
                    written = dst->sym;
                    if (written->regInfo && written->regInfo->id)
                        SbvClrBit(available, written->regInfo->id);
                    if (!hasOverlaps(written))
                        continue;
                    member = written->equiv;
                    break;
                case 6:
                    index = dst->field_28;
                    break;
                case KIND_PAS:
                    index = dst->field_24;
                    if (ItfPasDirection(t, dst) == -1)
                        continue;
                    break;
                default:
                    continue;
                }
                if (!written)
                    killAliases(available, index);
                else
                    killOverlaps(available, written, member);
            }
        }

        SbvMinus(pending, block->liveOut);
        if (pending->head) {
            for (unsigned long i = SbvNext(pending); i != ~0UL; i = SbvNext(0))
                UndoRegCandidate(func, tls_0.candidates[i], 0);
            SbvFreeList(pending);
            t = t->prev;
            while (!(t->flags & TUPLE_IS_INSTR) && t->kind != KIND_BLOCK)
                t = t->prev;
            setLine(func, t);
        }
        block->candidateIn = 0;
        block->candidateOut = 0;
    }
    SbvFree(pending);
    SbvFree(available);
}
