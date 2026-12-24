class Tuple;
struct tagFUNC;

extern __declspec(thread) int tls_dcf4;
extern __declspec(thread) int tls_dd08;
extern __declspec(thread) int tls_123f4; // compiling for WVM

class ValidateNoWorkerWrite;
class ValidateReadOnly;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;
class SymbolEmission {
public:
    static AccessControlled<bool, ValidateNoWorkerWrite> DeferSymbolEmission;
};

#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;             // 0x0c
    char field_10[8];
    int offset;                     // 0x18
    char field_1c[0x19];
    char kind;                      // 0x35
    char field_36;
    Tuple *label;                   // 0x37: the label's tuple
    char field_3b[0xc];
    unsigned short field_47_0 : 2;  // 0x47
    unsigned short alignLoop : 1;
    unsigned short field_47_3 : 1;
    unsigned short noAlign : 1;

    __forceinline int AlignLoop() const { int v = alignLoop; __assume(this != 0); return v; }
    __forceinline int NoAlign() const { int v = noAlign; __assume(this != 0); return v; }
};
#pragma pack(pop)

class Tuple {
public:
    void *vtable;                   // 0x00
    Tuple *next;                    // 0x04
    int opcode;                     // 0x08
    unsigned char kind;             // 0x0c
    unsigned char emits : 1;        // 0x0d
    unsigned char field_d_1 : 7;
    unsigned char field_e[2];
    unsigned short type;            // 0x10: the size in the low 12 bits
    unsigned short field_12;
    char field_14[0x10];
    unsigned char length;           // 0x24: bytes of code; for a label, the last pass
    char field_25[3];
    union {
        tagSYMBOL **entry;          // 0x28
        tagSYMBOL *segment;
        int alignment;
    };
    tagSYMBOL *symbol;              // 0x2c
};
struct Block {
    char field_0[0x1c];
    Tuple *first;                   // 0x1c
};
struct FlowGraph {
    Block *first;
};
struct tagFUNC {
    tagSYMBOL *symbol;              // 0x00
    char field_4[4];
    FlowGraph *graph;               // 0x08
};
struct DATABUF {
    char field_0[8];
    int length;                     // 0x08
};

int __fastcall AlignmentWins(Tuple *, int);
long __fastcall MdAdjustBranchLength(Tuple **, long, unsigned char, long, tagSYMBOL *);
long __fastcall WvmMdAdjustBranchLength(Tuple **, long, unsigned char, long);
DATABUF *__fastcall CoffGetDataBuffer(tagSYMBOL *, int);

// Assign the offsets again and again, growing short branches that no longer reach, until nothing changes.
// @ 0x1011b560 forced 0,1,2,3,4,5,12,13,14,8,9,10,11,16,17,18,19,20,6,7~,15,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,49,44,45,46,47,48,43/50,51,52,53,54; lines docs/forced/1011b560.txt
void __fastcall EncLengthenBranches(tagFUNC *func)
{
    tagSYMBOL *home = func->symbol->segment;
    long offset = 0;
    tagSYMBOL *segment = 0;
    unsigned char pass = 0;

    do {
        ++pass;
        bool changed = false;
        long adjust = 0;
        Tuple *volatile branch;  // what the length functions get by address; volatile keeps its store apart from t
        Tuple *t = func->graph->first->first;
        branch = t;
        if (!t)
            return;
        do {
            Tuple *next = t->next;
            if (t->kind == 0x17) {
                tagSYMBOL *entry = *t->entry;
                offset = entry->offset;
                segment = entry->segment;
            } else if (t->kind == 0x16) {
                int opcode = t->opcode;
                if (opcode == 0x59c) {
                    offset = (offset - 1 + t->alignment) & ~(t->alignment - 1);
                } else if (opcode == 0x59f) {
                    segment = t->segment;
                    offset = SymbolEmission::DeferSymbolEmission.value ? 0 : segment->offset;
                    adjust = 0;
                }
            } else {
                if (t->emits) {
                    offset += t->length;
                } else if (t->kind == 0x1a) {
                    tagSYMBOL *label = t->symbol;
                    int kind = label->kind;

                    if (label->AlignLoop() && !label->NoAlign() && !tls_123f4 && tls_dd08 && tls_dcf4
                        && !FWvmSafe.value && offset % 16 > 0 && AlignmentWins(t, offset % 16) && segment == home) {
                        offset = (offset + 15) & ~15;
                        if (offset != label->offset)
                            changed = true;
                        long delta = label->offset - offset + adjust;
                        if (delta > 0)
                            adjust -= delta;
                        if (adjust < 0)
                            adjust = 0;
                    } else if (kind == 2 && next->opcode == 0x74 && (next->type & 0xfff) == 4) {
                        offset = (offset + 3) & ~3;
                        if (offset != label->offset)
                            changed = true;
                    }
                    label->offset = offset;
                    t->symbol->label->length = pass;
                }
                if (t->kind == 0x11) {
                    long delta;
                    if (tls_123f4)
                        delta = WvmMdAdjustBranchLength((Tuple **)&branch, offset, pass, adjust);
                    else
                        delta = MdAdjustBranchLength((Tuple **)&branch, offset, pass, adjust, segment);
                    adjust += delta;
                    offset += delta;
                    if (delta && !changed)
                        changed = true;
                }
            }
            t = next;
            branch = t;
        } while (t);
        if (!changed)
            break;
        CoffGetDataBuffer(segment, 0)->length = offset;
    } while (true);
}
