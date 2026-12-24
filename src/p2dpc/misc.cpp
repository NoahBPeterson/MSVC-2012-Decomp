// build: /GS
// Miscellaneous p2dpc entry points.
#include "tuple.h"
#include "pool.h"
#include <map>

struct tagBLOCK_ {
    char field_0[0x1c];
    Tuple *first, *last;
};
struct BlockRange { tagBLOCK_ *first, *last; };
struct tagFUNC {
    char field_0[8];
    BlockRange *blocks;
    char field_c[0x3c];
    unsigned lineBase;
};
extern __declspec(thread) tagFUNC *tls_dccc;
extern __declspec(thread) unsigned tls_dcbc, tls_dcb0;

struct ptrInfo {
    int field_0;
    int mode;                            // 0x4
    int field_8;
    int unused, readOnly;                // 0xc, 0x10
    int field_14[3];
    tagSYM *sym;                         // 0x20
};
typedef std::map<unsigned, ptrInfo, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, ptrInfo> > > TagInfoMap;
typedef std::map<unsigned, unsigned, std::less<unsigned>,
                 UTCPoolAllocator<0, std::pair<unsigned, unsigned> > > TagMap;


struct ShaderState {
    char field_0[0x1c];
    int field_1c;
    int numberedBuffers;                 // 0x20
    char field_24[0x28];
    int field_4c;
    int field_50;
    TagInfoMap *tagInfo;                 // 0x54
    char field_58[0x28];
    TagMap *tagAliases;                  // 0x80
    Tuple *debugInfoTuple;               // 0x84
};

template <int N, class T> T *__fastcall Allocate();
ShaderState *sub_102342d0();
int IsDPDebugInfoGenerationEnabled();
extern "C" void sub_1022c1f0(Tuple *operand);
extern "C" tagSYM *sub_10236040(Tuple *t, int create, TagInfoMap *tags);
extern "C" void sub_10236160(Tuple *t, TagMap *tags);
extern "C" void sub_102361d0(Tuple *t);
extern "C" void sub_10236310(Tuple *t);
extern "C" void sub_10236360(Tuple *t);
extern "C" tagSYM *sub_10236440(Tuple *t, int create, TagInfoMap *tags);
extern "C" void sub_10236640(tagSYM *sym, Tuple *t);

// @ 0x1022cb00 forced frame align on; reg t322 edx; prio tagInfo first; reg tagInfo ebx
// Collects the buffer intrinsics of the stub into the two tag maps and reports static
// operands until the context check intrinsic says to stop.
void DPProcessStubBufferInfoAndContextErrorCheck(tagFUNC *fn)
{
    TagInfoMap *tagInfo = Allocate<0, TagInfoMap>();
    TagMap *tagAliases = Allocate<0, TagMap>();
    int contextChecked = 0;
    Tuple *end = fn->blocks->last->last;
    for (Tuple *t = fn->blocks->first->first->next; t != end; ) {
        Tuple *next = t->next;
        tls_dcbc = t->line;
        if (t->line)
            tls_dcb0 = tls_dccc->lineBase + t->line;
        if (t->flags & TUPLE_IS_INSTR) {
            if (!contextChecked) {
                Tuple *opnd;
                for (opnd = t->dst; opnd; opnd = opnd->next)
                    sub_1022c1f0(opnd);
                for (opnd = t->src; opnd; opnd = opnd->next)
                    sub_1022c1f0(opnd);
            }
            if (t->kind == 0x12) {
                switch (t->intrinNum) {
                case 0x94b:
                    sub_10236360(t);
                    contextChecked = sub_102342d0()->field_1c;
                    break;
                case 0xb7b: {
                    tagSYM *sym = sub_10236440(t, 1, tagInfo);
                    if (!sub_102342d0()->numberedBuffers)
                        sub_10236640(sym, t);
                    break;
                }
                case 0x94c: {
                    tagSYM *sym = sub_10236040(t, 1, tagInfo);
                    if (!sub_102342d0()->numberedBuffers)
                        sub_10236640(sym, t);
                    break;
                }
                case 0x94d:
                    sub_10236160(t, tagAliases);
                    break;
                case 0x94e:
                    sub_102361d0(t);
                    break;
                case 0x94f:
                    sub_10236310(t);
                    break;
                case 0xb8a:
                    if (IsDPDebugInfoGenerationEnabled())
                        sub_102342d0()->debugInfoTuple = t;
                    break;
                }
            }
        }
        t = next;
    }
    sub_102342d0()->tagInfo = tagInfo;
    sub_102342d0()->tagAliases = tagAliases;
}

// @ 0x10237300 open other: needs the thread-local symbol flags and their exact offsets
void UseDwordAddressingMode(tagFUNC *) {}
