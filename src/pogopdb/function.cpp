#include "context.h"
#include "fesymbol.h"
#include "module.h"
class ValidateNoWorkerWrite {};
template <typename T, typename V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;

struct SymExtra { char field_0[0xfe]; unsigned char field_fe; };
struct tagPGDFUNCRECORD;

extern "C" __declspec(dllimport) void __stdcall PogoDbSetLogicalModule(int *m);
extern "C" __declspec(dllimport) int * __stdcall PogoDbGetLogicalModule();
extern "C" __declspec(dllimport) unsigned int __stdcall PogoDbLookupId(unsigned a, unsigned b, unsigned c);
extern "C" __declspec(dllimport) int __stdcall PogoDbLocateFunctionRecord(unsigned id, void **rec);
extern "C" __declspec(dllimport) void __stdcall PogoDbOpenFunction(void *rec);

// @ 0x10216f90 forced 0,1,2,3,4,5,6,7,8,9,10,12,13,14,11,15,16
tagPGDFUNCRECORD * __fastcall PogoLocateFunction(tagSYMBOL *sym, int param, tagMOD *mod)
{
    volatile int savedParam = param;
    if (((SymExtra *)sym->field_58)->field_fe & 1)
        return 0;
    unsigned int symId = (unsigned int)sym->name_04;
    tlsContext.tls_10814 = 0;
    tlsContext.dataSet = 0;
    if (!param)
        tlsContext.tls_10818 = 0;
    int *pmodule;
    if (Ltcg.value) {
        pmodule = (int *)mod->database;
        if (!pmodule)
            return 0;
        if (!param)
            PogoDbSetLogicalModule(pmodule);
    } else {
        pmodule = PogoDbGetLogicalModule();
    }
    unsigned int id = PogoDbLookupId(symId, 0xfffff, *pmodule);
    if (!id)
        return 0;
    if (!PogoDbLocateFunctionRecord(id, &((void *&)tlsContext.tls_10814)))
        return 0;
    if (!savedParam) {
        ((void *&)tlsContext.tls_10818) = ((void *&)tlsContext.tls_10814);
        PogoDbOpenFunction(((void *&)tlsContext.tls_10814));
    }
    return (tagPGDFUNCRECORD *)((void *&)tlsContext.tls_10814);
}
