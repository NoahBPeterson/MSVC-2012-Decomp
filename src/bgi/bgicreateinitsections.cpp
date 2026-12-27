// Creates the initializer sections for the globals and functions that buffer-overrun coloring changed.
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
struct tagMOD;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e799c;
extern _tag_NSYMLIST g_103e7964;
void AnalyzeModuleEmitLists(_tag_NSYMLIST *);
void CreateGlobalInitializers(_tag_NSYMLIST *);
void CreateFunctionInitializers(_tag_NSYMLIST *);
// @ 0x101c4050 forced frame align on
void BGICreateInitSections()
{
    if (g_103e799c.value) {
        tagMOD *saved = tlsContext.module;
        _tag_NSYMLIST globals = { 0, 0, 0, 4 };
        AnalyzeModuleEmitLists(&globals);
        tlsContext.module = ModListHead.value;
        CreateGlobalInitializers(&globals);
        CreateFunctionInitializers(&g_103e7964);
        g_103e7964.count = 0;
        g_103e7964.head = 0;
        g_103e7964.tail = 0;
        g_103e7964.pool = 4;
        tlsContext.module = saved;
    }
}
