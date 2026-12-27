// Analyzes the emitted globals of every module for buffer-overrun coloring.
#include "context.h"
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
struct _tag_NSYMLIST {
    unsigned count;
    tagSYMLIST *head;
    tagSYMLIST *tail;
    unsigned pool;
};
struct tagMOD {
    tagMOD *next;
    void *symtab;
    int field_8[4];
    tagSYMLIST *emitted;
};
struct ModState { tagMOD *module; void *symtab; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
void AnalyzeEmittedSymbol(tagSYMBOL *, _tag_NSYMLIST *);
// @ 0x101c3e70 forced frame align pad
void AnalyzeModuleEmitLists(_tag_NSYMLIST *list)
{
    tagMOD *saved = ((ModState &)tlsContext.module).module;
    for (((ModState &)tlsContext.module).module = ModListHead.value; ((ModState &)tlsContext.module).module; ((ModState &)tlsContext.module).module = ((ModState &)tlsContext.module).module->next) {
        ((ModState &)tlsContext.module).symtab = ((ModState &)tlsContext.module).module->symtab;
        for (tagSYMLIST *l = ((ModState &)tlsContext.module).module->emitted; l; l = l->next)
            AnalyzeEmittedSymbol(l->sym, list);
    }
    ((ModState &)tlsContext.module).module = saved;
}
