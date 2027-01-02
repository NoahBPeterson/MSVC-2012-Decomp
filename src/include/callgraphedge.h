// An edge of the call graph: from a function to one that it calls.
#pragma once

struct tagCALLGRAPHCALLSITE;
struct tagCALLGRAPHNODE;

// 0x15 bytes: MscListNew<tagCALLGRAPHEDGE> allocates and clears that many.
#pragma pack(push, 1)
struct tagCALLGRAPHEDGE {
    tagCALLGRAPHEDGE *nextCallee;          // 0x0: the caller's next edge
    tagCALLGRAPHEDGE *nextCaller;          // 0x4: the next edge to the same function
    tagCALLGRAPHNODE *caller;              // 0x8
    tagCALLGRAPHNODE *callee;              // 0xc
    tagCALLGRAPHCALLSITE *sites;           // 0x10
    unsigned char flags;                   // 0x14
};
#pragma pack(pop)
