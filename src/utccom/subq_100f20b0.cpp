// build: ltcg
// @ 0x100f20b0 open 88% inline: `delete p` gives a 5-byte `call ??3@YAXPAX@Z` thunk where the original has the
// 6-byte `call dword ptr [imp_??3@YAXPAX@Z]`. The compiler predeclares operator delete, so it cannot be redeclared
// dllimport (C2375). An inlined forwarder through a pointer gives the 6-byte call, but then the link moves the ??1CC2
// call out into the callers and drops the flags argument (15 bytes), also with a caller that may not inline
// (inline_depth(0), try, __try). One more caller under `#pragma optimize("", off)` keeps the ??1CC2 call and `ret 4`,
// but also the test of the flags (32 bytes).
// Scalar deleting destructor of CC2 (utccom.obj).
struct CC2 {
    char field_0[16];
    ~CC2();
};

void subq_100f20b0_probe(CC2 *p) { delete p; }
