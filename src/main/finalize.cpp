// build: /GS
#include <algorithm>
#include "accesscontrolled.h"

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag, NoMTDependencies;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WorkerThreadCount;
bool CompileTargetsClr();

// @ 0x100f2d20 forced 0,1,4,5,6,8,9,2,3,7
void FinalizeWorkerThreadCount()
{
    if (PogoMasterFlag.value == 1)
        WorkerThreadCount.value = 1;
    else if (CompileTargetsClr()) {
        NoMTDependencies.value = 1;
        WorkerThreadCount.value = 1;
    } else {
        unsigned long count = WorkerThreadCount.value;
        WorkerThreadCount.value = std::min(std::max(count, 1ul), 64ul);
    }
}
