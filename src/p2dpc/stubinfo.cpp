// build: /GS /Zc:wchar_t-
// The intrinsics a data-parallel stub starts with: buffer numbers, tag aliases and the constant buffer's bounds.
#include "tuple.h"
#include "pool.h"
#include <map>

struct tagSYM {
    TupleType type;
    char field_4[8];
    tagSYM *base;                                   // 0xc
    char field_10[8];
    Tuple *def;                                     // 0x18
    char field_1c[8];
    int size;                                       // 0x24
};

// The leaf's kind, if it is one that names a symbol. The local keeps the `and`, which the original has.
static __forceinline int SymbolKind(Tuple *leaf)
{
    int mask = (1 << leaf->kind) & 6;
    if (!mask)
        return 0;
    return mask;
}

struct ptrInfo {
    int field_0;
    int mode;                                       // 0x4
    int field_8;
    int unused, readOnly;                           // 0xc, 0x10
    int field_14[3];
    tagSYM *sym;                                    // 0x20
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagInfoMap;
typedef std::map<unsigned, unsigned, std::less<unsigned>, UTCPoolAllocator<0, std::pair<unsigned, unsigned> > > TagMap;

// Declared without a body: the compiler must not see that insert only reads the pair, or sub_10236040 loses its stack
// cookie.
typedef std::_Tree<std::_Tmap_traits<unsigned, ptrInfo, std::less<unsigned>,
    UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> >, false> > TagInfoTree;
template<> template<>
std::pair<TagInfoTree::iterator, bool> TagInfoTree::insert<std::pair<unsigned, ptrInfo> >(std::pair<unsigned, ptrInfo> &&);

enum tagMEMPOOL { Permanent };
struct tagBV;
struct DPCState {
    char field_0[0x24];
    tagSYM *constants;                              // 0x24
    unsigned slot, first, last;                     // 0x28
    tagBV *written;                                 // 0x34
    int field_38;
    unsigned lastTag;                               // 0x3c
    unsigned readOnlyCount;                         // 0x40
};
DPCState *sub_102342d0();
tagSYM *sub_10230390();
extern "C" tagSYM *sub_10234300(unsigned tag, TagInfoMap *tags);
unsigned sub_10234380(Tuple *instr, Tuple *src, Tuple **def);
tagBV *FbvCreate(tagMEMPOOL, unsigned long);
__declspec(noreturn) void assert(const unsigned short *, int);

#define ASSERT_AT(line, condition) \
    if (!(condition)) \
        assert(L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2dpc.cpp", line)

// Reads the buffer intrinsic's two constants; gives back the buffer's symbol, a new one when `create` is set.
// @ 0x10236040 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
tagSYM *sub_10236040(Tuple *t, int create, TagInfoMap *tags)
{
    unsigned values[2];
    DPCState *state = sub_102342d0();
    int count = 0;
    Tuple *next;
    for (Tuple *src = t->src; src; src = next) {
        next = src->next;
        Tuple *def = 0;
        values[count++] = sub_10234380(t, src, &def);
        if (def) {
            Tuple::Remove(def, 0);
            Tuple::ReplaceSrc(t, src, Tuple::MakeIntConst(src->type, values[count - 1]));
        }
    }
    ASSERT_AT(0x3f4, count == 2);
    if (create) {
        ptrInfo info;
        ptrInfo &r = info;                          // the reference gives info its stack slot beside the pair's
        r.field_0 = 1;
        info.readOnly = 0;
        if (values[0] == 0) {
            state->readOnlyCount++;
            info.mode = 0;
            info.readOnly = 1;
        } else {
            info.mode = 1;
        }
        info.unused = 0;
        if (values[1] > state->lastTag)
            state->lastTag = values[1];
        tagSYM *sym = sub_10230390();
        info.sym = sym;
        tags->insert(std::pair<unsigned, ptrInfo>(values[1], info));
        return sym;
    }
    return sub_10234300(values[1], tags);
}

// Records that the first tag stands for the second, and removes the intrinsic.
// @ 0x10236160 forced conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; shrinkwrap off
void sub_10236160(Tuple *t, TagMap *tags)
{
    unsigned values[2];
    int count = 0;
    for (Tuple *src = t->src; src; src = src->next) {
        Tuple *def = 0;
        values[count++] = sub_10234380(t, src, &def);
        if (def)
            Tuple::Remove(def, 0);
    }
    tags->insert(std::pair<unsigned, unsigned>(values[0], values[1]));
    Tuple::Remove(t, 0);
}

// Takes the constant buffer's symbol, slot and bounds from the intrinsic, and removes it.
// @ 0x102361d0 forced 0,1,2,5,6,8,9,10,11,12,13,14,15,16,17,19,3,4,18,7; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; counts entry=0 fill; speed off
void sub_102361d0(Tuple *t)
{
    Tuple *def = 0;
    Tuple *src = t->src;
    if (SymbolKind(src) && src->sym->def) {
        def = Tuple::FindDefSym(t, src->sym, 0);
        ASSERT_AT(0x4a6, def->opcode == 0x50d);
        src = def->src;
    }
    ASSERT_AT(0x4a9, src->kind == 3);
    tagSYM *sym = src->sym;
    sub_102342d0()->constants = sym->base;
    if (def)
        Tuple::Remove(def, 0);
    unsigned values[3];
    int count = 0;
    for (src = t->src; src; src = src->next) {
        if (src != t->src) {
            Tuple *operand = 0;
            values[count++] = sub_10234380(t, src, &operand);
            if (operand)
                Tuple::Remove(operand, 0);
        }
    }
    sub_102342d0()->slot = values[0];
    sub_102342d0()->first = values[1];
    sub_102342d0()->last = values[2];
    ASSERT_AT(0x4c1, sub_102342d0()->first <= sub_102342d0()->last);
    tagBV *written = FbvCreate(Permanent, sub_102342d0()->constants->size / 4);
    sub_102342d0()->written = written;
    Tuple::Remove(t, 0);
}
