// One-word global initialisers from globalsmd.obj (first part, AlignmentInfo to
// NColMdIntDWordRegsMasterBv): each sets the wrapped global it names. The functions
// have no public names and carry their addresses; the globals have theirs.
struct tagBV;
struct tagSYMBOL;
class rwlock;
class InitEHDataSeg;
class ValidateNoWorkerWrite {};

// volatile: the original stores with a mov, where /O1 clears a plain field with an and.
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
template <class T, rwlock *&Lock, class Init> class SingletonPtr {
public:
    volatile T value;
};

extern rwlock *global_symtab_lock;
extern AccessControlled<int, ValidateNoWorkerWrite> AlignmentInfo;
extern AccessControlled<long, ValidateNoWorkerWrite> DataThreshold;
extern SingletonPtr<tagSYMBOL *, global_symtab_lock, InitEHDataSeg> EHDataSeg;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> ImageBaseSsr;

// The register allocator's master bit vectors, one for each register class or preference.
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12MasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefR12RBPR13MasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdAntiPrefRBPR13MasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdDoubleFloatRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtDWordRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtQWordRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdExtWordRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntByteRegsMasterBv;
extern AccessControlled<tagBV *, ValidateNoWorkerWrite> NColMdIntDWordRegsMasterBv;

// @ 0x10296e60 exact
void sub_10296e60()
{
    AlignmentInfo.value = 0;
}

// @ 0x10296e70 exact
void sub_10296e70()
{
    DataThreshold.value = 0x7fff;
}

// @ 0x10296e80 exact
void sub_10296e80()
{
    EHDataSeg.value = 0;
}

// @ 0x10296e90 exact
void sub_10296e90()
{
    ImageBaseSsr.value = 0;
}

// @ 0x10296ea0 exact
void sub_10296ea0()
{
    NColMdAntiPrefR12MasterBv.value = 0;
}

// @ 0x10296eb0 exact
void sub_10296eb0()
{
    NColMdAntiPrefR12RBPR13MasterBv.value = 0;
}

// @ 0x10296ec0 exact
void sub_10296ec0()
{
    NColMdAntiPrefRBPR13MasterBv.value = 0;
}

// @ 0x10296ed0 exact
void sub_10296ed0()
{
    NColMdDoubleFloatRegsMasterBv.value = 0;
}

// @ 0x10296ee0 exact
void sub_10296ee0()
{
    NColMdExtByteRegsMasterBv.value = 0;
}

// @ 0x10296ef0 exact
void sub_10296ef0()
{
    NColMdExtDWordRegsMasterBv.value = 0;
}

// @ 0x10296f00 exact
void sub_10296f00()
{
    NColMdExtQWordRegsMasterBv.value = 0;
}

// @ 0x10296f10 exact
void sub_10296f10()
{
    NColMdExtWordRegsMasterBv.value = 0;
}

// @ 0x10296f20 exact
void sub_10296f20()
{
    NColMdIntByteRegsMasterBv.value = 0;
}

// @ 0x10296f30 exact
void sub_10296f30()
{
    NColMdIntDWordRegsMasterBv.value = 0;
}
