// A call, as an edge of the call graph lists it.
#pragma once

struct tagINLSAVINGS;

// 0xe bytes: MscListNew<tagCALLGRAPHCALLSITE> allocates and clears that many.
#pragma pack(push, 1)
struct tagCALLGRAPHCALLSITE {
    tagCALLGRAPHCALLSITE *next;            // 0x0
    tagINLSAVINGS *savings;                // 0x4
    unsigned path;                         // 0x8: the number of the call in the profile
    unsigned short number;                 // 0xc
};
#pragma pack(pop)
