// build: /O2
// UWSetRunningCodeSize (unwindmd.obj): numbers the instructions of a function and its funclets, records the
// running code size at each, and divides them into segments.
#include "tuple.h"
#include "context.h"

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

char *getmem(unsigned pool, unsigned size);
extern "C" void *__cdecl memset(void *, int, unsigned);

// The original reads the field again at each test. The assertion on its address keeps the reads apart.
static __forceinline int SingleFunction()
{
    int &single = tlsContext.managed;
    __assume(&single != 0);
    return single;
}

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

// The order of some statements was chosen by the code: segmentStart before offset, field_8 before extra. The size is
// added through &location[count] and [-1], not through location[count - 1].
// @ 0x10114940 forced 0,2,3,4,5,6,7,8,9,10,11,12,13,77,14,15,16,17,60,70,71,75,76,61,62,63,64,18,19,20,21,44,22,23,52,24,25,26,27,28,29,30,31,32,33,34,79,35,36,37,38,65,72,73,74,78,66,67,68,69,39,1,40,41,42,80,43,45,46,47,53,54,48,49,50,51~,58,59,55,56,57/81,82,83,84; lines docs/forced/10114940.txt
void __fastcall UWSetRunningCodeSize(tagFUNC *root)
{
    if (tlsContext.managed)
        return;

    tlsContext.tls_11bfc = 0;
    tlsContext.tls_119ec = 0;
    tlsContext.tls_119f4 = 0;
    memset(tlsContext.unwindLists, 0, sizeof(tlsContext.unwindLists));
    for (tagFUNCLETLIST *p = root->funclets; p; p = p->next)
        p->funclet->segment = -1;

    int marks = 0;
    int functions = 0;
    tagFUNCLETLIST *entry = root->funclets;
    tagFUNC *saved = tlsContext.func;
    tagFUNC *func = root;
    do {
        tlsContext.func = func;
        for (Tuple *t = func->graph->first->head; t; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) && t->opcode != 0x54e && (t->opcode != 0x16a || !tlsContext.tls_119ec))
                tlsContext.tls_119ec++;
            else if (t->opcode == 0x59f)
                marks++;
        }
        functions++;
        func = NextUnwindFunc(func, root, entry);
    } while (func);
    tlsContext.func = saved;

    tlsContext.tls_119f0 = (tagFUNCLOC *)getmem(0, tlsContext.tls_119ec * sizeof(tagFUNCLOC));
    int segments = marks + functions;
    tlsContext.tls_119f8 = (tagSEGDSCR *)getmem(0, segments * sizeof(tagSEGDSCR));
    tlsContext.tls_119f4 = segments;

    int count = 0;
    int index = 0;
    tagSEGDSCR *seg = tlsContext.tls_119f8;
    entry = root->funclets;
    saved = tlsContext.func;
    func = root;
    do {
        tlsContext.func = func;
        int segmentStart = 0;
        int offset = 0;
        seg->symbol = func->symbol;
        seg->func = func;
        seg->base = 0;
        for (Tuple *t = func->graph->first->head; t; t = t->next) {
            if ((t->flags & TUPLE_IS_INSTR) || t->kind == 0x1a) {
                tagREGION *region = t->region;
                if (region && region->segment != index && region->segment == -1) {
                    while (region && region->segment == -1) {
                        region->segment = index;
                        region = region->parent;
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
                    tagFUNCLOC *next = &tlsContext.tls_119f0[count];
                    next[-1].extra += size;
                } else {
                    tagFUNCLOC *loc = &tlsContext.tls_119f0[count];
                    offset += (unsigned char)t->field_24;
                    loc->field_8 = t->field_2c;
                    loc->extra = 0;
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
                if (func->symbol != seg->symbol) {
                    offset = ((tagSYMBOL *)t->indirectSym)->offset - seg->symbol->offset + segmentStart;
                } else {
                    offset = ((tagSYMBOL *)t->indirectSym)->offset - func->symbol->offset;
                }
            }
        }
        for (Tuple *t = func->graph->first->head; t; t = t->next)
            ;
        index++;
        seg++;
        func = NextUnwindFunc(func, root, entry);
    } while (func);
    tlsContext.func = saved;
}
