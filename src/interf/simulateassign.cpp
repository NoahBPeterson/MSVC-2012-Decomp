// Accumulate aliases on the definition reached by an assignment.
#include "tuple.h"
#include "context.h"

struct tagSYM {
    char pad_0[0xa];
    unsigned char flags;
    char pad_b[0xd];
    void *field_18;
};
struct tagPAS;
struct DEFINFO {
    char pad_0[4];
    tagPAS *pas;
    char pad_8[0x10];
};
struct SCOPESTACK {
    int field_0;
    tagSYM *sym;
};

int __fastcall ProcessOprBeingTracked(Tuple *opr, tagBV *bv, DEFINFO *def);
void __fastcall ProcessOprGoingGlobal(Tuple *opr, tagBV *bv);
tagPAS *__fastcall AddToPas(tagPAS *list, tagSYM *sym, int pool);

// @ 0x10190740 exact
void __fastcall ItfSimulateAssignEffect(Tuple *t, Tuple *opr, SCOPESTACK *stack, unsigned index, tagBV *bv)
{
    // This pass uses the previous-tuple slot as a definition number.
    unsigned number = (unsigned)t->prev;
    if (number) {
        DEFINFO *def = &((DEFINFO *&)tlsContext.pasDefinitions)[number];
        int tracked = ProcessOprBeingTracked(opr, bv, def) != 0;
        if (t->sym->flags & 0x10)
            ProcessOprGoingGlobal(opr, bv);
        if (tracked) {
            def->pas = AddToPas(def->pas, tlsContext.tls_ec30, 8);
            def->pas = AddToPas(def->pas, stack[index].sym, 8);
        }
    } else if (!((1u << t->kind) & 6) || !t->sym->field_18) {
        ProcessOprGoingGlobal(opr, bv);
    }
}
