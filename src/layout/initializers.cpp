// One-word global initialisers from layout.obj: each sets the wrapped global it names. The
// functions have no public names and carry their addresses; the globals have theirs.
struct tagLOGGRAPH;
class ValidateNoWorkerWrite {};

// volatile: the original stores with a mov, where /O1 clears a plain field with an and.
template <class T, class V> class AccessControlled {
public:
    volatile T value;
};

extern AccessControlled<int, ValidateNoWorkerWrite> LayoutCacheLineSize;
extern AccessControlled<int, ValidateNoWorkerWrite> LayoutPageSize;
extern AccessControlled<tagLOGGRAPH *, ValidateNoWorkerWrite> LogGraph;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoDataLayout;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoPagePacker;

// @ 0x10296040 exact
void sub_10296040()
{
    LayoutCacheLineSize.value = 0x100;
}

// @ 0x10296050 exact
void sub_10296050()
{
    LayoutPageSize.value = 0x2000;
}

// @ 0x10296060 exact
void sub_10296060()
{
    LogGraph.value = 0;
}

// @ 0x10296070 exact
void sub_10296070()
{
    PogoDataLayout.value = 1;
}

// @ 0x10296080 exact
void sub_10296080()
{
    PogoPagePacker.value = 1;
}
