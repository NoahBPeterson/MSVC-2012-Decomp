// The layout of basic blocks in the PGO-instrumented compiler (layout.obj).
#pragma once
#include "access.h"

struct tagCALLGRAPHNODE;
struct tagLOGNODE;
struct tagLOGGRAPH;
struct tagFUNC;
struct tagSYMBOL;
struct tagPOGODATASET;
struct tagGRAPH;
struct tagGRAPHNODE;
struct tagGRAPHEDGE;

tagGRAPHNODE *GrAddNode(tagGRAPH *g);
tagGRAPHEDGE *GrAddEdge(tagGRAPH *g, tagGRAPHNODE *a, tagGRAPHNODE *b);
tagGRAPHEDGE *GrFindEdge(tagGRAPHNODE *a, tagGRAPHNODE *b);

struct tagLOGEDGE {
    int field_0;
    int field_4;
    tagLOGNODE *from;                               // +8
    tagLOGNODE *to;                                 // +0xc
    __int64 weight;                                 // +0x10
};

struct tagLOGNODE {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    tagCALLGRAPHNODE *sym;                          // +0x1c
    tagLOGNODE *field_20;
    tagLOGNODE *component;                          // +0x24
    tagLOGNODE *field_28;
    int field_2c;
    __int64 weight;                                 // +0x30
    int field_38;                                   // +0x38
    int field_3c;                                   // +0x3c
};

struct tagLOGGRAPH {
    tagLOGEDGE *head;                               // +0
    tagLOGEDGE *tail;                               // +4
    int field_8;
    int field_c;
    int edge_pool;                                  // +0x10
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int edge_count;                                 // +0x28
    int field_2c;
    int field_30;
    tagLOGNODE *first_node;                         // +0x34
    int node_count;                                 // +0x38
};

struct tagINVCOUNTS {
    unsigned field_0;
    volatile int field_4;
    int field_8[0x16];                              // up to 0x60
    int field_60;
    int field_64;
};

#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *field_0;
    tagCALLGRAPHNODE *field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    tagLOGNODE *field_24;
    char pad_28[0x9e - 0x28];
    tagINVCOUNTS *counts;                           // +0x9e
    char pad_a2[0xbf - 0xa2];
    int field_bf;
};
#pragma pack(pop)
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;                // CGnodes

extern AccessControlled<tagLOGGRAPH *, ValidateNoWorkerWrite> LogGraph;                     // LogGraph

tagLOGGRAPH *LayoutCreateGraph();
int __cdecl LayoutEdgeCompare(const void *, const void *);
int __cdecl LayoutNodeCompare(const void *, const void *);
tagLOGEDGE *LogMakeEdge(tagLOGNODE *, tagLOGNODE *, __int64);
void LogAddComponentEdge(tagLOGNODE *, tagLOGNODE *, __int64);
void LogSubComponentEdge(tagLOGNODE *, tagLOGNODE *, __int64);
tagLOGNODE *LogGetComponent(tagCALLGRAPHNODE *);

#pragma pack(push, 1)
struct tagLAYOUTINV {
    char pad_0[0x68];
    int field_68;                                   // +0x68
};
struct tagFUNC {
    char pad_0[0x9e];
    tagLAYOUTINV *inv;                              // +0x9e
    char pad_a2[0xfe - 0xa2];
    unsigned char field_fe;                         // +0xfe
};
struct tagSYMBOL {
    char pad_0[0x58];
    tagFUNC *fn;                                    // +0x58
};
#pragma pack(pop)

void LayoutAddEdge(tagSYMBOL *from, tagSYMBOL *to, __int64 weight, int unused);
void LayoutCombineSegment(tagLOGNODE *a, tagLOGNODE *b);
__declspec(noreturn) void __fastcall assert(const char *, int);
void LayoutFormSegments(tagLOGEDGE ** const, int, int, __int64);
void LayoutSetPogoLiveData(tagFUNC *);
void LayoutInline(tagSYMBOL *, tagSYMBOL *, tagPOGODATASET *, __int64);
int LayoutThreadLayoutNodes(tagCALLGRAPHNODE **);
extern int PogoDataLayout;
extern int NoCodeGenPass;
tagSYMBOL *PogoGetVCallSymbol(int);

struct tagSYMTAB;
struct tagMOD;
tagSYMBOL *symlook(unsigned __int64, tagMOD *);
bool SSMarkIsPogoLive(tagSYMBOL *);
void LayoutSetLiveInitData(tagSYMBOL *);
struct tagSRGLINK {
    int field_0;
    tagSRGLINK *next;                                 // +4
    int field_8;                                      // +8
};
struct tagINVOC {
    char pad_0[0x37];
    tagSRGLINK *srg;                                  // +0x37
};
