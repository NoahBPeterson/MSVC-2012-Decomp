// build: ltcg
// GenMemResourceNameToTmp: formats the name of a memory resource into the emitter's temp buffer.
#include <stdarg.h>

struct SymType {
    char pad_0[0x20];
    unsigned flags;       // 0x20
};

struct SymInfo {
    char pad_0[4];
    SymType *type;        // 0x4
};

struct tagSYM {
    char pad_0[0xc];
    SymInfo *info;        // 0xc
    char pad_10[0x10];
    unsigned bv;          // 0x20
    char pad_24[0x2c];
    unsigned char flags;  // 0x50
};

struct ptrInfo {
    int field_0;          // 0x0
    int field_4;          // 0x4
    int mode;             // 0x8
    char pad_c[0x14];
    tagSYM *sym;          // 0x20
};

struct CompileState {
    char pad_0[0x20];
    int field_20;         // 0x20
};

extern char g_10021ea8[];
extern char g_100221d8[];
extern char g_100221e8[];
extern char g_100221b8[];
extern char g_100221c8[];
extern char g_1002a890[];
extern char g_1001d694[];

extern "C" CompileState *__fastcall sub_102342d0();
// Stand-in with the original's body (0x102348a0): the whole-program link needs it to know ecx survives the call.
extern "C" __declspec(noinline) int __fastcall sub_102348a0(tagSYM *sym)
{
    SymType *t = sym->info->type;
    return t ? (t->flags & 0x10000000) : 0;
}

class DPCCodeEmitter {
public:
    char pad_0[0xd8];
    unsigned field_d8;
    char pad_dc[0x10];
    int field_ec;
    int field_f0;
protected:
    void __cdecl SprintfToTmpBuffer(const char *fmt, ...);
    static int __fastcall UseArray(tagSYM *);
    int GenMemResourceNameToTmp(unsigned int a, const ptrInfo &pi);
};

// @ 0x10231410 open 84% frame: only the unused 4-byte stack slot (push ecx / pop ecx) is missing; the rest is identical (needs frame:align=pad)
int DPCCodeEmitter::GenMemResourceNameToTmp(unsigned int a, const ptrInfo &pi)
{
    int result = 0;
    field_ec = 0;
    field_f0 = 0;
    if (a <= field_d8) {
        if (pi.field_0 != 0) {
            if (sub_102342d0()->field_20 != 0) {
                SprintfToTmpBuffer(g_1002a890, g_10021ea8, a - 1);
            } else {
                SprintfToTmpBuffer(g_1002a890, pi.field_4 ? g_100221d8 : g_100221e8, pi.mode);
            }
            result = 1;
            field_f0 = result;
        } else {
            SprintfToTmpBuffer(g_1002a890, pi.field_4 ? g_100221b8 : g_100221c8, pi.mode);
        }
    } else {
        tagSYM *sym = pi.sym;
        SprintfToTmpBuffer(g_1002a890, g_1001d694, sym->bv);
        if (!sub_102348a0(sym) && (sym->flags & 5))
            field_ec = 1;
        result = UseArray(sym);
    }
    return result;
}
