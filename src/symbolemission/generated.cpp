#include "fesymbol.h"
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
struct tagMOD;
class SymbolEmission {
public:
    static AccessControlled<tagMOD *, ValidateNoWorkerWrite> CompilerGeneratedModule;       // for the symbols that the compiler makes
    static void MarkAsCompilerGenerated(tagSYMBOL *sym);
};

// Marks a symbol as made by the compiler and moves it to the module kept for those.
// @ 0x101a9d80 exact
void SymbolEmission::MarkAsCompilerGenerated(tagSYMBOL *sym)
{
    sym->module = CompilerGeneratedModule.value;
    sym->flags_3b |= 0x2000;
}
