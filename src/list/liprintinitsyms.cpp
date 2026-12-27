// Prints the initial values of the symbols in a list, each in the module it belongs to.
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
struct tagMOD {
    char field_0[0x394];
    unsigned char flags;
};
struct tagListFuncTable {
    void *field_0[4];
    void (*printInit)(initil *);
};
tagSYMBOL *LiPrintSegEnd(tagSYMBOL *);

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> g_103e7f64;
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
// @ 0x100f43f0 forced 0,11,1/2,3,4,5,6,7,8,9,10
void LiPrintInitSyms(tagSYMLIST *list)
{
    tagMOD *saved = tlsContext.module;
    if (g_103e7f64.value) {
        tlsContext.sourceLine = 0;
        for (; list; list = list->next) {
            tlsContext.module = list->sym->mod;
            if (!Ltcg.value || (tlsContext.module->flags & 1))
                tlsContext.tls_98a4->printInit(list->sym->init);
        }
        if (tlsContext.module && (tlsContext.module->flags & 1))
            tlsContext.segment = LiPrintSegEnd(tlsContext.segment);
        tlsContext.module = saved;
    }
}
