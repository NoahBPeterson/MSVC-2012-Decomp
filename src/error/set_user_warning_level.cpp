// build: /Zc:wchar_t-
// SetUserWarningLevel (error.obj): a #pragma warning for one warning number, kept per module.
#include "pool.h"
#include <map>

struct tagMOD;

struct WarningEntry {
    short number;                                // 0x00
    short level;                                 // 0x02
};
class WARNING_TABLE { public: WarningEntry entries[631]; };
typedef std::map<tagMOD *, WARNING_TABLE, std::less<tagMOD *>,
                 UTCPoolAllocator<48, std::pair<tagMOD *, WARNING_TABLE> > > WarningMap;

// The compiler's thread state, named by its offset in the thread's block.
extern __declspec(thread) WarningMap *tls_6b0;   // the warning tables of all modules
extern __declspec(thread) tagMOD *tls_850;       // the current module
extern __declspec(thread) int tls_dd30;          // compiling an inlinee
extern __declspec(thread) tagMOD *tls_ebbc;      // the inlinee's module
extern __declspec(thread) unsigned tls_11560;    // the number of entries in use

short __fastcall MergeInlineeWarning(short caller, short inlinee);
__declspec(noreturn) void assert(const unsigned short *, int);

// The original reads the count again at every use.
static __forceinline unsigned EntryCount() { return *(volatile unsigned *)&tls_11560; }

// @ 0x100fa340 forced 0,1,2,3,4,6,7,8,9,14,16,18,19,10,12,13/5,11,17,15; frame align on; prio _table$1 first; reg _table$1 ebx; reg t310 edi
void __fastcall SetUserWarningLevel(short number, short level)
{
    int inlinee = tls_dd30;
    WarningMap *map = *(WarningMap *volatile *)&tls_6b0;    // volatile: read before the module is chosen
    WARNING_TABLE &table = (*map)[inlinee ? tls_ebbc : tls_850];
    if (number < 700)
        number += 700;
    if (inlinee && number == 746)
        return;
    for (unsigned i = 0; i < EntryCount(); i++) {
        if (table.entries[i].number == number) {
            if (inlinee)
                table.entries[i].level = MergeInlineeWarning(table.entries[i].level, level);
            else
                table.entries[i].level = level;
            return;
        }
    }
    if (EntryCount() >= 631)
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c", 0x140);
    table.entries[EntryCount()].number = number;
    if (inlinee)
        level = MergeInlineeWarning(0, level);
    unsigned last = EntryCount();
    tls_11560 = last + 1;
    table.entries[last].level = level;
}
