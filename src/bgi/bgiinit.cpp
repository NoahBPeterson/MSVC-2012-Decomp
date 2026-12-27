// Sets up buffer-overrun coloring: off for managed code, otherwise empties the lists and makes the two initializer segments.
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
struct tagMOD { tagMOD *next; void *symtab; char field_8[0x390]; unsigned flags; };
struct _tag_NSYMLIST { unsigned count; void *head; void *tail; unsigned pool; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;
extern _tag_NSYMLIST g_103e7954;
extern _tag_NSYMLIST g_103e7964;
struct _tag_StringHashTable { unsigned buckets; void **table; };
extern _tag_StringHashTable g_103e7994;
extern char *g_103e7998;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7974;
extern AccessControlled<tagSYMBOL *, ValidateNoWorkerWrite> g_103e7978;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e798c;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7990;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e799c;
bool CompileTargetsClr();
char *getmem(unsigned, unsigned);
unsigned long newkey();
tagSYMBOL *newseg(const char *, char *, unsigned long, int, int);
// @ 0x101c4160 forced frame align pad
void BGIInit()
{
    if (CompileTargetsClr()) {
        BGIEnabled.value = 0;
        for (tagMOD *m = ModListHead.value; m; m = m->next) {
            tlsContext.moduleName = m->symtab;
            m->flags &= 0x87ffffff;
        }
        return;
    }
    g_103e7954.count = 0;
    g_103e7954.head = 0;
    g_103e7954.tail = 0;
    g_103e7954.pool = 4;
    g_103e7964.count = 0;
    g_103e7964.head = 0;
    g_103e7964.tail = 0;
    g_103e7964.pool = 4;
    g_103e7994.buckets = 0x4a3;
    g_103e7998 = getmem(4, 0x128c);
    unsigned long key = newkey();
    g_103e7974.value = newseg(".ids$x", "CONST", key, 4, 1);
    g_103e7974.value->field_47[4] = 0;
    g_103e7974.value->alignment = g_103e798c.value;
    key = newkey();
    g_103e7978.value = newseg(".fids$x", "CONST", key, 4, 1);
    g_103e7978.value->field_47[4] = 0;
    g_103e7978.value->alignment = g_103e7990.value;
    g_103e799c.value = 1;
}
