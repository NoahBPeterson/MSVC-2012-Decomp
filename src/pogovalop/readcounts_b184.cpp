// Reading the value profile of a function into its value probes.
#include "accessors.h"

class ValidateNoWorkerWrite;
template <class T, class V> class AccessControlled {
public:
    T value;
};
struct tagFUNC;
struct tagPROBEINFO;

class Tuple {
public:
    static unsigned char __fastcall IsOpcodeBinary(unsigned long opcode);
    int field_0;
    Tuple *next;                                    // 0x04
    unsigned long opcode;                           // 0x08
    unsigned char kind;                             // 0x0c
    char pad_d[0x1b];
    struct tagSWITCHINFO *info;                     // 0x28
};
struct tagSWITCHINFO {
    char pad_0[0x18];
    tagPROBEINFO *counts;                           // 0x18
};
struct tagPOGOVALUEPROBE {
    tagPOGOVALUEPROBE *next;                        // 0x00
    Tuple *tuple;                                   // 0x04
    int field_8;
    unsigned index;                                 // 0x0c: its first place in the array of results
    char pad_10[0x18];
    int field_28;                                   // 0x28
};
struct tagPROBEINFO {
    int field_0;
    int field_4;
    unsigned index;                                 // 0x08
};
struct tagPGDState {
    char pad_0[0x28];
    unsigned short count28;                         // 0x28
    char pad_2a[8];
    unsigned short count32;                         // 0x32
};
struct tagPGOInfo {
    char pad_0[0xe];
    unsigned short count;                           // 0x0e
};

extern AccessControlled<int, ValidateNoWorkerWrite> PogoIncrementalAllowed;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoPGDName;
extern __declspec(thread) tagPGDState *tls_107c0;
extern __declspec(thread) tagPGOInfo *tls_10814;
extern __declspec(thread) tagPOGOVALUEPROBE *tls_107f0; // first value probe

__declspec(noreturn) void __cdecl fatal(int, ...);
char *getmem(unsigned pool, unsigned size);
tagPROBEINFO *__fastcall PogoAnnotateValueOpFromPool(Tuple *, __int64, unsigned, int);
void __fastcall PogoValReadValueCountsEx(tagPROBEINFO **results);

CHECKED_READ(count)

static __forceinline tagPGDState *State()
{
    tagPGDState *state = tls_107c0;
    __assume(state != 0);
    return state;
}

// @ 0x1021d5f0 open 82% regalloc: with frame align on, layout 0,1,...,17, reg count ecx and reg state eax only one thing differs: the original copies tls_107c0 to a second register (mov ecx, eax) for the first store
int __fastcall PogoValReadValueCounts(tagFUNC *)
{
    tls_107c0->count32 = tls_107c0->count28;
    unsigned short count = Read_count(tls_10814);
    if (State()->count32 != count) {
        if (PogoIncrementalAllowed.value)
            return 0;
        fatal(0x133, PogoPGDName.value);
    }
    tagPROBEINFO **results = (tagPROBEINFO **)getmem(8, State()->count32 * sizeof(tagPROBEINFO *));
    for (tagPOGOVALUEPROBE *probe = tls_107f0; probe; probe = probe->next) {
        Tuple *tuple;
        unsigned count;
        if (probe->field_28 == 0) {
            tuple = probe->tuple;
            count = Tuple::IsOpcodeBinary(tuple->opcode) ? 2 : 1;
        } else {
            tuple = probe->tuple->next;
            count = 1;
        }
        tagPROBEINFO *info;
        if (tuple->kind == 0xe) {
            info = PogoAnnotateValueOpFromPool(0, 0, count, 0);
            tuple->info->counts = info;
        } else
            info = PogoAnnotateValueOpFromPool(tuple, 0, count, 0);
        unsigned first = probe->index;
        info->index = first;
        for (unsigned i = 0; i < count; i++)
            results[first + i] = info;
    }
    PogoValReadValueCountsEx(results);
    return 1;
}
