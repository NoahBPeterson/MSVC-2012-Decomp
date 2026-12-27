// Machine-dependent initialisation and shutdown of the compiler's clean-up list.
#include "tuple.h"
#include "context.h"

struct tagSYMTAB;
struct tagSYMBOL;
enum tagMEMPOOL { tagMEMPOOL_8 = 8 };

tagSYMBOL *__fastcall newnametabwithname(char *, tagSYMTAB *, unsigned, __int64,
                                         unsigned short, tagMEMPOOL, int,
                                         unsigned long, unsigned char, int);
extern char Symtab0[];
extern TupleType g_103fa808;
extern int ImageBaseSsr;

// @ 0x101415d0 exact
void __fastcall MdmEndClean()
{
    void *node = tlsContext.cleanupList;
    if (!node)
        return;
    do {
        void *next = *(void **)((char *)node + 4);
        Tuple::Free((Tuple *)node);
        node = next;
    } while (node);
}

// @ 0x10141600 exact
void __fastcall MdmInitClean()
{
    Tuple *c = Tuple::MakeIntConst(*(TupleType *)&g_103fa808.bits, 0);
    tlsContext.cleanupList = c;
}

void __fastcall MdmCreateImageBase();
