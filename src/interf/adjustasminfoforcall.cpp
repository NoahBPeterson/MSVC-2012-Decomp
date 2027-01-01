// Merge the callee's killed globals into the points-at set of a call.
#include "fesymbol.h"
#include "bottomup.h"
#include "symbol.h"
#include "tuple.h"
#include "bitvector.h"
#include "accessors.h"
#include "context.h"

CHECKED_READ(node)

struct tagSSRTREE;
struct tagPAS;
struct tagCALLGRAPHNODE {
    char pad_0[0x50];
    BottomUpInformation facts;
};
#pragma pack(push, 1)
#pragma pack(pop)
struct tagASMINFO {
    char pad_0[4];
    tagPAS *pas;
    char pad_8[0x14];
    unsigned flags;
};
struct SymLink {
    SymLink *next;
    tagSYM *sym;
};
struct SymList {
    char pad_0[0x38];
    SymLink *head;
};
enum tagMEMPOOL { Pool8 = 8 };
struct tagCALLGRAPHNODE;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SsrTreePopulateBvSyms(tagSSRTREE *tree, tagBV *bv);
unsigned char __fastcall SbvTestBit(tagBV *bv, unsigned long bit);
void __fastcall SbvFree(tagBV *bv);
tagPAS *__fastcall AddToPas(tagPAS *pas, tagSYM *sym, int flag);

static __forceinline int Bit(unsigned bits, int at)
{
    int found = bits >> at & 1;
    if (found)
        found = 1;
    return found;
}
// @ 0x101c9f90 forced frame align pad; reg t266 eax
void __fastcall AdjustAsmInfoForCall(Tuple *t, tagASMINFO *info)
{
    tagSYMBOL *sym;
    if (CGnodes.value && !tlsContext.tls_dd00 && (sym = Tuple::GetCallFeSym(t)) != 0 &&
        sym->kind == 4 && Bit(sym->flags3b, 15) &&
        Read_node(sym)->facts.get_ipSafeGlobalNotKilled()) {
        if (Read_node(sym)->facts.get_ipKilledSafeGlobs()) {
            tagBV *bv = BvAllocPbv(Pool8);
            bv->pool = 8;
            SsrTreePopulateBvSyms(Read_node(sym)->facts.get_ipKilledSafeGlobs(), bv);
            for (SymLink *link = ((SymList *)tlsContext.tls_ec34)->head; link; link = link->next) {
                if (SbvTestBit(bv, link->sym->symbol->bit))
                    info->pas = AddToPas(info->pas, link->sym, 0);
            }
            SbvFree(bv);
        }
    } else {
        info->flags |= 1;
    }
}
