// build: /GS
// Writes one def-range record (S_DEFRANGE_*) of a local: where the variable lives, over one stretch of code with gaps.
// The original has no exception frame although `gaps` has a destructor: its calls are known not to throw.
// A file of its own: the original calls Append, GenerateReloc and the generator's other methods.
#include <string.h>
#include <stddef.h>
#pragma intrinsic(memset)
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x70];
    unsigned long debugStart;                       // 0x70
    unsigned long debugEnd;                         // 0x74
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0xe8];
    tagSYMBOL *coldSymbol;                          // 0xec: the separated part of the function
    unsigned coldStart;                             // 0xf0
    unsigned coldLength;                            // 0xf4
};
struct CV_LVAR_ADDR_RANGE {
    unsigned long offStart;
    unsigned short isectStart;
    unsigned short cbRange;
};
struct CV_LVAR_ADDR_GAP {
    unsigned short gapStartOffset;
    unsigned short cbRange;
};
enum SYM_ENUM_e {
    S_DEFRANGE_REGISTER = 0x1141,
    S_DEFRANGE_FRAMEPOINTER_REL = 0x1142,
    S_DEFRANGE_SUBFIELD_REGISTER = 0x1143,
    S_DEFRANGE_REGISTER_REL = 0x1145
};
struct CV_RANGEATTR {
    unsigned short maybe : 1;
    unsigned short padding : 15;
};
struct DEFRANGESYMREGISTER {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned short reg;
    CV_RANGEATTR attr;
    CV_LVAR_ADDR_RANGE range;                       // the gaps follow it
};
struct DEFRANGESYMFRAMEPOINTERREL {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned long offFramePointer;
    CV_LVAR_ADDR_RANGE range;
};
struct DEFRANGESYMSUBFIELDREGISTER {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned short reg;
    CV_RANGEATTR attr;
    unsigned long offParent : 12;
    unsigned long padding : 20;
    CV_LVAR_ADDR_RANGE range;
};
struct DEFRANGESYMREGISTERREL {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned short baseReg;
    unsigned short spilledUdtMember : 1;
    unsigned short padding : 3;
    unsigned short offsetParent : 12;
    unsigned long offBasePointer;
    CV_LVAR_ADDR_RANGE range;
};
void __fastcall UnpackUdtMember(DEFRANGESYMREGISTERREL &rec, unsigned packed) throw();

namespace CPPCollectionClasses {
template<int Pool> class PooledMemoryAllocator {};
// Storage that starts inside the object and moves to the pool when it grows.
template<unsigned N, class A> class Buffer {
public:
    char *data;                                     // 0x00
    unsigned length;
    unsigned capacity;
    bool pooled;                                    // 0x0c
    char storage[N];
    Buffer() throw();
    // the byte 8 before a pool block marks it free
    ~Buffer() { if (pooled && data) data[-8] = 0; }
};
template<class T, unsigned N, class A> class Array : public Buffer<N * sizeof(T), A> {
public:
    unsigned count;
    Array() : count(0) {}
    // the `if` keeps the test of a loop in one place
    bool Contains(unsigned i) const { if (i < count) return true; return false; }
    void Append(const T &item) throw();
    void Append(const T *const items, unsigned n) throw();
    T &operator[](unsigned i) { return ((T *)this->data)[i]; }
};
}
namespace OptDbg { class CDbgInfoGenerator; }
namespace DebugInfoClasses {
class DebugSSubsection {
    friend class OptDbg::CDbgInfoGenerator;
public:
    int field_0;
    CPPCollectionClasses::Array<unsigned char, 0x400, CPPCollectionClasses::PooledMemoryAllocator<0> > buffer;
protected:
    void GenerateReloc(int kind, tagSYMBOL *symbol, tagSYMBOL *base) throw();
};
class DebugSOptimizedCodeSymbols {
public:
    virtual void EnterInlinee();
    DebugSSubsection sub;
};
}
struct DebugState {
    char field_0[0x107f4];
    unsigned field_107f4;
};
extern __declspec(thread) DebugState tls_8;
static __forceinline DebugState *State()
{
    DebugState *state = &tls_8;
    __assume(state != 0);
    return state;
}

namespace OptDbg {
template<class T, unsigned N> class Array {
public:
    T *data;
    unsigned length;
    unsigned capacity;
    bool pooled;
    char storage[N * sizeof(T)];
    unsigned count;                                 // 0x210
};
class CDbgInfoGenerator {
protected:
    virtual void CollectBinaryAnnotation();
    void GenerateDefRangeSym(SYM_ENUM_e type, unsigned packed, unsigned offset,
        Array<CV_LVAR_ADDR_RANGE, 0x40> &ranges, tagSYMBOL *symbol);
    void GenerateOnStackFullRangeRecord(long offset) throw();
private:
    void EmitSavedSepCodeSymInfo() throw();
public:
    DebugInfoClasses::DebugSOptimizedCodeSymbols *syms;
    void *inlinees[3];
    tagFUNC *func;                                  // 0x14
    char field_18[0x20];
    int sepCode;                                    // 0x38: a record of the separated code is held back
    unsigned long sepCodeOffset;                    // 0x3c
};

// The assertion on the value keeps it a value of its own, loaded before the comparison.
static __forceinline unsigned long DebugStart(const tagSYMBOL *symbol) { unsigned long n = symbol->debugStart; __assume(n != ~0u); return n; }
// @ 0x101dc2c0 forced frame align pad
void CDbgInfoGenerator::GenerateDefRangeSym(SYM_ENUM_e type, unsigned packed, unsigned offset,
    Array<CV_LVAR_ADDR_RANGE, 0x40> &ranges, tagSYMBOL *symbol)
{
    CV_LVAR_ADDR_RANGE *range = ranges.data;
    unsigned count = ranges.count;
    CPPCollectionClasses::Array<CV_LVAR_ADDR_GAP, 0x40, CPPCollectionClasses::PooledMemoryAllocator<8> > gaps;
    // the ranges become one range with gaps
    int start = range->offStart;
    int length = range->cbRange;
    for (unsigned i = 1; i < count; i++) {
        int between = range[i].offStart - length - start;
        if (between > 0) {
            CV_LVAR_ADDR_GAP gap;
            gap.gapStartOffset = (unsigned short)length;
            gap.cbRange = (unsigned short)between;
            gaps.Append(gap);
        }
        // written out twice: the original steps a pointer to cbRange, which takes two uses of it
        if (range[i].cbRange + between > 0)
            length += range[i].cbRange + between;
    }
    range->cbRange = (unsigned short)length;
    unsigned gapSize = gaps.count * sizeof(CV_LVAR_ADDR_GAP);
    if (type == S_DEFRANGE_FRAMEPOINTER_REL && func->symbol == symbol &&
        (!func->coldLength || (sepCode && offset == sepCodeOffset)) && gapSize == 0 &&
        range->offStart <= DebugStart(symbol) && range->cbRange >= symbol->debugEnd) {
        GenerateOnStackFullRangeRecord(offset);
        sepCode = 0;
        return;
    }
    EmitSavedSepCodeSymInfo();
    switch (type) {
    case S_DEFRANGE_REGISTER: {
        DEFRANGESYMREGISTER rec;
        memset(&rec, 0, sizeof(rec));
        rec.reclen = (unsigned short)(sizeof(rec) - sizeof(rec.reclen) + gapSize);
        rec.rectyp = S_DEFRANGE_REGISTER;
        rec.reg = (unsigned short)packed;
        rec.attr.maybe = packed >> 16;
        syms->sub.buffer.Append((const unsigned char *)&rec, offsetof(DEFRANGESYMREGISTER, range));
        break;
    }
    case S_DEFRANGE_FRAMEPOINTER_REL: {
        if (symbol == func->coldSymbol && range->cbRange == func->coldLength && gapSize == 0 &&
            State()->field_107f4 <= 1) {
            sepCode = 1;
            sepCodeOffset = offset;
            return;
        }
        DEFRANGESYMFRAMEPOINTERREL rec;
        memset(&rec, 0, sizeof(rec));
        rec.reclen = (unsigned short)(sizeof(rec) - sizeof(rec.reclen) + gapSize);
        rec.rectyp = S_DEFRANGE_FRAMEPOINTER_REL;
        rec.offFramePointer = offset;
        syms->sub.buffer.Append((const unsigned char *)&rec, offsetof(DEFRANGESYMFRAMEPOINTERREL, range));
        break;
    }
    case S_DEFRANGE_SUBFIELD_REGISTER: {
        DEFRANGESYMSUBFIELDREGISTER rec;
        memset(&rec, 0, sizeof(rec));
        rec.reclen = (unsigned short)(sizeof(rec) - sizeof(rec.reclen) + gapSize);
        rec.rectyp = S_DEFRANGE_SUBFIELD_REGISTER;
        rec.reg = (unsigned short)packed;
        rec.attr.maybe = packed >> 16;
        rec.offParent = offset;
        syms->sub.buffer.Append((const unsigned char *)&rec, offsetof(DEFRANGESYMSUBFIELDREGISTER, range));
        break;
    }
    default: {
        DEFRANGESYMREGISTERREL rec;
        memset(&rec, 0, sizeof(rec));
        rec.reclen = (unsigned short)(sizeof(rec) - sizeof(rec.reclen) + gapSize);
        rec.rectyp = S_DEFRANGE_REGISTER_REL;
        rec.offBasePointer = offset;
        UnpackUdtMember(rec, packed);
        syms->sub.buffer.Append((const unsigned char *)&rec, offsetof(DEFRANGESYMREGISTERREL, range));
        break;
    }
    }
    syms->sub.GenerateReloc(0, symbol, 0);
    syms->sub.buffer.Append((const unsigned char *)range, sizeof(*range));
    for (unsigned i = 0; gaps.Contains(i); i++)
        syms->sub.buffer.Append((const unsigned char *)&gaps[i], sizeof(CV_LVAR_ADDR_GAP));
}
}
