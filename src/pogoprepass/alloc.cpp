// Allocating the node array for the prepass.
#include "pool.h"

struct NodeArrayInfo {
    char field_0[0x3c];
    unsigned field_3c;
};


extern void *g_103fa260;

class ValidateNoWorkerWrite {};

template <class T, class V>
class AccessControlled {
public:
    int value;
    AccessControlled &operator=(T v) { value = (int)v; return *this; }
};
class ValidateNoWorkerWrite;
struct ProfileSummary;
extern AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;

// @ 0x10217990 exact
void __fastcall PogoPrepAllocNodeArray()
{
    g_103fa260 = getmem(20, ((NodeArrayInfo *)g_103fa244.value)->field_3c * 4);
    PogoPrepNodeCount = 0;
}
