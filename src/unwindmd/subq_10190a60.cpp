// build: /Zc:wchar_t-
// Collapses a chain of unwind regions into the one region that continues it.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagSEGDSCR;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; int field_24; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
};
struct tagFUNCLOC {
    Tuple *tuple;
    int field_4;
    int field_8;
    int segment;
    int field_10;
};
struct tagWRAPRGN;
struct tagWRAPLST {
    tagWRAPLST *next;
    tagWRAPRGN *region;
};
struct tagUWLIST {
    int slots;
    unsigned char offset;
    unsigned char operation : 4;
    unsigned char info : 4;
    unsigned short operand[2];
    unsigned short field_a;
    tagUWLIST *next;
};
struct tagWRAPRGN {
    tagSYMBOL *sym;
    tagSYMBOL *unwindSym;
    tagSEGDSCR *segment;            // 0x08
    int id;
    tagWRAPRGN *parent;             // 0x10
    tagWRAPLST *children;           // 0x14
    tagSYMBOL *field_18;
    tagFUNCLOC *start;              // 0x1c
    tagFUNCLOC *end;                // 0x20
    long saved;
    long mask;                      // 0x28
    unsigned char version : 3;      // 0x2c
    unsigned char flags2 : 5;
    unsigned char prologSize;       // 0x2d
    unsigned char slots;            // 0x2e
    unsigned char frameRegister : 4;
    unsigned char frameOffset : 4;
    int field_30;
    tagUWLIST *codes;               // 0x34
    unsigned short *flatCodes;
    char field_3c[0x1c];
    unsigned char flags;            // 0x58
};

int __fastcall UWIsSepSeg(tagSEGDSCR *);
__declspec(noreturn) void assert(const unsigned short *, int);

// Walks up from `region` while the parent stands in the same segment. True when an ancestor stands in another one.
static __forceinline bool LeavesSegment(tagWRAPRGN *inner)
{
    while (inner->parent) {
        if (inner->parent->segment != inner->segment) {
            if (!UWIsSepSeg(inner->segment))
                assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\amd64\\unwindmd.c", 0x99c);
            return true;
        }
        inner = inner->parent;
    }
    return false;
}

static __forceinline bool HasCodeAtStart(tagUWLIST *code)
{
    for (; code; code = code->next) {
        if (!code->offset)
            return true;
    }
    return false;
}

// The size of the instruction a location starts with.
static __forceinline unsigned char SizeAt(tagFUNCLOC *loc)
{
    unsigned char size = loc->tuple->size;
    __assume(loc != 0);
    return size;
}

// @ 0x10190a60 forced 0,1,2,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,30,23,24,25,26,27,28,29,31,3,33/21,22,32; counts entry=1000 bi@37.0=0:0:0 bi@45.0=0:0:0 bi@61.0=0:0:0 fill; speed off; reg _size$1 dl
void __fastcall UWCollapseChains(tagWRAPLST *list)
{
    do {
        tagWRAPRGN *region = list->region;
        tagWRAPLST *children = region->children;
        if (!children)
            continue;
        tagFUNCLOC *start = region->start;
        tagFUNCLOC *end;
        if (start && (end = region->end) != 0 && !children->next && !(region->flags & 8)) {
            tagWRAPRGN *child = children->region;
            if ((region->mask | child->mask) == child->mask &&
                child->segment == region->segment &&
                end + 1 == child->start) {
                if (LeavesSegment(region))
                    continue;
                if (HasCodeAtStart(child->codes))
                    continue;
                tagUWLIST *code = child->codes;
                tagFUNCLOC *childStart = child->start;
                unsigned char childSize = SizeAt(childStart);
                unsigned char size = SizeAt(start);
                int delta = childStart->field_4 - start->field_4;
                delta -= childSize;
                delta += size;
                if (child->prologSize + delta < 0xff) {
                    child->start = start;
                    child->parent = region->parent;
                    while (code) {
                        code->offset += delta;
                        _ReadWriteBarrier();  // keeps the store before the load of the next pointer
                        tagUWLIST *next = code->next;
                        if (!next) {
                            code->next = region->codes;
                            break;
                        }
                        code = next;
                    }
                    child->prologSize += delta;
                    child->slots += region->slots;
                    region->flags |= 8;
                    UWCollapseChains(region->children);
                    continue;
                }
            }
        }
        UWCollapseChains(children);
    } while (list = list->next);
}
