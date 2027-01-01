// Writing the partially inlined functions for a data set.
#include "callgraph.h"
extern "C" {
    __declspec(dllimport) unsigned __stdcall PogoDbLookupId(const void *key, unsigned flags, unsigned hint);
    __declspec(dllimport) void __stdcall PogoDbWritePartialInlineesStart(unsigned id, unsigned count);
    __declspec(dllimport) void __stdcall PogoDbWritePartialInlineeEntry(unsigned id, unsigned entry);
    __declspec(dllimport) void __stdcall PogoDbWritePartialInlineesEnd();
}

struct tagBV;
struct tagSBVNEXTPOS {
    unsigned char field_0[0xc];
};
unsigned long __fastcall SbvNextEx(tagBV *bv, tagSBVNEXTPOS *pos);

struct tagPOGODATASET {
    char field_0[8];
    unsigned field_8;
    char field_c[0x40 - 0xc];
    tagBV *bv;
    char field_44[0x4c - 0x44];
    unsigned *entries;
};


// @ 0x1021ac90 exact
void __fastcall PogoPrepWritePartialInlinee(tagCALLGRAPHNODE *node, tagPOGODATASET *ds)
{
    void *field4 = node->symbol;
    void *mod = *(void **)((char *)field4 + 8);
    void *name = *(void **)((char *)mod + 0x2f0);
    tagSBVNEXTPOS state;
    unsigned id = PogoDbLookupId(*(void **)((char *)field4 + 4), 0xfffff, *(unsigned *)name);
    PogoDbWritePartialInlineesStart(id, ds->field_8);
    unsigned long idx = SbvNextEx(ds->bv, &state);
    if (idx != (unsigned long)-1) {
        unsigned i = 0;
        do {
            PogoDbWritePartialInlineeEntry(idx, ds->entries[i++]);
            idx = SbvNextEx(0, &state);
        } while (idx != (unsigned long)-1);
    }
    PogoDbWritePartialInlineesEnd();
}
