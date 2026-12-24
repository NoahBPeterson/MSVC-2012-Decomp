// build: ltcg
// Associate a small array index with an equivalent reaching definition set.
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    tagSBV *head;
};
struct tagBLOCK;
struct IndexInfo {
    char pad_0[0x24];
    unsigned char index;
};
struct tagSYM {
    char pad_0[0x18];
    IndexInfo *info;
};
struct tagPASRDLIST {
    tagPASRDLIST *next;
    unsigned char index;
};

// The link gives the thread block of this file its start at 0x40.
struct ThreadState {
    char field_40[0xec78 - 0x40];
    tagPASRDLIST **indexDefs;           // 0xec78, by alias set
};
extern __declspec(thread) ThreadState tls_40;
int __fastcall GetUserVars(tagSYM *, tagBV *, tagSYM **, tagBV **, int *);
int __fastcall ItfSameValue(tagPASRDLIST *, tagBLOCK *, tagBV *, int);
tagPASRDLIST *__fastcall NewIndexDefsPair(unsigned, tagBV *, tagBLOCK *, tagPASRDLIST *, int);
void __fastcall SbvFree(tagBV *);

// SbvCount as it is in bitvect/count.cpp: the link sees that it changes nothing in memory.
static __forceinline unsigned CountHalf(unsigned x)
{
    unsigned y = (x >> 1) & 0x55555555;
    y += x & 0x55555555;
    x = (y >> 2) & 0x33333333;
    x += y & 0x33333333;
    y = (x >> 4) & 0x0f0f0f0f;
    y += x & 0x0f0f0f0f;
    x = (y >> 8) & 0x00ff00ff;
    x += y & 0x00ff00ff;
    return (x >> 16) + (x & 0xffff);
}

__declspec(noinline) unsigned long __fastcall SbvCount(tagBV *bv)
{
    unsigned long count = 0;
    for (tagSBV *node = bv->head; node; node = node->next) {
        unsigned __int64 bits = node->bits;
        count += CountHalf((unsigned)bits) + CountHalf((unsigned)(bits >> 32));
    }
    return count;
}

static __forceinline int GetIndexDefs(tagSYM *sym, tagBV *bv, tagBV **defs)
{
    tagSYM *user;
    return GetUserVars(sym, bv, &user, defs, 0);
}

// @ 0x10180d60 forced 0,1,14,3,4,5,6,9,10,12,13,7,8,2,11; frame align pad
void __fastcall ComputeArrayIndexValue(tagSYM *sym, unsigned pas, tagBV *bv, tagBLOCK *block)
{
    tagBV *defs = 0;
    if (GetIndexDefs(sym, bv, &defs) <= 0) {
        sym->info->index = 0;
        if (defs)
            SbvFree(defs);
        return;
    }
    unsigned char index = 1;
    int multiple = SbvCount(defs) > 1;
    tagPASRDLIST *entry = tls_40.indexDefs[pas];
    while (entry) {
        if (ItfSameValue(entry, block, defs, multiple))
            break;
        entry = entry->next;
        ++index;
    }
    if (entry) {
        index = entry->index;
        SbvFree(defs);
    } else if (index < 255) {
        tls_40.indexDefs[pas] = NewIndexDefsPair(index, defs, block, tls_40.indexDefs[pas], 0);
    } else {
        index = 0;
    }
    sym->info->index = index;
}
