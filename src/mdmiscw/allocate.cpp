#include "managed.h"
#include "context.h"
struct tagWVMOVERLAY {
    tagWVMOVERLAY *next;
    tagSYM *current, *pending;
};
class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
void WvmAllocUnrefLocal(tagSYMBOL *);
void sub_1005efc0(void *, tagSYMBOL *);
void walk_syms_with_context(int, void *, void (*)(void *, tagSYMBOL *));

// @ 0x100f1670 forced 0,2,4,1/3
void WvmAllocUnrefLocals()
{
    if ((!tlsContext.optimizing || FWvmSafe.value) && (((WvmOptions *)tlsContext.module)->flags & 0x1000))
        walk_syms_with_context(1, (void *)WvmAllocUnrefLocal, sub_1005efc0);
}

// @ 0x100f1620 forced 0,15,1/2,3,4,5,6,7,8,9,10,11,12,13,14
void WvmAllocOverlayedSyms(tagWVMOVERLAY *overlay)
{
    for (; overlay; overlay = overlay->next) {
        tagSYM *pending = overlay->pending;
        int slot = pending->kind == 3 ? pending->field_2c : pending->symbol->frameOffset_18;
        for (tagSYM *sym = overlay->current; sym; sym = sym->field_34_sym) {
            if (sym->kind == 3)
                sym->field_2c = slot;
            else {
                sym->symbol->frameOffset_18 = slot;
                if (((WvmOptions *)tlsContext.module)->flags & 0x1000)
                    WvmAttachTypeSigSym(sym->symbol);
            }
        }
    }
}
