// build: /O2
// The arguments of the phis in a successor block.
#include "decls.h"
#include "context.h"

// Whether nothing but its own name can touch the operand: a register, or a scalar whose address nobody takes.
static __forceinline bool IsUnaliased(Tuple *t)
{
    if (!NoCodeGenPass) {
        if (t->kind == 1)
            return true;
        if (t->kind == 2) {
            tagSYM *sym = t->sym;
            if (!sym->base->field_10 && (sym->kind == 4 || sym->kind == 3 || sym->kind == 5 || sym->kind == 6) &&
                (!(sym->flags & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && (t->sym->flags_44 & 4))
            return true;
    }
    return false;
}

static __forceinline bool IsRenamedClass(tagSYM *sym)
{
    return Read_kind(sym) == 3 || Read_kind(sym) == 4 || Read_kind(sym) == 5 || Read_kind(sym) == 6;
}

// The same with the class of the symbol read again for every test.
static __forceinline bool IsUnaliasedLeaf(Tuple *t)
{
    if (!NoCodeGenPass) {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && !t->sym->base->field_10) {
            tagSYM *sym = *(tagSYM *volatile *)&t->sym;
            if (IsRenamedClass(sym) && (!(sym->flags & 2) || !(sym->field_a & 0x80)))
                return true;
        }
    } else {
        if (t->kind == 1)
            return true;
        if (t->kind == 2 && (t->sym->flags_44 & 4))
            return true;
    }
    return false;
}

// The definition a phi argument is reached by is the one on top of its stack.
static __forceinline void WirePhiArg(Tuple *arg, const volatile int &index, tagOPTRENAME *top)
{
    if (top && top->state != 3) {
        for (int i = index; i; --i)
            arg = arg->next;
        arg->ud_link = top->def;
        ++top->uses;
    }
}

// @ 0x1005d5c0 forced 0,1,2,3,4,5,6,7,8,12,13,14,15,16,20~,22,30,31,32,33,34,35,36,38,17,18,19,37~,39,70,78,21~,23,24,25,40,41,42,43,44,45,46,47,58,62,63,64,65,66,67,69,48,49,52,68~,59,60,53,54,50,51,61/9,10,11,26,27,28,29,55,56,57,71,72,73,74,75,76,77; reg t781 dl; frame align pad; corder _block$1$18308 < _argIndex$18014; order 9 3 < 2
void SsaGoptRenamePhis(tagARC *arc, SSACLASS cls)
{
    tagBLOCK *block = arc->destination;
    int index = 0;
    volatile int argIndex = 0;                          // volatile: the original has it on the stack for two of the loops
    tagARC *p = block->incoming;
    if (p) {
        do {
            if (arc == p)
                break;
            ++index;
            p = p->nextIn;
        } while (p);
        argIndex = index;
    }
    if (cls == SSACLASS_THREE) {
        for (Tuple *t = block->first->next; t != block->last; t = t->next) {
            if (t->opcode == 0x529) {
                Tuple *leaf = t->src;
                tagOPTRENAME *top;
                if (leaf->kind == 7) {
                    int hash = leaf->field_28;
                    top = t->flags & 8 ? tlsContext.stacks[hash] : tlsContext.tls_11468[hash];
                } else {
                    int hash = SsaOptHshLeaf(leaf);
                    if (IsUnaliased(leaf))
                        top = tlsContext.killsBySymbol[hash];
                    else if ((leaf->flags & 1) || leaf->kind == 5)
                        top = tlsContext.tls_11468[hash];
                    else
                        top = tlsContext.stacks[hash];
                }
                WirePhiArg(leaf, argIndex, top);
            } else if (t->kind != 0x1a) {
                return;
            }
        }
        return;
    }
    Tuple *t = block->first->next;
    if (cls == SSACLASS_ONE) {
        for (; t != block->last; t = t->next) {
            if (t->opcode == 0x529 && !IsUnaliasedLeaf(t->dst)) {
                Tuple *leaf = t->src;
                tagOPTRENAME *top;
                if (leaf->kind == 7) {
                    int hash = leaf->field_28;
                    top = t->flags & 8 ? tlsContext.stacks[hash] : tlsContext.tls_11468[hash];
                } else {
                    top = SsaOptTos(SsaOptHshLeaf(leaf), leaf);
                }
                WirePhiArg(leaf, argIndex, top);
            } else if (t->kind != 0x1a) {
                return;
            }
        }
    } else {
        for (; t != block->last; t = t->next) {
            if (t->opcode == 0x529 && t->dst->kind == 7 && !(t->flags & 8))
                SsaOptRenamePhiArg(t, index);
            else if (t->kind != 0x1a)
                return;
        }
    }
}
