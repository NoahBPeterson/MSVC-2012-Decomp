// Locate the instruction where the global-register pass inserts an entry load.
struct tagSYM;
class Tuple {
public:
    void *vtable;
    Tuple *next;
    unsigned long opcode;
    unsigned char kind;
    unsigned char flags;
    char pad_e[0xa];
    Tuple *prev;
    char pad_1c[4];
    unsigned short line;
    char pad_22[2];
    tagSYM *sym;
    char pad_28[8];
    Tuple *src;
    Tuple *dst;
    char pad_38[4];
    void *field_3c;

    static Tuple *MakeSymSimple(tagSYM *sym);
};
struct tagSYM {
    char pad_0[8];
    unsigned char kind;
    char pad_9[0xf];
    Tuple *definition;
};
struct tagBLOCK {
    char pad_0[0x20];
    Tuple *end;
};
struct tagFUNC {
    char pad_0[0x48];
    int lineBase;
};
extern __declspec(thread) int tls_dcbc;
extern __declspec(thread) int tls_dcb0;

#include "accessors.h"
Tuple *__fastcall ItfDefInRange(Tuple *first, Tuple *last, Tuple *operand);
void __fastcall GrgSetLineNum(Tuple *t, tagFUNC *func);
CHECKED_READ(line)
CHECKED_READ(src)
CHECKED_READ(next)
CHECKED_READ(sym)

// Kinds 0x11 and 0x13. The mask in a local keeps the `and`, where a test in place compiles to `test`.
static __forceinline bool IsBranchKind(unsigned kind)
{
    int mask = (1u << kind) & 0xa0000;
    if (!mask)
        return false;
    return true;
}

// @ 0x1016bc80 forced 0,1,3,4,5,6,15,24,19,20,8,9,10,14,27,28,29,30,36,37,38,39,43,44,45,49,50,7,11,12,31,32,25,26,21,22,23,13,35,16,17,18,2/33,34,40,41,42,46,47,48; counts entry=1000 bi@1.0=0:0:0 bi@21.0=0:0:0 bi@81.0=0:0:0 fill; speed off; reg _p$1 ecx; reg t542 edx
Tuple *__fastcall GetEnterInsertPoint(tagBLOCK *block, tagSYM *sym, tagFUNC *func)
{
    Tuple *pos = block->end->prev;
    unsigned char k;                        // read into another variable than `kind`: gives `mov cl, al` after the loop
    while ((k = pos->kind) == 0x1b)
        pos = pos->prev;
    unsigned char kind = pos->kind;
    if (kind != 0xf) {
        if (IsBranchKind(kind)) {
            if (sym->kind == 0xd) {
                Tuple *p = pos->prev;
                while (p->opcode == 0x518)
                    p = p->prev;
                if ((p->flags & 1) && p->dst && !p->dst->next &&
                    p->dst->kind == 1 && p->dst->sym->kind == 3 && p->dst->sym->definition)
                    pos = p;
            }
        } else {
            pos = pos->next;
        }
    }
    if (pos->flags & 1) {
        tls_dcbc = Read_line(pos);
        if (Read_line(pos))
            tls_dcb0 = Read_line(pos) + func->lineBase;
    } else {
        Tuple *line = pos->prev;
        while (line && !(line->flags & 1))
            line = line->prev;
        if (!line) {
            line = pos->next;
            while (!(line->flags & 1))
                line = line->next;
        }
        tls_dcbc = Read_line(line);
        if (Read_line(line))
            tls_dcb0 = Read_line(line) + func->lineBase;
    }
    if (pos->kind == 0x11 &&
        (pos->field_3c || pos->opcode == 0x54d ||
         (pos->opcode > 0x5bb &&
          pos->opcode < 0x71d &&
          pos->opcode != 0x627 && pos->opcode != 0x63f && pos->opcode != 0x6ae && pos->opcode != 0x6af))) {
        if (sym->kind == 0xd ||
            !ItfDefInRange(Read_sym(Read_next(Read_src(pos)))->definition, pos, Tuple::MakeSymSimple(sym)))
            pos = Read_sym(Read_next(Read_src(pos)))->definition;
    }
    GrgSetLineNum(pos, func);
    return pos;
}
