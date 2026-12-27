// A pre-pass over the instructions of a function before lowering.
#include "accessors.h"
#include "context.h"
CHECKED_READ(line)
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[0x13];
    unsigned short line;
};
struct tagREGION { char field_0[4]; Tuple *first; char field_8[0x18]; Tuple *last; };
struct tagBLOCKX { char field_0[0x1c]; tagREGION *entry; };
struct tagGRAPH { tagBLOCKX *head; tagREGION *tail; };
struct tagFUNC { char field_0[8]; tagGRAPH *graph; char field_c[0x3c]; int firstLine; };
void WvmLoRemoveSymSets(Tuple *);

// @ 0x101a5390 forced 0,1,2,3,4~,7,9,10,11,12,5,8,6~
void WvmLoPreprocess(tagFUNC *func)
{
    Tuple *end = func->graph->tail->last;
    Tuple *next;
    for (Tuple *t = func->graph->head->entry->first; t != end; t = next) {
        next = t->next;
        tlsContext.line = t->line;
        unsigned short line = Read_line(t);
        if (line)
            tlsContext.sourceLine = line + func->firstLine;
        unsigned char kind = t->kind;
        if (kind <= 0x10)
            WvmLoRemoveSymSets(t);
        else if (kind == 0x11) {
            if (t->opcode != 0x54d)
                WvmLoRemoveSymSets(t);
        } else if (kind <= 0x14)
            WvmLoRemoveSymSets(t);
    }
}
