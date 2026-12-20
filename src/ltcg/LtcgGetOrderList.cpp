// Fills the /LTCG function order list buffer: one 12-byte record per qualifying entry-order node.

struct LtcgOrderInfo {
    char pad0[0x2d8];
    unsigned field_2d8;
    unsigned field_2dc;
};

#pragma pack(push, 1)
struct LtcgOrderType {
    char pad0[0x4e];
    unsigned field_4e;
};
#pragma pack(pop)

struct LtcgOrderSym {
    char pad0[8];
    LtcgOrderInfo *info;           // 8
    LtcgOrderType *type;           // 0xc
    char pad1[0x26];
    unsigned char flags36_bit0 : 1;   // 0x36
    unsigned char flags36_bit1 : 1;
    char pad2[0x25];
    unsigned flags5c;              // 0x5c
};

struct LtcgOrderNode {
    char pad0[4];
    LtcgOrderSym *sym;             // 4
    char pad1[0x10];
    LtcgOrderNode *orderNext;      // 0x18
};

struct LtcgOrderRecord {
    unsigned a;
    unsigned b;
    unsigned c;
};

class CLinkData {
public:
    void *AllocBuffer(int len);   // __thiscall: this in ecx, len on stack
};

struct ValidateNoWorkerWrite {};
template<class T, class V> struct AccessControlled { T value; };

extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<LtcgOrderNode *, ValidateNoWorkerWrite> EntryOrderList;
void CgReverseOrderList();
unsigned __fastcall PogoCgGenerateLTCGOrderList();

// @ 0x10199350 open 76% frame: align pad (push ecx/leave) is a link decision; the bit test at sym+0x36 stays shr/and/je in the original (we get test byte,2); loops and the cold PogoCgGenerateLTCGOrderList call are laid out differently (profile)
void __fastcall LtcgGetOrderList(void *out)
{
    unsigned count = 0;
    if (PogoMasterFlag.value != 2) {
        CgReverseOrderList();
        LtcgOrderNode *n = EntryOrderList.value;
        while (n) {
            LtcgOrderSym *s = n->sym;
            if (s->flags36_bit1 && (s->flags5c & 2))
                count++;
            n = n->orderNext;
        }
    } else {
        count = PogoCgGenerateLTCGOrderList();
    }
    unsigned *p = (unsigned *)((CLinkData *)out)->AllocBuffer(count * 12);
    LtcgOrderNode *n = EntryOrderList.value;
    while (n) {
        LtcgOrderSym *s = n->sym;
        if (s->flags36_bit1 && (s->flags5c & 2)) {
            LtcgOrderInfo *info = s->info;
            *p++ = info->field_2d8;
            *p++ = info->field_2dc;
            *p++ = s->type->field_4e;
        }
        n = n->orderNext;
    }
}
