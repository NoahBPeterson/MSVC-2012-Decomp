// One-word global initialisers from globalw.obj: each clears the wrapped global it names.
class ValidateNoWorkerWrite {};
class NoValidation {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};
struct tagSYMBOL;

extern AccessControlled<int, ValidateNoWorkerWrite> FWvmAmbientManaged;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmMbRequiresIndir;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSIAuthor;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmWinCE;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> WvmFuncPtrRelocsKey;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> WvmIndirCallSymbol;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDelDtor;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindDtor;
extern AccessControlled<tagSYMBOL *, NoValidation> WvmSsrCallUnwindVecDtor;

// @ 0x102954d0 exact
void sub_102954d0()
{
    FWvmAmbientManaged.value = 0;
}

// @ 0x102954e0 exact
void sub_102954e0()
{
    FWvmMbRequiresIndir.value = 0;
}

// @ 0x102954f0 exact
void sub_102954f0()
{
    FWvmSIAuthor.value = 0;
}

// @ 0x10295500 exact
void sub_10295500()
{
    FWvmSafe.value = 0;
}

// @ 0x10295510 exact
void sub_10295510()
{
    FWvmWinCE.value = 0;
}

// @ 0x10295520 exact
void sub_10295520()
{
    WvmFuncPtrRelocsKey.value = 0;
}

// @ 0x10295530 exact
void sub_10295530()
{
    WvmIndirCallSymbol.value = 0;
}

// @ 0x10295540 exact
void sub_10295540()
{
    WvmSsrCallUnwindDelDtor.value = 0;
}

// @ 0x10295550 exact
void sub_10295550()
{
    WvmSsrCallUnwindDtor.value = 0;
}

// @ 0x10295560 exact
void sub_10295560()
{
    WvmSsrCallUnwindVecDtor.value = 0;
}
