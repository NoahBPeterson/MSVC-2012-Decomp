// Interface subsystem initialisation: the two name tables it builds.
#include "internal.h"

struct tagSYMBOL;
struct tagSYMTAB;
enum tagMEMPOOL;

extern tagSYMTAB Symtab0;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a94;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7a98;

tagSYMBOL *__fastcall newnametabwithname(char *name, tagSYMTAB *tab, unsigned a3,
                                         long a4, unsigned short a5, tagMEMPOOL pool,
                                         int a7, unsigned long a8, unsigned char a9, int a10, int a11);

// @ 0x100fbe80 forced frame align on
void __fastcall ItfInit()
{
    g_103e7a94.value = newnametabwithname("DummyGlobal", &Symtab0, 2, 8, 2, (tagMEMPOOL)4, 2, 0, 0, 1, 0);
    g_103e7a98.value = newnametabwithname("DummySafeGlobal", &Symtab0, 2, 8, 2, (tagMEMPOOL)4, 2, 0, 0, 1, 0);
}
