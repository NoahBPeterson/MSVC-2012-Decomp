// build: ltcg /EHs-c-
// vect_vnf.obj: turns a loop of the flow graph into a do-loop statement: its bounds, step and test are copied into
// the statement's record, and the code of the three parts (before, body, after) is taken out of the instruction list.

struct tagSYM;
struct tagBV;
struct tagFUNC;
struct tagARC;
struct DoLoopInfo;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum LUR_ANALYSIS_RESULT { LUR_NONE = 0 };
enum { KIND_REG = 1, KIND_BRANCH = 0x11, KIND_BLOCK = 0x19 };

class TupleType {
public:
    unsigned bits;
    __forceinline TupleType(const TupleType &other) : bits(other.bits) {}
};

class Tuple {
public:
    typedef void (*Insert)(Tuple *, Tuple *);
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind, flags, field_e;
    unsigned char condition : 5, conditionFlag : 1; // 0x0f
    TupleType type;                                 // 0x10
    unsigned web : 2, defNo : 30;                   // 0x14
    Tuple *prev;                                    // 0x18: for a leaf its definition's leaf, or the instruction it is in
    int field_1c, field_20;
    tagSYM *sym;                                    // 0x24
    union { tagSYM *reg; int field_28; };
    int field_2c;
    Tuple *src, *dst;                               // 0x30, 0x34
    int field_38;
    DoLoopInfo *info;                               // 0x3c

    void set_ssa_DefNo(unsigned value);
    static struct tagBLOCK *FindBlock(Tuple *);
    static Tuple *MakeDoLoop(unsigned long opcode, Insert insert, Tuple *where);
    static Tuple *MakePhi(TupleType type);
    static Tuple *MakeBlock();
    static Tuple *Copy(Tuple *, tagMEMPOOL);
    static Tuple *ChangeToSym(Tuple *);
    static void ChangeSDSUtoSDMU(Tuple *);
    static Tuple *UnlinkDst(Tuple *, Tuple *);
    static Tuple *AppendDst(Tuple *, Tuple *);
    static void RemoveSrc(Tuple *, Tuple *);
    static void Remove(Tuple *, int);
    static void RemoveEx(Tuple *);
    static void RemoveBranch(Tuple *);
    static void RemoveRange(Tuple *, Tuple *);
    static void InsertAfter(Tuple *, Tuple *);
    static void UnlinkList(Tuple *, Tuple *);
};

#pragma pack(push, 1)
struct tagSYM {
    char field_0[8];
    unsigned char regClass;                         // 0x08
    char field_9[3];
    int key;                                        // 0x0c
    char field_10[8];
    Tuple *definition;                              // 0x18
    char field_1c[4];
    unsigned number;                                // 0x20
    char field_24[0x13];
    Tuple *label;                                   // 0x37
};
#pragma pack(pop)

struct tagBLOCK {
    tagBLOCK *next, *prev;
    struct BlockEdge { char field_0[8]; tagBLOCK *block; } *in;   // 0x08
    char field_c[0x10];
    Tuple *marker, *end;                            // 0x1c, 0x20
    char field_24[8];
    tagBV *live;                                    // 0x2c
};

struct tagLUR {
    char field_0[0x38];
    Tuple *lower;                                   // 0x38
    Tuple *start;                                   // 0x3c: the leaf that brings the first value into the loop
    Tuple *upper;                                   // 0x40
    Tuple *stride;                                  // 0x44
    Tuple *iv;                                      // 0x48
    Tuple *field_4c;
    Tuple *increment;                               // 0x50
    char field_54[0xc];
    Tuple *doLoop;                                  // 0x60
};

struct tagLOOP {
    tagLOOP *next;
    char field_4[8];
    tagBLOCK *preheader, *before, *header, *latch, *after;  // 0x0c to 0x1c
    char field_20[0x20];
    tagLUR *lur;                                    // 0x40
    char field_44[8];
    unsigned field_4c : 1, guarded : 1, field_4c_2 : 30;    // 0x4c
};

struct DoLoopInfo {
    Tuple *lower, *upper;
    char field_8[0x14];
    Tuple *stride;                                  // 0x1c
    Tuple *iv;                                      // 0x20
    Tuple *bodyStart, *beforeStart, *afterStart;    // 0x24
    int number;                                     // 0x30
    int field_34;
    bool guarded;                                   // 0x38
    unsigned char condition;                        // 0x39
    unsigned char conditionFlag;                    // 0x3a
    char field_3b;
    unsigned compareType, limitType;                // 0x3c, 0x40
    unsigned char field_44;
    bool field_45;
    char field_46[2];
    int field_48;
    bool field_4c, field_4d, field_4e, field_4f, field_50;
    char field_51[3];
    Tuple *bodyEnd, *beforeEnd, *afterEnd;          // 0x54
    tagBV *liveIn, *liveOut;                        // 0x60
    char field_68[0xc];
    Tuple *beforePhi, *guardPhi, *afterPhi;         // 0x74
    Tuple *field_80, *field_84, *field_88, *field_8c, *field_90, *field_94, *field_98, *field_9c;
    char field_a0[0x18];
    int guardProbe, branchProbe;                    // 0xb8, 0xbc
};

struct FuncFlags { char field_0[0xe4]; unsigned flags; };
class VectorizerDiagnosticManager {
public:
    void QueueDoLoopFormDiagnostic(tagLOOP *, LUR_ANALYSIS_RESULT);
};

// The thread's block. It is defined here so that the file's own link puts it at 0.
struct ThreadBlock {
    char field_0[0xdccc];
    FuncFlags *func;                                // 0xdccc
    char field_dcd0[0x18e0];
    VectorizerDiagnosticManager *diagnostics;       // 0xf5b0
    char field_f5b4[8];
    int doLoopNumber;                               // 0xf5bc
    char field_f5c0[0x117c];
    int pogoMode;                                   // 0x1073c, 2: the profile is being used
};
__declspec(thread) ThreadBlock tls_0;
extern TupleType g_103f38f4;
extern const unsigned char TupCCInverse[];
extern const unsigned long RegAttrib[];

void sub_10079580(tagLOOP *);
int LurMultipleExits(tagLOOP *);
Tuple *sub_10086ef0(Tuple *, Tuple *);
void sub_100873f0(Tuple *);
void VNF_CopyDebugTagsAndRegion(Tuple *, Tuple *);
void SbvCopy(tagBV *, tagBV *);
void SbvClrBit(tagBV *, unsigned long);
void SsaAddUse(unsigned, Tuple **, Tuple *);
void SsaAddAllUses(Tuple *);
void SsaRemoveAllUses(Tuple *);
tagBLOCK *FgSplitBlock(tagFUNC *, tagBLOCK *, Tuple *);
void FgDeleteArcBlks(tagBLOCK *, tagBLOCK *, tagFUNC *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
__declspec(noreturn) void assert(const unsigned short *, int);
#define SOURCE_FILE (const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\vect_vnf.cpp"

// The body of Tuple::FindBlock (tuple/instrblock.cpp): the caller relies on the registers that it leaves alone.
__declspec(noinline) tagBLOCK *Tuple::FindBlock(Tuple *t)
{
    do {
        if (t->kind == KIND_BLOCK)
            return (tagBLOCK *)t->field_28;
        t = t->prev;
    } while (t);
    return 0;
}

// VNF_MatchSrcs (vnf_matchsrcs.cpp). Its body stands here too: the link sees that it does not keep the addresses.
static __forceinline bool ConvertedFromKey(Tuple *operand, int key)
{
    return ((1 << operand->kind) & 6) && operand->sym->definition && operand->sym->definition->opcode == 0x514 &&
           operand->sym->definition->src->sym->key == key;
}
__declspec(noinline) void VNF_MatchSrcs(Tuple *t, tagSYM *sym, bool *first, bool *second, bool *either)
{
    int key = sym->key;
    Tuple *s = t->src;
    bool const1 = s->kind == 2 && s->sym->key == key;
    Tuple *s2 = s->next;
    bool const2 = s2->kind == 2 && s2->sym->key == key;
    bool conv1 = ConvertedFromKey(t->src, key);
    bool conv2 = ConvertedFromKey(s->next, key);
    *first = const1 | conv1;
    *second = const2 | conv2;
    *either = conv1 | conv2;
}

// A short stand-in for sub_10087d90 (the whole one is in classify_loop_b168.cpp): can the loop become a do-loop?
// It stands here for one thing: the link sees that the two addresses are written through and not kept.
__declspec(noinline) int sub_10087d90(tagLOOP *loop, Tuple **limit, Tuple **culprit)
{
    *culprit = 0;
    if (!loop->preheader)
        return 0x10;
    if (LurMultipleExits(loop))
        return 9;
    for (Tuple *t = loop->header->marker; t != loop->latch->end->next; t = t->next) {
        if (t->opcode == 0x54f) {
            *culprit = t;
            return 0x26;
        }
    }
    *limit = loop->latch->end->prev;
    return 0;
}

static __forceinline unsigned Flags(FuncFlags *func) { __assume(func != 0); return func->flags; }

// Accessors with an assertion: the original reads the field again at each use.
static __forceinline Tuple *Definition(tagSYM *sym) { __assume(sym != 0); return sym->definition; }
static __forceinline Tuple *DefinitionOf(Tuple *leaf) { __assume(leaf != 0); return leaf->prev; }
static __forceinline unsigned DefNo(Tuple *leaf) { __assume(leaf != 0); return leaf->defNo; }

static __forceinline unsigned char KindOf(Tuple *t) { unsigned char kind = t->kind; __assume(t != 0); return kind; }

// Is the tuple of one of the kinds?
static __forceinline int KindMask(Tuple *t, int kinds)
{
    int mask = (1 << KindOf(t)) & kinds;
    if (!mask)
        return 0;
    return mask;
}
static __forceinline int IsLeaf(Tuple *t) { return KindMask(t, 6); }

// The place is worked out before the copy is made.
static __forceinline void SetCopy(Tuple *&place, Tuple *leaf) { place = Tuple::Copy(leaf, MEMPOOL_DEFAULT); }

static __forceinline Tuple *&Link(Tuple **slot) { return (*slot)->prev; }
static __forceinline void AddUse(Tuple **slot, Tuple *doLoop)
{
    __assume(slot != 0);
    Tuple *t = *slot;
    if (KindMask(t, 6) || KindMask(t, 0x60)) {
        if (t->kind == KIND_REG && t->reg && t->reg->regClass == KIND_REG && (RegAttrib[t->reg->number] & 4))
            return;
        if (Link(slot))
            SsaAddUse(Link(slot)->defNo, slot, doLoop);
    }
}

// @ 0x10087490 forced 0,2,3,4,19,20,21,22,23,24,25,26,108,27,28,29,30,31,33,36,38,41,43,44,45,46,47,48,49,50,58,59,60,61,64,66,70,71,74,76,77,79,82,83,90,91,98,99,106,39,92,96,97,34,35,84,88,89,37,1,51,52,53,54,55,56,78,42,57,5,8,10,12,14,16,17,32,9,11,13,15,69/6,7,18,40,62,63,65,67,107,68,72,73,75,80,81,85,86,87,93,94,95,100,101,102,103,104,105; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; conv ?MakeDoLoop@Tuple@@SIPAV1@KP6IXPAV1@0@Z0@Z dead=0,1; cse L225#21 off; cse L226#21 off; cse L227#21 off; cse L76#5 off; cse L80#6 off; cse L90#7 off; cse L213#1 off; reg t2007 ecx; reg t2041 ecx; reg t2044 esi; reg t2047 ecx; reg t2051 ecx; reg t2054 esi; reg t2059 eax; reg t2091 edx; reg t2097 ecx; reg _to$1 ebx; prio t2130 last; prio t2120 last; reg t2076 eax; reg t2095 ecx; reg t2109 eax; reg t2131 eax; reg t2133 eax; reg t2149 eax; reg t2150 eax; reg t2087 ecx; reg t2089 eax; prio t2152 last; order 14 9 < 8; order 14 58 < 59; order 14 59 < 60
tagLOOP *sub_10087490(tagFUNC *func, tagLOOP *loop)
{
    bool hasCount = false;
    int count = 0;
    bool pragma1 = false, pragma2 = false, pragma3 = false, pragma4 = false, pragma5 = false;
    tagBLOCK *block = loop->preheader ? loop->preheader : loop->header->prev;
    Tuple *first = block->marker;
    for (Tuple *t = block->end->prev, *prev; t != first; t = prev) {
        prev = t->prev;
        if (t->kind == 0xe)
            break;
        if (t->kind == 0x16) {
            if (t->opcode == 0x5b0) {
                if (!hasCount) {
                    hasCount = true;
                    count = t->field_28;
                }
            } else if (t->opcode == 0x5b1)
                pragma1 = true;
            else if (t->opcode == 0x5b2)
                pragma2 = true;
            else if (t->opcode == 0x5b3)
                pragma3 = true;
            else if (t->opcode == 0x5b4)
                pragma4 = true;
            else if (t->opcode == 0x5b5)
                pragma5 = true;
            else
                continue;
            Tuple::RemoveEx(t);
        }
    }

    if (loop->guarded && !(Flags(tls_0.func) & 0x4000000) && !(Flags(tls_0.func) & 0x200000) &&
        !(Flags(tls_0.func) & 0x800000))
        sub_10079580(loop);
    Tuple *limit = 0;
    Tuple *culprit = 0;
    int reason = sub_10087d90(loop, &limit, &culprit);
    if (reason) {
        tls_0.diagnostics->QueueDoLoopFormDiagnostic(loop, (LUR_ANALYSIS_RESULT)reason);
        return loop->next;
    }

    Tuple *guard = 0;
    if (loop->guarded)
        guard = loop->before->in->block->end->prev;
    Tuple *where = loop->preheader->end->prev;
    if (guard)
        where = guard->prev->prev;
    if (where->kind == KIND_BRANCH) {
        tagBLOCK *from = Tuple::FindBlock(where);
        tagBLOCK *to = from->next;
        tagBLOCK *added = FgSplitBlock(func, from, where->next);
        FgDeleteArcBlks(from, to, func);
        FgAddArc(func, from, added);
        FgAddArc(func, added, to);
        where = added->marker;
        loop->preheader = added;
    }

    Tuple *doLoop = Tuple::MakeDoLoop(0x556, Tuple::InsertAfter, where);
    tagLUR *lur = loop->lur;
    lur->doLoop = doLoop;
    SbvCopy(doLoop->info->liveIn, loop->header->live);
    SbvCopy(doLoop->info->liveOut, loop->after->next->live);
    SbvClrBit(doLoop->info->liveIn, lur->iv->sym->number);
    SbvClrBit(doLoop->info->liveOut, lur->iv->sym->number);
    doLoop->info->field_45 = hasCount;
    doLoop->info->field_4c = pragma1;
    doLoop->info->field_48 = count;
    doLoop->info->field_4d = pragma2;
    doLoop->info->field_4e = pragma3;
    doLoop->info->field_4f = pragma4;
    doLoop->info->field_50 = pragma5;
    doLoop->info->number = tls_0.doLoopNumber;
    tls_0.doLoopNumber++;
    doLoop->info->guarded = loop->guarded;
    SetCopy(doLoop->info->lower, lur->lower);
    if (IsLeaf(doLoop->info->lower) && Definition(doLoop->info->lower->sym)) {
        Tuple::ChangeSDSUtoSDMU(Definition(doLoop->info->lower->sym));
        Tuple::ChangeToSym(doLoop->info->lower);
    }
    if (DefNo(doLoop->info->lower)) {
        doLoop->info->lower->web = 0;
        doLoop->info->lower->set_ssa_DefNo(0);
        doLoop->info->lower->prev = lur->start;
    }
    SetCopy(doLoop->info->upper, lur->upper);
    if (IsLeaf(doLoop->info->upper) && Definition(doLoop->info->upper->sym)) {
        Tuple::ChangeSDSUtoSDMU(Definition(doLoop->info->upper->sym));
        Tuple::ChangeToSym(doLoop->info->upper);
    }
    SetCopy(doLoop->info->stride, lur->stride);
    VNF_CopyDebugTagsAndRegion(doLoop, loop->latch->end->prev);
    doLoop->info->beforePhi = Tuple::MakePhi(g_103f38f4);
    doLoop->info->guardPhi = Tuple::MakePhi(g_103f38f4);
    doLoop->info->afterPhi = Tuple::MakePhi(g_103f38f4);

    // The do-loop itself defines the induction variable from here on.
    Tuple *phi = loop->lur->iv->prev;
    Tuple *iv = phi->dst;
    Tuple::UnlinkDst(phi, iv);
    doLoop->info->iv = iv;
    iv->prev = doLoop;
    Tuple *next = lur->increment->dst;
    if (!guard) {
        Tuple::UnlinkDst(lur->increment, next);
        Tuple::AppendDst(doLoop, next);
        next->prev = doLoop;
    }
    for (Tuple *s = phi->src; s; s = s->next) {
        if (s->prev->defNo == lur->start->defNo)
            SetCopy(doLoop->info->field_80, s);
    }
    SsaRemoveAllUses(phi);
    Tuple::Remove(phi, 0);

    if (guard) {
        Tuple *exitPhi = sub_10086ef0(guard->src->sym->label, doLoop->info->iv);
        if (exitPhi) {
            Tuple *initial = 0;
            unsigned defNo = lur->start->defNo;
            int sources = 0;
            for (Tuple *s = exitPhi->src; s; s = s->next) {
                sources++;
                if (s->prev->defNo == defNo)
                    initial = s;
            }
            if (sources == 2) {
                Tuple *dst = exitPhi->dst;
                Tuple::UnlinkDst(exitPhi, dst);
                Tuple::AppendDst(doLoop, dst);
                dst->prev = doLoop;
                SsaRemoveAllUses(exitPhi);
                Tuple::Remove(exitPhi, 0);
            } else {
                SsaRemoveAllUses(exitPhi);
                Tuple::RemoveSrc(exitPhi, initial);
                SsaAddAllUses(exitPhi);
                Tuple *dst = lur->increment->dst;
                Tuple::UnlinkDst(lur->increment, dst);
                Tuple::AppendDst(doLoop, dst);
                dst->prev = doLoop;
            }
        }
        Tuple *tested = guard->src->next;
        if (!IsLeaf(tested) || !Definition(tested->sym))
            assert(SOURCE_FILE, 0x381);
        Tuple *result = tested->prev;
        Tuple *compare = result->prev;
        SsaRemoveAllUses(compare);
        SetCopy(doLoop->info->field_90, result);
        bool isFirst, isSecond, converted;
        VNF_MatchSrcs(compare, iv->sym, &isFirst, &isSecond, &converted);
        Tuple *bound;
        if (isFirst)
            bound = compare->src->next;
        else if (isSecond)
            bound = compare->src;
        else
            assert(SOURCE_FILE, 0x38f);
        SetCopy(doLoop->info->field_88, bound);
        sub_100873f0(compare->src->prev);
        if (tls_0.pogoMode == 2)
            doLoop->info->guardProbe = guard->field_28;
        VNF_CopyDebugTagsAndRegion(doLoop->info->guardPhi, guard);
        Tuple::RemoveEx(compare);
        Tuple::RemoveBranch(guard);
    }

    Tuple *branch = loop->latch->end->prev;
    doLoop->info->condition = branch->condition;
    doLoop->info->conditionFlag = branch->conditionFlag;
    SetCopy(doLoop->info->field_94, lur->increment->src->prev);
    SetCopy(doLoop->info->field_8c, next);
    SetCopy(doLoop->info->field_98, branch->src->next->prev);
    Tuple *start = lur->field_4c->prev; doLoop->info->field_9c = start;
    SsaRemoveAllUses(lur->increment);
    sub_100873f0(lur->increment->src->prev);
    VNF_CopyDebugTagsAndRegion(doLoop->info->beforePhi, lur->increment);
    VNF_CopyDebugTagsAndRegion(doLoop->info->afterPhi, branch);
    Tuple *compare = branch->prev;
    doLoop->info->compareType = compare->type.bits;
    bool isFirst, isSecond, converted;
    VNF_MatchSrcs(compare, iv->sym, &isFirst, &isSecond, &converted);
    if (isFirst) {
        doLoop->info->limitType = compare->src->type.bits;
        SetCopy(doLoop->info->field_84, compare->src->next);
    } else if (isSecond) {
        doLoop->info->limitType = compare->src->next->type.bits;
        SetCopy(doLoop->info->field_84, compare->src);
        doLoop->info->condition = TupCCInverse[doLoop->info->condition];
    } else
        assert(SOURCE_FILE, 0x3c4);
    if (tls_0.pogoMode == 2)
        doLoop->info->branchProbe = branch->field_28;
    SsaRemoveAllUses(branch->prev);
    if (isFirst && converted)
        sub_100873f0(compare->src->prev);
    if (isSecond && converted)
        sub_100873f0(compare->src->next->prev);
    Tuple::RemoveEx(lur->increment);
    Tuple::RemoveRange(branch->prev, branch->next);

    // Give each part a block tuple as its end and take it out of the list.
    Tuple *bodyEnd = Tuple::MakeBlock();
    Tuple::InsertAfter(loop->latch->end->prev, bodyEnd);
    doLoop->info->bodyEnd = bodyEnd;
    doLoop->info->beforeStart = loop->before->marker;
    Tuple *beforeEnd = Tuple::MakeBlock();
    doLoop->info->beforeEnd = beforeEnd;
    Tuple::InsertAfter(loop->before->end->prev, beforeEnd);
    doLoop->info->afterStart = loop->after->marker;
    Tuple *afterEnd = Tuple::MakeBlock();
    doLoop->info->afterEnd = afterEnd;
    Tuple::InsertAfter(loop->after->end->prev, afterEnd);
    Tuple::UnlinkList(loop->before->marker, loop->before->end->prev);
    Tuple::UnlinkList(loop->after->marker, loop->after->end->prev);
    Tuple::UnlinkList(loop->header->marker, bodyEnd);
    doLoop->info->bodyStart = loop->header->marker;
    tagBLOCK *entry = loop->before->prev; entry->end = loop->after->next->marker;
    loop->before->end = beforeEnd;
    loop->latch->end = bodyEnd;
    loop->after->end = afterEnd;
    AddUse(&doLoop->info->lower, doLoop);
    AddUse(&doLoop->info->upper, doLoop);
    AddUse(&doLoop->info->stride, doLoop);
    return loop->next;
}
