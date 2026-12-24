// build: ltcg /Ob1
// Return-value optimisation (misc.obj): a function that builds a local and copies it into the caller's return slot
// builds it there in the first place.
#include <intrin.h>
#include "tuple.h"
#include "accessors.h"

struct tagSYMBOL {
    char field_0[0x42];
    unsigned char field_42 : 5;
    unsigned char alignmentCounts : 1;
    char field_43[0x19];
    unsigned field_5c;                  // bit 20: the function returns a structure through a hidden pointer
};

struct tagSYM {
    TupleType type;
    tagSYMBOL *symbol;
    unsigned char storage;              // 0x08
    char field_9[3];
    tagSYM *base;
    char field_10[8];
    Tuple *definition;                  // 0x18
    char field_1c[8];
    int size;                           // 0x24
    int offset;                         // 0x28
    char field_2c[4];
    unsigned char alignment;            // 0x30
};

struct ListEnds { char field_0[0x1c]; Tuple *first; Tuple *last; };
struct FuncGraph { ListEnds *entry; ListEnds *exit; };

struct tagFUNC {
    tagSYMBOL *symbol;
    tagSYMBOL *returnSymbol;
    FuncGraph *graph;
    char field_c[0xd8];
    unsigned field_e4;
    unsigned field_e8;
};

// The code that runs when an exception leaves the statement: an instruction list of its own.
struct ExceptInfo { Tuple *list; int field_4; unsigned flags; };

// An instruction as this pass sees it: two marks where a leaf keeps its symbol.
struct RvoInstr {
    char field_0[0x24];
    unsigned char isCopy;               // 0x24: copies the local into the return slot
    unsigned char isDead;               // 0x25: goes away with such a copy
    char field_26[6];
    RvoInstr *partner;                  // 0x2c
    char field_30[0xc];
    union { ExceptInfo *except; Tuple *asmList; unsigned char alignment; };  // 0x3c
};
static __forceinline unsigned AlignmentCounts(tagSYMBOL *symbol)
{
    unsigned bit = symbol->alignmentCounts;
    __assume(symbol != 0);
    return bit;
}
static __forceinline unsigned char IsCopy(RvoInstr *t)
{
    unsigned char mark = t->isCopy;
    __assume(t != 0);
    return mark;
}
CHECKED_READ(definition)
static __forceinline unsigned char ExceptKind(ExceptInfo *e)
{
    unsigned kind = e->flags & 7;
    return (unsigned char)kind;
}
static __forceinline RvoInstr *Rvo(Tuple *t) { return (RvoInstr *)t; }

enum { OP_ASSIGN = 0x525, OP_ASM = 0x555, OP_EXCEPT_NONE = 0x577, OP_EXCEPT = 0x579 };
enum { FUNC_HAS_EH = 0x1a00000, FUNC_HAS_ASM = 0x40 };

// One struct for the thread's state keeps the members on the original's offsets in this file's own link.
struct ThreadState {
    char field_100[0xdcbc - 0x100];
    int field_dcbc;
    char field_dcc0[0xdcf4 - 0xdcc0];
    int field_dcf4;
};
extern __declspec(thread) ThreadState tls_100;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern TupleType g_103e816c;

tagSYM *EntryHasReturnUDT(Tuple *entry);
tagSYM *SymMakeUserVar(tagSYMBOL *symbol);
int MscIsCopyConstructorForRVO(Tuple *t, tagSYM *result, tagSYM **source);
int MscIsConstructorForRVO(Tuple *t, tagSYM *sym);
int MscDestructorForSym(Tuple *list, tagSYM *sym);
int MscReplaceLeafsForLVO(Tuple *t, tagSYM *old, tagSYM *replacement);
unsigned char MscTupleCouldBeInLoop(Tuple *entry, Tuple *first, Tuple *last);
Tuple *MscTupListFindSym(Tuple *list, tagSYM *sym);
Tuple *SduRemoveNoEffect(Tuple *t, int);

// The mask in a local, returned by value, keeps the full-width `and eax, 6` of the original (docs/codegen.md).
static __forceinline int IsRegOrSym(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

// The whole-program link knows that this callee does not keep the address of `source`, and that Remove does not read
// its second parameter. The real bodies are in sdsu/savant_b140.cpp and tuple/list_edits.cpp.
__declspec(noinline) int MscIsCopyConstructorForRVO(Tuple *call, tagSYM *result, tagSYM **source)
{
    *source = 0;
    if (call->opcode == OP_ASSIGN) {
        Tuple *dst = call->dst;
        if (dst->kind == 6) {
            Tuple *address = dst->src;
            if (address->kind != 2 || address->sym != result)
                return 0;
            Tuple *value = call->src;
            if (value->kind == 2) {
                tagSYM *sym = value->sym;
                if (sym->storage == 4 || sym->storage == 3) {
                    if (sym->offset)
                        return 1;
                    if (sym->base->size == ((unsigned short)call->type.bits & 0xfff))
                        *source = sym->base;
                }
            }
            return 1;
        }
    }
    if (call->kind != 0xe)
        return 0;
    tagSYM *object = 0;
    int found = 0;
    for (Tuple *src = call->src; src; src = src->next) {
        if (((1 << src->kind) & 6) && src->sym->definition) {
            Tuple *def = src->sym->definition;
            if (def->opcode == 0x50d || def->opcode == 0x524) {
                Tuple *s = def->src;
                if (s->kind == 2 && result == s->sym) {
                    found = 1;
                } else {
                    if (s->kind != 3 || object)
                        return found;
                    object = s->sym;
                    if ((object->storage != 4 && object->storage != 3) || object->offset)
                        return found;
                }
            }
        }
    }
    if (found && object)
        *source = object->base;
    return found;
}

__declspec(noinline) void Tuple::Remove(Tuple *t, int)
{
    t->prev->next = t->next;
    t->next->prev = t->prev;
    Free(t);
}

// @ 0x10095540 forced 0,1,2,4,90,5,6,7,8,16,15,17,18,19,20,21,22,24,31,57,58,59,60,62,72,87,88,89,9,10,11,13,14~,73,79,84,80,81,83,85,61,63,66,67,68,69,70,71,32,33,34,40,46,47,48,51,53,54,55,56~,41,43,44,45,39,82,35,36,37,42,49,50~,64,65,74,75,76,77,78,12~,3,52,86/23,25,26,27,28,29,30,38; reg _leaf$1 edi; reg s971 eax
void MscRVOProcessFunc(tagFUNC *f)
{
    Tuple *entry = 0;
    Tuple *copy = 0;
    tagSYM *result;

    if (!tls_100.field_dcf4 || FWvmSafe.value)
        return;
    if (f->returnSymbol) {
        result = SymMakeUserVar(f->returnSymbol)->base;
    } else {
        if (!(f->symbol->field_5c & 0x100000))
            return;
        entry = Tuple::FindNext(f->graph->entry->first, 0x17);
        result = EntryHasReturnUDT(entry);
        if (!result)
            return;
    }

    // Every copy into the return slot has to come from the same local.
    tagSYM *local = 0;
    int copies = 0;
    tagSYM *source;
    int nested;
    for (Tuple *t = f->graph->entry->first; t; t = t->next) {
        if (t->flags & TUPLE_IS_INSTR) {
            Rvo(t)->isCopy = 0;
            Rvo(t)->isDead = 0;
            if (MscIsCopyConstructorForRVO(t, result, &source)) {
                if (!source)
                    return;
                if (!local)
                    local = source;
                else if (local != source)
                    return;
                Rvo(t)->isCopy = 1;
                copy = t;
                copies++;
                if (copies > 1 && (f->field_e4 & FUNC_HAS_EH))
                    return;
            }
        }
    }
    if (!local)
        return;

    if (copy->opcode == OP_ASSIGN) {
        Tuple *dst = copy->dst;
        if (dst->kind == 6) {
            tagSYM *base = local->base;
            unsigned char have = Rvo(dst)->alignment;
            unsigned char need = local->alignment;
            if (base->symbol && AlignmentCounts(local->symbol) && need > have)
                return;
        }
    }

    if (f->field_e4 & FUNC_HAS_ASM) {
        for (Tuple *t = f->graph->entry->first; t; t = t->next)
            if ((t->flags & TUPLE_IS_INSTR) && t->opcode == OP_ASM && MscTupListFindSym(Rvo(t)->asmList, local))
                return;
    }

    // With exception handling: the instruction that starts the life of the local.
    Tuple *start = 0;
    if (f->field_e4 & FUNC_HAS_EH) {
        nested = 0;
        for (Tuple *t = f->graph->entry->first; t; t = t->next) {
            if (!(t->flags & TUPLE_IS_INSTR))
                continue;
            if (MscIsConstructorForRVO(t, local)) {
                if (t->next->opcode == OP_EXCEPT && MscDestructorForSym(Rvo(t->next)->except->list, local))
                    continue;
                if (start && start->opcode == OP_EXCEPT)
                    return;
                start = t;
            } else if (t->opcode == OP_EXCEPT) {
                if (ExceptKind(Rvo(t)->except) == 4)
                    nested = 1;
                if (MscDestructorForSym(Rvo(t)->except->list, local)) {
                    if (start)
                        return;
                    start = t;
                }
            }
        }
        if (nested) {
            if (!start)
                return;
            if (start->opcode != OP_EXCEPT)
                return;
        }
    }
    if ((f->field_e4 & FUNC_HAS_EH) && entry && start && MscTupleCouldBeInLoop(entry, start, copy))
        return;

    f->field_e8 |= 0x200000;
    _ReadWriteBarrier();
    tls_100.field_dcbc = 0;
    _ReadWriteBarrier();

    Tuple *end = f->graph->exit->last;
    Tuple *next, *leaf;
    for (Tuple *t = f->graph->entry->first->next; t != end; t = next) {
        next = t->next;
        if (!(t->flags & TUPLE_IS_INSTR))
            continue;
        if (Rvo(t)->isDead == 1) {
            Tuple::Remove(t, 0);
        } else if (t->opcode == OP_EXCEPT) {
            if (MscDestructorForSym(Rvo(t)->except->list, local)) {
                // The caller destroys the object now.
                Rvo(t)->except->flags |= 0x10;
                if (Rvo(t)->except->list) {
                    Tuple::FreeList(Rvo(t)->except->list);
                    Rvo(t)->except->list = Tuple::MakeExcept(OP_EXCEPT_NONE, g_103e816c);
                }
            } else {
                for (Tuple *p = Rvo(t)->except->list; p; p = p->next)
                    if (p->flags & TUPLE_IS_INSTR)
                        MscReplaceLeafsForLVO(p, local, result);
            }
        } else if (IsCopy(Rvo(t))) {
            if (next->opcode == OP_EXCEPT) {
                Tuple *except = next;
                next = next->next;
                leaf = except->src;
                if (leaf && IsRegOrSym(leaf) && Read_definition(leaf->sym))
                    Tuple::ChangeSDSUtoSDMU(Read_definition(leaf->sym));
                Tuple::MoveBefore(start, except);
            }
            for (leaf = t->src; leaf; leaf = leaf->next)
                if (IsRegOrSym(leaf) && Read_definition(leaf->sym))
                    SduRemoveNoEffect(Read_definition(leaf->sym), 0);
            if (Rvo(t)->partner)
                Rvo(t)->partner->isDead = 1;
            Tuple::Remove(t, 0);
        } else {
            MscReplaceLeafsForLVO(t, local, result);
        }
    }
}
