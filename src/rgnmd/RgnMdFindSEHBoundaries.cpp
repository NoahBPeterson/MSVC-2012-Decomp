struct tagREGION {
    int field_0;
    int kind;                       // 0x04
    char field_8[0x24];
    void *location;                 // 0x2c
};
struct REGIONNODE {
    tagREGION *region;              // 0x00
    REGIONNODE *next;               // 0x04
};
struct tagFUNC {
    char field_0[0x30];
    REGIONNODE *regions;            // 0x30
    int sehBoundary;                // 0x34
    char field_38[0xac];
    unsigned flags;                 // 0xe4
};
class Tuple;
typedef void (__fastcall *REGIONCALLBACK)(Tuple *, tagREGION *);

extern __declspec(thread) int tls_119e0;
extern __declspec(thread) int tls_119e4;
void __fastcall RgnMdOpenSehRegion(Tuple *, tagREGION *);
void __fastcall RgnMdCloseSehRegion(Tuple *, tagREGION *);
void __fastcall RgnWalkRegionBoundaries(tagFUNC *, REGIONCALLBACK, REGIONCALLBACK, int, int, int);

// Finds where each __try region of a function begins and ends.
// @ 0x101b3d40 layout
void __fastcall RgnMdFindSEHBoundaries(tagFUNC *func)
{
    for (REGIONNODE *n = func->regions; n; n = n->next) {
        if (n->region->kind != 4)
            continue;
        n->region->location = 0;
    }
    tls_119e4 = 0;
    tls_119e0 = 0;
    RgnWalkRegionBoundaries(func, RgnMdOpenSehRegion, RgnMdCloseSehRegion, 1, (func->flags >> 19) & 1, 1);
    func->sehBoundary = tls_119e0;
}
