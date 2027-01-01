#include "fesymbol.h"
#include "bitvector.h"
#include "accessors.h"
CHECKED_READ(node)
enum tagMEMPOOL { MP_4 = 4, MP_5 = 5 };
enum tagSSR_TYPE { SSR_14 = 14 };
enum PutSymFlags { PUTSYM_NONE };
struct tagSYMTAB { int field_0; };
class BottomUpInformation {
    unsigned field_0;
    unsigned field_4;
    unsigned field_8;
    unsigned field_c;
    char field_10[0xc];
    tagBV *field_1c;
    tagBV *field_20;
    bool CanWriteRealValue();
public:
    void set_field_20(tagBV *bv) { if (CanWriteRealValue()) field_20 = bv; }
    void set_field_1c(tagBV *bv) { if (CanWriteRealValue()) field_1c = bv; }
    void set_field_0(unsigned v) { if (CanWriteRealValue()) field_0 = v; }
    void set_field_4(unsigned v) { if (CanWriteRealValue()) field_4 = v; }
    void set_field_8(unsigned v) { if (CanWriteRealValue()) field_8 = v; }
    void set_field_c(unsigned v) { if (CanWriteRealValue()) field_c = v; }
    void set_ipNoUnknownKills(bool);
    void set_ipNoUnknownRefs(bool);
    void set_ipSafeGlobalNotKilled(bool);
    void set_ipSafeGlobalNotRefd(bool);
    void set_ipNoGlobalStateMods(bool);
    void set_ipNoGlobalStateRefs(bool);
    void set_ipHasOnlyCanCseIntrinsics(bool);
};
struct tagCALLGRAPHNODE {
    int field_0;
    tagSYMBOL *sym;
    char field_8[0x48];
    BottomUpInformation bui;
};
#pragma pack(push, 1)
#pragma pack(pop)
tagSYMBOL *newsym(tagSSR_TYPE, tagMEMPOOL);
tagCALLGRAPHNODE *CgAllocNode();
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
char *pstrdup(const char *, tagMEMPOOL);
int SSMarkIsInstantiate(tagSYMBOL *);
tagBV *BvAllocPbv(tagMEMPOOL);
tagSYMBOL *putsym(tagSYMTAB *, tagSYMBOL *, PutSymFlags);
extern tagSYMTAB Symtab0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> MscInitializerDummyFuncSymbol;
// @ 0x100f1ae0 forced conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0
void MscMakeDummyFuncSymbol()
{
    tagSYMBOL *sym = newsym(SSR_14, MP_4);
    tagCALLGRAPHNODE *node = CgAllocNode();
    node->sym = sym;
    sym->bits |= 0x8000;
    sym->node = node;
    sym->storage = 4;
    SSSetKey(sym, newkey());
    sym->name = pstrdup("__MscInitializerDummyFuncSymbolUniqueName1", MP_4);
    sym->flags = 0;
    sym->field_36 |= 6;
    sym->bits = sym->bits & 0xfffffe67 | 0x4067;
    SSMarkIsInstantiate(sym);
    sym->field_5c |= 2;
    sym->bits |= 0x100000;
    tagBV *kills = BvAllocPbv(MP_5);
    kills->pool = 5;
    Read_node(sym)->bui.set_field_20(kills);
    Read_node(sym)->bui.set_ipNoUnknownKills(true);
    Read_node(sym)->bui.set_ipNoUnknownRefs(true);
    Read_node(sym)->bui.set_ipSafeGlobalNotKilled(true);
    Read_node(sym)->bui.set_ipSafeGlobalNotRefd(true);
    Read_node(sym)->bui.set_ipNoGlobalStateMods(true);
    Read_node(sym)->bui.set_ipNoGlobalStateRefs(true);
    Read_node(sym)->bui.set_ipHasOnlyCanCseIntrinsics(true);
    tagBV *refs = BvAllocPbv(MP_5);
    refs->pool = 5;
    Read_node(sym)->bui.set_field_1c(refs);
    Read_node(sym)->bui.set_field_0(0);
    Read_node(sym)->bui.set_field_4(0);
    Read_node(sym)->bui.set_field_8(0);
    Read_node(sym)->bui.set_field_c(0);
    putsym(&Symtab0, sym, PUTSYM_NONE);
    MscInitializerDummyFuncSymbol.value = sym;
}
