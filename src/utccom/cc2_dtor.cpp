// Destructor of CC2 (utccom.obj): stops the LTCG helpers, frees the saved argument vector,
// tears down the thread pool when no worker state is active, and frees recycled objects.
#include <stdlib.h>
#include "symtab.h"
#include "utccom.h"
#include "context.h"

void LtcgUnmapAllFiles();
void MainFinal();
void DestroyThreadPool();
void FreeAllRecycledObjects();

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<unsigned short **, ValidateNoWorkerWrite> NoResetArgv;
extern AccessControlled<int, ValidateNoWorkerWrite> NoResetArgc;

// @ 0x100f2270 exact
CC2::~CC2()
{
    LtcgUnmapAllFiles();
    MainFinal();
    if (coff)
        CCOFF::operator delete(coff);
    if (NoResetArgv.value) {
        int i = NoResetArgc.value;
        while (i != 0) {
            --i;
            free(NoResetArgv.value[i]);
        }
        free(NoResetArgv.value);
    }
    CContext *tls = &tlsContext;
    if (!tls || tls->tls_6ec == 0)
        DestroyThreadPool();
    FreeAllRecycledObjects();
}
