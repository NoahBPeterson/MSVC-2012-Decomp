// build: ltcg
#include "fesymbol.h"
#include "pool.h"
#include <list>


// Defined here as well so c2 knows this callee keeps edx (the original TU had it in ecg.obj).
__declspec(noinline) int IsConstructor(tagSYMBOL *function)
{
    return (function->functionKind & 0x7f) == 1;
}

struct WorkItem {
    tagSYMBOL *sym;
    int flags;
};

// @ 0x100fc8d0 forced 0,3,4,1,2; frame align pad
void ECGAddToWorkList(std::list<WorkItem, UTCPoolAllocator<41, WorkItem> > &workList, tagSYMBOL *sym, int isCtor)
{
    if (!isCtor && IsConstructor(sym)) {
        WorkItem item;
        item.sym = sym;
        item.flags = 0;
        workList.push_front(std::move(item));
    } else {
        WorkItem item;
        item.sym = sym;
        item.flags = isCtor;
        workList.push_back(std::move(item));
    }
}
