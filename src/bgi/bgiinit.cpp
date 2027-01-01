// Sets up buffer-overrun coloring: off for managed code, otherwise empties the lists and makes the two initializer segments.
#include "module.h"
#include "context.h"
#include "fesymbol.h"
struct initil;
struct _tag_NSYMLIST { unsigned count; void *head; void *tail; unsigned pool; };
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagMOD *, ValidateNoWorkerWrite> ModListHead;
extern AccessControlled<int, ValidateNoWorkerWrite> BGIEnabled;
extern _tag_NSYMLIST g_103e7954;
extern _tag_NSYMLIST g_103e7964;
struct _tag_StringHashTable { unsigned size; char *buckets; };
extern _tag_StringHashTable g_103e7994;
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
            m->flags_398 &= 0x87ffffff;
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
    g_103e7994.size = 0x4a3;
    g_103e7994.buckets = getmem(4, 0x4a3 * sizeof(char *));
    unsigned long key = newkey();
    g_103e7974.value = newseg(".ids$x", "CONST", key, 4, 1);
    g_103e7974.value->field_4b = 0;
    g_103e7974.value->alignment = g_103e798c.value;
    key = newkey();
    g_103e7978.value = newseg(".fids$x", "CONST", key, 4, 1);
    g_103e7978.value->field_4b = 0;
    g_103e7978.value->alignment = g_103e7990.value;
    g_103e799c.value = 1;
}
