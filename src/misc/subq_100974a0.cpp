// MscConvertVolatileOps: a load or store marked volatile becomes an ordinary one, and is folded into the instruction at
// the other end of its temporary where nothing in between forbids it.
#include "func.h"
#include "block.h"
#include "symbol.h"
struct tagSYM;
unsigned long MapOpcode(unsigned long opcode);
int MscMovableInRange(Tuple *from, Tuple *to, Tuple *instr);

static __forceinline bool HasDef(tagSYM *s) { __assume(s != 0); return s->def != 0; }

// The __assume keeps `lea ecx, [ecx + 0x10]` for the member call, where c2 would write add.
static __forceinline const TupleType &TypeOf(const Tuple *t) { __assume(t != 0); return t->type; }

// Keeps the mask in a local, so that c2 keeps the `and`.
static __forceinline int IsRegOrTemp(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// @ 0x100974a0 forced 0,1,2,3,4,24,25,5,6,7,8,9,10,23,15,16,17,18,11,12,13,14,22/19,20,21; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; prio _opcode$1 first; reg _opcode$1 ebx; frame align pad; reg t457 edx; reg s525 eax
void MscConvertVolatileOps(tagFUNC *func)
{
    Tuple *end = func->graph->last->last;
    Tuple *next;
    for (Tuple *t = func->graph->first->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        unsigned opcode = t->opcode_u32;
        switch (opcode) {
        case 0x511:
        case 0x527: {
            unsigned char k = t->kind;
            volatile unsigned char kind = k;     // read back from the stack below, as the original does
            unsigned long plain = MapOpcode((((1u << k) & 0x2000) ? 0x15 : 0) + 0x510);
            t->opcode_u32 = plain;
            if (IsRegOrTemp(t->dst->kind) && HasDef(t->dst->sym)) {
                unsigned other = (((1u << kind) & 0x2000) ? 0x17 : 0) + 0x50d;
                Tuple *operand;
                Tuple *use = Tuple::FindUse(t, &operand);
                unsigned useOpcode = use->opcode_u32;
                if (useOpcode == t->opcode_u32 || useOpcode == other || useOpcode == 0x528 || useOpcode == opcode) {
                    Tuple *read = operand;
                    if (read == use->src
                        && read->type.IsCompatibleWith(t->src->type)
                        && MscMovableInRange(t->next, use->prev, t)) {
                        Tuple::ReplaceSrcMemOpt(use, read, t->src);
                        Tuple::Remove(t, 0);
                    }
                }
            } else if (IsRegOrTemp(t->src->kind) && HasDef(t->src->sym)) {
                Tuple *def = t->src->sym->def;
                if ((def->opcode_u32 == plain || opcode == plain)
                    && TypeOf(t->src).IsCompatibleWith(def->dst->type)
                    && MscMovableInRange(def->next, t->prev, t)) {
                    Tuple::ReplaceDstMemOpt(def, def->dst, t->dst);
                    Tuple::Remove(t, 0);
                }
            }
            break;
        }
        }
    }
}
