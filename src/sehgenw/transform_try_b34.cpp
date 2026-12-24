// build: /GS
// sehgenw.obj: turns the try/catch/finally tuples of the common exception model into the ones for native exceptions.
#include <malloc.h>

class Tuple;

class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &other) : bits(other.bits) {}
};

struct tagEXCEPTINFO {
    char field_0[0x14];
    int index;                          // 0x14
    char field_18[4];
};

class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    char field_c[0x14];
    unsigned short line;                // 0x20
    unsigned short field_22;
    unsigned char field_24;             // 0x24
    char field_25[0x17];
    tagEXCEPTINFO *except;              // 0x3c

    static void InsertBefore(Tuple *where, Tuple *t);
    static void InsertAfter(Tuple *where, Tuple *t);
    static Tuple *MakeExcept(unsigned long opcode, TupleType type);
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
};

struct tagBODY {
    tagBLOCK *entry;                    // 0x00
};

struct tagFUNC {
    char field_0[8];
    tagBODY *body;                      // 0x08
    char field_c[0x3c];
    int firstLine;                      // 0x48
};

// One open try block.
struct TryBlock {
    Tuple *begin;                       // 0x00
    Tuple *handler;                     // 0x04
    TryBlock *outer;                    // 0x08
    int field_c;
};

extern __declspec(thread) int tls_dcb0;     // the current source line
extern __declspec(thread) int tls_dcbc;     // the same, counted from the function's first line
extern __declspec(thread) void *tls_dce4, *tls_dce8, *tls_dcec;
extern __declspec(thread) int tls_1297c;    // the number of handlers
extern __declspec(thread) int tls_12984;
extern TupleType g_103fa150;

char *getmem(unsigned pool, unsigned size);
void WvmEHTransformCatch(Tuple *handler, Tuple *unused, Tuple *end, int depth);

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
// Loads the line again at each use, as the original does.
static __forceinline unsigned short Line(Tuple *t)
{
    unsigned short line = t->line;
    __assume(t != 0);
    return line;
}

// Numbers the try blocks and closes the handlers in front of a nested region.
// @ 0x100c4c60 forced 0,1,2,3,28,4,5,6,7,8,9,27,19,21,16,17,18,26,22,24,25,29,30,32,20,23,31/10,11,12,13,14,15; conv ?WvmEHTransformCatch@@YIXPAVTuple@@00H@Z dead=1
void ComEHTryCatchFinallyTransform(tagFUNC *func)
{
    int depth = 0;
    TryBlock *freeBlocks = 0;
    TryBlock *block = 0;
    tls_1297c = 0;
    Tuple *t;
    for (t = func->body->entry->first; t; t = t->next)
        t->field_24 = 0;

    for (t = func->body->entry->first; t; t = t->next) {
        unsigned char done = t->field_24;
        if (done)
            continue;
        switch (t->opcode) {
        case 0x57d: {
            TryBlock *fresh;
            if (freeBlocks) {
                fresh = freeBlocks;
                freeBlocks = freeBlocks->outer;
            } else
                fresh = (TryBlock *)_alloca(sizeof(TryBlock));
            fresh->handler = 0;
            fresh->outer = block;
            fresh->begin = t;
            block = fresh;
            t->except->index = ++depth;
            break;
        }
        case 0x57e:
            if (block->handler)
                WvmEHTransformCatch(block->handler, t, t, depth);
            block->handler = t;
            break;
        case 0x57f: {
            if (block->handler)
                WvmEHTransformCatch(block->handler, t, t, depth);
            TryBlock *rest = freeBlocks;
            freeBlocks = block;
            block = block->outer;
            freeBlocks->outer = rest;
            depth--;
            break;
        }
        case 0x586:
        case 0x58b: {
            Tuple *handler = block->handler;
            if (!handler)
                break;
            WvmEHTransformCatch(handler, t, t, depth);
            tls_dcbc = Line(t);
            if (Line(t))
                tls_dcb0 = Line(t) + func->firstLine;
            Tuple *end = Tuple::MakeExcept(0x57f, g_103fa150);
            end->except = (tagEXCEPTINFO *)getmem(0, sizeof(tagEXCEPTINFO));
            Tuple::InsertBefore(t, end);
            tls_dcbc = Line(block->begin);
            if (Line(block->begin))
                tls_dcb0 = Line(block->begin) + func->firstLine;
            Tuple *begin = Tuple::MakeExcept(0x57d, g_103fa150);
            begin->except = (tagEXCEPTINFO *)getmem(0, sizeof(tagEXCEPTINFO));
            begin->except->index = block->begin->except->index;
            Tuple::InsertAfter(block->begin, begin);
            block->handler = 0;
            break;
        }
        }
    }

    // The barriers keep these stores in the order written, as in the original.
    tls_12984 = 0;
    _ReadWriteBarrier();
    if (tls_1297c) {
        tls_dce4 = getmem(0, tls_1297c * 4);
        _ReadWriteBarrier();
        tls_dce8 = getmem(0, tls_1297c * 4);
        _ReadWriteBarrier();
        tls_dcec = getmem(0, tls_1297c * 4);
    } else {
        tls_dcec = 0;
        _ReadWriteBarrier();
        tls_dce8 = 0;
        tls_dce4 = 0;
    }
}
