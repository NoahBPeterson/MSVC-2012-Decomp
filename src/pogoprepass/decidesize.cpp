// Decide which functions are compiled for speed: those above the speed threshold of the dynamic instruction count.
struct tagSYMBOL;
struct tagPGDINFO;
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *sym;
    char field_8[0x96];
    tagPGDINFO *pgd;                // 0x9e
    char field_a2[0x5a];
    unsigned flags;                 // 0xfc
};
#pragma pack(pop)
struct tagPGDINFO {
    char field_0[0x60];
    __int64 dynInst;                // 0x60
    unsigned rank;                  // 0x68, the node's place when ordered by dynInst
};
struct ProfileSummary {
    char field_0[0x48];
    __int64 hotCount;               // 0x48, dynInst of the last node inside the hot region
};

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled {
public:
    T value;
};
extern AccessControlled<unsigned long, ValidateNoWorkerWrite> PogoPrepNodeCount;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalDynInst;
extern AccessControlled<__int64, ValidateNoWorkerWrite> PogoPrepTotalStaInst;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoSpeedThreshold;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoHotRegionThreshold;
extern AccessControlled<tagCALLGRAPHNODE **, ValidateNoWorkerWrite> g_103fa260;   // the nodes, PogoPrepNodeCount of them
extern AccessControlled<ProfileSummary *, ValidateNoWorkerWrite> g_103fa244;

extern "C" __declspec(dllimport) void __cdecl qsort(void *, unsigned, unsigned, int (__cdecl *)(const void *, const void *));
int __cdecl FCmpNodeDynInstr(const void *a, const void *b);
int __cdecl dbprint(const char *format, ...);

enum { NODE_FOR_SPEED = 0x20000, MIN_STATIC_INSTRS = 6000 };

// @ 0x102189b0 forced frame align pad; speed off; counts entry=0 bi@5.0=0:0:0 bi@9.0=0:0:0 fill
void __fastcall PogoPrepDecideSizeSpeed()
{
    unsigned total = 0;
    unsigned speed = 0;
    unsigned i;
    qsort(g_103fa260.value, PogoPrepNodeCount.value, sizeof(tagCALLGRAPHNODE *), FCmpNodeDynInstr);
    __int64 sum = 0;
    for (i = 0; i < PogoPrepNodeCount.value; i++) {
        tagCALLGRAPHNODE *node = g_103fa260.value[i];
        node->pgd->rank = i;
        sum += node->pgd->dynInst;
    }
    __assume(sum == PogoPrepTotalDynInst.value);    // an assertion, presumably: the loop keeps its sum though nothing reads it
    __int64 speedLimit = (__int64)((double)(PogoSpeedThreshold.value * PogoPrepTotalDynInst.value) / 100000.0);
    __int64 hotLimit = (__int64)((double)(PogoHotRegionThreshold.value * PogoPrepTotalDynInst.value) / 100.0);
    sum = 0;
    for (i = 0; i < PogoPrepNodeCount.value; i++) {
        tagCALLGRAPHNODE *node = g_103fa260.value[i];
        tagPGDINFO *pgd = node->pgd;
        if (pgd->dynInst > speedLimit || PogoPrepTotalStaInst.value < MIN_STATIC_INSTRS) {
            node->flags |= NODE_FOR_SPEED;
            speed++;
        }
        total++;
        if (sum <= hotLimit)
            g_103fa244.value->hotCount = pgd->dynInst;
        sum += node->pgd->dynInst;
    }
    if (total == 0)
        dbprint("no profile data found in program database\n");
    else
        dbprint("%lu of %lu (%6.2f%%) profiled functions will be compiled for speed%s\n", speed, total, (double)speed / (double)total * 100.0, speed == total ? "" : ", and the rest of the functions will be compiled for size");
}
