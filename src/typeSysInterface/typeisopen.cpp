// typeSysInterface.obj: whether a type is open under the closeness policy.

struct tagBV;
struct tagRICHTYPE {
    unsigned id;                    // 0x00: the bit index in the closeness exceptions
};

class ValidateNoWorkerWrite {};

template <class T, class V> class AccessControlled {
    T ptr;
public:
    operator T() const { return ptr; }
};

unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);

namespace TypeSystem {
    extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
    extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;

    // Whether the type is open. With types closed by default exactly the listed exceptions are open; with the
    // policy off, everything but the exceptions is.
    // @ 0x1013ab20 forced 0,1,3,2; reg _open$1 ecx
    int TypeIsOpen(tagRICHTYPE *type)
    {
        unsigned char exception = SbvTestBit(closenessExceptions, type->id);
        int open = 0;
        if (fTypesAreClosedByDefault)
            open = exception != 0;
        else
            open = exception == 0;
        return open;
    }
}
