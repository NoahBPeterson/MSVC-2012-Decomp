// Declarations shared by the pogoprepass functions. Calls to other c2 functions use a name with their
// address, which is how the comparison tool knows which function is meant. Parameters are void * so
// that a reconstructed caller need not guess the other function's private types.
#pragma once

typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned int DWORD;
typedef __int64 LONGLONG;
typedef unsigned __int64 ULONGLONG;

#pragma pack(push, 1)

struct tagFLOWGRAPH;
struct tagFUNC;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
struct tagBV;
struct tagARC;
struct Tuple;

struct tagPgoHandle {
    char gap[0xa];
    WORD field_a;
    char gap2[2];
    WORD field_e;
};

struct tagCALLGRAPHNODE {
    char gap[4];
    void *sym;
    char gap2[0x96];
    tagPgoHandle *pgo;
};

struct tagPOGODATASET {
    char gap[0x10];
    DWORD field_14;
    DWORD field_10;
    char gap2[0x18];
    DWORD field_30;
    char gap3[4];
    DWORD field_38;
};

// Thread variables, each anchored at its offset in the thread block.
extern __declspec(thread) DWORD tls_dd24;
struct tagTlsInfo {
    char gap[0x18];
    void *ptr_18;
    char gap2[8];
    WORD field_24;
    WORD field_26;
    WORD field_28;
    WORD field_2a;
    char gap3[8];
    WORD field_34;
    WORD field_36;
};
extern __declspec(thread) tagTlsInfo *tls_107c0;
extern __declspec(thread) void *tls_10814;
extern __declspec(thread) DWORD tls_10868;
extern __declspec(thread) LONGLONG *tls_10874;
extern __declspec(thread) DWORD tls_108b4;
extern __declspec(thread) DWORD tls_1081c;

// Imported functions: the decorated stdcall name is what the import table holds.
extern "C" {
__declspec(dllimport) void __stdcall PogoDbCloseFunction(void);
__declspec(dllimport) void __stdcall PogoDbOpenFunction(void *);
__declspec(dllimport) void *__stdcall PogoDbReadFunction(void *);
__declspec(dllimport) void *__stdcall PogoDbReadDataSet(void *);
__declspec(dllimport) void *__stdcall PogoDbReadFlowGraph(void *);
__declspec(dllimport) int __stdcall PogoDbReadFlowGraphInfo(void);
__declspec(dllimport) void __stdcall PogoDbStreamReplace(int, void *, int);
__declspec(dllimport) DWORD __stdcall PogoDbStreamQueryCb(int, void *);
__declspec(dllimport) void __stdcall PogoDbStreamTruncate(int, void *);
__declspec(dllimport) void __stdcall PogoDbStreamAppend(int, void *, int);
__declspec(dllimport) void __stdcall PogoDbModifiedFunctionData(void);
__declspec(dllimport) void __stdcall PogoDbModifiedDataSets(void);
__declspec(dllimport) void __cdecl free(void *);
__declspec(dllimport) void __cdecl qsort(void *, int, int, int (*)(const void *, const void *));
__declspec(dllimport) void __cdecl memset(void *, int, int);
}

// Other functions of c2, named by address.
extern "C" {
int sub_1010b900(void *, void *, int);
void sub_1020d6d0(void *, void *);
int sub_10219640(void *, void *);
int sub_102043e0(int, LONGLONG *);
int sub_10219600(void *);
void sub_10217eb0(void *);
void *sub_10219fe0(void *, int *);
void *sub_101200c0(int);
void *sub_10204cc0(void *);
void sub_102072f0(void *, int, LONGLONG);
int sub_10204b40(int);
int sub_10204390(void *, int, LONGLONG *);
void sub_102073c0(void *, int, LONGLONG);
void *sub_10216f10(unsigned int);
LONGLONG sub_10255960(int, int, LONGLONG);
int sub_101c9c40(void *, void *, int, int, int, int);
int sub_101c9f50(int, int, int, int, int, int, int);
int sub_100bc330(void *, void *, int, int, int);
void *sub_100600f0(void *, void *, void *, int *);
int sub_101f980(void *, void *, int, int);
int sub_10109450(void *, void *, int, void *);
void *sub_100e16d0(void *, void *);
void *sub_10070c50(int, int);
void sub_10070ba0(void *, unsigned int);
int sub_101c0580(const char *);
void sub_10219190(void *, void *);
void sub_10212cf0(void *, void *, LONGLONG, int);
void sub_10212090(void *, void *, LONGLONG);
void *sub_102023a0(void *, void *, LONGLONG, int, int);
char *sub_10128440(int, int);
void sub_10217560(void *, int);
void *sub_10201590(int, int);
void *sub_101ae3e0(int);
void *sub_100458b0(void *, void *, void *);
void *sub_10106550(void *, void *, void *);
void *sub_101ad460(void *, int);
int sub_10218f70(void *, void *, void *, void *);
void *sub_102096c0(unsigned int);
void *sub_10218260(void *, void *);
void sub_10217970(void);
void *sub_10219be0(void);
void sub_1021a0f0(void *, void *);
void sub_1004f570(void *, int);
int sub_10050e20(void *);
void *sub_10126710(int, int);
int sub_10050d70(void *);
void sub_1004f5a0(void *, int);
int sub_10050e40(void *);
void *sub_100646e0(void *, unsigned char);
int sub_10095c30(void *, void *);
void sub_10201dc0(void *);
void sub_10217a30(void *);
void sub_100839d0(void *);
void sub_100834d0(void *);
void *sub_102179b0(void *, unsigned int);
void sub_10218290(void *, void *);
void sub_10217d80(void *, void *, void *);
int sub_100951b0(void *);
int sub_10210700(void *, void *);
void sub_101d7150(void *);
void sub_10083950(void *);
void sub_10083240(void *);
void sub_1017f890(void *, int);
void sub_10211df0(void *);
void sub_1017df80(void *, void *, void *);
void *sub_10106a40(void *, void *);
void sub_1021a0c0(void *, LONGLONG);
void sub_1020d7c0(void *, void *, void *, int);
void sub_10217d30(void *);
void *sub_10218f50(void *, unsigned int);
void sub_10218300(void *, unsigned int, unsigned int);
void sub_1021ac30(void *, void *);
void sub_1021ac90(void *, void *);
LONGLONG sub_ftol2(void);
}

// Globals named by their address.
extern int g_103fa244, g_103fa254, g_103fa258, g_103fa25c, g_103fa260, g_103fa27c, g_103fa284;
extern int g_10304058;
extern char g_1003ce50;
extern const double g_100421b0;

#pragma pack(pop)
