enum tagMEMPOOL { POOL_22 = 0x22 };
struct tagBV {
    int field_0;
    unsigned char pool;
};

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
tagBV *BvAllocPbv(tagMEMPOOL pool);
void SbvFreeList(tagBV *bv);
namespace TypeSystem {
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> closenessExceptions;
extern AccessControlled<int, ValidateNoWorkerWrite> fTypesAreClosedByDefault;
extern AccessControlled<int, ValidateNoWorkerWrite> fEasyDebugHelper;
extern AccessControlled<char, ValidateNoWorkerWrite> typeDumpFileName[260];
extern AccessControlled<char, ValidateNoWorkerWrite> devirtParamFileName[260];

// Sets the type system's options to their defaults.
// @ 0x100f7b60 exact
void SetDefaultConfiguration()
{
    fTypesAreClosedByDefault.value = 1;
    fEasyDebugHelper.value = 0;
    typeDumpFileName[0].value = 0;
    devirtParamFileName[0].value = 0;
    if (closenessExceptions.value) {
        SbvFreeList(closenessExceptions.value);
    } else {
        tagBV *bv = BvAllocPbv(POOL_22);
        bv->pool = POOL_22;
        closenessExceptions.value = bv;
    }
}
}
