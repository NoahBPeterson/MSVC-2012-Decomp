// Weak entry instantiation: look a symbol's weak entry up again, mark it as
// used and, when it still needs instantiating, tell the code generator.
// build: ltcg
#include <intrin.h>

struct tagMOD;

// Offsets read off the disassembly; the fields live at byte offsets that do
// not follow natural alignment, so pack the struct.
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[8];
    unsigned long field_8;                 // 0x08: the name to look up
    char field_c[0x28];
    unsigned char kind;                    // 0x34: 4 = function
    char field_35;
    long usageFlags;                       // 0x36: bit 0 = was used
    char field_3a;
    union {
        long field_3b;                     // 0x3b: bit 0x8000 = needs instantiating
        struct {
            unsigned short field_3b_low;   // 0x3b
            unsigned short field_3d;       // 0x3d: bit 0 = weak entry
        };
    };
    char field_3f[0x1d];
    tagMOD *field_5c;                      // 0x5c: the module the name is looked up in
};
#pragma pack(pop)

tagSYMBOL *symlook(unsigned long name, tagMOD *mod);
void CgMarkInstantiateAndPropagate(tagSYMBOL *sym, int);

// Body of the p2symtab-accessors accessor. noinline keeps it a call here (the
// real body is 15 bytes; with only this one caller in the link the prepass
// would inline it, which the original build did not do). The whole-program
// link learns from the body that the call keeps ecx.
__declspec(noinline) unsigned long SSMarkWasUsed(tagSYMBOL *sym)
{
    return !_interlockedbittestandset(&sym->usageFlags, 0);
}

class SymbolEmission {
public:
    static void InstantiateWeakEntry(tagSYMBOL *sym);
};

// @ 0x100f1760 open 57% frame: the original keeps a frame with a 4-byte slot it never uses (push ecx), so its
// last call stays a call; this build has no frame and tail-jumps. It also folds the weak-entry test to a byte
// test where the original reads the word
void SymbolEmission::InstantiateWeakEntry(tagSYMBOL *sym)
{
    if (sym->kind == 4 && (sym->field_3d & 1)) {
        tagSYMBOL *found = symlook(sym->field_8, sym->field_5c);
        SSMarkWasUsed(found);
        if (found->field_3b & 0x8000)
            CgMarkInstantiateAndPropagate(found, 0);
    }
}
