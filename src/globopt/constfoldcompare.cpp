// build: ltcg /O2 /Ob1
// Folding a compare in a successor block whose outcome the branch at the end of this block already decides.
//
// The block ends in a conditional branch on a compare (0x53d).  Each successor is walked forward (through
// fall-through blocks and unconditional branches, up to ten jumps, past one copy 0x512 and past instructions
// that touch no operand the compare reads) to the first compare it executes.  When that compare tests the same
// operands (or the operands the copy came from), its branch is redirected to the side that is known to be taken.
// With copy propagation allowed, the successor's compare is rebuilt on fresh operands and folded when
// propagation turns both sides into constants.
#include "accessors.h"
CHECKED_READ(kind)
CHECKED_READ(next)
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x34];
    unsigned char kind;                             // 3: a label
    char field_35[2];
    class Tuple *label;                             // the label's tuple
};
#pragma pack(pop)

struct tagSYM {
    char field_0[0x18];
    class Tuple *def;                               // the instruction that defines a temporary
    int field_1c;
    unsigned long number;                           // the bit of the symbol in the block sets
};

enum POGOBRANCHSTATUS { BRANCH_NORMAL, BRANCH_REVERSED, BRANCH_NEVER_TAKEN, BRANCH_ALWAYS_TAKEN, BRANCH_DEAD,
                        BRANCH_UNKNOWN = 6 };
enum POGOBRANCHTYPE { BRANCH_TYPE_0 };
struct tagPOGOBRANCHINFO {
    tagPOGOBRANCHINFO *next;
    unsigned short id;                              // +4
    int type;                                       // +8
    POGOBRANCHSTATUS status;                        // +0xc
    unsigned char copy;                             // +0x10
};
struct tagPOGOCALLSITE {
    char field_0[0x18];
    tagPOGOBRANCHINFO **branches;                   // +0x18
    char field_1c[0x18];
    unsigned short branchBuckets;                   // +0x34
};
struct tagPROBEINFO {
    tagPOGOCALLSITE *site;
    int field_4;
    int id;                                         // +8
    int field_c;
    int state;                                      // +0x10: up to 2: the kind of branch; 5: a branch that is gone
    unsigned char copy;                             // +0x14
};
struct tagBV;
struct tagLOOP;
struct tagGOPTLIST {
    tagGOPTLIST *next;
    void *item;
};

class TupleType {
public:
    unsigned bits;                                  // bits 12..16: the base type
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char cc : 5;                           // the condition code of a branch
    unsigned char ccUnsigned : 1;
    unsigned char field_f : 2;
    TupleType type;
    int field_14;
    Tuple *prev;
    unsigned operandFlags;
    int field_20;
    union {
        tagSYM *sym;
        tagSYMBOL *symbol;
        struct {
            unsigned char field_24;
            unsigned char field_25;                 // what an instruction does to its operands
        };
    };
    union {
        tagPROBEINFO *probe;                        // of a branch
        struct tagBLOCK *labelBlock;                // of a label
        __int64 value;                              // of an integer constant
    };
    Tuple *src;
    Tuple *dst;
    int field_38;
    Tuple *condSetterList;

    static Tuple *FindUseSym(Tuple *t, tagSYM *sym, Tuple **out);
    static Tuple *MakeTmpReg(TupleType type);
    static Tuple *MakeBinary(unsigned long op, TupleType type, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *where);
    static Tuple *MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b, Tuple *c,
                             void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static int CmpLeafs(Tuple *a, Tuple *b);
    static int HasBranchLabel(Tuple *t);
    static void Free(Tuple *t);
};

struct tagARC {
    tagARC *nextOut;
    tagARC *nextIn;
    struct tagBLOCK *source;
    struct tagBLOCK *destination;
};

struct tagBLOCK {
    tagBLOCK *next;
    tagBLOCK *prev;
    tagARC *incoming;
    tagARC *outgoing;
    char field_10[12];
    Tuple *marker;
    Tuple *last;
    char field_24[0x30];
    tagBV *availOut;
    char field_58[0x54];
    tagLOOP *loop;                                  // +0xac: what LgIsParentLoop is given
    char field_b0[8];
    int number;
};

struct tagFLOWGRAPH;
struct tagFUNC {
    void *symbol;
    int field_4;
    tagFLOWGRAPH *graph;
    char field_c[0xd8];
    unsigned flags;
};

// The global optimiser's thread state: what this pass reads of it.
struct GoptThreadState {
    char field_0[0xdc50];
    unsigned long maxSuccessors;                    // +0xdc50: the most successors looked at
    char field_dc54[0xdd08 - 0xdc54];
    int field_dd08;                                 // +0xdd08
    char field_dd0c[0xde70 - 0xdd0c];
    tagGOPTLIST *freeNodes;                         // +0xde70: list nodes to use again
    int field_de74;
    tagGOPTLIST *deadBlocks;                        // +0xde78: blocks whose arcs the redirection left to delete
    char field_de7c[0x1073c - 0xde7c];
    int foldMode;                                   // +0x1073c: 1: no folding; 2: only branches the profile saw live
};
__declspec(thread) GoptThreadState tls_0;
extern TupleType g_103f3870;
extern const unsigned char TupCCInverse[];
extern const unsigned char TupCCReverse[];

unsigned char GoptCopyPropagation(Tuple *t);
int GoptIntCmpEval(__int64 a, __int64 b, int isUnsigned, unsigned type, unsigned char cc);
tagARC *GoptRedirectConstantCompareJump(tagFUNC *func, tagARC *arc, Tuple *use, int taken, tagBLOCK *dest,
                                        Tuple *copy);
void GoptDeleteFlowArc(tagBLOCK *src, tagBLOCK *dst, tagFUNC *func, int flag);
void FgCorrectDominatorsGraph(tagFLOWGRAPH *graph);
int LgIsParentLoop(tagLOOP *loop, tagLOOP *parent);
unsigned char SbvTestBit(tagBV *bv, unsigned long bit);

// The next five are marked in other files.  The original was linked with their bodies in view: the first four only
// read, so a value can be loaded again behind a call of them.
__declspec(noinline) tagPOGOBRANCHINFO *PogoLookupBranchInfoFromData(tagPOGOCALLSITE *site, unsigned id, unsigned copy,
                                                                     POGOBRANCHTYPE type)
{
    for (tagPOGOBRANCHINFO *info = site->branches[id % site->branchBuckets]; info; info = info->next)
        if (info->id == id && info->copy == copy && info->type == type)
            return info;
    return 0;
}
__declspec(noinline) tagPOGOBRANCHINFO *PogoLookupBranchInfo(tagPROBEINFO *probe)
{
    return PogoLookupBranchInfoFromData(probe->site, probe->id, probe->copy, (POGOBRANCHTYPE)probe->state);
}
__declspec(noinline) POGOBRANCHSTATUS PogoGetBranchStatus(tagPROBEINFO *probe)
{
    if (probe->state == 5)
        return BRANCH_DEAD;
    if (probe->state > 2)
        return BRANCH_NORMAL;
    tagPOGOBRANCHINFO *info = PogoLookupBranchInfo(probe);
    if (!info)
        return BRANCH_UNKNOWN;
    return info->status;
}
__declspec(noinline) int PogoBranchStatusIsLive(POGOBRANCHSTATUS status)
{
    return status == BRANCH_NORMAL || status == BRANCH_REVERSED;
}
__declspec(noinline) tagGOPTLIST *GoptListPop(tagGOPTLIST *list, void **item)
{
    if (list) {
        tagGOPTLIST *rest = list->next;
        *item = list->item;
        list->next = tls_0.freeNodes;
        tls_0.freeNodes = list;
        return rest;
    }
    *item = 0;
    return 0;
}

// The kind of an operand, read anew at every test.
static __forceinline unsigned char KindOf(Tuple *t)
{
    return t->kind;
}

// Is there an instruction between two tuples?  In the file because its caller relies on edx being left alone.
__declspec(noinline) int GoptSideEffectsInRange(Tuple *from, Tuple *to)
{
    Tuple *end = to->prev->next;
    Tuple *t = from;
    do {
        t = t->next;
        if (t == end)
            return 0;
    } while (!(t->flags & 1));
    return 1;
}

// Stand-in for the function of that name (0x10061da0): a call the whole-program link can look into.  Like the
// original it never reads its third argument, so the caller passes whatever ecx holds.
__declspec(noinline) unsigned char GoptCompareSpecialCase(Tuple *t, __int64 *sa, __int64 *sb, unsigned __int64 *ua,
                                                          unsigned __int64 *ub, unsigned char *isUnsigned)
{
    if (!GoptIntCmpEval(t->value, t->src->value, t->kind, t->opcode, t->flags))
        return 0;
    *sa = t->value;
    *ua = t->value;
    *ub = t->src->value;
    *isUnsigned = t->kind;
    return 1;
}

// Is this opcode, from 0x5bc on, none of the conditional branches?
static __forceinline int IsPlainOpcode(unsigned long op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline unsigned CcUnsignedOf(Tuple *t)
{
    unsigned v = t->ccUnsigned;
    __assume(v <= 1);
    return v;
}

// 1 << kind for an integer or an address constant, 0 for any other.
static __forceinline int ConstantMask(Tuple *t)
{
    unsigned char kind = t->kind;
    int mask = (1 << kind) & 0x180;
    if (!mask)
        return 0;
    return mask;
}

static __forceinline unsigned char CcUnsignedByte(Tuple *t)
{
    unsigned char v = t->ccUnsigned;
    __assume(v <= 1);
    return v;
}

// 1 << kind for a register or a memory operand, 0 for any other.
static __forceinline int SymRefMask(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// A branch that tests a condition: it has condition setters, or is one of the conditional opcodes.
static __forceinline bool IsCondBranch(Tuple *t)
{
    return t->condSetterList || t->opcode == 0x54d || (t->opcode > 0x5bb && !IsPlainOpcode(t->opcode));
}

// Walks t back to the last instruction or label of its block; t becomes 0 when the block's marker comes first.
static __forceinline void FindLastInstrOrLabel(Tuple *&t)
{
    for (; t; t = t->prev) {
        if (t->flags & 1)
            return;
        if (Read_kind(t) == 0x19)
            break;
        if (Read_kind(t) == 0x1a)
            return;
    }
    t = 0;
}

// @ 0x101119f0 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,21,22,23,24,25,26,30,27,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,17,18,19,20,28,29,80,81,54,55,56,57,58,59,60,61,62,63,64,65,66,67,68,69,70,71,72,73,74,75,76,77,153,78,79,84,85,86,87,88,89,90,82,83,93,94,112,113,95,96,118,119,120,121,122,91,92,124,101,102,103,104,105,106,107,98,99,100,114,115,108,109,110,111,137,138,97,116,117,161,162,125,126,127,155,156,139,140,128,129,130,131,132,141,163,164,123,133,134,135,136,157,158,159,160,150,151,152~,146,147,148,149,142,143,144,145,154/165,166,167,168,169,170,171,172,173,174,175,176,177,178,179,180; counts entry=115131000 fill L4#1=114975000/156000 L2#1=115128697/2303 L14#1=79237398/2153902 L16#1=33991453/45245945 L18#1=594/29692369 L18#2=594/29691775 L18#3=594/29691181 L19#1=29691181/0 L22#1=594/29690587 L22#2=594/29689993 L22#3=594/29689399 L22#4=594/29688805 L38#1=33713396/24001 L40#2=54726437/28471708 @127=10447764 @128=73971324 L44#2=2086/104311695 L48#1=39691980/64619715 L48#2=33314306/31305409 @143=2347 @144=117335883 L57#2=98212187/79988638 L73#1=96141352/2070835 L80#1=87431100/9241271 L86#1=21864275/65566825 L86#2=3676710/61890115 L86#3=307976/61582139 L90#1=1243/62144883 L90#2=5768433/56376450 @125=73969238 @126=30342457 L201#1=84052097/366991 L26#1=79177399/59999 L40#1=29692651/49484749 L58#1=60866159/19122479 @141=1217 @142=60864942 L66#1=8265883/10860160 L92#1=5415468/352965 L94#1=4893519/521949 L99#1=5066400/102 L101#1=1056878/4009535 L101#2=4009455/80 L103#1=3270569/1795764 L106#1=101/5066196 L106#2=101/5066095 L106#3=4844135/221960 L108#1=4462203/381932 L125#1=1020816/3675340 L125#2=3138436/536904 L153#1=4136256/22996 L153#4=1874661/2519545 L153#5=5999/2513546 L158#1=1747685/765861 L159#1=1650702/770861 L162#1=2062628/285948 L167#2=2135615/118978 L175#1=2513546/0 L177#1=2229592/283954 L81#1=8677315/563956 L103#2=1795728/36 L73#3=31/1540816 L73#4=1000/1539816 L76#1=1539785/31 L159#2=697874/72987 L158#2=511907/253954 L158#3=91983/161971 L131#1=216961/319943 L134#1=162971/156972 L153#2=257947/6 L153#3=3/3 L94#2=306970/214979 L94#3=172983/41996 L110#2=81984/299940 L110#3=233953/65987 @647=7 @648=366984 @645=366984 @646=8000 L181#1=235960/47994 L184#1=210962/24999 L184#2=24995/4 L134#2=3/156969 L134#3=84983/71986 L138#1=2/84984 L168#1=91983/26995 L170#1=93981/2 L170#2=1/1 L181#2=47990/4 L191#1=13997/58994 L191#2=50995/7999 L28#1=2/59997 L29#1=2/59995 L168#2=2000/24995 L99#2=51/51 L99#4=13/13 L181#3=1/3 L181#4=1/2 L181#5=1/1 L184#3=1/3 L184#4=1/2 L184#5=1/1 L162#2=99982/185966 L19#2=0/0 L32#1=1/1 L35#1=1/2 L175#2=0/0; prio t1672#1 64; prio _tmp$1#1 66; prio _dest$1#1 80; prio t1685#1 81; prio _copy$1#1 84; prio _newCmp$1#1 85; prio _use$1#1 87; prio _ub$1#1 89; prio _v$1#2 90; prio _cc$1#1 92; prio t1662#1 93; prio _taken$1#2 95; prio _cmp$1#1 98; prio t1683#1 101; reg t1677#1 edx; spill t1591#1; prio _s$1#1 32; reg t1598#1 eax; reg t1597#1 ecx; reg s2024#1 edx; reg _ua$1#1 esi; reg _label$1#1 edx; prio _special$1#1 94; cjoin @20 @8; cjoin @19 @16; cjoin @28 @17; corder @30 < @17 < @25 < @23 < @22 < @24 < @18 < @16; slot _dead$ -8; lines docs/forced/101119f0.txt
void GoptConstantFoldCompareBlk(tagBLOCK *block, tagFUNC *func, int flag)
{
    if (tls_0.foldMode == 1)
        return;
    int special = (func->flags & 0x4000800) ? 1 : 0;
    int propagated = 0;
    int hasCmp = 0;
    Tuple *cmp;                                     // read only when hasCmp is set

    // The last instruction or label of the block.
    Tuple *t = block->last->prev;
    FindLastInstrOrLabel(t);
    if (t) {
        unsigned long op = t->opcode;
        if (op == 0x54d)
            return;
        if (t->kind == 0x11 && IsCondBranch(t)) {
            Tuple *label = t->src;
            if (label->kind == 4 && label->symbol->kind == 3 && label->symbol->label) {
                if (tls_0.foldMode == 2 && !PogoBranchStatusIsLive(PogoGetBranchStatus(t->probe)))
                    return;
                cmp = label->next->sym->def;
                if (cmp && cmp->opcode == 0x53d && cmp->src->kind != 6 && Read_kind(cmp->src->next) != 6)
                    hasCmp = 1;
            }
        }
        if (special) {
            // Only a block that ends in an assignment of a constant.
            if (op != 0x510) {
                if (op != 0x547)
                    return;
                t = t->prev;
                if (t->opcode != 0x510)
                    return;
            }
            if (Read_kind(t->dst) != 2 || !ConstantMask(t->src))
                return;
        }
    } else if (special)
        return;
    if (!hasCmp && !flag)
        return;

    unsigned count = 0;
    for (tagARC *next = block->outgoing; next && ++count <= tls_0.maxSuccessors; ) {
        tagARC *arc = next;
        next = arc->nextOut;
        tagBLOCK *dest = arc->destination;
        if (block->next == dest && !tls_0.field_dd08)
            continue;

        // Walk the successor to the first instruction that matters.
        Tuple *copy = 0;
        unsigned jumps = 0;
        Tuple *p = dest->marker;
        for (;;) {
            p = p->next;
            while (p && !(p->flags & 1)) {
                if (Read_kind(p) == 0x19) {
                    p = 0;
                    break;
                }
                p = p->next;
            }
            if (!p) {
                dest = dest->next;
                if (!dest) {
                    p = 0;
                    break;
                }
                p = dest->marker;
                continue;
            }
            if (Read_kind(p) == 0x11 && !IsCondBranch(p) && Tuple::HasBranchLabel(p) && !(p->flags & 8)) {
                p = p->src->symbol->label;
                dest = p->labelBlock;
                if (++jumps > 10)
                    break;
                continue;
            }
            if (p->opcode == 0x512) {
                if (copy)
                    break;
                copy = p;
                continue;
            }
            if (p->field_25 != 2 && p->field_25 != 1 && p->field_25 != 0x12)
                break;
        }
        Tuple *u = p;
        if (!u || u->opcode != 0x53d)
            continue;
        if (dest->number <= block->number)
            continue;
        if (block->loop != dest->loop && (!block->loop || LgIsParentLoop(dest->loop, block->loop)))
            continue;

        Tuple *a = u->src;
        Tuple *b = u->src->next;
        if (special && (KindOf(a) != 2 || !ConstantMask(b) || a->sym != t->dst->sym))
            continue;
        if (KindOf(a) == 2 && (a->operandFlags & 0x100))
            continue;
        if (KindOf(b) == 2 && (b->operandFlags & 0x100))
            continue;
        Tuple *use = Tuple::FindUseSym(u, u->dst->sym, 0);
        if (!use || GoptSideEffectsInRange(u, use) || use->kind == 0x10)
            continue;
        if (copy) {
            Tuple *d = copy->dst;
            if (!SymRefMask(d) || !d->sym->field_1c || Tuple::CmpLeafs(d, u->src))
                continue;
            a = copy->src;
        }

        // The successor's compare and branch, rebuilt on their own.
        TupleType type = u->type;
        Tuple *tmp = Tuple::MakeTmpReg(g_103f3870);
        Tuple *newCmp = Tuple::MakeBinary(0x53d, type, tmp, a, b, 0, 0);
        tmp->sym->def = newCmp;
        Tuple *br = Tuple::MakeBranch(0x546, use->cc, use->src->symbol->label, newCmp->dst, newCmp, 0, 0);
        newCmp->next = br;
        br->prev = newCmp;
        br->ccUnsigned = CcUnsignedByte(use);

        if (flag && GoptCopyPropagation(newCmp)) {
            propagated = 1;
            __int64 sa, sb;
            unsigned __int64 ua, ub;
            unsigned char isUnsigned;
            bool known = true;
            if (!GoptCompareSpecialCase(newCmp, &sa, &sb, &ua, &ub, &isUnsigned)) {
                Tuple *s = newCmp->src;
                Tuple *s2;
                if (s->kind != 7 || ((s2 = s->next) && Read_kind(s2) != 7))
                    known = 0;
                else {
                    sa = ua = s->value;
                    unsigned __int64 right = s2 ? s2->value : 0;
                    ub = right;
                    isUnsigned = (newCmp->type.bits & 0x1f000) == 0x1000;
                }
            }
            if (known) {
                unsigned char taken = GoptIntCmpEval(ua, ub, isUnsigned, (unsigned short)u->type.bits & 0xfff,
                                                     use->cc);
                next = GoptRedirectConstantCompareJump(func, arc, use, taken, dest, copy);
                Tuple::Free(newCmp);
                Tuple::Free(br);
                continue;
            }
        }
        if (!(propagated && copy && SbvTestBit(dest->availOut, copy->dst->sym->number))
            && hasCmp && !GoptSideEffectsInRange(cmp, t)) {
            // Does the successor's compare test what this block's compare tested?
            int same = 0;
            unsigned char cc = br->cc;
            int ccUnsigned = CcUnsignedOf(br);
            if (newCmp->type.bits == cmp->type.bits || cc == 1 || cc == 2) {
                if (!Tuple::CmpLeafs(newCmp->src, cmp->src) && !Tuple::CmpLeafs(newCmp->src->next, Read_next(cmp->src)))
                    same = 1;
                else if (!Tuple::CmpLeafs(newCmp->src, cmp->src->next)
                         && !Tuple::CmpLeafs(newCmp->src->next, cmp->src)) {
                    cc = TupCCReverse[cc];
                    same = 1;
                }
            }
            if (!same && copy) {
                if (!Tuple::CmpLeafs(u->src, cmp->src) && !Tuple::CmpLeafs(u->src->next, cmp->src->next))
                    same = 1;
                else if (!Tuple::CmpLeafs(u->src, cmp->src->next) && !Tuple::CmpLeafs(u->src->next, cmp->src)) {
                    cc = TupCCReverse[cc];
                    same = 1;
                }
            }
            if (tls_0.foldMode == 2 && !PogoBranchStatusIsLive(PogoGetBranchStatus(t->probe)))
                return;
            if (same) {
                unsigned char taken;
                int known = 1;
                if (cc == t->cc && ((u->type.bits & 0x1f000) != 0x5000 || cc == 2 || cc == 1
                                    || ccUnsigned == t->ccUnsigned))
                    taken = 1;
                else if (cc == TupCCInverse[t->cc] && ((u->type.bits & 0x1f000) != 0x5000 || cc == 2 || cc == 1
                                                       || ccUnsigned != t->ccUnsigned))
                    taken = 0;
                else
                    known = 0;
                if (known) {
                    // The arc leads to where the branch jumps when it starts with the branch's label.
                    Tuple *first = arc->destination->marker->next;
                    if (first->kind != 0x1a || t->src->symbol->label != first)
                        taken = !taken;
                    next = GoptRedirectConstantCompareJump(func, arc, use, taken, dest, 0);
                }
            }
        }
        Tuple::Free(newCmp);
        Tuple::Free(br);
    }

    if (tls_0.deadBlocks) {
        FgCorrectDominatorsGraph(func->graph);
        while (tls_0.deadBlocks) {
            tagBLOCK *dead;
            tls_0.deadBlocks = GoptListPop(tls_0.deadBlocks, (void **)&dead);
            GoptDeleteFlowArc(0, dead, func, 0);
        }
    }
}
