// build: /O2
// @ 0x10114940 open 89% regalloc: singleFunction is read again at each test (volatile here), as in the original; left are the registers and spills of the two loops (offset, count and the byte offset of the location in edx, ecx and ebx there) and the block order. Register lines take the difference from 159 instructions to 94, no further
// UWSetRunningCodeSize (unwindmd.obj): numbers the instructions of a function and its funclets, records the
// running code size at each, and divides them into segments.
#include "tuple.h"

struct tagREGION {
    char field_0[0x10];
    tagREGION *parent;              // 0x10
    int field_14;
    int segment;                    // 0x18
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *head;                    // 0x1c
};
struct tagFLOWGRAPH { tagBLOCK *first; };

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x18];
    int offset;                     // 0x18
    char field_1c[0x47 - 0x1c];
    unsigned short startsSegment : 1;  // 0x47
};
#pragma pack(pop)

struct tagFUNCLETLIST;
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    int field_4;
    tagFLOWGRAPH *graph;            // 0x08
    char field_c[0x24];
    tagFUNCLETLIST *funclets;       // 0x30
};
struct tagEHFUNCLET {
    int field_0;
    int kind;                       // 0x04
    char field_8[0x10];
    int segment;                    // 0x18
    char field_1c[0x2c];
    tagFUNC *func;                  // 0x48
};
struct tagFUNCLETLIST {
    tagEHFUNCLET *funclet;
    tagFUNCLETLIST *next;
};

struct tagFUNCLOC {
    Tuple *tuple;
    int offset;                     // 0x04, code size up to and with this instruction
    int field_8;
    int segment;                    // 0x0c
    unsigned char extra : 4;        // 0x10, size of what follows and has no entry of its own
};
struct tagSEGDSCR {
    tagFUNC *func;
    tagSYMBOL *symbol;
    tagFUNCLOC *base;
};

// The thread state; only the fields this function touches.
struct ThreadState {
    char field_0[0xdccc];
    tagFUNC *func;                  // 0xdccc
    char field_dcd0[0x119ec - 0xdcd0];
    int locations;                  // 0x119ec
    tagFUNCLOC *location;           // 0x119f0
    int segments;                   // 0x119f4
    tagSEGDSCR *segment;            // 0x119f8
    char field_119fc[0x200];        // 0x119fc
    int field_11bfc;                // 0x11bfc
    char field_11c00[0x123f4 - 0x11c00];
    int singleFunction;             // 0x123f4
};
extern __declspec(thread) ThreadState tls_0;

char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);

static __forceinline int SingleFunction() { return *(volatile int *)&tls_0.singleFunction; }

// Steps from the root function to its funclets, in the order of its list.
static __forceinline tagFUNC *NextUnwindFunc(tagFUNC *func, tagFUNC *root, tagFUNCLETLIST *&entry)
{
    do {
        if (func == root)
            func = 0;
        else
            entry = entry->next;
        if (SingleFunction() || !entry)
            break;
    } while (entry->funclet->kind != 7 && entry->funclet->kind != 8 && entry->funclet->kind != 6 &&
             entry->funclet->kind != 5);
    return entry && !SingleFunction() ? entry->funclet->func : 0;
}

void __fastcall UWSetRunningCodeSize(tagFUNC *root)
{
    if (tls_0.singleFunction)
        return;

    tls_0.field_11bfc = 0;
    tls_0.locations = 0;
    tls_0.segments = 0;
    memset(tls_0.field_119fc, 0, sizeof(tls_0.field_119fc));
    for (tagFUNCLETLIST *p = root->funclets; p; p = p->next)
        p->funclet->segment = -1;

    int marks = 0;
    int functions = 0;
    tagFUNCLETLIST *entry = root->funclets;
    tagFUNC *saved = tls_0.func;
    tagFUNC *func = root;
    do {
        tls_0.func = func;
        for (Tuple *t = func->graph->first->head; t; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x54e && (t->opcode != 0x16a || !tls_0.locations))
                tls_0.locations++;
            else if (t->opcode == 0x59f)
                marks++;
        }
        functions++;
        func = NextUnwindFunc(func, root, entry);
    } while (func);
    tls_0.func = saved;

    tls_0.location = (tagFUNCLOC *)getmem(0, tls_0.locations * sizeof(tagFUNCLOC));
    int segments = marks + functions;
    tls_0.segment = (tagSEGDSCR *)getmem(0, segments * sizeof(tagSEGDSCR));
    tls_0.segments = segments;

    int count = 0;
    int index = 0;
    tagSEGDSCR *seg = tls_0.segment;
    entry = root->funclets;
    saved = tls_0.func;
    func = root;
    do {
        tls_0.func = func;
        int offset = 0;
        int segmentStart = 0;
        seg->symbol = func->symbol;
        seg->func = func;
        seg->base = 0;
        for (Tuple *t = func->graph->first->head; t; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) || t->kind == 0x1a) {
                tagREGION *region = t->region;
                if (region) {
                    int segment = region->segment;
                    if (segment != index && segment == -1) {
                        do {
                            region->segment = index;
                            region = region->parent;
                        } while (region && region->segment == -1);
                    }
                }
            }
            if (t->flags & TUPLE_IS_INSTR) {
                if (t->opcode == 0x54e) {
                    t->field_2c = count - 1;
                } else if (t->opcode == 0x16a && count > 0) {
                    unsigned char size = (unsigned char)t->field_24;
                    offset += size;
                    t->field_2c = count - 1;
                    tls_0.location[count - 1].extra += size;
                } else {
                    tagFUNCLOC *loc = &tls_0.location[count];
                    offset += (unsigned char)t->field_24;
                    loc->extra = 0;
                    loc->field_8 = t->field_2c;
                    loc->segment = index;
                    loc->tuple = t;
                    loc->offset = offset;
                    t->field_2c = count;
                    count++;
                    seg->base = loc;
                }
            } else if (t->opcode == 0x59f) {
                if (seg->base) {
                    seg++;
                    index++;
                    seg->func = func;
                    seg->base = 0;
                }
                Tuple *label = Tuple::FindNextLabelOrInstr(t);
                ((tagSYMBOL *)label->indirectSym)->startsSegment = 1;
                seg->symbol = (tagSYMBOL *)label->indirectSym;
                segmentStart = offset;
            } else if (t->opcode == 0x590) {
                tagSYMBOL *sym = (tagSYMBOL *)t->indirectSym;
                if (func->symbol == seg->symbol) {
                    offset = sym->offset - func->symbol->offset;
                } else {
                    offset = sym->offset - seg->symbol->offset;
                    offset += segmentStart;
                }
            }
        }
        for (Tuple *t = func->graph->first->head; t; t = t->next)
            ;
        index++;
        seg++;
        func = NextUnwindFunc(func, root, entry);
    } while (func);
    tls_0.func = saved;
}
