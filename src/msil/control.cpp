// MSIL lowering: control flow, stack operations and token translation.
#include "msil.h"

void Tuple::InsertBefore(Tuple *, Tuple *) {}
void TupleType::Init(TyBaseType, unsigned short, TyFEAlign) {}

extern char *__fastcall getmem(unsigned, unsigned);
extern tagSYMBOL *__fastcall funcnewlabel(tagFUNC *);
extern Tuple *__fastcall MSILLoweredBranch(unsigned long, Tuple *, Tuple *, unsigned int, tagLABELOFFSETLIST *);
extern void __fastcall p2type(TupleType *, tagFUNC *, unsigned int *);
extern tagSYM *__fastcall SymMakeUserVar(tagSYMBOL *);

struct tagFUNC { char pad[0xe4]; unsigned flags; void *first; void *last; };
struct RVAMapStruct { unsigned field_0; char pad[0x14]; unsigned flags; };

// @ 0x101fe720 open
// other: original calls TupleType::Init with a stack-based temporary produced from t->type.
Tuple *__fastcall MSILLengthenOpr(Tuple *t, Tuple *other)
{
    int saved = *(int *)&t->prev;
    TupleType ty;
    ty.Init((TyBaseType)t->type.BaseType(), 0, (TyFEAlign)4);
    t->RdrAddCvts(t, &ty);
    Tuple *r = Tuple::Copy(t, (tagMEMPOOL)0);
    *(int *)&r->prev = saved;
    return r;
}

// @ 0x101fd110 open
// regalloc: original uses `push 0; pop ebx` and keeps the kind in dl; our compiler differs.
Tuple *__fastcall MSILDup(Tuple *t)
{
    unsigned char kind = t->kind;
    Tuple *src = t->src;
    if (src) {
        Tuple::ChangeToSym(t);
        Tuple::ChangeToSym(src);
    }
    Tuple *r = Tuple::Copy(t, (tagMEMPOOL)0);
    *(int *)&r->prev = (int)t;
    return r;
}

// @ 0x101f9f20 open
// other: original walks a chained list of RVA map elements with a specific register allocation.
void __fastcall MSILAddRVA(unsigned long rva, int token)
{
    RVAMapStruct *m = MSILGetRvaMapElem(rva);
    if (!m) {
        m = (RVAMapStruct *)getmem(0x14, 1);
        m->flags = rva;
        m->field_0 = token;
    }
}

// @ 0x101ff400 open
// other: original builds a switch chain with a counted loop and specific register reuse.
Tuple *__fastcall MSILLoweredSwitch(Tuple *t, Tuple *where, tagFUNC *func,
                                    unsigned count, tagLABELOFFSETLIST *labels)
{
    Tuple *head = 0, *tail = 0;
    unsigned n = 0;
    for (Tuple *p = t; p; p = (Tuple *)p->next) {
        n++;
        Tuple *c = Tuple::MakeIntConst(g_103fa184.type, n);
        Tuple *b = MSILLoweredBranch(0x66f, c, where, n, labels);
        Tuple::AppendSrc(b, c, 0);
        if (!head)
            head = b;
        tail = b;
    }
    return head;
}

// @ 0x102008e0 open
// other: original calls p2type and RdrAddCvts to build the return tuple.
Tuple *__fastcall MSILReturn(Tuple *t, Tuple *where, tagFUNC *func)
{
    TupleType ty;
    unsigned int kind = 0;
    p2type(&ty, func, &kind);
    Tuple *r = Tuple::MakeReturn(0x528, ty, t, where, Tuple::InsertBefore, where);
    Tuple::MakeBranch(0x547, 0, r, 0, 0, Tuple::InsertBefore, where);
    return r;
}

// @ 0x10200850 open
// other: original walks a tuple chain removing and moving EH markers with specific locals.
void __fastcall MSILReorderEh(tagFUNC *func)
{
    Tuple *t = (Tuple *)func->first;
    Tuple *end = (Tuple *)func->last;
    Tuple *first = 0;
    while (t && t != end) {
        Tuple *next = (Tuple *)t->next;
        if (t->opcode == 0x5b6) {
            first = t;
            Tuple::Remove(t, 0);
        } else if (t->opcode == 0x5b7) {
            Tuple *p = (Tuple *)t->prev;
            Tuple::Remove(t, 0);
            Tuple::MoveRangeBefore(first, p, t);
        }
        t = next;
    }
}

// @ 0x101fe6c0 open
// frame: original takes six stack/register args and returns int with a `ret 0x10`.
int __fastcall MSILLeaveTargetToStartOfParentTry(int a1, unsigned a2, unsigned a3,
                                                 unsigned long a4, unsigned long a5,
                                                 tagCOMEHMARKER *markers)
{
    int start = a1 + (int)a2;
    if (start == 0)
        return 0;
    int target = start - (int)a2;
    if (a4 == 0)
        return 0;
    return target;
}
