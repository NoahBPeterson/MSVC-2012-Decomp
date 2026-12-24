// One-word global initialisers from globalsmd.obj: each stores the start value of the wrapped global it names.
class ValidateNoWorkerWrite {};
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> NoPrefetch;
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> Seg_align;
extern AccessControlled<long, ValidateNoWorkerWrite> StackThreshold;

// @ 0x10297020 exact
void sub_10297020()
{
    NoPrefetch.value = 0;
}

// @ 0x10297030 exact
void sub_10297030()
{
    Seg_align.value = 0x20;
}

// @ 0x10297040 exact
void sub_10297040()
{
    StackThreshold.value = 0x1000;
}
