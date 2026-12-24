// build: ltcg
// Scalar deleting destructor of CC2 (utccom.obj).
#pragma warning(disable: 4483)
extern "C" __declspec(dllimport) void __cdecl __identifier("??3@YAXPAX@Z")(void *);
extern "C" __declspec(dllimport) void __cdecl free(void *);

struct CC2 {
    void *field_0;
    void *field_4;
    char field_8[8];
    ~CC2();
    // forwards to the imported operator delete, so ??_G calls the IAT entry
    __forceinline static void __cdecl operator delete(void *p) { __identifier("??3@YAXPAX@Z")(p); }
};

// Stand-in for ~CC2, whose real body and marker are in cc2_dtor.cpp. The link must see a destructor
// too large to inline, or it moves the call out of ??_G and drops the delete flag.
CC2::~CC2()
{
    free(field_0);
    free(field_4);
}

// @ 0x100f20b0 exact
void subq_100f20b0_probe(CC2 *p) { delete p; }
