// Allocating the node array for the prepass.
#include "pool.h"
#include "access.h"

struct NodeArrayInfo {
    char field_0[0x3c];
    unsigned field_3c;
};

struct ProfileSummary;
extern AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;
struct tagCALLGRAPHNODE;
extern AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa260;

extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;

// @ 0x10217990 exact
void __fastcall PogoPrepAllocNodeArray()
{
    g_103fa260.value = (tagCALLGRAPHNODE **)getmem(20, ((NodeArrayInfo *)g_103fa244.value)->field_3c * 4);
    PogoPrepNodeCount.value = 0;
}
