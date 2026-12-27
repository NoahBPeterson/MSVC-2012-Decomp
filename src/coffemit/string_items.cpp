struct tagSTRINGTABLEITEM {
    char *text;
    unsigned short size;
    unsigned char emitted : 1;
};
template<int Pool, class T> class BTree {
    void *root;
    unsigned count;
    void Add(unsigned, T *);
public:
    unsigned Count() const { return count; }
    void Append(T *item) { Add(count++, item); }
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagSTRINGTABLEITEM> *, ValidateNoWorkerWrite> g_103e6fcc;
extern AccessControlled<tagSTRINGTABLEITEM *, ValidateNoWorkerWrite> g_103e6fd4;
char *getmem(unsigned, unsigned);

// @ 0x100f7270 forced 0,2,3,1; speed off
tagSTRINGTABLEITEM *CoffAllocSTI(unsigned long *index)
{
    BTree<10, tagSTRINGTABLEITEM> *table = g_103e6fcc.value;
    *index = table->Count();
    // String table indices start at one. Allocate another page every 512 items.
    if ((*index & 511) == 1) {
        g_103e6fd4.value = (tagSTRINGTABLEITEM *)getmem(4, 512 * sizeof(tagSTRINGTABLEITEM));
        table = g_103e6fcc.value;
    }
    table->Append(g_103e6fd4.value);
    return g_103e6fd4.value++;
}
