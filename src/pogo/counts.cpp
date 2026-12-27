#include "fleet/pogo_s021.h"
#include "context.h"

// The recorded count at an index; -1 means there is none.
// @ 0x102043e0 exact
int __fastcall PogoGetProfileCount(unsigned index, __int64 *out)
{
    __int64 count = ((PogoCounts *)tlsContext.callsite)->table->counts[index];
    if (count != -1) {
        *out = count;
        return 1;
    }
    return 0;
}

// Sum the non-return counts of the instrumented tuples from first through last.
// @ 0x10205710 forced 0,7,1,2,3,4,5,6,8; reg _p$1 eax
__int64 __fastcall PogoNonReturnCount(Tuple *first, Tuple *last)
{
    __int64 total = 0;
    Tuple *end = last->next;
    for (Tuple *t = first; t != end; t = t->next) {
        if ((t->flags & TUPLE_IS_INSTR) && t->field_28) {
            PogoProbeData *p = (PogoProbeData *)t->field_28;
            if (p->field_4 == 0x12 && !(p->field_49 & 0x20))
                total += p->nonreturn;
        }
    }
    return total;
}

// Called when the profile no longer matches the tuples: stop generating code.
// @ 0x10206cf0 forced frame align pad; reg t141 ecx
void __fastcall PogoProbedTupleMismatch(tagFUNC *func)
{
    struct SymbolFlagsHolder { int field_0[0x16]; FuncFlags *flags; }; // 0x58
    FuncFlags *flags = ((SymbolFlagsHolder *)func->field_0)->flags;
    if (NoCodeGenPass.value != 0)
        flags->flags &= ~0x2000;
    tlsContext.profileMode = 0;
    PogoEarlyBailout(func);
}
