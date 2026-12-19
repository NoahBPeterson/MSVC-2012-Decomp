// Writing the list of inlined functions for a call-graph node.
extern "C" {
    __declspec(dllimport) unsigned __stdcall PogoDbLookupId(void *key, unsigned flags, unsigned hint);
    __declspec(dllimport) void __stdcall PogoDbWriteLinearFlowInlineesStart(unsigned id, unsigned count);
    __declspec(dllimport) void __stdcall PogoDbWriteLinearFlowInlinee(unsigned id);
    __declspec(dllimport) void __stdcall PogoDbWriteLinearFlowInlineesEnd();
}

struct tagPOGODATASET {
    char field_0[8];
    unsigned field_8;
    char field_10[0x30];
    unsigned short *inlinees;
};

struct tagCALLGRAPHNODE {
    char field_0[4];
    void *field_4;
};

// @ 0x1021ac30 exact
void __fastcall PogoPrepWriteLinearFlowInlinees(tagCALLGRAPHNODE *node, tagPOGODATASET *ds)
{
    if (!ds->inlinees || !*ds->inlinees)
        return;
    void *nodeInfo = node->field_4;
    void *mod = *(void **)((char *)nodeInfo + 8);
    void *name = *(void **)((char *)mod + 0x2f0);
    unsigned id = PogoDbLookupId(*(void **)((char *)nodeInfo + 4), 0xfffff, *(unsigned *)name);
    PogoDbWriteLinearFlowInlineesStart(id, ds->field_8);
    unsigned short *p = ds->inlinees;
    unsigned short cur = *p;
    while (cur) {
        PogoDbWriteLinearFlowInlinee(cur);
        cur = *++p;
    }
    PogoDbWriteLinearFlowInlineesEnd();
}
