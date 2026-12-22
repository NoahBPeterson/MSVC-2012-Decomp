// Calls a function for every back-end symbol that the tuples of a function and of its funclets name.
class Tuple;
struct tagSYM;
struct tagSYMWALKDATA {
    tagSYM **slot;
    int field_4, field_8, field_c;
    void *context;
};
typedef void (__fastcall *SymWalkCallback)(tagSYMWALKDATA *);
struct tagFUNC;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *marker;
};
struct tagGRAPH {
    tagBLOCK *first;
};
struct tagFUNC {
    int field_0, field_4;
    tagGRAPH *graph;
    char field_c[0x24];
    struct RegionLink *regions;
};
struct tagREGION {
    int field_0;
    int kind;
    char field_8[0x40];
    tagFUNC *func;
};
struct RegionLink {
    tagREGION *region;
    RegionLink *next;
};
void SymWalkTuples(Tuple *, SymWalkCallback, tagSYMWALKDATA *);
extern __declspec(thread) int tls_1073c;
extern __declspec(thread) tagSYM *tls_107e8;
extern __declspec(thread) int tls_123f4;
extern "C" void *__cdecl memset(void *, int, unsigned);
#pragma intrinsic(memset)
// @ 0x10090730 forced 0,1,2,3,4,5,6,9,10,12,15,7,8,11/13,14; reg t231 ebx; spill t228
void SymWalkFunction(tagFUNC *func, SymWalkCallback callback, int context)
{
    tagSYMWALKDATA data;
    memset(&data, 0, sizeof(data));
    data.context = (void *)context;
    SymWalkTuples(func->graph->first->marker, callback, &data);
    if (!tls_123f4) {
        for (RegionLink *link = func->regions; link; link = link->next) {
            tagREGION *region = link->region;
            if (region->kind == 7 || region->kind == 8 || region->kind == 6 || region->kind == 5) {
                if (region->func)
                    SymWalkTuples(region->func->graph->first->marker, callback, &data);
            }
        }
    }
    if (tls_1073c && tls_107e8) {
        memset(&data, 0, sizeof(data));
        data.slot = &tls_107e8;
        callback(&data);
    }
}
