// Which register-colouring pass to run; the new one keeps a per-thread snapshot.
#include "context.h"
class ValidateNoWorkerWrite { };

template <class T, class V> class AccessControlled {
    T value;
public:
    operator T() const { return value; }
};
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor;

struct tagFUNC;

void __fastcall RegSimpleAssignBody(tagFUNC *);
void __fastcall NColor(tagFUNC *);

// @ 0x10225010 forced shrinkwrap off
void __fastcall EhgColor(tagFUNC *func)
{
    if (!UseNewColor) {
        RegSimpleAssignBody(func);
    } else {
        void *saved = ((void *&)tlsContext.optimizing);
        tlsContext.tls_dd00 = 1;
        tlsContext.optimizing = 0;
        NColor(func);
        tlsContext.tls_dd00 = (saved == 0);
        ((void *&)tlsContext.optimizing) = saved;
    }
    tlsContext.nothingToColor = 1;
}
