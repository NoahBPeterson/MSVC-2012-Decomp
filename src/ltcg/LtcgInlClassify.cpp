// Totals the ticks of every entry symbol that has the 0x20 flag (ltcg.obj).

extern "C" __declspec(dllimport) unsigned __int64 __stdcall InterlockedCompareExchange64(volatile unsigned __int64 *, unsigned __int64, unsigned __int64);

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };

struct tagSYMBOL {
    char field_0[0x5c];
    unsigned char flags;       // 0x5c, bit 0x20: counts
    char field_5d[3];
    unsigned short ticks;      // 0x60
    char field_62[0x1e];
    tagSYMBOL *nextEntry;      // 0x80
};

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
// The 64-bit total (g_103e7f80 low, g_103e7f84 high), changed only through the compare-exchange.
extern volatile unsigned __int64 g_103e7f80;

// @ 0x1019a050 exact
unsigned __int64 __fastcall LtcgInlClassify(void)
{
    g_103e7f80 = 0;
    for (tagSYMBOL *sym = Eentry_list.value; sym; sym = sym->nextEntry) {
        if (sym->flags & 0x20) {
            __int64 add = (unsigned short)sym->ticks;
            unsigned __int64 old;
            do {
                old = g_103e7f80;
            } while (InterlockedCompareExchange64(&g_103e7f80, old + add, old) != old);
        }
    }
    return g_103e7f80;
}
