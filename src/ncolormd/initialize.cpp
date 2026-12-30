// Build the master bit vectors of every register class the new colourer hands out, once at start-up.
// Each is an owned copy allocated from pool 5 (pool 4 for the anti-preference sets of r12/rbp/r13),
// with the class's register numbers set. The integer classes leave the register-number aliases out.
#include "bitvector.h"

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntQWordRegsMasterBv, NColMdIntDWordRegsMasterBv, NColMdIntWordRegsMasterBv, NColMdIntByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdMMXRegsMasterBv, NColMdYMMX256RegsMasterBv, NColMdXMMX128RegsMasterBv, NColMdXMMX64RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMX32RegsMasterBv, NColMdXMMXI128RegsMasterBv, NColMdXMMXI64RegsMasterBv, NColMdXMMXI32RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdXMMXD128RegsMasterBv, NColMdXMMXD64RegsMasterBv, NColMdXMMXD32RegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdDoubleFloatRegsMasterBv, NColMdSingleFloatRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtQWordRegsMasterBv, NColMdExtDWordRegsMasterBv, NColMdExtWordRegsMasterBv, NColMdExtByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12MasterBv, NColMdAntiPrefRBPR13MasterBv, NColMdAntiPrefR12RBPR13MasterBv;
enum tagMEMPOOL { MEMPOOL_4 = 4, MEMPOOL_5 = 5 };
tagBV *__fastcall BvAllocPbv(tagMEMPOOL pool);
void __fastcall SbvSetBit(tagBV *bv, unsigned long bit);

// @ 0x100fc340 exact
void __fastcall NColMdInitialize() {
    tagMEMPOOL pool = MEMPOOL_5;
    unsigned i;
    tagBV *bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 1; i <= 0x10; i++) {
        if (i == (unsigned)pool || i == 6) continue;
        SbvSetBit(bv, i);
    }
    NColMdIntQWordRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x11; i <= 0x20; i++) {
        if (i == 0x15 || i == 0x16) continue;
        SbvSetBit(bv, i);
    }
    NColMdIntDWordRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    SbvSetBit(bv, 0x21); SbvSetBit(bv, 0x22); SbvSetBit(bv, 0x23); SbvSetBit(bv, 0x24);
    SbvSetBit(bv, 0x27); SbvSetBit(bv, 0x28); SbvSetBit(bv, 0x29); SbvSetBit(bv, 0x2a);
    SbvSetBit(bv, 0x2b); SbvSetBit(bv, 0x2c); SbvSetBit(bv, 0x2d); SbvSetBit(bv, 0x2e);
    SbvSetBit(bv, 0x2f); SbvSetBit(bv, 0x30);
    NColMdIntWordRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    SbvSetBit(bv, 0x31); SbvSetBit(bv, 0x32); SbvSetBit(bv, 0x33); SbvSetBit(bv, 0x34);
    SbvSetBit(bv, 0x36); SbvSetBit(bv, 0x37); SbvSetBit(bv, 0x38); SbvSetBit(bv, 0x39);
    SbvSetBit(bv, 0x3a); SbvSetBit(bv, 0x3b); SbvSetBit(bv, 0x3c); SbvSetBit(bv, 0x3d);
    SbvSetBit(bv, 0x3e); SbvSetBit(bv, 0x3f); SbvSetBit(bv, 0x40);
    NColMdIntByteRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    SbvSetBit(bv, 0xd); SbvSetBit(bv, 0xe); SbvSetBit(bv, 0xf); SbvSetBit(bv, 0x10);
    NColMdExtQWordRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    SbvSetBit(bv, 0x1d); SbvSetBit(bv, 0x1e); SbvSetBit(bv, 0x1f); SbvSetBit(bv, 0x20);
    NColMdExtDWordRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    SbvSetBit(bv, 0x2d); SbvSetBit(bv, 0x2e); SbvSetBit(bv, 0x2f); SbvSetBit(bv, 0x30);
    NColMdExtWordRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    SbvSetBit(bv, 0x3d); SbvSetBit(bv, 0x3e); SbvSetBit(bv, 0x3f); SbvSetBit(bv, 0x40);
    NColMdExtByteRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x68; i <= 0x6f; i++) SbvSetBit(bv, i);
    NColMdMMXRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x90; i <= 0x9f; i++) SbvSetBit(bv, i);
    NColMdXMMX128RegsMasterBv.value = bv;

    bv = BvAllocPbv(MEMPOOL_4);
    bv->pool = 4;
    SbvSetBit(bv, 0xd); SbvSetBit(bv, 0x1d);
    NColMdAntiPrefR12MasterBv.value = bv;

    bv = BvAllocPbv(MEMPOOL_4);
    bv->pool = 4;
    SbvSetBit(bv, 6); SbvSetBit(bv, 0x16); SbvSetBit(bv, 0xe); SbvSetBit(bv, 0x1e);
    NColMdAntiPrefRBPR13MasterBv.value = bv;

    bv = BvAllocPbv(MEMPOOL_4);
    bv->pool = 4;
    SbvSetBit(bv, 0xd); SbvSetBit(bv, 0x1d); SbvSetBit(bv, 6); SbvSetBit(bv, 0x16);
    SbvSetBit(bv, 0xe); SbvSetBit(bv, 0x1e);
    NColMdAntiPrefR12RBPR13MasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0xf0; i <= 0xff; i++) SbvSetBit(bv, i);
    NColMdXMMX64RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x120; i <= 0x12f; i++) SbvSetBit(bv, i);
    NColMdXMMX32RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0xa0; i <= 0xaf; i++) SbvSetBit(bv, i);
    NColMdXMMXD128RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x100; i <= 0x10f; i++) SbvSetBit(bv, i);
    NColMdXMMXD64RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0xb0; i <= 0xbf; i++) SbvSetBit(bv, i);
    NColMdXMMXI128RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x110; i <= 0x11f; i++) SbvSetBit(bv, i);
    NColMdXMMXI64RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x130; i <= 0x13f; i++) SbvSetBit(bv, i);
    NColMdXMMXI32RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x70; i <= 0x7f; i++) SbvSetBit(bv, i);
    NColMdYMMX256RegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x140; i <= 0x14f; i++) SbvSetBit(bv, i);
    NColMdDoubleFloatRegsMasterBv.value = bv;

    bv = BvAllocPbv(pool);
    bv->pool = (unsigned char)pool;
    for (i = 0x150; i <= 0x15f; i++) SbvSetBit(bv, i);
    NColMdSingleFloatRegsMasterBv.value = bv;
}
