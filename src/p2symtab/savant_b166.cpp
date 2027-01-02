// p2symtab.obj: adding the import alias of a symbol to the alias list.
#include "fesymbol.h"
#include "func.h"
#include "block.h"
#include "context.h"

template <class T> T *__fastcall MscListNew(int, T **);

// ---------------------------------------------------------------------------
// encode.obj: re-encoding the condition codes of a flow graph's instructions.
#include "tuple.h"
#include "sym.h"

// A symbol's flags word, 0x47 bytes into it.
#pragma pack(push, 1)
struct tagSYMFlags {
    char field_0[0x47];
    unsigned short flags_47;    // 0x47
};
#pragma pack(pop)

extern const int TupCCEncode[];
tagSYMBOL *__fastcall newlabel();

// An opcode that ends a block: a branch of the 0x5bc..0x71c range, less the
// non-branch ones.
static __forceinline int Opcode(Tuple *t)
{
    __assume(t != 0);
    return t->opcode;
}

static __forceinline int EndsBlock(Tuple *t)
{
    unsigned op = Opcode(t);
    if (op == 0x54d)
        return 1;
    if (op <= 0x5bb)
        return 0;
    if (op == 0x627)
        return 0;
    if (op == 0x6ae)
        return 0;
    if (op >= 0x71d)
        return 0;
    if (op == 0x63f)
        return 0;
    if (op == 0x6af)
        return 0;
    return 1;
}

// The assertion after the read gives the kind a register of its own while registers are chosen, although the
// comparison ends up in memory: that is what keeps `last` out of eax from here on.
static __forceinline unsigned char Kind(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// @ 0x1011b890 forced 0,1,2,6,7,18,19,20,22,8,16,17,9,10,11,12,13,14,15~,3,4,21/5; frame align pad
void __fastcall EncCondCodes(tagFUNC *func)
{
    Tuple *last = func->graph->last->last;
    Tuple *t = func->graph->first->marker->next;
    Tuple *target = 0;
    if (t == last)
        return;
    do {
        Tuple *next = t->next;
        int opcode = t->opcode;
        if (opcode == 0x54e) {
            target = t->src->sym->target;
            Tuple *prev = Tuple::FindPrevInstr(next);
            if (prev && Tuple::HasFallThrough(prev)) {
                Tuple *label = Tuple::MakeLabel(newlabel());
                Tuple::InsertBefore(next, label);
                ((tagSYMFlags *)label->field_2c)->flags_47 |= 2;
                ((tagSYMFlags *)label->field_2c)->flags_47 |= 1;
            }
        } else if (opcode != 0x54d && Kind(t) == 0x11) {
            if (t->field_3c || EndsBlock(t)) {
                CContext *state = &tlsContext;
                __assume(state != 0);
                if (!state->managed) {
                    unsigned char cond = t->condition;
                    t->condition = (unsigned char)(((cond ^ TupCCEncode[cond & 0x1f]) & 0x1f) ^ cond);
                }
            }
        }
        t = next;
    } while (t != last);
    if (target) {
        ((tagSYMFlags *)target->field_2c)->flags_47 |= 2;
        ((tagSYMFlags *)target->field_2c)->flags_47 |= 1;
    }
}

