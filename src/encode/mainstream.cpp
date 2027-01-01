// Encoder: the last pass over the instructions before the inline assembly blocks are taken apart.
#include "func.h"
#include "fesymbol.h"
#include "block.h"
#include "tuple.h"
struct tagSYM;
struct FuncInfo {
    char field_0[0x20];
    unsigned flags;             // 0x20
};
unsigned long MapOpcode(unsigned long);

// @ 0x101c1e40 forced frame align pad; reg t ebx; reg inner edi; spill last#2
void EncMainstreamAsm(tagFUNC *func)
{
    unsigned framed = func->symbol->flags & 0x400;
    Tuple *last = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != last; t = next) {
        next = t->next;
        if (t->kind == 0x15 && t->opcode == 0x555) {
            for (Tuple *inner = t->condSetterList; inner; inner = inner->next) {
                if (inner->flags & 1 && framed) {
                    for (Tuple *src = inner->src; src; src = src->next) {
                        if (src->opcode == 0x509) {
                            src->opcode = MapOpcode(0x4f7);
                            src->reg = func->frameRegister_70;
                            src->field_2c = 0;
                        }
                    }
                }
            }
            Tuple::InlineTupList(t);
        }
    }
}
