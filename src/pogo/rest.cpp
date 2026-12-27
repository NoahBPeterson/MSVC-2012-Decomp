// build: /GS
#include "fleet/pogo_s021.h"
#include <stdarg.h>
#include "context.h"

extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> Eentry_list;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoFilename;
extern AccessControlled<int, ValidateNoWorkerWrite> FPogoOverride;
extern AccessControlled<unsigned short *, ValidateNoWorkerWrite> PogoLogFilename;
void __fastcall PogoOpenDatabase(unsigned short *, unsigned short *);
char *__fastcall und_name_aux(tagSYMBOL *, int, int);
int __cdecl PogoPrint(int, const char *, ...);
int __cdecl PogoWriteLog(const char *, ...);
extern "C" __declspec(dllimport) int __cdecl _wfopen_s(_iobuf **, const wchar_t *, const wchar_t *);
extern "C" __declspec(dllimport) void __cdecl _wperror(const wchar_t *);
extern "C" __declspec(dllimport) int __cdecl _vsnprintf_s(char *, unsigned, unsigned, const char *, va_list);

// @ 0x10201500 exact
void __fastcall PogoAddBranchStatus(tagPOGOCALLSITE *site, unsigned a, unsigned b, POGOBRANCHTYPE type, POGOBRANCHSTATUS status, int flag)
{
    struct BranchStatusNode {
        BranchStatusNode *next;
        unsigned short a;
        char pad_6[2];
        POGOBRANCHTYPE type;
        POGOBRANCHSTATUS status;
        unsigned char b;
        char pad_11[3];
        int flag;
    };
    struct Callsite {
        char field_0[0x18];
        BranchStatusNode **table;
        char pad_1c[0x18];
        unsigned short buckets;
    };
    Callsite *callsite = (Callsite *)site;
    unsigned bucket = a % callsite->buckets;
    BranchStatusNode *node = (BranchStatusNode *)getmem(0, 0x18);
    node->b = (unsigned char)b;
    node->type = type;
    node->status = status;
    node->flag = flag;
    node->a = (unsigned short)a;
    node->next = callsite->table[bucket];
    callsite->table[bucket] = node;
}

// @ 0x102035a0 exact
void __fastcall PogoCreateFinalOrder(tagSYMLIST **out)
{
    struct FinalOrderNode {
        FinalOrderNode *next;
        tagSYMBOL *entry;
    };
    FinalOrderNode *head = 0;
    for (tagSYMBOL *e = Eentry_list.value; e; e = *(tagSYMBOL **)((char *)e + 0x80)) {
        if (!(*(unsigned char *)((char *)*(int *)((char *)e + 8) + 0x388) & 4)) {
            FinalOrderNode *node = (FinalOrderNode *)getmem(0x12, 8);
            node->next = head;
            node->entry = e;
            head = node;
            *(int *)((char *)*(int *)((char *)e + 0x58) + 0xfc) &= ~0xc;
        }
    }
    *out = (tagSYMLIST *)head;
}

// @ 0x102035f0 exact
void __fastcall PogoDatabaseInit(unsigned short *name)
{
    PogoOpenDatabase(PogoFilename.value, name);
    if (FPogoOverride.value == 0 && name) {
        PogoLogFile.value = 0;
        if (PogoLogFilename.value &&
            _wfopen_s(&PogoLogFile.value, (const wchar_t *)PogoLogFilename.value, L"a") != 0)
            _wperror((const wchar_t *)PogoLogFilename.value);
    }
}

// @ 0x102045a0 exact
void __fastcall PogoInlineWarn(tagFUNC *func, Tuple *t, char *name)
{
    tagSYMBOL *sym = Tuple::GetCallFeSym(t);
    PogoPrint(0x7f, "ERR:\tPogo wants to inline %s into ", und_name_aux(sym, 0, 1));
    PogoPrint(0x7f, "%s but can't: %s\n", und_name_aux((tagSYMBOL *)func->field_0, 0, 1), name);
}

// @ 0x10205d70 exact
int __cdecl PogoPrint(int level, const char *fmt, ...)
{
    char buffer[0x2080];
    va_list args;
    va_start(args, fmt);
    int result = _vsnprintf_s(buffer, 0x2080, -1, fmt, args);
    PogoWriteLog("%s", buffer);
    return result;
}

// @ 0x10207330 exact
void __fastcall PogoSetBranchProb(Tuple *t)
{
    char *probe = (char *)t->field_28;
    __int64 taken = *(__int64 *)(probe + 0x20);
    __int64 notTaken = *(__int64 *)(probe + 0x28);
    __int64 total = taken + notTaken;
    if (total == 0)
        *(__int64 *)(probe + 0x30) = 0;
    else
        *(__int64 *)(probe + 0x30) = (taken * 100000000) / total;
}

// Reached through the address of the thread's state, which the assumption keeps in a register of its own
// (docs/codegen.md, "Thread-local state").
static __forceinline decltype(tlsContext.profileMode) &State_1073c()
{
    CContext *state = &tlsContext;
    __assume(state != 0);
    return ((decltype (tlsContext.profileMode)&)state->profileMode);
}

// @ 0x10207890 exact
void __fastcall PogoTupInvertCBranch(Tuple *t)
{
    if (State_1073c() != 2)
        return;
    PogoProbeData *p = (PogoProbeData *)t->field_28;
    if (!p)
        return;
    __int64 a = *( __int64 *)((char *)p + 0x20);
    __int64 b = *( __int64 *)((char *)p + 0x28);
    *( __int64 *)((char *)p + 0x20) = b;
    *( __int64 *)((char *)p + 0x28) = a;
    *( __int64 *)((char *)p + 0x30) = 100000000 - *( __int64 *)((char *)p + 0x30);
}
