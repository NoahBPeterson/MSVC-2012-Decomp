// build: ltcg
// Fills in the reference-counting instructions of a function's tuples
// (refcounting.obj).

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct tagFUNC;
struct tagSYMBOL;

class Tuple {
public:
    void *vtable;           // 0x00
    Tuple *next;            // 0x04
    unsigned opcode;        // 0x08
    unsigned char kind;     // 0x0c
    unsigned char flags;    // 0x0d
    unsigned char field_e;  // 0x0e
    unsigned char condition;// 0x0f
    unsigned type;          // 0x10
    int field_14;           // 0x14
    Tuple *prev;            // 0x18
    int field_1c;           // 0x1c
    int field_20;           // 0x20
    int field_24;           // 0x24
    int field_28;           // 0x28
    int field_2c;           // 0x2c
    Tuple *src;             // 0x30
    Tuple *dst;             // 0x34
    int field_38;           // 0x38
    Tuple *field_3c;        // 0x3c

    static tagSYMBOL *GetCallFeSym(Tuple *t);
    static Tuple *FindNextOpcode(Tuple *t, unsigned long opcode);
    static void UnlinkList(Tuple *first, Tuple *last);
    static void Remove(Tuple *t, int flag);
};

struct tagBLOCK {
    char field_0[4];
    tagBLOCK *next;         // 0x04
    char field_8[0x14];
    Tuple *marker;          // 0x1c
    Tuple *last;            // 0x20
};

struct tagFLOWGRAPH {
    tagBLOCK *first;        // 0x00
    tagBLOCK *last;         // 0x04
};

struct tagFUNC {
    char field_0[8];
    tagFLOWGRAPH *graph;    // 0x08
};

// The compiler's state in the thread's block, as one struct: a whole-program build gives each variable a place of its own.
struct ThreadState {
    char field_0[0x108f0];
    char field_108f0;       // 0x108f0: a reference instruction was made from a call
    char field_108f1;       // 0x108f1: one of them has no instructions of its own: expand it
};
__declspec(thread) ThreadState tls_0;

class RefCountingOpt {
public:
    static bool IsEnabled();
};

class RefCounting {
public:
    static void FillRefInstrs(tagFUNC *f);
    static void InlineRefInstrs(tagFUNC *f, bool first);
    static Tuple *TryCreateRefInstrFromCall(Tuple *t, tagSYMBOL *sym, Tuple **top);
    static void SummarizeAndCleanupRefInstr(Tuple *ref);
private:
    static void CompleteRefInstrFromCall(Tuple *ref, Tuple *t);
};

Tuple *SduTreeRoot(Tuple *t);
Tuple *SduTreeTop(Tuple *root);
void FgBuildFlowGraph(tagFUNC *f, int flag);

// The callees whose use of registers the whole-program link knows: FindNextOpcode leaves ecx alone, the other two do not
// read their second parameter.
__declspec(noinline) Tuple *Tuple::FindNextOpcode(Tuple *t, unsigned long opcode)
{
    for (t = t->next; t; t = t->next)
        if (t->opcode == opcode)
            return t;
    return 0;
}

// A second caller with another opcode, so that the link passes the opcode instead of putting it into FindNextOpcode.
Tuple *FindRegionEnd(Tuple *t)
{
    return Tuple::FindNextOpcode(t, 0x59f);
}

void Free(Tuple *t);

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

void FgFreeExistingGraph(tagFUNC *f);
void FgBuildBasicBlocks(tagFUNC *f);

// Stand-in: the real body has more passes.
__declspec(noinline) void FgBuildFlowGraph(tagFUNC *f, int)
{
    FgFreeExistingGraph(f);
    FgBuildBasicBlocks(f);
}

// @ 0x10103e40 forced 0,23,1,2,3,4,8,9,10,11,16,17,18,19,20,22,5,6,12,14,15,21/7,13; reg t327 eax
void RefCounting::FillRefInstrs(tagFUNC *f)
{
    if (!RefCountingOpt::IsEnabled())
        return;
    Tuple *end = f->graph->last->last;
    Tuple *next, *other;
    for (Tuple *t = f->graph->first->marker->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & 1))
            continue;
        if (t->kind == 0xe) {
            tagSYMBOL *sym = Tuple::GetCallFeSym(t);
            if (!sym)
                continue;
            other = SduTreeTop(SduTreeRoot(t));
            Tuple *ref = TryCreateRefInstrFromCall(t, sym, &other);
            if (!ref)
                continue;
            CompleteRefInstrFromCall(ref, t);
            SummarizeAndCleanupRefInstr(ref);
            tls_0.field_108f0 = 1;
            _ReadWriteBarrier();        // keeps the load below the store, as in the original
            next = ref->next;
        } else if (t->opcode == 0x521 || t->opcode == 0x520 || t->opcode == 0x522 || t->opcode == 0x523) {
            Tuple *start = t->next;
            Tuple *found = Tuple::FindNextOpcode(start, 0x5b9);
            Tuple *first = start->next;
            next = found;
            other = found;
            if (first == next) {
                tls_0.field_108f1 = 1;
            } else {
                t->field_3c = first;
                Tuple::UnlinkList(first, next->prev);
            }
            next = next->next;
            Tuple::Remove(start, 0);
            Tuple::Remove(other, 0);
            SummarizeAndCleanupRefInstr(t);
        }
    }
    if (tls_0.field_108f0) {
        if (tls_0.field_108f1)
            InlineRefInstrs(f, false);
        FgBuildFlowGraph(f, 0);
    }
}
