// build: ltcg
// DebugSSymbols::db_funcwalk: when call-site info is on, walks the first block's instruction stream and
// writes an S_CALLSITEINFO for every call with a signature type. Follows the 2005 source
// (MSVC-2005-Decomp/c2/dbg.c: DebugSSymbols_db_funcwalk) with the 2012 field/kind numbers.

struct tagSYMBOL;

class Tuple {
public:
    void *vtable;                  // 0x00
    Tuple *next;                   // 0x04
    int opcode;                    // 0x08
    unsigned char kind;            // 0x0c
    unsigned char flags;           // 0x0d
    char pad_e[0x16];
    int field_24;                  // 0x24
    int field_28;                  // 0x28
    int field_2c;                  // 0x2c
    Tuple *src;                    // 0x30
    Tuple *dst;                    // 0x34
    int field_38;                  // 0x38
    int field_3c;                  // 0x3c
    int field_40;                  // 0x40
    int field_44;                  // 0x44
    static int HasBranchLabel(Tuple *);
    static Tuple *FindNextLabelOrInstr(Tuple *);
};

struct tagFUNCBODY { char pad_0[0x1c]; Tuple *first; };
struct tagFUNC {
    tagSYMBOL *entry;              // 0x00
    char pad_4[4];
    tagFUNCBODY **body;            // 0x08
};

namespace DebugInfoClasses {
class DebugSSymbols {
    void db_callsiteinfo(tagSYMBOL *, unsigned long, int);
public:
    void db_funcwalk(tagFUNC *);
};
}

// The thread's state, laid out so that this file's own link gives the original's offsets.
struct DebugTls {
    char pad_0[0x123ec];
    int field_123ec;
};
struct ThreadState {
    char pad_0[8];
    DebugTls field_8;
};
__declspec(thread) ThreadState tls_0;

class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> DebugCallSiteInfo;


// The symbol a branch's target operand names.
#pragma pack(push, 1)
struct LABELSYM {
    char pad_0[0x34];
    unsigned char kind;            // 0x34
    char pad_35[2];
    int label;                     // 0x37
};
#pragma pack(pop)

// A stand-in with HasBranchLabel's meaning (src/tuple/navigation.cpp), written so that it uses edx as the original
// does: the whole-program build sees that it writes no memory,
// so the tuple's kind read before the call is still good after it.
__declspec(noinline) int Tuple::HasBranchLabel(Tuple *t)
{
    Tuple *src = t->src;
    LABELSYM *sym = (LABELSYM *)src->field_24;
    int found = src->kind == 4;
    if (found && (sym->kind != 3 || !sym->label))
        found = 0;
    return found;
}

using DebugInfoClasses::DebugSSymbols;

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// @ 0x101190a0 forced 0,2,3,4,5,7,8,9,15,16,17,13,14,1,18,10,11,12,19,20/6; frame align pad; counts entry=1000 bi@9.0=0:0:0 fill; speed off
void DebugSSymbols::db_funcwalk(tagFUNC *func)
{
    DebugTls *state = &tls_0.field_8;
    __assume(state != 0);
    if (state->field_123ec != 0 || DebugCallSiteInfo.value == 0)
        return;
    tagSYMBOL *fn = func->entry;
    int off = 0;
    for (Tuple *t = (*func->body)->first; t; t = t->next) {
        if (t->opcode == 0x59f) {
            fn = (tagSYMBOL *)Tuple::FindNextLabelOrInstr(t)->field_2c;
            off = 0;
        }
        if (t->flags & 1) {
            if (t->src != 0 && KindOf(t->src) != 4) {
                unsigned long ty = 0;
                if (t->kind == 0x11 && !Tuple::HasBranchLabel(t))
                    ty = t->field_40;
                else if (t->kind == 0xe)
                    ty = t->field_44;
                if (ty != 0)
                    db_callsiteinfo(fn, ty, off);
            }
            off += (unsigned char)t->field_24;
        }
    }
}
