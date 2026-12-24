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

extern __declspec(thread) char tls_8;
extern int DebugCallSiteInfo;

using DebugInfoClasses::DebugSSymbols;

static __forceinline unsigned char KindOf(Tuple *t)
{
    unsigned char kind = t->kind;
    __assume(t != 0);
    return kind;
}

// @ 0x101190a0 open 84% regalloc: fn kept in ebx instead of the argument slot, t->kind in al instead of bl, src->kind compared in memory; the winmd TLS access misses the add eax,8; the rare arms are not moved cold
void DebugSSymbols::db_funcwalk(tagFUNC *func)
{
    char *state = &tls_8;
    __assume(state != 0);
    if (*(int *)(state + 0x123ec) != 0 || DebugCallSiteInfo == 0)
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
                unsigned char kind = t->kind;
                if (kind == 0x11 && !Tuple::HasBranchLabel(t))
                    ty = t->field_40;
                else if (kind == 0xe)
                    ty = t->field_44;
                if (ty != 0)
                    db_callsiteinfo(fn, ty, off);
            }
            off += (unsigned char)t->field_24;
        }
    }
}
