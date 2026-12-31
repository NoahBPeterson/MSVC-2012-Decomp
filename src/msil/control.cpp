// build: ltcg /Ob1
// MSIL lowering: control flow, stack operations and token translation.
#include "tuple.h"
struct tagSYM;
struct tagSYMBOL;
struct tagLABELOFFSETLIST;

enum tagMEMPOOL { MEMPOOL_DEFAULT = 0 };
enum TyBaseType { TYBT_UNKNOWN = 0 };
enum TyFEAlign { TYFEA_DEFAULT = 0 };
enum { KIND_MEMREF = 2, KIND_INSTR = 6, KIND_EH_MARKER = 0x16 };



struct tagSYM {
    char field_0[0x18];
    Tuple *def;                                     // the one instruction that sets this temporary
};

// Read again for every use, as the original does.
static __forceinline Tuple *DefOf(tagSYM *sym)
{
    return *(Tuple *volatile *)&sym->def;
}

struct Block {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct Graph {
    Block *entry, *exit;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x3b];
    unsigned returnType : 5;
    unsigned field_3b : 27;
    char field_3f[5];
    int returnSize;
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    Graph *graph;
};

struct RVAMapStruct;
struct RVAMapElem {
    RVAMapElem *next;
    unsigned long rva;
    RVAMapStruct *section;
    int field_c;
    int token;
};
extern RVAMapElem *g_103fa174;                      // the tokens with an RVA, by RVA
extern RVAMapElem *g_103fa178;                      // the last of them
extern TupleType g_103fa180;
extern TupleType g_103fa184;

struct tagCOMEHMARKER {
    unsigned start;
    unsigned length;
    Tuple *region;
    int field_c;
};

TupleType p2type(unsigned base, unsigned long size, unsigned short, unsigned short);
char *getmem(unsigned, unsigned);
RVAMapStruct *MSILGetRvaMapElem(unsigned long);
Tuple *RdrAddCvts(Tuple **, TupleType, Tuple **);
Tuple *MSILLoweredBranch(unsigned long, Tuple *, Tuple *, unsigned, tagLABELOFFSETLIST *);

// Whether the operand is a register or a memory reference.
static __forceinline int HasSym(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & (1 << KIND_REG | 1 << KIND_MEMREF);
    if (!mask)
        return 0;
    return mask;
}

// @ 0x101fe720 forced conv ?Init@TupleType@@AAEXW4TyBaseType@@GW4TyFEAlign@@@Z dead=3
Tuple *MSILLengthenOpr(Tuple *t, Tuple *other)
{
    Tuple *below = t->link;
    Tuple *last = other->link;
    Tuple *source = t;
    RdrAddCvts(&source, TupleType((TyBaseType)source->type.BaseType(), 4, TYFEA_DEFAULT), &last);
    Tuple *copy = Tuple::Copy(source, MEMPOOL_DEFAULT);
    copy->link = below;
    return copy;
}

// @ 0x101fd110 forced reg _src$1 edi; reg _def$1#2 ebx
Tuple *MSILDup(Tuple *t)
{
    unsigned char kind = t->kind;
    tagSYM *sym;
    if (HasSym(t) && DefOf(sym = t->sym)) {
        Tuple *def = DefOf(sym);
        sym->def = 0;
        if (t->kind == KIND_REG) {
            Tuple::ChangeToSym(t);
            Tuple::ChangeToSym(def->dst);
        }
    } else if (kind == KIND_INSTR) {
        Tuple *src = t->src;
        if (HasSym(src) && DefOf(sym = src->sym)) {
            Tuple *def = DefOf(sym);
            sym->def = 0;
            if (t->src->kind == KIND_REG) {
                Tuple::ChangeToSym(t->src);
                Tuple::ChangeToSym(def->dst);
            }
        }
    }
    Tuple *copy = Tuple::Copy(t, MEMPOOL_DEFAULT);
    copy->link = t;
    return copy;
}

// @ 0x102008e0 forced conv ?MakeReturn@Tuple@@SIPAV1@KVTupleType@@PAV1@1P6IX11@Z1@Z dead=2; conv ?p2type@@YI?AVTupleType@@IKGG@Z dead=3,4
Tuple *MSILReturn(Tuple *value, Tuple *where, tagFUNC *func)
{
    if (value) {
        Tuple *source = value;
        Tuple *last;
        TupleType type;
        unsigned base = func->symbol->returnType;
        type = p2type(base, func->symbol->returnSize, 0, 0);
        if (type.bits != source->type.bits) {
            last = where->link;
            RdrAddCvts(&source, type, &last);
        }
        Tuple::MakeReturn(0x528, type, 0, source, Tuple::InsertBefore, where);
    }
    Tuple::MakeBranch(0x547, 0, where, 0, 0, Tuple::InsertBefore, where);
    return 0;
}

// @ 0x10200850 forced shrinkwrap off; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1
void MSILReorderEh(tagFUNC *func)
{
    Tuple *last = func->graph->exit->last;
    Tuple *before = last->link->link;
    int depth = 0;
    Tuple *start = 0;
    Tuple *next;
    for (Tuple *t = func->graph->entry->first->next; t != last; t = next) {
        next = t->next;
        if (t->kind == KIND_EH_MARKER && t->opcode == 0x5b6) {
            if (!depth) {
                start = next;
                Tuple::Remove(t, 0);
            }
            ++depth;
        } else if (t->kind == KIND_EH_MARKER && t->opcode == 0x5b7) {
            if (depth == 1) {
                Tuple *end = t->link;
                Tuple::Remove(t, 0);
                Tuple::MoveRangeBefore(before, start, end);
                start = 0;
            }
            --depth;
        }
    }
}

// @ 0x101fe6c0 exact
int MSILLeaveTargetToStartOfParentTry(int offset, unsigned end, unsigned size, unsigned long, unsigned long count,
                                      tagCOMEHMARKER *markers)
{
    offset += size;
    if (offset == 0)
        return 0;
    end -= size;
    unsigned target = offset + end;
    if (offset < 0) {
        unsigned i = 0;
        if (i < count) {
            tagCOMEHMARKER *m = markers - 1;
            do {
                if (m->start < target)
                    break;
                if (m->start == target) {
                    switch (m->region->opcode) {
                    case 0x56d:
                    case 0x57d:
                        if (end < target + m->length)
                            return 1;
                    }
                }
                --m;
                ++i;
            } while (i < count);
        }
    }
    return 0;
}
