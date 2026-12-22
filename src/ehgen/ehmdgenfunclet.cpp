// Generates the code of an exception handler funclet as a function of its own, once.
class Tuple;
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *head;                    // 0x1c
};
struct tagEHFUNCLET {
    tagEHFUNCLET *next;
    int kind;                       // 0x04
    Tuple *head;                    // 0x08
    int field_c;
    int field_10;
    char field_14[0xc];
    int field_20;
    char field_24[0x24];
    struct tagFUNC *func;           // 0x48
    char field_4c[0xc];
    unsigned flags : 2;             // 0x58
    unsigned field_58 : 30;
};
struct tagFUNCLETLIST {
    tagEHFUNCLET *funclet;
    tagFUNCLETLIST *next;
};
struct tagFUNC {
    char field_0[8];
    tagBLOCK **blocks;              // 0x08
    char field_c[0x20];
    tagEHFUNCLET *funclet;          // 0x2c
    tagFUNCLETLIST *funclets;       // 0x30
    char field_34[0xb0];
    unsigned field_e4;
};
struct tagEHSTATE {
    char field_0[0x20];
    int field_20;
    char field_24[0x10];
    tagFUNC *func;                  // 0x34
};
struct tagEHINFO {
    int field_0;
    tagEHSTATE *state;              // 0x04
};
class Tuple {
public:
    char field_0[0x3c];
    tagEHINFO *eh;                  // 0x3c
};
enum FG_MERGE_ENUM { FG_MERGE_NONE };
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
extern AccessControlled<int, ValidateNoWorkerWrite> NoCodeGenPass;
struct ThreadState {
    char field_0[0xdcb0];
    int field_dcb0;
    char field_dcb4[8];
    int field_dcbc;
    char field_dcc0[0xc];
    tagFUNC *field_dccc;
    char field_dcd0[0x24];
    int field_dcf4;
    char field_dcf8[8];
    int field_dd00;
    char field_dd04[0x40];
    int field_dd44;
};
extern __declspec(thread) ThreadState tls_0;
void MscConvertVolatileOps(tagFUNC *);
void Lower(tagFUNC *);
void NColor(tagFUNC *);
void FgDoLateFlowOpts(tagFUNC *, FG_MERGE_ENUM);
void LoFinalLower(tagFUNC *);
void LoFinalRunAtEnd(tagFUNC *);
char *getmem(unsigned, unsigned);
// @ 0x100989d0 forced 0,2,3,5,6,7,8,4,1; frame align pad
int EhMdGenFunclet(Tuple *t)
{
    tagFUNC *owner = t->eh->state->func;
    if (owner->field_e4 & 0x100000)
        return 0;
    owner->field_e4 |= 0x100000;
    tagFUNC *f = t->eh->state->func;
    tls_0.field_dcb0 = 0;
    tls_0.field_dcbc = 0;
    MscConvertVolatileOps(f);
    tls_0.field_dd44 = 1;
    int wvm = tls_0.field_dcf4 && !FWvmSafe.value;
    tls_0.field_dd00 = 1;
    tls_0.field_dcf4 = 0;
    if (!NoCodeGenPass.value) {
        tagFUNC *saved = tls_0.field_dccc;
        tls_0.field_dccc = f;
        Lower(f);
        NColor(f);
        FgDoLateFlowOpts(f, FG_MERGE_NONE);
        LoFinalLower(f);
        LoFinalRunAtEnd(f);
        tls_0.field_dccc = saved;
    }
    tls_0.field_dd00 = wvm == 0;
    tls_0.field_dcf4 = wvm;
    tagFUNCLETLIST *link = (tagFUNCLETLIST *)getmem(0, 8);
    tagEHFUNCLET *funclet = (tagEHFUNCLET *)getmem(0, 0x64);
    link->next = tls_0.field_dccc->funclets;
    link->funclet = funclet;
    tls_0.field_dccc->funclets = link;
    funclet->kind = 7;
    funclet->head = (*f->blocks)->head;
    funclet->next = 0;
    funclet->field_10 = 0;
    funclet->field_c = 0;
    funclet->field_20 = t->eh->state->field_20;
    funclet->flags = 0;
    funclet->func = f;
    f->funclet = funclet;
    return 1;
}
