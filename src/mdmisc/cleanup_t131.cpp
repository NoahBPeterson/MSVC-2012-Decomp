// Machine-dependent initialisation and shutdown of the compiler's clean-up list.
#include "tuple.h"
#include "context.h"

struct tagSYMTAB;
struct tagSYMBOL;
enum tagMEMPOOL { tagMEMPOOL_8 = 8 };

tagSYMBOL *__fastcall newnametabwithname(char *, tagSYMTAB *, unsigned, long,
                                         unsigned short, tagMEMPOOL, int,
                                         unsigned long, unsigned char, int, int);
extern tagSYMTAB Symtab0;
extern int g_103fa808;
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> ImageBaseSsr;

void __fastcall MdmEndClean();

void __fastcall MdmInitClean();

// @ 0x1019ce10 forced frame align on
void __fastcall MdmCreateImageBase()
{
    ImageBaseSsr.value = newnametabwithname("__ImageBase", &Symtab0, 7, 0, 2,
                                           (tagMEMPOOL)4, 2, 0, 0, 1, 0);
}
