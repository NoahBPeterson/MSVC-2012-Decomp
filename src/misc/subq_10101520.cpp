// build: /GS /EHs-c- /D_HAS_EXCEPTIONS=0 /Oy
// MscSetDeadParamMap: finds the parameters nobody has to pass, clears their bits in the function's map of live ones and
// gives each a user variable of its own (misc.obj).
#include "pool.h"
#include <string>

struct tagSYM;
struct tagCONSTPARAMINFO;
enum tagMEMPOOL { POOL_0 };
class TupleType {
public:
    unsigned bits;
};
class Tuple {
public:
    void *vtable;                       // 0x00
    Tuple *next;                        // 0x04
    int opcode;                         // 0x08
    unsigned char kind;                 // 0x0c
    unsigned char flags;
    unsigned short field_e;
    TupleType type;                     // 0x10
    int field_14;                       // 0x14
    Tuple *prev;                        // 0x18
    void *block;                        // 0x1c
    int line;                           // 0x20
    tagSYM *sym;                        // 0x24
    int field_28;                       // 0x28
    Tuple *parameters;                  // 0x2c
    static Tuple *FindNext(Tuple *t, unsigned char kind);
};
struct tagSYMBOL {
    int field_0;
    char *name;                         // 0x04
    char field_8[0x18];
    unsigned flags;                     // 0x20: without 0x100 the parameter counts as dead
    char field_24[0x1b];
    unsigned char field_3f;             // 0x3f
};
struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;                  // 0x04
    unsigned char kind;                 // 0x08
    char field_9[3];
    tagSYM *base;                       // 0x0c
    tagSYM *next;                       // 0x10
};

class BottomUpInformation {
    char field_0[0x2c];
    unsigned deadParamMap;              // 0x2c
    bool CanWriteRealValue();
public:
    unsigned get_deadParamMap();
    void set_deadParamMap(unsigned map)
    {
        if (CanWriteRealValue())
            deadParamMap = map;
    }
};
struct CallGraphNode {
    char field_0[0x50];
    BottomUpInformation info;           // 0x50
};
struct Entry {
    char field_0[0x58];
    CallGraphNode *node;                // 0x58
    char field_5c[0x31];
    unsigned char flags;                // 0x8d
};
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;                       // 0x1c
};
struct Graph {
    tagBLOCK *first;
};
struct tagFUNC {
    Entry *entry;                       // 0x00
    tagSYMBOL *returnSymbol;            // 0x04
    Graph *graph;                       // 0x08
};

int WpaCodeGenParamIsConst(tagFUNC *, tagSYMBOL *, tagCONSTPARAMINFO **);
tagSYMBOL *dupsym(tagSYMBOL *, tagMEMPOOL);
unsigned long newkey();
unsigned long SSSetKey(tagSYMBOL *, unsigned long);
void SSSetBESym(tagSYMBOL *, tagSYM *);
tagSYMBOL *symadd(tagSYMBOL *, int);
char *pstrdup(const char *, tagMEMPOOL);
tagSYM *SymMakeUserVar(tagSYMBOL *);
void ItfAddPasForTmpVar(tagSYM *);
extern const char g_100186c8[];

typedef std::basic_string<char, std::char_traits<char>, UTCPoolAllocator<8, char> > PoolString;

// @ 0x10101520 forced 0,1,2,3,16,4,5,6,15,17,7,8,9,10,11,14,12,13~; conv ?CanWriteRealValue@BottomUpInformation@@AAE_NXZ dead=0; conv ?WpaCodeGenParamIsConst@@YIHPAUtagFUNC@@PAUtagSYMBOL@@PAPAUtagCONSTPARAMINFO@@@Z dead=2; frame align on; inline ?append@?$basic_string@DU?$char_traits@D@std@@V?$UTCPoolAllocator@$07D@@@std@@QAEAAV12@PBD@Z no; inline ??1?$basic_string@DU?$char_traits@D@std@@V?$UTCPoolAllocator@$07D@@@std@@QAE@XZ/?_Tidy@?$basic_string@DU?$char_traits@D@std@@V?$UTCPoolAllocator@$07D@@@std@@QAEX_NI@Z no; reg s31#1 edi
void MscSetDeadParamMap(tagFUNC *func)
{
    Entry *entry = func->entry;
    if (!(entry->flags & 0x10))
        return;
    entry->node->info.set_deadParamMap(~0u);
    Tuple *p = Tuple::FindNext(func->graph->first->first, 0x17)->parameters;
    int index = func->returnSymbol != 0;
    for (; p; p = p->next) {
        ++index;
        tagSYM *sym = p->sym->base;
        if (index == 32)
            return;
        tagSYMBOL *symbol = sym->symbol;
        if (!(symbol->flags & 0x100) || WpaCodeGenParamIsConst(func, symbol, 0)) {
            CallGraphNode *node = entry->node;
            node->info.set_deadParamMap(node->info.get_deadParamMap() & ~(1u << index));
            symbol = sym->symbol;
            tagSYMBOL *copy = dupsym(symbol, POOL_0);
            SSSetKey(copy, newkey());
            SSSetBESym(copy, 0);
            symadd(copy, 1);
            PoolString name(symbol->name);
            name.append(g_100186c8);
            copy->name = pstrdup(name.c_str(), POOL_0);
            tagSYM *var = SymMakeUserVar(copy);
            p->sym = var;
            ItfAddPasForTmpVar(var);
            if (symbol->flags & 0x100) {
                symbol->field_3f = symbol->field_3f & 0xf3 | 2;
                do {
                    sym->kind = 4;
                    sym = sym->next;
                } while (sym);
            }
        }
    }
}
