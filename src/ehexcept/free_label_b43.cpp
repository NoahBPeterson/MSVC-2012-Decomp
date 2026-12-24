// build: ltcg
// Labels of the exception handler tables that go away (ehexcept.obj).
#include "tuple.h"

struct tagSYMBOL;

struct _eh_try_info;
struct _catch_info {
    _catch_info *next;                              // 0x00
    char field_4[0xc];
    tagSYMBOL *label;                               // 0x10
};

#pragma pack(push, 1)
struct EhSym {
    char field_0[0x37];
    Tuple *labelTarget;                             // 0x37
};
#pragma pack(pop)

struct EhLabelRef {
    EhLabelRef *next;                               // 0x00
    tagSYMBOL *label;                               // 0x04
};

struct _eh_try_info {
    char field_0[0x1c];
    int count;                                      // 0x1c
    _catch_info *first;                             // 0x20
    char field_24[4];
    Tuple *field_28;                                // 0x28
    char field_2c[4];
    EhSym *field_30;                                // 0x30
    char field_34[0xc];
    EhLabelRef *field_40;                           // 0x40
};

struct EhNode {
    char field_0[4];
    EhNode *next;                                   // 0x04
    char field_8[8];
    union {
        unsigned char kind;                         // 0x10
        unsigned flags;                             // 0x10
    };
    char field_14[8];
    _eh_try_info *info;                             // 0x1c
};

struct EhGlobal {
    char field_0[0xe4];
    unsigned field_e4;                              // 0xe4
    unsigned field_e8;                              // 0xe8
};

struct EhThreadState {
    char field_0[0xdb3c];
    EhNode *nodes;                                  // 0xdb3c
    char field_db40[0xdccc - 0xdb40];
    EhGlobal *global;                               // 0xdccc
    char field_dcd0[0xdd1c - 0xdcd0];
    int field_dd1c;                                 // 0xdd1c
    int field_dd20;                                 // 0xdd20
    char field_dd24[0x123f4 - 0xdd24];
    int field_123f4;                                // 0x123f4
    char field_123f8[0x12428 - 0x123f8];
    int field_12428;                                // 0x12428
};
__declspec(thread) EhThreadState tls_0;

struct tagREGION {
    char field_0[0x10];
    tagREGION *parent;                              // 0x10
};

void __fastcall ComEHCleanupDeadTuples(_eh_try_info *info);
void __fastcall RgnDeleteTryRegion(tagREGION *region);

// The real body: the caller relies on the register it leaves alone.
__declspec(noinline) void Tuple::set_region(tagREGION *r)
{
    region = tls_0.field_123f4 ? 0 : r;
}

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// These are read again at each use.
static __forceinline EhGlobal *GlobalFlags()
{
    _ReadWriteBarrier();
    return tls_0.global;
}

static __forceinline _eh_try_info *InfoOf(EhNode *node)
{
    _ReadWriteBarrier();
    return node->info;
}

static __forceinline Tuple *NextOf(Tuple *t)
{
    _ReadWriteBarrier();
    return t->next;
}

// @ 0x1019f110 forced 0,1,2,3,4,5,6,7,9,10,11,12,13,14,15,18,16,19,20,21,22,24,25,26,27,28,29,30,31,32,33,42,34,41,43,44,45,46,47,48,8~,17,23/35,36,37,38,39,40; reg _last$1 edx; reg _next$1 ecx; reg _info$1 ecx; copyprop L30#2 off; copyprop L30#8 off
void EhFreeLabel(tagSYMBOL *label)
{
    int flag = 1;
    if (tls_0.field_12428 != 0)
        return;
    for (EhNode *node = tls_0.nodes; node; node = node->next) {
        if (node->kind != 6 || !node->info)
            continue;
        _catch_info **link = &node->info->first;
        unsigned char advanced = 0;
        _catch_info *item = *link;
        while (item && item->label != label) {
            link = &item->next;
            item = item->next;
            advanced = 1;
        }
        if (item) {
            *link = item->next;
            node->info->count--;
            if (!advanced && !item->next) {
                if (node->flags & 0x400)
                    continue;
                node->flags |= 0x400;
                Tuple *t = node->info->field_28;
                if (t) {
                    Tuple *target = node->info->field_30->labelTarget;
                    Tuple::Remove(t->next, 0);
                    if (target) {
                        Tuple *last = target;       // of the labels
                        for (;;) {
                            Tuple *next = NextOf(last);
                            if (!next || next->kind != KIND_LABEL)
                                break;
                            last = next;
                        }
                        Tuple *end = Tuple::FindNextLabelOrInstr(last);
                        if (end && end->opcode == 0x581)
                            Tuple::Remove(end, 0);
                    }
                    if (tls_0.field_123f4)
                        ComEHCleanupDeadTuples(node->info);
                    tagREGION *region = t->region;
                    if (region) {
                        tagREGION *parent = region->parent;
                        for (Tuple *p = t->next; p != target; p = p->next)
                            if (p->region == region)
                                p->set_region(parent);
                        RgnDeleteTryRegion(region);
                    }
                    Tuple::Remove(t, 0);
                }
                continue;
            }
        }
        _eh_try_info *info = InfoOf(node);
        if (info->field_40 && info->field_40->label == label) {
            if (!(node->flags & 0x400)) {
                Tuple *t = info->field_28;
                node->flags |= 0x400;
                _ReadWriteBarrier();    // the store stays ahead of the test
                if (tls_0.field_123f4)
                    ComEHCleanupDeadTuples(info);
                if (t)
                    Tuple::Remove(t, 0);
            }
        } else {
            flag &= (node->flags >> 10) & 1;
        }
    }
    if (!flag)
        return;
    GlobalFlags()->field_e4 &= 0xff7fffff;
    GlobalFlags()->field_e8 &= 0xfffffffd;
    if (!(GlobalFlags()->field_e4 & 0x200000)) {
        tls_0.field_dd1c = 0;
        tls_0.field_dd20 = 0;
    }
}
