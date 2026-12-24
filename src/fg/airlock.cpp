// build: ltcg
// Insert an airlock between an arc's source and destination. The whole-program link is needed for the calls of
// FgIsTransferTarget: the original counts on it leaving edx, the label, alone.
#include "tuple.h"

struct tagGRAPH;
struct tagGRAPHEDGE;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
    Tuple *last;
    char field_24[0x98];
    unsigned char profiled;
    char field_bd;
    short field_be;
    short field_c0;
    char field_c2[14];
    __int64 count;
};

struct tagARC {
    char field_0[0x18];
    __int64 count;
    unsigned char field_20;
};

struct tagFUNC {
    char field_0[8];
    tagGRAPH *graph;
    char field_c[0x3c];
    unsigned baseLine;
};

#pragma pack(push, 1)
struct LabelInfo {
    char field_0[0x47];
    unsigned short field_47 : 2;
    unsigned short airlocked : 1;
};
#pragma pack(pop)

// The compiler's thread-local state, with the fields used here. The one-file link places it at offset 0xa0 of
// the thread's block; the padding puts the members at the original's offsets.
struct ThreadState {
    char field_a0[0xdcb0 - 0xa0];
    unsigned absoluteLine;      // 0xdcb0
    int field_dcb4[2];
    unsigned line;              // 0xdcbc
    char field_dcc0[0x1073c - 0xdcc0];
    int profileMode;            // 0x1073c: 2 when a profile is used
};
extern __declspec(thread) ThreadState tls_a0;
void GrDeleteEdge(tagGRAPH *, tagGRAPHEDGE *);
tagBLOCK *FgInsertBlock(tagFUNC *, tagBLOCK *, Tuple *, Tuple *);
tagARC *FgAddArc(tagFUNC *, tagBLOCK *, tagBLOCK *);
tagSYMBOL *newlabel();
Tuple *FgMakeLabelInBlock(tagSYMBOL *, tagBLOCK *);
Tuple *FgMakeGoto(Tuple *, Tuple *);
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
__int64 PogoFgAirlockCount(tagARC *, tagBLOCK *);

// The body of src/fg/transfer_t192.cpp.
__declspec(noinline) Tuple *FgIsTransferTarget(Tuple *t, Tuple *target)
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

static __forceinline unsigned char KindOf(Tuple *t)
{
    __assume(t != 0);
    return t->kind;
}

static __forceinline int IsTransfer(Tuple *t)
{
    int mask = (1 << KindOf(t)) & 0xa0000;
    __assume(t != 0);           // after the read: keeps the masked value apart from the test
    return mask;
}

static __forceinline bool IsExtendedBranch(unsigned op)
{
    return op >= 0x71d || op == 0x627 || op == 0x63f || op == 0x6ae || op == 0x6af;
}

static __forceinline unsigned IsAirlocked(LabelInfo *info)
{
    unsigned airlocked = info->airlocked;
    __assume(info != 0);
    return airlocked;
}

// Whether control can fall through t, the last tuple before a block.
static __forceinline bool FallsThrough(Tuple *t)
{
    if (!t || !IsTransfer(t))
        return true;
    if (t->kind != 0x11)
        return false;
    if (t->field_3c)
        return true;
    unsigned op = t->opcode;
    return op == 0x54d || (op > 0x5bb && !IsExtendedBranch(op));
}

static __forceinline void SetLine(tagFUNC *f, Tuple *&t)
{
    tls_a0.line = t->prev->line;
    _ReadWriteBarrier();        // the original reads the line again
    if (t->prev->line)
        tls_a0.absoluteLine = t->prev->line + f->baseLine;
}

static __forceinline unsigned short LineOf(Tuple *t)
{
    unsigned short line = t->prev->line;
    __assume(t != 0);
    return line;
}

// The same, but the line is read once more for the sum.
static __forceinline void SetLineAgain(tagFUNC *f, Tuple *&t)
{
    tls_a0.line = t->prev->line;
    _ReadWriteBarrier();
    if (LineOf(t))
        tls_a0.absoluteLine = LineOf(t) + f->baseLine;
}

// @ 0x100471f0 forced 0,30,2,4,6,27,29,7,8,16,9,10,11,12,14,15,20,21,22,28,17,33,38,39,23,34,35,24,43,25,51,26,36,40,41,42,44,45,31,32,18,19,13/1,3,5,37,46,47,48,49,50~; speed off; frame align pad; slot _label$1 -12; slot _branch$1 12; slot _newLabel$1 12; reg _inserted$1 edi; prio _inserted$1 first; counts entry=1000 bi@69.0=0:0:0 bi@121.0=0:0:0 fill; cse L56#2 off; cse L67#2 off; reg _before$1 edx; reg _first$1 eax; reg _source$1#1 ecx; cse L60#2 off; reg t668 ecx; reg t669 ecx; order 3 20 < 22
tagBLOCK *FgInsertAirlockBlock(tagFUNC *f, tagARC *arc, tagBLOCK *source, tagBLOCK *dest)
{
    // The profile query appears on both sides of the count snapshot.
    // Capture both counts before GrDeleteEdge can recycle the original arc.
    __int64 profileCount = tls_a0.profileMode == 2 ? PogoFgAirlockCount(arc, source) : arc->count;
    __int64 arcCount = arc->count;
    if (tls_a0.profileMode == 2)
        profileCount = PogoFgAirlockCount(arc, source);
    GrDeleteEdge(f->graph, (tagGRAPHEDGE *)arc);

    Tuple *marker = Tuple::MakeBlock();
    Tuple::InsertBefore(dest->marker, marker);
    tagBLOCK *inserted = FgInsertBlock(f, dest, marker, dest->marker);
    inserted->field_be = dest->field_be;
    inserted->field_c0 = dest->field_c0;
    if (tls_a0.profileMode == 2) {
        inserted->count = profileCount;
        inserted->profiled = 1;
    }

    tagARC *in = FgAddArc(f, source, inserted);
    in->count = arcCount;
    in->field_20 = 1;
    tagARC *out = FgAddArc(f, inserted, dest);
    out->count = arcCount;
    out->field_20 = 1;

    Tuple *label = dest->marker;
    while (label && label->kind != KIND_LABEL)
        label = label->next;

    Tuple *t = source->last;
    while (t && !IsTransfer(t))
        t = t->prev;
    // Walk back past intervening markers while successive transfers miss.
    // As in the original, neither t nor branch is set when source has no transfer.
    Tuple *branch;
    while (_ReadWriteBarrier(), IsTransfer(t)) {     // the kind is read again
        branch = FgIsTransferTarget(t, label);
        if (branch)
            break;
        do {
            t = t->prev;
            _ReadWriteBarrier();
        } while (t->kind == 0x1b);
        // A block marker: go on with the transfer before it.
    }
    if (branch) {
        Tuple *newLabel = FgMakeLabelInBlock(newlabel(), inserted);
        Tuple::ReplaceBranchTarget(branch, newLabel, 1);
        LabelInfo *info = (LabelInfo *)label->field_2c;
        if (IsAirlocked(info)) {
            info->airlocked = 0;
            ((LabelInfo *)newLabel->field_2c)->airlocked = 1;
        }
        SetLineAgain(f, inserted->last);
        FgMakeGoto(label, inserted->last);
    }
    Tuple *first = inserted->marker;
    if (first != source->last) {
        Tuple *before = inserted->marker;
        while (before && !(before->flags & 1) && before->kind != KIND_LABEL)
            before = before->prev;
        Tuple *last = before;       // a variable of its own: the original tests it for null again
        if (FallsThrough(last)) {
            _ReadWriteBarrier();
            SetLine(f, inserted->marker);
            FgMakeGoto(label, inserted->marker);
        }
    }
    return inserted;
}
