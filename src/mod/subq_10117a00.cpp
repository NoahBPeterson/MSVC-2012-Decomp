// Walks the symbols of a module, one per call.
#include "mod.h"

struct tagL2SYMTAB {
    tagSYMBOL *buckets[0x4000];
};
extern tagL2SYMTAB L2Symtab;

tagSYMLIST *ModGetCurrModSsrList(tagMOD *mod);

// A variable that only the main thread may write.
template<class T> class MainThreadValue {
    T value;
public:
    __forceinline MainThreadValue() { value = 0; }
    __forceinline MainThreadValue(T v) : value(v) {}
    __forceinline operator T() const { return value; }
    __forceinline T operator->() const { return value; }
    __forceinline void operator=(T v) { value = v; }
};

// Called with a module it starts the walk; called with 0 it returns the next symbol, or 0 at the end. A module that
// keeps a list of its symbols is walked along that list, any other by looking through the whole L2 table.
// @ 0x10117a00 forced 0,2,3,5,6,8,9,11,13,14,16,17,19,20,21,24,25,26,22,27,36,23,18,35,28,31,32,30,33,34,29,1,4,7,10,12,15
tagSYMBOL *ModForeachSsr(tagMOD *mod)
{
    static MainThreadValue<int> g_103fa9dc;               // bucket of the L2 table
    static MainThreadValue<tagSYMBOL *> g_103fa9e0;       // current symbol
    static MainThreadValue<tagSYMBOL *> g_103fa9e4;       // the one after it
    static MainThreadValue<tagMOD *> g_103fa9e8;          // module
    static MainThreadValue<tagSYMLIST *> g_103fa9ec;      // current list entry
    static MainThreadValue<tagSYMLIST *> g_103fa9f0;      // the one after it

    if (mod) {
        g_103fa9dc = -1;
        g_103fa9e0 = 0;
        g_103fa9e8 = mod;
        g_103fa9ec = ModGetCurrModSsrList(mod);
        return 0;
    }
    if (g_103fa9ec) {
        if (g_103fa9e0)
            g_103fa9ec = g_103fa9f0;
        while (g_103fa9ec) {
            if (g_103fa9ec->symbol) {
                g_103fa9f0 = g_103fa9ec->next;
                g_103fa9e0 = g_103fa9ec->symbol;
                return g_103fa9e0;
            }
            g_103fa9ec = g_103fa9ec->next;
        }
        return 0;
    }
    // Whether there is a current symbol is tested once, before the loop: after that its two halves follow each other.
    switch ((unsigned)(tagSYMBOL *)g_103fa9e0) {
        for (;;) {
    default:
            g_103fa9e0 = g_103fa9e4;
            while (!g_103fa9e0) {
    case 0:
                g_103fa9dc = g_103fa9dc + 1;
                if (g_103fa9dc >= 0x4000)
                    return 0;
                g_103fa9e0 = L2Symtab.buckets[g_103fa9dc];
            }
            g_103fa9e4 = g_103fa9e0->nextL2;
            if (g_103fa9e0->module == g_103fa9e8)
                return g_103fa9e0;
        }
    }
}
