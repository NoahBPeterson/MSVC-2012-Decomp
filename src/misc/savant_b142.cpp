// c2 17.00.61030: pass entry points around register allocation and frame layout (main.obj),
// the volatile-memory-op conversion (misc.obj) and the synchronous EH cleanup (ehexcept.obj).

struct tagBLOCK {
    tagBLOCK *next;
    char field_4[0x18];
    struct Tuple *first, *last;  // 0x1c, 0x20
    char field_24[0x88];
    void *loop;
};
struct Graph { tagBLOCK *first, *last; };
// An entry of the EH cleanup list.
struct _eh_list {
    _eh_list *next;               // 0x00
    _eh_list *prev;               // 0x04
    _eh_list *owner;              // 0x08
};
// A tuple of the cleanup list, with the list entry it stands for.
struct EhNode {
    EhNode *next;               // 0x00
    struct Tuple *tuple;        // 0x04
};
// The EH bookkeeping a tuple points at from Tuple::field_3c.
struct EhState {
    int count;                  // 0x00
    _eh_list *first;              // 0x04
    char field_8[8];
    EhNode *field_10;           // 0x10
};
// The function's _eh_info.
struct _eh_info {
    char field_0[0xc];
    _eh_info *field_c;            // 0x0c
    unsigned flags;             // 0x10
};
struct tagFUNC {
    struct tagSYMBOL *symbol;   // 0x00
    char field_4[4];
    Graph *graph;               // 0x08
    char field_c[0x30];
    EhState *state;             // 0x3c
    char field_40[0xc];
    unsigned field_4c;          // 0x4c  stack alignment
    char field_50[0xc];
    unsigned char flags_5c;     // 0x5c
    char field_5d[0x87];
    unsigned flags_e4;          // 0xe4
};
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags;             // 0x20
};

class TupleType {
public:
    unsigned bits;
    int IsCompatibleWith(TupleType other) const;
};

class Tuple {
public:
    void *vtable;              // 0x00
    Tuple *next;               // 0x04
    int opcode;                // 0x08
    unsigned char kind;        // 0x0c
    unsigned char flags;       // 0x0d
    unsigned char field_e;     // 0x0e
    unsigned char condition;   // 0x0f
    TupleType type;            // 0x10
    int field_14;              // 0x14
    Tuple *prev;               // 0x18  (ud_link)
    void *block;               // 0x1c
    unsigned short line;       // 0x20
    unsigned short field_22;   // 0x22
    struct tagSYM *sym;        // 0x24
    struct tagSYM *reg;        // 0x28
    void *field_2c;            // 0x2c
    Tuple *src;                // 0x30
    Tuple *dst;                // 0x34
    int field_38;              // 0x38
    EhState *eh;               // 0x3c  (cond setter list, inline list or EH state)
    static Tuple *FindUse(Tuple *t, Tuple **out);
    static Tuple *ReplaceSrcMemOpt(Tuple *instr, Tuple *use, Tuple *mem);
    static Tuple *ReplaceDstMemOpt(Tuple *instr, Tuple *use, Tuple *mem);
    static void Remove(Tuple *t, int how);
    static void Unlink(Tuple *t);
    static void InsertBefore(Tuple *where, Tuple *t);
};
struct tagSYM {
    char field_0[0x18];
    Tuple *def;                // 0x18
};
enum { TUPLE_IS_INSTR = 1 };

unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall MscMovableInRange(Tuple *t, Tuple *range, Tuple *other);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor, UseLinScan, FWvmSafe;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);
extern __declspec(thread) int tls_dcbc, tls_dcf4, tls_1073c;
extern __declspec(thread) unsigned char tls_f6d8;

void __fastcall LinScanRegAlloc(tagFUNC *);
void __fastcall StkSetStackAlignment(tagFUNC *);
void __fastcall MdmSetFramePointerRegs(tagFUNC *);
void __fastcall RgnMdInitializeUWHelper(tagFUNC *);
void __fastcall MdmInitParamShadowUsage(tagFUNC *);
void __fastcall MdmCalculateFrameInfo(tagFUNC *);
void __fastcall MdmInsertEntryExit(tagFUNC *);
void __fastcall NColor(tagFUNC *);
void __fastcall RegSimpleAssignBody(tagFUNC *);

// The stack packer's object. Only the fields the caller sets before StkStackAlloc are named.
class StackPack {
    char field_0[0x20];
    void *elements;            // 0x20
    int field_24;              // 0x24
    char field_28[0xc];
protected:
    void StkStackAlloc(tagFUNC *);
    friend void __fastcall dop2_CodegenUpdate(tagFUNC *);
};


// The synchronous EH cleanup: takes a tuple out of the cleanup list and unlinks its list entry.
// @ 0x10098b90 open 90% regalloc: only `prev` is left: the original has it in esi inside the search loop alone (t waits in its slot meanwhile), ours in its slot throughout. 8 instructions differ (order left out) with `conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; speed off; frame align pad; prio _next$1 first; prio _node$1 first; reg _node$1 edi; reg t261 eax; counts entry=1000 fill L15#1=30/1 L19#1=3/1 L27#1=100/10 L3#1=100/3 L5#1=10/1000`; no spill, prio or reg line for prev and t moves that range
void __fastcall EhSyncCleanDtor(Tuple *t, _eh_info *info, _eh_list *list)
{
    EhNode *prev = 0;
    if (info->field_c)
        info = info->field_c;
    if (t->opcode == 0x57b) {
        if (!(info->flags & 0x400))
            return;
        EhNode *node = t->eh->field_10;
        while (info != (_eh_info *)node->tuple->eh->first) {
            prev = node;
            node = node->next;
        }
        Tuple::Remove(node->tuple, 0);
        EhNode *next = node->next;
        if (prev)
            prev->next = next;
        else
            t->eh->field_10 = next;
        if (t->eh->field_10) {
            Tuple::Unlink(t);
            Tuple::InsertBefore(t->eh->field_10->tuple, t);
        }
    }
    if (info->flags & 0x400) {
        t->eh->count--;
        if (list) {
            if (list->prev) {
                list->prev->next = list->next;
                if (list->next)
                    list->next->prev = list->prev;
                else
                    t->eh->first->owner = list->prev;
            } else {
                t->eh->first = list->next;
                if (list->next) {
                    list->next->prev = 0;
                    t->eh->first->owner = list->owner;
                }
            }
        }
    }
}
