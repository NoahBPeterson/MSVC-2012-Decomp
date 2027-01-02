// c2 17.00.61030: pass entry points around register allocation and frame layout (main.obj),
// the volatile-memory-op conversion (misc.obj) and the synchronous EH cleanup (ehexcept.obj).
#include "func.h"
#include "fesymbol.h"
#include "block.h"
#include "tuple.h"
#include "symbol.h"
#include "context.h"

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

unsigned long __fastcall MapOpcode(unsigned long op);
int __fastcall MscMovableInRange(Tuple *t, Tuple *range, Tuple *other);

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> UseNewColor, UseLinScan, FWvmSafe;
extern volatile long AbortInProgress;
extern "C" void __fastcall ExitPass(unsigned long);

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
// @ 0x10098b90 forced 0,1,2,3,4,5,6,7,8,9,10,11,13,14,15,17,18,16,19,12,20/21,22,23; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; speed off; frame align pad; prio _next$1 first; counts entry=1000 fill L15#1=30/1 L19#1=3/1 L27#1=100/10 L3#1=100/3 L5#1=10/1000 bi@13.0=0:0:0
void __fastcall EhSyncCleanDtor(Tuple *t, _eh_info *info, _eh_list *list)
{
    EhNode *prev = 0;
    if (info->field_c)
        info = info->field_c;
    if (t->opcode == 0x57b) {
        if (!(info->flags & 0x400))
            return;
        EhNode *node = ((EhState *)t->eh)->field_10;
        while (info != (_eh_info *)((EhState *)node->tuple->eh)->first) {
            prev = node;
            node = node->next;
        }
        Tuple::Remove(node->tuple, 0);
        EhNode *next = node->next;
        if (prev)
            prev->next = next;
        else
            ((EhState *)t->eh)->field_10 = next;
        if (((EhState *)t->eh)->field_10) {
            Tuple::Unlink(t);
            Tuple::InsertBefore(((EhState *)t->eh)->field_10->tuple, t);
        }
    }
    if (info->flags & 0x400) {
        ((EhState *)t->eh)->count--;
        if (list) {
            if (list->prev) {
                list->prev->next = list->next;
                if (list->next)
                    list->next->prev = list->prev;
                else
                    ((EhState *)t->eh)->first->owner = list->prev;
            } else {
                ((EhState *)t->eh)->first = list->next;
                if (list->next) {
                    list->next->prev = 0;
                    ((EhState *)t->eh)->first->owner = list->owner;
                }
            }
        }
    }
}
