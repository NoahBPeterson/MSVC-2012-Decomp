// Give every register class its private, per-function copy of the master bit vectors. The four integer classes are
// allocated afresh from pool 0 and copied; the wider classes keep a pointer to the shared, read-only master set.
#include "context.h"
struct tagBV { int field_0; unsigned char pool_kind; unsigned char field_5[3]; };
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };

extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntQWordRegsMasterBv, NColMdIntDWordRegsMasterBv, NColMdIntWordRegsMasterBv, NColMdIntByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdMMXRegsMasterBv, NColMdYMMX256RegsMasterBv, NColMdXMMX128RegsMasterBv, NColMdXMMX64RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMX32RegsMasterBv, NColMdXMMXI128RegsMasterBv, NColMdXMMXI64RegsMasterBv, NColMdXMMXI32RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXD128RegsMasterBv, NColMdXMMXD64RegsMasterBv, NColMdXMMXD32RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdDoubleFloatRegsMasterBv, NColMdSingleFloatRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtQWordRegsMasterBv, NColMdExtDWordRegsMasterBv, NColMdExtWordRegsMasterBv, NColMdExtByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12MasterBv, NColMdAntiPrefRBPR13MasterBv, NColMdAntiPrefR12RBPR13MasterBv;

enum tagMEMPOOL { MP_HEAP = 0 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvCopy(tagBV *dst, tagBV *src);


// @ 0x100d43d0 forced frame align pad
void __fastcall LocalizeBVs() {
    unsigned char zero = 0;
    tagBV *bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    tlsContext.registerSets[0] = bv;
    SbvCopy(bv, NColMdIntQWordRegsMasterBv.value);
    bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    tlsContext.registerSets[1] = bv;
    SbvCopy(bv, NColMdIntDWordRegsMasterBv.value);
    bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    tlsContext.registerSets[2] = bv;
    SbvCopy(bv, NColMdIntWordRegsMasterBv.value);
    bv = BvAllocPbv(MP_HEAP);
    bv->pool_kind = zero;
    tlsContext.registerSets[3] = bv;
    SbvCopy(bv, NColMdIntByteRegsMasterBv.value);
    tlsContext.tls_11980 = NColMdMMXRegsMasterBv.value;
    tlsContext.tls_11984 = NColMdYMMX256RegsMasterBv.value;
    tlsContext.tls_11988 = NColMdXMMX128RegsMasterBv.value;
    tlsContext.tls_1198c = NColMdXMMX64RegsMasterBv.value;
    tlsContext.tls_11990 = NColMdXMMX32RegsMasterBv.value;
    tlsContext.tls_11994 = NColMdXMMXI128RegsMasterBv.value;
    tlsContext.tls_11998 = NColMdXMMXI64RegsMasterBv.value;
    tlsContext.tls_1199c = NColMdXMMXI32RegsMasterBv.value;
    tlsContext.tls_119a0 = NColMdXMMXD128RegsMasterBv.value;
    tlsContext.tls_119a4 = NColMdXMMXD64RegsMasterBv.value;
    tlsContext.tls_119a8 = NColMdXMMXD32RegsMasterBv.value;
    tlsContext.tls_119b0 = NColMdDoubleFloatRegsMasterBv.value;
    tlsContext.tls_119ac = NColMdSingleFloatRegsMasterBv.value;
    ((tagBV * &)tlsContext.tls_119b4) = NColMdExtQWordRegsMasterBv.value;
    tlsContext.tls_119b4[1] = NColMdExtDWordRegsMasterBv.value;
    tlsContext.tls_119b4[2] = NColMdExtWordRegsMasterBv.value;
    tlsContext.tls_119b4[3] = NColMdExtByteRegsMasterBv.value;
    tlsContext.tls_119c8 = NColMdAntiPrefR12MasterBv.value;
    tlsContext.tls_119cc = NColMdAntiPrefRBPR13MasterBv.value;
    tlsContext.tls_119d0 = NColMdAntiPrefR12RBPR13MasterBv.value;
}
