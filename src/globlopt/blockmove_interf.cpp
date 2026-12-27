// Whether anything in a loop interferes with a block move that is to replace an initialising assignment (globlopt.obj).

#include "accessors.h"
#include "context.h"

// Something recorded about a symbol. Only its operation is read here.
struct SymRecord {
    unsigned char field_0[4];
    unsigned long opcode;           // 0x04
};

struct tagSYM {
    unsigned char field_0[0x1c];
    SymRecord *record;              // 0x1c
    CHECKED_READ(record)
};

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    unsigned long opcode;           // 0x08
    unsigned char kind;             // 0x0c: 6 an indirection
    unsigned char flags;            // 0x0d: 1 an instruction
    unsigned char field_e[0x24 - 0xe];
    tagSYM *sym;                    // 0x24
    unsigned char field_28[8];
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
};

struct tagBLOCK {
    tagBLOCK *next;                 // 0x00
    unsigned char field_4[0x1c - 4];
    Tuple *first;                   // 0x1c: the label
    Tuple *last;                    // 0x20
};

struct tagLOOP {
    unsigned char field_0[0x14];
    tagBLOCK *first;                // 0x14
    tagBLOCK *last;                 // 0x18
};

int ItfPartialInterf(Tuple *a, Tuple *b);

static __forceinline int IsSymOrReg(Tuple *t)
{
    int mask = (1 << t->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x10158520 forced 0,1,2,8,9,12,13,14,3,4,7,5,6,10,11,15,16,46,47,17,44,45,18,21,27,28,29,30,31,33,34,35,36,37,38,39,40,41,42,19,20~,43,22,23,25,26,32~,24
unsigned char LoptCheckBlockMoveInitInterf(Tuple *dst, Tuple *src, Tuple *init, tagLOOP *loop, unsigned char *needsMode)
{
    unsigned char interferes = 0;
    unsigned char saved = tlsContext.compareFields;
    tlsContext.compareFields = 0;
    if (!src) {
        for (tagBLOCK *block = loop->first, *end = loop->last->next; block != end; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (!(t->flags & 1))
                    continue;
                for (Tuple *op = t->src; op; op = op->next) {
                    if (ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
                if (t == init)
                    continue;
                for (Tuple *op = t->dst; op; op = op->next) {
                    if (ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
            }
            if (interferes)
                break;
        }
    } else {
        for (tagBLOCK *block = loop->first; block != loop->last->next; block = block->next) {
            for (Tuple *t = block->first->next; t != block->last; t = t->next) {
                if (!(t->flags & 1))
                    continue;
                for (Tuple *op = t->src; op; op = op->next) {
                    if (src == op && op->kind == 6) {
                        if (ItfPartialInterf(dst, op))
                            *needsMode = 1;
                        tlsContext.compareFields = saved;
                        if (ItfPartialInterf(dst, op)) {
                            interferes = 1;
                            break;
                        }
                        tlsContext.compareFields = 0;
                    } else if (ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                    if (t != init && IsSymOrReg(op) && tagSYM::Read_record(op->sym) && tagSYM::Read_record(op->sym)->opcode == 0x512
                        && ItfPartialInterf(op, init->src)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
                if (t == init)
                    continue;
                for (Tuple *op = t->dst; op; op = op->next) {
                    if (ItfPartialInterf(src, op) || ItfPartialInterf(dst, op)) {
                        interferes = 1;
                        break;
                    }
                }
                if (interferes)
                    break;
            }
            if (interferes)
                break;
        }
    }
    tlsContext.compareFields = saved;
    return interferes;
}
