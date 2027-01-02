#include "accesscontrolled.h"
template<class T> class InterlockedCounter {
public:
    volatile T value;
};
extern AccessControlled<int, ValidateNoWorkerWrite> P2IsCOM;
extern AccessControlled<int, ValidateNoWorkerWrite> LurUnrollWhileLoopMaxCnt;
extern AccessControlled<int, ValidateNoWorkerWrite> CilToObjPass;
extern InterlockedCounter<long> Nerrors;

void MainInit(int, unsigned short **);
void MainCont();
void MainEnd();
void MainFinal();

// @ 0x100f8d30 forced frame align on
int context_main(int argc, unsigned short **argv)
{
    MainInit(argc, argv);
    LurUnrollWhileLoopMaxCnt.value = 10000;
    if (!P2IsCOM.value) {
        if (!CilToObjPass.value)
            MainCont();
        MainEnd();
        MainFinal();
    }
    return Nerrors.value;
}
