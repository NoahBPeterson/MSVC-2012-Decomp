// Lowering: the registers and the home slots of a function's formal parameters.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class Tuple;

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;                         // 0x20
    char field_24[0x1b];
    unsigned char isDbgHomed : 1;           // 0x3f
    unsigned char storage : 3;
    unsigned char inRegister : 1;
    unsigned char : 3;
    char field_40[8];
    int parameterBytes;                     // 0x48: of a function
    char field_4c[0x13];
    struct tagSYM *reg;                     // 0x5f
};
#pragma pack(pop)

struct tagSYM {
    char field_0[4];
    tagSYMBOL *symbol;                      // 0x04
    unsigned char kind;                     // 0x08
    char field_9[3];
    tagSYM *root;                           // 0x0c
    tagSYM *nextEquiv;                      // 0x10
};

class Tuple {
public:
    void *vtable;
    Tuple *next;
    int opcode;
    unsigned char kind;
    char field_d[3];
    int field_10[2];
    Tuple *prev;                            // 0x18
    int field_1c[2];
    tagSYM *sym;                            // 0x24
    tagSYM *reg;                            // 0x28
    Tuple *parameters;                      // 0x2c

    static Tuple *FindNext(Tuple *t, unsigned char kind);
    static void InsertAfter(Tuple *where, Tuple *t);
};

struct tagBLOCK { char field_0[0x1c]; Tuple *firstTuple; };
struct tagFLOWGRAPH { tagBLOCK *first; };
struct tagFUNC { tagSYMBOL *symbol; int field_4; tagFLOWGRAPH *graph; };

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

extern __declspec(thread) int tls_dcf4;     // managed code
extern __declspec(thread) unsigned tls_dd18;
extern __declspec(thread) int tls_116bc;    // argument registers taken so far
extern __declspec(thread) int tls_116c0;    // where the parameters without a register start
extern __declspec(thread) int tls_116c4;    // the registers that parameters took

void MscStructParam(tagFUNC *func, Tuple *entry);
unsigned long LoAllocFormalArgReg(tagFUNC *func, Tuple *entry, Tuple *arg, Tuple *where, int *offset, Tuple **last);
long datalloc(tagSYMBOL *symbol);

// @ 0x100645c0 forced 0,1,4,5,6,7,8,22,23,9,11,12,13,14,15,16,2,3,10/17,18,19,20,21,24,25,34,26,27,35,36,28,29,30,31,32,33; conv ?LoAllocFormalArgReg@@YIKPAUtagFUNC@@PAVTuple@@11PAHPAPAV2@@Z dead=0; counts entry=1000 fill; speed off; recalc k1429 on; recalc k256 off; prio k256 first; reg k256 edi
void LoProcessFormalParams(tagFUNC *func)
{
    tagSYMBOL *symbol = func->symbol;
    Tuple *entry = Tuple::FindNext(func->graph->first->firstTuple, 0x17);
    MscStructParam(func, entry);
    unsigned flags = symbol->flags;
    if (flags & 0x400)
        return;
    unsigned convention = (unsigned char)flags;
    __assume(convention < 256);             // keeps the value in front of the variable's address
    int total = 0;
    tls_dd18 = ((convention & 2) | 4) * 2;
    tls_116bc = 0;
    Tuple *mark = Tuple::FindNext(entry, 0x16);
    for (;;) {
        if (mark->opcode == 0x595)
            break;
        _ReadWriteBarrier();                // the original compares the field in memory both times
        if (mark->opcode == 0x596)
            break;
        mark = mark->next;
    }
    Tuple *where = mark->prev;
    Tuple *arg = entry->parameters;
    int offset = 8;
    Tuple *last = 0;
    while (arg) {
        Tuple *next = arg->next;
        if (!LoAllocFormalArgReg(func, entry, arg, where, &offset, &last))
            break;
        arg = next;
    }
    if (last)
        Tuple::InsertAfter(entry, last);
    tls_116c0 = offset;
    tls_116c4 = tls_116bc;
    for (arg = entry->parameters; arg; arg = arg->next) {
        tagSYMBOL *home = arg->sym->root->symbol;
        tagSYM *reg;
        if (arg->kind == 1 && (reg = arg->reg) != 0 && reg->kind == 1) {
            if (tls_dcf4 && !FWvmSafe.value) {
                home->inRegister = 1;
                home->reg = reg;
            }
            if (!(home->flags & 0x100) && tls_dcf4 && !FWvmSafe.value)
                continue;
            home->flags |= 0x100;
            if (home->storage != 3)
                home->storage = 1;
            for (tagSYM *sym = arg->sym->root; sym; sym = sym->nextEquiv)
                sym->kind = 4;
            datalloc(home);
        } else {
            total += datalloc(home);
        }
    }
    symbol->parameterBytes = total;
}
