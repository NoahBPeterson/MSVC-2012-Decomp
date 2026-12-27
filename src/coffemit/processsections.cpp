// Iterates through physical COFF sections and processes each section marked with flag 2.
#include "context.h"
struct tagCOFF_PHYSSECT {
    tagCOFF_PHYSSECT *sym; // 0x00
    char pad_04[0x10];
    unsigned int flags;    // 0x14
};

template <int N, class T>
class BTree {
public:
    T *Foreach(bool reset);
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_VIRTSECT> *, ValidateNoWorkerWrite> g_103e6fdc;

void __fastcall CoffProcessSection(tagCOFF_PHYSSECT *sect);

// @ 0x100f5830 forced 0,1,3,4,2; frame align pad; counts entry=1000 bi@9.0=0:0:0 fill; speed off
void __fastcall CoffProcessSections()
{
    ((BTree<10, tagCOFF_PHYSSECT> *)g_103e6fdc.value)->Foreach(true);
    for (;;) {
        tagCOFF_PHYSSECT *s = ((BTree<10, tagCOFF_PHYSSECT> *)g_103e6fdc.value)->Foreach(false);
        if (!s)
            break;
        if (s->flags & 2) {
            ((tagCOFF_PHYSSECT *&)tlsContext.section) = s;
            CoffProcessSection(s->sym);
        }
    }
}
