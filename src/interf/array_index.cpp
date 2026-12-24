// Associate a small array index with an equivalent reaching definition set.
struct tagBV;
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

extern __declspec(thread) tagPASRDLIST **tls_ec78;
int __fastcall GetUserVars(tagSYM *, tagBV *, tagSYM **, tagBV **, int *);
unsigned long __fastcall SbvCount(tagBV *);
int __fastcall ItfSameValue(tagPASRDLIST *, tagBLOCK *, tagBV *, int);
tagPASRDLIST *__fastcall NewIndexDefsPair(unsigned, tagBV *, tagBLOCK *, tagPASRDLIST *, int);
void __fastcall SbvFree(tagBV *);

static __forceinline int GetIndexDefs(tagSYM *sym, tagBV *bv, tagBV **defs)
{
    tagSYM *user;
    return GetUserVars(sym, bv, &user, defs, 0);
}

// @ 0x10180d60 open 86% regalloc: the original keeps the current definition set in edi and reloads it on the back edge
void __fastcall ComputeArrayIndexValue(tagSYM *sym, unsigned pas, tagBV *bv, tagBLOCK *block)
{
    tagBV *defs = 0;
    if (GetIndexDefs(sym, bv, &defs) <= 0) {
        sym->info->index = 0;
        if (defs)
            SbvFree(defs);
        return;
    }
    // The search rereads the definitions after unsuccessful probes.
    tagBV *current = defs;
    unsigned char index = 1;
    int multiple = SbvCount(current) > 1;
    tagPASRDLIST *entry = tls_ec78[pas];
    while (entry) {
        if (ItfSameValue(entry, block, current, multiple))
            break;
        entry = entry->next;
        ++index;
        current = defs;
    }
    if (entry) {
        index = entry->index;
        SbvFree(defs);
    } else if (index < 255) {
        tls_ec78[pas] = NewIndexDefsPair(index, current, block, tls_ec78[pas], 0);
    } else {
        index = 0;
    }
    sym->info->index = index;
}
