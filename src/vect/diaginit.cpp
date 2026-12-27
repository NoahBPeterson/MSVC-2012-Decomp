// Lazy creation of the vectoriser's diagnostic manager.
#include "vect.h"
#include "context.h"

struct tagFUNC;
class VectorizerDiagnosticManager {
public:
    static VectorizerDiagnosticManager *__fastcall Init();
    char filler[0x14];
};
struct tagMOD { char pad[0x398]; unsigned value; };

template <int Pool, class T, class A1, class A2, class A3>
T *__fastcall Allocate(A1 a1, A2 &&a2, A3 &&a3);

// @ 0x10164d40 forced frame align pad
VectorizerDiagnosticManager *__fastcall VectorizerDiagnosticManager::Init()
{
    if (tlsContext.diagnostics == 0)
    {
        unsigned value = tlsContext.module->value;
        unsigned v2 = (value >> 0x17) & 0xf;
        unsigned v1 = (value >> 0x10) & 0xf;
        tlsContext.diagnostics = Allocate<33, VectorizerDiagnosticManager, tagFUNC *&, unsigned, unsigned>(
            tlsContext.func, static_cast<unsigned &&>(v1), static_cast<unsigned &&>(v2));
    }
    return tlsContext.diagnostics;
}
