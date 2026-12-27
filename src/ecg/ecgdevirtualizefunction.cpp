// Turns the virtual calls of a function into the direct calls that were decided on.
struct tagMOD;
struct tagSYMBOL;
struct tagCALLGRAPHNODE;
class Tuple;
struct tagRICHTYPE;
#pragma pack(push, 4)
struct tagSBV {
    unsigned long firstBit;
    unsigned __int64 bits;
    tagSBV *next;
};
#pragma pack(pop)
struct tagBV {
    union { tagSBV *head; tagBV *nextFree; };
    signed char pool;
};
struct tagSBVNEXTPOS { unsigned state[3]; };
struct TypeModifier {
    unsigned flags;
    TypeModifier *next;
};
struct TypeList {
    tagRICHTYPE *type;
    TypeList *next;
};
struct tagRICHTYPE {
    unsigned long id;
    unsigned kind : 8;
    char field_8[8];
    union { tagRICHTYPE *pointee; TypeModifier *modifiers; TypeList *bases; };
    tagRICHTYPE *base;
    char field_18[0xc];
    unsigned derivedSize;
    tagBV *related;
    tagBV *closure;
};
struct TemporaryCallee {
    TemporaryCallee *next;
    tagCALLGRAPHNODE *node;
    tagSYMBOL *symbol;
};
struct tagVirtualCalleeMapEntry {
    unsigned type;
    unsigned long offset;
    tagSYMBOL *symbol;
    tagSYMBOL *target;
    union { TemporaryCallee *callees; tagSYMBOL *second; };
    unsigned flags;
};
struct CallGraphInfo {
    char field_0[8];
    tagBV *outParams;
};
#pragma pack(push, 1)
struct tagCALLGRAPHNODE {
    char field_0[0x96];
    CallGraphInfo *info;
    char field_9a[0x19];
    unsigned flags;
    char field_b7[0x18];
    int size;
    char field_d3[0x21];
    unsigned short firstSite, endSite;
    tagVirtualCalleeMapEntry *sites;
    unsigned field_fc;
};
struct tagSYMBOL {
    tagSYMBOL *link;
    const char *name;
    tagMOD *module;
    char field_c[0x1c];
    unsigned long id;
    unsigned field_2c;
    tagRICHTYPE *type;
    unsigned char kind;
    char field_35[6];
    unsigned flags;
    char field_3f[0xd];
    unsigned char field_4c;
    char field_4d[0xb];
    tagCALLGRAPHNODE *node;
};
#pragma pack(pop)
struct tagSYM {
    char field_0[8];
    unsigned char kind;
    char field_9[0x17];
    int number;
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind, flags;
    char field_e[6];
    unsigned field_14;
    char field_18[0x10];
    tagSYM *reg;
    Tuple *params;
    char field_30[0x13];
    unsigned char callFlags;
    char field_44[8];
    unsigned short site;
};
struct tagFUNC {
    tagSYMBOL *symbol;
    int field_4;
    struct Blocks {
        struct Block { char field_0[0x1c]; Tuple *first; } *entry;
    } *blocks;
};
struct TLSSTATE { char field_0[0xdcec]; int field_dcec; };
extern __declspec(thread) TLSSTATE tls_8;
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
int ECGDontSelfDevirtualize(tagFUNC *);
int LTCGCanSpeculativelyInline(Tuple *);
int LTCGShouldSpeculativeInline(tagCALLGRAPHNODE *);
void LTCGInsertVCallCheck(tagFUNC *, Tuple *, tagSYMBOL *, int, int);
namespace TypeSystem {
void DevirtualizeCall(unsigned, tagFUNC *, Tuple *, unsigned type, unsigned long offset, tagSYMBOL *target);
}
// @ 0x10184740 forced 0,1,2,3,4,18,19,5,6,7,17,15,8,13~,16,14/9,10,11,12; frame align pad; conv ?DevirtualizeCall@TypeSystem@@YIXIPAUtagFUNC@@PAVTuple@@IKPAUtagSYMBOL@@@Z dead=0,1; blockmove L27#1 off
void ECGDevirtualizeFunction(tagFUNC *func)
{
    TLSSTATE *state = &tls_8;
    __assume(state != 0);
    if (!state->field_dcec || FWvmSafe.value)
        return;
    tagCALLGRAPHNODE *node = func->symbol->node;
    if (!(node->flags & 2))
        return;
    int notSelf = ECGDontSelfDevirtualize(func);
    Tuple *next;
    for (Tuple *t = func->blocks->entry->first; t; t = next) {
        next = t->next;
        if ((t->flags & 1) && t->opcode == 0x545 && (t->callFlags & 2)) {
            tagVirtualCalleeMapEntry *entry = &node->sites[t->site - node->firstSite];
            tagSYMBOL *target = entry->target;
            tagSYMBOL *second = entry->second;
            if (target) {
                if (second) {
                    if (LTCGCanSpeculativelyInline(t)) {
                        tagCALLGRAPHNODE *secondNode = second->node;
                        if (LTCGShouldSpeculativeInline(target->node) && LTCGShouldSpeculativeInline(secondNode)) {
                            LTCGInsertVCallCheck(func, t, target, 1, 0);
                            LTCGInsertVCallCheck(func, t, second, 0, 1);
                        }
                    }
                } else if (!notSelf || target != func->symbol)
                    TypeSystem::DevirtualizeCall(0, func, t, entry->type, entry->offset, target);
            }
        }
    }
}
