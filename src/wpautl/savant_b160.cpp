// build: /GS
// Functions of wpautl.obj, dbg.obj and p2symtab.obj brought together in one file.
// Each object sees its own layout of the shared records, so the dbg and p2symtab
// parts below declare what they need themselves.

#include "tuple.h"
#include "buffer.h"
#include <malloc.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;

extern const unsigned char TupCCInverse[];

struct tagMOD;

// The compiler's symbol record, as the functions here read it.
struct tagSYMBOL {
    void *field_0;              // 0x00
    unsigned field_4;           // 0x04
    tagMOD *module;            // 0x08
    char field_c[0xc];
    unsigned long offset;      // 0x18
    unsigned field_1c;         // 0x1c
    unsigned flags;            // 0x20
    char field_24[0x30];
    void *field_54;            // 0x54
};

// ---------------------------------------------------------------------------
// wpautl.obj: the range parameter summaries of a function.
// ---------------------------------------------------------------------------

// The parameter summaries of a call graph entry: one range descriptor list per parameter.
struct tagWPACONSTINFO {
    unsigned char kind;         // 0x00
    char field_1[7];
    union {
        __int64 integer;
        struct s_realt *real;
        tagSYMBOL *symbol;
    };
};

struct tagWPARANGEDESC {
    tagWPARANGEDESC *next;      // 0x00
    int field_4;                // 0x04
    tagWPACONSTINFO low;        // 0x08
    tagWPACONSTINFO high;       // 0x18
    unsigned char condition;    // 0x28
    unsigned char field_29;     // 0x29
    char field_2a[6];           // 0x2a
};

struct tagWPARANGEPARAMINFO {
    unsigned char param;        // 0x00
    tagWPARANGEDESC *range;     // 0x04
};

struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;               // 0x1c
};

struct tagFLOWGRAPH {
    tagBLOCK *blocks;           // 0x00
};

struct tagFUNC {
    tagSYMBOL *symbol;          // 0x00
    int field_4;                // 0x04
    tagFLOWGRAPH *graph;        // 0x08
};

tagWPARANGEPARAMINFO *WpaEntryRangeParamInfo(tagSYMBOL *);
int WpaWpaParamHasRange(unsigned param, tagSYMBOL *sym, unsigned char *index);
void WpaClearRangeParamInfo(unsigned char param, tagWPARANGEPARAMINFO *ranges);
Tuple *WpaGenRangeAssume(Tuple *instr, Tuple *value, TupleType type, unsigned char cc);
// Tuple::MakeUserAddr (0x10048030), a static member of Tuple that tuple.h does not declare.
Tuple *sub_10048030(tagSYMBOL *sym);

// @ 0x100ce6a0 forced 0,1,38,2,3,7,37,8,35,36,9,10,11,12,23,24,25,27,28,30,31,32,33,34,26,29/4,5,6,13,14,15,16,17,18,19,20,21,22
void __fastcall WpaGenRangeParamInfoUse(tagFUNC *func)
{
    unsigned char param = 1;
    if (PogoMasterFlag.value == 1)
        return;
    tagSYMBOL *sym = func->symbol;
    tagWPARANGEPARAMINFO *ranges = WpaEntryRangeParamInfo(sym);
    if (!ranges || !ranges->param)
        return;
    Tuple *next = Tuple::FindNext(func->graph->blocks->first, 0x17);
    unsigned char index;
    if (func->field_4) {
        if (WpaWpaParamHasRange(param, sym, &index))
            WpaClearRangeParamInfo(index, ranges);
        param = 2;
    }
    for (Tuple *p = next->parameters; p; p = p->next) {
        if (WpaWpaParamHasRange(param, sym, &index)) {
            TupleType type = p->type;
            for (tagWPARANGEDESC *desc = ranges[index].range; desc; desc = desc->next) {
                if (!desc->condition)
                    continue;
                Tuple *value;
                switch (desc->low.kind) {
                case 1:
                    value = Tuple::MakeIntConst(type, desc->condition == 6 || desc->condition == 4
                                                         ? desc->low.integer : desc->high.integer);
                    break;
                case 2:
                    value = Tuple::MakeFloatConst(type, desc->condition == 4 || desc->condition == 6
                                                          ? desc->low.real : desc->high.real);
                    break;
                case 3:
                    value = sub_10048030(desc->low.symbol);
                    break;
                case 4:
                    value = sub_10048030(desc->low.symbol);
                    break;
                default:
                    value = Tuple::MakeUserVar(desc->low.symbol);
                    break;
                }
                unsigned char cc = (desc->field_29 & 1) ? desc->condition : TupCCInverse[desc->condition];
                Tuple::InsertAfter(next, WpaGenRangeAssume(p, value, type, cc));
            }
        }
        if (++param == 0xfe)
            return;
    }
}

// ---------------------------------------------------------------------------
// dbg.obj: emitting a debug section.
// ---------------------------------------------------------------------------

struct tagMOD;

struct DATABUF {
    char field_0[8];
    unsigned size;             // 0x08
    void Write(const char *, unsigned, int, unsigned char);
    void FixFarOffset48(unsigned long, tagSYMBOL *);
    void FixTokenOffset(unsigned long, tagSYMBOL *, unsigned char);
};
DATABUF *CoffGetDataBuffer(tagSYMBOL *, int);

extern AccessControlled<void (__fastcall *)(tagSYMBOL *), ValidateNoWorkerWrite> obj_setcurrent;
extern AccessControlled<void (__fastcall *)(const char *, unsigned), ValidateNoWorkerWrite> obj_mbyte;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *), ValidateNoWorkerWrite> obj_fixfaroffset48;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, tagSYMBOL *, DATABUF *),
                         ValidateNoWorkerWrite> obj_fix2faroffsets48;
extern AccessControlled<void (__fastcall *)(unsigned long, tagSYMBOL *, unsigned char),
                         ValidateNoWorkerWrite> obj_fixTokenOffset;

// The debug-info state object at TLS offset 8, and the module pointer at 0x850.
struct DbgThreadState {
    char field_0[0x6e4];
    int field_6e4;                    // 0x6e4
    char field_6e8[0x848 - 0x6e8];
    tagMOD *field_848;               // 0x848: the module pointer, TLS 0x850
    char field_84c[0x58e8 - 0x84c];
    unsigned char field_58e8;         // 0x58e8
};
extern "C" unsigned long __readfsdword(unsigned long);
extern "C" int _tls_index;
extern __declspec(thread) DbgThreadState tls_8;
extern __declspec(thread) tagMOD *tls_850;

namespace DebugInfoClasses {

using CPPCollectionClasses::Array;
using CPPCollectionClasses::Buffer;
using CPPCollectionClasses::GrowableBuffer;

// An array whose element count can be read.
template<class T, int N, class Alloc>
class DbgArray : public Array<T, N, Alloc> {
public:
    __forceinline unsigned Count() const { return this->count; }
};

// One relocation of the bytes emitted so far.
struct Relocation {
    unsigned kind;              // 0x00: 0 fix up, 1 two far offsets, 2 token
    unsigned offset;            // 0x04: offset in the section
    tagSYMBOL *symbol;          // 0x08
    tagSYMBOL *target;          // 0x0c
};

struct DebugSSectionWriter {
    tagSYMBOL *section;                                 // 0x00
    DbgArray<unsigned char, 4096, PoolAlloc4> bytes;    // 0x04
    DbgArray<Relocation, 64, PoolAlloc0> relocations;    // 0x1018
    unsigned long EmitSection();
};

// The loop and the first test use `debug`, a second name for the state pointer: c2 drops a null test of the pointer it
// has already read through.
// @ 0x101198d0 forced 0,2,3,4,6,7,8,16,17,18,20,21,22,19,5,1/9,10,11,12,13,14,15; copyprop L10#1 off; copyprop L25#2 off; copyprop L34#2 off; counts entry=0 bi@45.0=0:0:0 fill; speed off; reg _this$1 edi; reg t310 edx
unsigned long DebugSSectionWriter::EmitSection()
{
    DbgThreadState *state = &tls_8;
    tagMOD *saved = state->field_848;
    DbgThreadState *debug = state;
    if (!section)
        return 0;
    unsigned long result = 0;
    const char *data = (const char *)bytes.data;
    DATABUF *buf = 0;
    if (debug && debug->field_6e4) {
        buf = CoffGetDataBuffer(section, 1);
        buf->Write(data, bytes.Count(), 0, state->field_58e8);
    } else {
        obj_setcurrent.value(section);
        result = section->offset;
        obj_mbyte.value(data, bytes.Count());
        section->offset += bytes.Count();
    }
    for (unsigned i = 0; i < relocations.Count(); i++) {
        Relocation *r = &((Relocation *)relocations.data)[i];
        unsigned offset = r->offset - bytes.Count();
        tls_850 = r->symbol->module;
        switch (r->kind) {
        case 0:
            if (debug && debug->field_6e4)
                buf->FixFarOffset48(offset, r->symbol);
            else
                obj_fixfaroffset48.value(offset, r->symbol);
            break;
        case 1:
            obj_fix2faroffsets48.value(offset, r->symbol, r->target, buf);
            break;
        case 2:
            if (debug && debug->field_6e4)
                buf->FixTokenOffset(offset, r->symbol, offset);
            else
                obj_fixTokenOffset.value(offset, r->symbol, 1);
            break;
        }
    }
    tls_850 = saved;
    return result;
}

}

// ---------------------------------------------------------------------------
// p2symtab.obj: the symbol of a C++/CLI method, from its metadata signature.
// ---------------------------------------------------------------------------

struct tagSYM;
struct tagCILMETASCOPE {
    int field_0;
};

// The signature of a COR method: a count and that many bytes.
struct tagCORSIG {
    unsigned count;             // 0x00
    char data[];                // 0x04
};

// What getmem puts behind tagSYMBOL::field_54.
struct CorMethodInfo {
    char field_0[0x10];
    unsigned method;            // 0x10
    unsigned char field_14;     // 0x14
};

// The compiler's global state, at TLS 0x850.
struct tagGLOBALSTATE {
    char field_0[0x2f4];
    tagCILMETASCOPE scope;      // 0x2f4
};

// The thread block, reached through fs:[0x2c][tls_index].
struct DbgThreadBlock {
    char field_0[0x850];
    tagGLOBALSTATE *globalState; // 0x850
};

class NoValidation;
extern AccessControlled<int, NoValidation> IsCorModule;
extern const char g_1002a7bc[];                  // "%s(%s)"
extern const unsigned short g_10018870[];        // the file name assert reports
extern "C" unsigned long __readfsdword(unsigned long);
extern int tls_index;

char *IMetaMakePrettyName(const unsigned short *, const unsigned short *);
tagSYMBOL *libentry(const char *, int, unsigned long);
void IMetaGetSystemMethod(tagCILMETASCOPE *, const unsigned short *, const unsigned short *, void *, int, unsigned *);
char *getmem(unsigned pool, unsigned size);
unsigned WvmWriteSig(unsigned char *buf, unsigned long size, tagSYM *sym);
void assert(const unsigned short *expr, int line);


