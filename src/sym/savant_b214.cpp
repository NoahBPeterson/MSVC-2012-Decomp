// Batch 214: RdrShortCircuit (reader.obj), MscAllocateSegments (misc.obj) and SymMakeEquiv (sym.obj),
// each written from its disassembly with the types it uses.

enum TyBaseType { TY_BASE_UNKNOWN = 0 };
enum TyFEAlign { TY_ALIGN_DEFAULT = 0 };

// The 32-bit instruction type: bits 0..11 the size, 12..16 the base type.
class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
    TupleType(TyBaseType base, unsigned short size, TyFEAlign align) { Init(base, size, align); }
    unsigned BaseType() const { return (bits >> 12) & 0x1f; }
    unsigned short Size() const { return (unsigned short)(bits & 0xfff); }
private:
    void Init(TyBaseType base, unsigned short size, TyFEAlign align);
};

struct tagSYM;
struct tagSYMBOL;
struct tagFUNC;
struct tagBLOCK;
struct tagREGION;

// The instruction list, as the functions of this batch read it.
class Tuple {
public:
    void *vtable;                                   // +0
    Tuple *next;                                    // +4
    int opcode;                                     // +8
    unsigned char kind;                             // +0xc
    unsigned char flags;                            // +0xd
    unsigned char field_e;                          // +0xe
    unsigned char condition;                        // +0xf
    TupleType type;                                 // +0x10
    int field_14;                                   // +0x14
    union { Tuple *prev; Tuple *ud_link; };          // +0x18
    union { tagBLOCK *block; unsigned operandFlags; tagREGION *region; };  // +0x1c
    unsigned short line;                            // +0x20
    unsigned short field_22;                        // +0x22
    union { int field_24; tagSYM *sym; unsigned short rangeNumber; };  // +0x24
    union { int field_28; tagSYM *reg; };            // +0x28
    union { int field_2c; tagSYM *indirectSym; Tuple *parameters; };  // +0x2c
    Tuple *src;                                     // +0x30
    Tuple *dst;                                     // +0x34

    static Tuple *__fastcall MakeBranch(unsigned long opcode, unsigned char cond, Tuple *a, Tuple *b,
                                        Tuple *c, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *extra);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list);
    static void __fastcall InsertListAfter(Tuple *where, Tuple *list, Tuple *tail);
    static void __fastcall InvertCBranch(Tuple *t);
    static void __fastcall ReplaceBranchTarget(Tuple *t, Tuple *target, int);
    static Tuple *__fastcall GetListTail(Tuple *t);
    static Tuple *__fastcall MakeLabel(tagSYMBOL *sym);
};

enum { KIND_LABEL = 0x1a };

// The reader's tuple stack frame, as RdrShortCircuit reads it.
struct tagTUPSTACK {
    tagTUPSTACK *next;                              // +0
    void *held;                                     // +4
    Tuple *top;                                     // +8
    unsigned short field_c;                         // +0xc
    unsigned short field_e;                         // +0xe
    Tuple *field_10;                                // +0x10
    tagTUPSTACK *prelist;                            // +0x14
    tagTUPSTACK *postlist;                           // +0x18
};

// A node of the front-end tree.
struct tagNODE {
    unsigned long opcode;                           // +0
    char field_4[4];
    Tuple *tuple;                                   // +8
};

// The back-end symbol, as these functions read it.
struct tagSYM {
    TupleType type;                                 // +0
    tagSYMBOL *symbol;                              // +4
    unsigned char kind;                             // +8
    char field_9[3];
    tagSYM *base;                                   // +0xc
    tagSYM *nextEquiv;                              // +0x10
    char field_14[4];
    Tuple *definition;                              // +0x18
    char field_1c[8];
    unsigned long number;                           // +0x24
    long size;                                      // +0x28
    long offset;                                    // +0x2c
    char field_30[4];
    unsigned char alignment;                        // +0x34
};

extern __declspec(thread) tagFUNC *tls_dcd0;
extern TupleType g_103ea4cc;
extern const unsigned char TupCCInverse[];

unsigned char __fastcall RdrGetCondCode(tagTUPSTACK **stack);
Tuple *__fastcall RdrTopStackDst(tagTUPSTACK *stack, int a, TupleType type);
tagSYMBOL *__fastcall funcnewlabel(tagFUNC *func);
void __fastcall RdrInsertPrelist(tagTUPSTACK *stack);
void __fastcall RdrAppendPostList(tagTUPSTACK *stack);
__declspec(noreturn) void __fastcall assert(const unsigned short *expr, int line);

void __fastcall RdrShortCircuit(tagTUPSTACK **stack, Tuple *t, tagNODE *node);

// ---- MscAllocateSegments - misc.obj ----
// The segments waiting for their symbols to be placed, and the flags the allocator reads.
struct tagSYMLIST {
    tagSYMLIST *next;                               // +0
    tagSYMBOL *symbol;                              // +4
};
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0xc];
    tagSYMBOL *segment;                             // 0x0c
    char field_10[8];
    int field_18;                                  // 0x18: the segment's used size, or the symbol's offset
    int field_1c;                                  // 0x1c: the symbol's size
    unsigned flags;                                // 0x20
    char field_24[0x10];
    unsigned char field_34;                         // 0x34
    char field_35[6];
    unsigned long attributes;                      // 0x3b
    char field_3f[3];
    unsigned char field_42;                        // 0x42
    int field_43;                                  // 0x43: the segment's alignment
    tagSYMLIST *pending;                           // 0x47: the symbols waiting in this segment
    unsigned char field_4b;                        // 0x4b
    signed char kind;                              // 0x4c
};
#pragma pack(pop)
class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled {
public:
    T value;
};
extern AccessControlled<tagSYMLIST *, ValidateNoWorkerWrite> ToBeAllocatedSegs;
extern AccessControlled<int, ValidateNoWorkerWrite> Ltcg;
extern AccessControlled<int, ValidateNoWorkerWrite> OptRef;

template <class T> T *MscListGetTail(T *list);
template <class T> T *MscMergeSort(T *list, int (__fastcall *compare)(T *, T *), T **out);
unsigned char __fastcall MscDeleteUnrefSsr(tagSYMBOL *sym);
int __fastcall MdmDataAlignment(tagSYMBOL *sym);
tagSYMBOL *__fastcall allocateSortedSsr(tagSYMBOL *sym);
unsigned char __fastcall MscShouldFillGapPartially(unsigned long offset, int align, int size, int fill);
int __fastcall MscCompareSymPriority(tagSYMLIST *a, tagSYMLIST *b);

// Chains a symbol that got its place to the result, if it is one of those the caller wants.
#define APPEND_PLACED(node, placed)                                     \
    if ((placed) && ((placed)->flags & 0x480)) {                        \
        if (list)                                                       \
            tail->next = (node);                                        \
        else                                                            \
            list = (node);                                              \
        tail = (node);                                                  \
    }
#define SMALLER(a, b) ((a) < (b) ? (a) : (b))
#define LARGER(a, b) ((a) > (b) ? (a) : (b))

// Whether a symbol fits into the gap at the segment's end and leaves less of it.
// Read through a reference the size is loaded again at each use, as in the original.
static __forceinline int UsedSize(tagSYMBOL *segment)
{
    int &size = segment->field_18;
    return size;
}
static __forceinline unsigned char ShouldFillGap(tagSYMBOL *segment, int align, int size, int fill)
{
    int mask = align - 1;
    int gap = (align - UsedSize(segment)) & mask;
    int left = align - size;
    int rest = (left - UsedSize(segment)) & mask;
    if (!((fill - 1) & segment->field_18) && rest < gap)
        return 1;
    return 0;
}

static __forceinline int DeletesUnreferenced(tagSYMLIST *p)
{
    int deleted = 0;
    while (!deleted && p) {
        tagSYMLIST *next = p->next;
        deleted = MscDeleteUnrefSsr(p->symbol);
        p = next;
    }
    return deleted;
}

// The empty list leaves first, with a zero of its own: c2 lifts the two zeros above the test and stores the result once
// behind both ways out. With one zero in front of a while loop there are two stores.
static __forceinline tagSYMLIST *ReverseList(tagSYMLIST *list)
{
    if (!list)
        return 0;
    tagSYMLIST *reversed = 0;
    do {
        tagSYMLIST *next = list->next;
        list->next = reversed;
        reversed = list;
        list = next;
    } while (list);
    return reversed;
}

// misc.obj: place the pending symbols of every segment in ToBeAllocatedSegs, segment by segment.
// @ 0x10122980 forced 0,10,11,12,13,14,15,22,23,24,25,26,27,55,56,57,33,34,35,5,3,6,1,2,7,8,50,51,9,52,86,36,37,53,54,28,29,30,83,31,81,82,84,38,39,32,16,17,18,69,70,40,41,42,72,44,45,46,47,49,19,20,58,60,61,62,63,76,77,65,80,88,89,64,78,79,90,59,43,21,4,66,67,68,91,73,74,75,48~,71,93,85,92/87,94,95,96,97; counts entry=1000000 bi@49.0=0:0:0 bi@97.0=0:0:0 v@1=2:500,4:20,6:30,10:300 L74#1=1/99 fill; speed off; frame align pad; reg _size$1 ebx; reg _segment$1#1 edi; prio _segment$1 34; reg _newAlign$1#1 ecx; reg _offset$1 ebx; reg _sym$1#1 ecx; reg _sym$1#2 eax; swap 47; reg _segment$1#2 ecx; spill _segment$1#3; corder _smallestSize$1 < _newSize$1 < _align$1 < _list$1 < _smallestAlign$1 < _segment$1 < _tail$1
tagSYMLIST *__fastcall MscAllocateSegments(tagSYMLIST *list)
{
    tagSYMLIST *tail = MscListGetTail(list);
    for (tagSYMLIST *entry = ToBeAllocatedSegs.value; entry; entry = entry->next) {
        tagSYMBOL *segment = entry->symbol;
        if (!segment->pending)
            continue;
        if (Ltcg.value && OptRef.value && DeletesUnreferenced(segment->pending))
            continue;
        tagSYMLIST *head;
        switch (segment->kind) {
        case 1: case 3: case 4: case 0xe: case 0x10: case 0x22: case 0x23: case 0x24:
            head = ReverseList(segment->pending);
            break;
        default:
            head = MscMergeSort(segment->pending, MscCompareSymPriority, (tagSYMLIST **)0);
            break;
        }
        unsigned smallestSize = (unsigned)-1, smallestAlign = (unsigned)-1;
        int skip = 0;
        while (head) {
            tagSYMBOL *sym = head->symbol;
            unsigned align = MdmDataAlignment(sym);
            while (segment->field_18 & (align - 1)) {
                unsigned offset = segment->field_18;
                unsigned mask = align - 1;
                unsigned newSize = (unsigned)-1, newAlign = (unsigned)-1;
                unsigned gap;
                int fits = smallestAlign != -1 && (gap = mask & offset) > 0 && !(offset & ((gap - 1) & mask))
                        && smallestAlign <= gap;
                int partial = smallestAlign != -1 && !fits;
                if (smallestSize != -1 && ((align - offset) & mask) < smallestSize)
                    break;
                if (partial && !MscShouldFillGapPartially(offset, align, smallestSize, smallestAlign))
                    break;
                tagSYMLIST *before = head;
                tagSYMBOL *candidate;
                tagSYMLIST *p = head->next;
                while (p) {
                    candidate = p->symbol;
                    int candidateAlign = MdmDataAlignment(candidate);
                    int size = candidate->field_1c;
                    newSize = SMALLER(newSize, LARGER(size, candidateAlign));
                    newAlign = SMALLER(newAlign, candidateAlign);
                    int fill = !partial ? ShouldFillGap(segment, align, size, candidateAlign)
                                        : MscShouldFillGapPartially(segment->field_18, align, size, candidateAlign);
                    __assume(fill < 256);    // keeps the widening of the byte result, as in the original
                    if (fill)
                        break;
                    before = p;
                    p = p->next;
                }
                if (!p) {
                    smallestSize = newSize;
                    smallestAlign = newAlign;
                    break;
                }
                before->next = p->next;
                tagSYMBOL *placed = allocateSortedSsr(candidate);
                APPEND_PLACED(p, placed)
                p->next = 0;
            }
            tagSYMLIST *next = head->next;
            int mayWait = (sym->flags & 0x20) && segment->field_4b == 7 && !(sym->flags & 0x200);
            tagSYMBOL *placed = allocateSortedSsr(sym);
            if (mayWait && !placed) {
                skip = 1;
            } else {
                skip = 0;
                APPEND_PLACED(head, placed)
            }
            head->next = 0;
            head = next;
        }
        if (!skip)
            segment->pending = 0;
    }
    ToBeAllocatedSegs.value = 0;
    return list;
}

// ---- SymMakeEquiv - sym.obj ----

tagSYM *__fastcall SymFindEquiv(tagSYM *sym, TupleType type, unsigned long a, long b, tagSYM **out);
tagSYM *__fastcall SymNewEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);
void __fastcall SymNewBaseEquiv(tagSYM *base, tagSYM *old, tagSYM *last);
void __fastcall SymInsertEquivAt(tagSYM *root, tagSYM *after, tagSYM *sym);
void __fastcall SSSetBESym(tagSYMBOL *sym, tagSYM *beSym);
void __fastcall ItfChangePasSymEquivBase(tagSYM *oldSym, tagSYM *newSym);
unsigned char __fastcall MscRestrictAlign(TupleType type, unsigned char alignment);
void __fastcall SymChangeAlignment(tagSYM *sym, unsigned char align);
int __fastcall InDPStubProcessing();

tagSYM *__fastcall SymMakeEquiv(tagSYM *sym, TupleType type, unsigned long size, long offset);

