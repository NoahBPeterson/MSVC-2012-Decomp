// build: ltcg
// WpaBUCollectRestrictParams (wpabu.obj): which arguments of a call can be restrict parameters of the callee.
// The callees' bodies stand in this file because the whole-program link knows which registers they leave alone:
// the callee symbol stays in ecx and edx across the trackable tests, and the symbol in edx across the list test.
struct tagBV;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

struct tagCALLGRAPHNODE {
    char field_0[0x38];
    tagBV *restrictParams;          // 0x38
    tagBV *almostRestrictParams;    // 0x3c
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                 // 0x20
    char field_24[0x10];
    unsigned char kind;             // 0x34
    char field_35[6];
    unsigned attributes;            // 0x3b
    char field_3f[0x19];
    tagCALLGRAPHNODE *entry;        // 0x58
    char field_5c[0x4e];
    tagSYMBOL *original;            // 0xaa
    unsigned flags_ae;              // 0xae
};
#pragma pack(pop)

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // 0x4
};
struct tagBESYMLIST {
    tagBESYMLIST *next;
    tagSYM *sym;
};

class Tuple {
public:
    void *vtable;
    Tuple *next;                    // 0x4
    int opcode;                     // 0x8
    unsigned char kind;             // 0xc
    unsigned char flags;
    char field_e[0x24 - 0xe];
    union { tagSYM *sym; struct SpecInfo *spec; };  // 0x24
    int field_28;
    int field_2c;
    Tuple *src;                     // 0x30
    Tuple *dst;                     // 0x34
    static tagSYMBOL *GetCallFeSym(Tuple *call);
};
// The node a tree leaf's field_24 points at: the tuple that defines the leaf at 0x18.
struct SpecInfo {
    char field_0[0x18];
    Tuple *volatile def;            // 0x18: volatile keeps the test as a compare against memory
};

struct tagFUNC {
    tagSYMBOL *symbol;
};
// The thread's state: the function being compiled.
struct ThreadState {
    char pad_0[0xdccc];
    tagFUNC *func;                  // 0xdccc
};
__declspec(thread) ThreadState tls_0;

enum tagMEMPOOL { POOL_BITS = 5 };
tagBV *SbvCreate(tagMEMPOOL pool);
void SbvSetBit(tagBV *bits, unsigned long at);
void SbvClrBit(tagBV *bits, unsigned long at);
int WpaSymIsRestrict(tagSYM *sym, int user);
int WpaSymIsGlobal(tagSYM *sym);
tagBESYMLIST *WpaAddSymToList(tagBESYMLIST *list, tagSYM *sym, int pool);

namespace InterProceduralRestrictAnalysis {
class RestrictnessNode;
bool SymbolRestrictnessPending(tagSYMBOL *symbol);
RestrictnessNode *GetSymbolRestrictnessNode(tagSYMBOL *symbol);
RestrictnessNode *GetParameterRestrictnessNode(tagSYMBOL *function, int at);
void AddRestrictToRestrictDependencyEdge(tagCALLGRAPHNODE *node, RestrictnessNode *dependent, RestrictnessNode *source);
}
using namespace InterProceduralRestrictAnalysis;

// As in wpautl/params.cpp, wpautl/symbols.cpp, misc/queries.cpp and wpautl/sets.cpp.
__declspec(noinline) tagBV *WpaEntryRestrictParamInfo(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 || !sym->entry)
        return 0;
    return sym->entry->restrictParams;
}

__declspec(noinline) int WpaEntryMightBeTrackable(tagSYMBOL *sym)
{
    if (!sym || sym->kind != 4 || !(sym->attributes & 0x8000))
        return 0;
    return !(sym->flags & 0x2400);
}

__declspec(noinline) int WpaEntryIsTrackable(tagSYMBOL *entry)
{
    if (Ltcg.value)
        return WpaEntryMightBeTrackable(entry);
    return 0;
}

__declspec(noinline) int MscCanReorderParams(tagSYMBOL *sym)
{
    if (PogoMasterFlag.value == 1 && (sym->flags_ae & 0x400))
        sym = sym->original;
    return !(sym->flags & 0x2440);
}

__declspec(noinline) int WpaSymIsListMember(tagBESYMLIST *list, tagSYM *sym)
{
    for (; list; list = list->next)
        if (list->sym == sym)
            return 1;
    return 0;
}

// The mask in a local, returned by value, keeps the full-width `and` of the original.
static __forceinline int KindMask(unsigned char kind)
{
    int mask = (1 << kind) & 6;
    if (!mask)
        return 0;
    return mask;
}
// A conversion (opcodes 0x50d and 0x524) at the root of an argument's expression tree.
#define IS_CONVERSION(t) ((t)->opcode == 0x50d || (t)->opcode == 0x524)

// For a call t: the arguments that are restrict symbols converted once, each passed only once, are marked in the
// callee's restrict parameter set, and their restrict dependencies noted; the others are cleared from it.
// @ 0x101ecce0 forced frame align pad; reg _def$1 eax; reg _info$1 ecx
void WpaBUCollectRestrictParams(Tuple *t)
{
    unsigned char index = 1;
    tagSYMBOL *callee = Tuple::GetCallFeSym(t);
    if (!callee || !WpaEntryIsTrackable(callee) || !MscCanReorderParams(callee))
        return;
    tagCALLGRAPHNODE *node = callee->entry;
    tagBV *params = WpaEntryRestrictParamInfo(callee);
    int created;
    if (!params) {
        params = SbvCreate(POOL_BITS);
        node->restrictParams = params;
        created = 1;
    } else {
        created = 0;
    }
    // The symbols passed more than once, and those passed once.
    tagBESYMLIST *seen = 0;
    tagBESYMLIST *repeated = 0;
    for (Tuple *s = t->src->next; s; s = s->next) {
        SpecInfo *info;
        if (KindMask(s->kind) && (info = s->spec)->def) {
            Tuple *def = info->def;
            if (IS_CONVERSION(def)) {
                Tuple *leaf = def->src;
                if (leaf->kind == 2 && WpaSymIsRestrict(leaf->sym, 1) && !WpaSymIsListMember(repeated, leaf->sym)) {
                    if (WpaSymIsListMember(seen, leaf->sym))
                        repeated = WpaAddSymToList(repeated, leaf->sym, 8);
                    else
                        seen = WpaAddSymToList(seen, leaf->sym, 8);
                }
            }
        }
    }
    for (Tuple *s = t->src->next; s; s = s->next) {
        SpecInfo *info;
        if (KindMask(s->kind) && (info = s->spec)->def) {
            Tuple *def = info->def;
            if (IS_CONVERSION(def)) {
                if (def->opcode == 0x50d) {
                    Tuple *leaf = def->src;
                    tagSYM *sym;
                    if (leaf->kind == 2 && WpaSymIsRestrict(sym = leaf->sym, 1) && !WpaSymIsListMember(repeated, sym)
                        && !WpaSymIsGlobal(sym)) {
                        if (SymbolRestrictnessPending(sym->symbol)) {
                            tagCALLGRAPHNODE *caller = tls_0.func->symbol->entry;
                            AddRestrictToRestrictDependencyEdge(caller,
                                GetParameterRestrictnessNode(Tuple::GetCallFeSym(t), index),
                                GetSymbolRestrictnessNode(sym->symbol));
                        }
                        if (created)
                            SbvSetBit(params, index);
                    } else {
                        SbvClrBit(params, index);
                    }
                }
                index++;
            }
        }
    }
}
