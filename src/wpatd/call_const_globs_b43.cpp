// build: ltcg
// The collection of a call's constant globals (wpatd.obj).
#include "tuple.h"
#include "real_constant.h"

// The constant propagated for an SSA value: its kind, then the value (an
// integer, or for the other kinds a real constant).
struct tagWPACONSTINFO {
    unsigned char kind;             // +0x00
    char field_1[7];
    union {
        __int64 value;              // +0x08
        s_realt *real;
    };
};

// The symbol of one call operand that carries a propagatable constant.
struct tagCONSTGLOBINFO {
    tagSYMBOL *symbol;              // +0x00
    void *field_4;                  // +0x04
    tagWPACONSTINFO info;           // +0x08
};

struct tagCALLGRAPHNODE {
    char field_0[0x2c];
    tagCONSTGLOBINFO *entries;      // +0x2c: one per constant call operand, 0-terminated
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // +0x20
    char field_24[0x10];
    unsigned char kind;             // +0x34
    char field_35[6];
    unsigned attributes;            // +0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *node;         // +0x58
};
#pragma pack(pop)

struct tagSYM {
    int field_0;                    // +0x00
    tagSYMBOL *symbol;              // +0x04
    int field_8;                    // +0x08
    tagSYM *base;                   // +0x0c
    int field_10;                   // +0x10
    int field_14;                   // +0x14
    Tuple *definition;              // +0x18
};

struct tagREGION {
    int field_0;                    // +0x00
    int field_4;                    // +0x04
};

class ValidateNoWorkerWrite;
template<class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<tagWPACONSTINFO *, ValidateNoWorkerWrite> g_103f985c;

char *__fastcall getmem(unsigned pool, unsigned size);
tagCONSTGLOBINFO *__fastcall WpaEntryConstGlobInfo(tagSYMBOL *symbol);
int __fastcall WpaFindSSAGlobArgInCall(Tuple *call, tagSYMBOL *symbol, unsigned *number);
int __fastcall WpaLeafIsSSAGlobArg(Tuple *leaf, unsigned *number);
int __fastcall WpaEqualConstInfo(tagWPACONSTINFO *a, tagWPACONSTINFO *b);

// The real bodies: the caller relies on the registers they leave alone.
__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *symbol)
{
    if (!symbol || symbol->kind != 4 || !(symbol->attributes & 0x8000))
        return 0;
    return !(symbol->flags & 0x2400);
}

__declspec(noinline) int WpaSSAIsConstValidForGlobProp(unsigned number)
{
    unsigned char kind = g_103f985c.value[number].kind;
    if (kind != 0 && kind <= 4)
        return 1;
    return 0;
}

// @ 0x101078a0 forced 0,1,2,15,32,3,4,6,7,8,9,13,14~,16,17,18,21,22,23,24,25,31,26,27,28,30,19,20,10,11,12,29/5; frame align pad; slot _call$1 -12; slot _result$1 -12; slot _flag$1 -16; slot _leaf$1 -16; cse L16#1 off
void __fastcall WpaCollectCallConstGlobInfo(Tuple *call, tagSYMBOL *symbol)
{
    if (!symbol || !Ltcg.value)
        return;
    if (!WpaEntryMightBeTrackable(symbol))
        return;
    tagCALLGRAPHNODE *node = symbol->node;
    int flag = 0;
    if (call->region && call->region->field_4 == 6)
        flag = 1;
    unsigned number;
    tagCONSTGLOBINFO *info = WpaEntryConstGlobInfo(symbol);
    if (info) {
        for (unsigned char i = 0; info[i].symbol; i++) {
            if (WpaFindSSAGlobArgInCall(call, info[i].symbol, &number)) {
                if (!flag && (info[i].info.kind == 0 ||
                              WpaEqualConstInfo(&info[i].info, &g_103f985c.value[number])))
                    continue;
            }
            info[i].info.kind = 0;
        }
        return;
    }
    unsigned char count = 0;
    if (!flag) {
        for (Tuple *leaf = call->src->next; leaf; leaf = leaf->next)
            if (WpaLeafIsSSAGlobArg(leaf, &number) && WpaSSAIsConstValidForGlobProp(number))
                count++;
    }
    tagCONSTGLOBINFO *result =
        (tagCONSTGLOBINFO *)getmem(0x12, (count + 1) * sizeof(tagCONSTGLOBINFO));
    node->entries = result;
    if (count == 0)
        return;
    Tuple *leaf = call->src->next;
    for (unsigned char j = 0; leaf && j < count; leaf = leaf->next) {
        if (WpaLeafIsSSAGlobArg(leaf, &number)) {
            unsigned value = number;
            if (WpaSSAIsConstValidForGlobProp(value)) {
                result[j].symbol = leaf->sym->symbol;
                result[j].info = g_103f985c.value[value];
                j++;
            }
        }
    }
}
