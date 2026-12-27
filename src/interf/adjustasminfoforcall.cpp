// Merge the callee's killed globals into the points-at set of a call.
#include "accessors.h"
#include "context.h"

CHECKED_READ(info)

struct tagSYMBOL;
struct tagSSRTREE;
struct tagPAS;
class Tuple {
public:
    static tagSYMBOL *GetCallFeSym(Tuple *);
};
struct BottomUpInformation {
    bool get_ipSafeGlobalNotKilled();
    tagSSRTREE *get_ipKilledSafeGlobs();
};
struct CallInfo {
    char pad_0[0x50];
    BottomUpInformation facts;
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char pad_0[0x28];
    unsigned long bit;
    char pad_2c[8];
    unsigned char kind;
    char pad_35[6];
    unsigned flags3b;
    char pad_3f[0x19];
    CallInfo *info;
};
#pragma pack(pop)
struct tagSYM {
    unsigned type;
    tagSYMBOL *symbol;
};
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
struct tagBV {
    void *head;
    unsigned char pool;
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
// @ 0x101c9f90 forced frame align pad; reg t234 eax
void __fastcall AdjustAsmInfoForCall(Tuple *t, tagASMINFO *info)
{
    tagSYMBOL *sym;
    if (CGnodes.value && !tlsContext.tls_dd00 && (sym = Tuple::GetCallFeSym(t)) != 0 &&
        sym->kind == 4 && Bit(sym->flags3b, 15) &&
        Read_info(sym)->facts.get_ipSafeGlobalNotKilled()) {
        if (Read_info(sym)->facts.get_ipKilledSafeGlobs()) {
            tagBV *bv = BvAllocPbv(Pool8);
            bv->pool = 8;
            SsrTreePopulateBvSyms(Read_info(sym)->facts.get_ipKilledSafeGlobs(), bv);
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
