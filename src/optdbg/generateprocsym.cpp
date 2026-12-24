// build: /GS
// Writes the S_GPROC32/S_LPROC32 record (or its ID form) that opens the debug symbols of a function.
// A file of its own: the generator's other methods live in other files.
#include <string.h>
#include <stddef.h>
#pragma intrinsic(strlen, memset)

class BottomUpInformation {
public:
    bool get_ipIsNoReturn();
};
struct tagINLINEINFO { char field_0[0x50]; BottomUpInformation bottomUp; };   // 0x50
#pragma pack(push, 1)
struct tagSYMBOL {
    char field_0[0x20];
    unsigned char flags20;                          // 0x20: 0x80 marks a function that does not return
    char field_21[0xb];
    unsigned long typeIndex;                        // 0x2c
    char field_30[4];
    unsigned char storage;                          // 0x34
    char field_35[6];
    unsigned flags3b;                               // 0x3b: bits 5..8 are the kind; 0x8000 an inlinable body
    char field_3f[0x19];
    tagINLINEINFO *inlineInfo;                      // 0x58
    unsigned flags5c;                               // 0x5c: bit 23 marks __declspec(noinline)
    char field_60[0x10];
    unsigned long debugStart;                       // 0x70
    unsigned long debugEnd;                         // 0x74
};
#pragma pack(pop)
struct tagFUNC {
    tagSYMBOL *symbol;
    char field_4[0x68];
    unsigned long length;                           // 0x6c
    char field_70[0x74];
    unsigned flags;                                 // 0xe4: bit 13 a frame pointer is omitted... bit 19 no-return analysis off
};
namespace CPPCollectionClasses {
template<int Pool> class PooledMemoryAllocator {};
template<class T, unsigned N, class A> class Array {
public:
    void Append(const T *const items, unsigned n);
};
}
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> EmitIDRefProcSym;

namespace OptDbg { class CDbgInfoGenerator; }
namespace DebugInfoClasses {
class DebugSSubsection {
    friend class OptDbg::CDbgInfoGenerator;
public:
    int field_0;
    CPPCollectionClasses::Array<unsigned char, 0x400, CPPCollectionClasses::PooledMemoryAllocator<0> > buffer;
protected:
    void GenerateReloc(int kind, tagSYMBOL *symbol, tagSYMBOL *base);
};
class DebugSOptimizedCodeSymbols {
public:
    virtual void EnterInlinee();
    DebugSSubsection sub;
};
}

struct CV_PROCFLAGS {
    unsigned char CV_PFLAG_NOFPO : 1;
    unsigned char CV_PFLAG_INT : 1;
    unsigned char CV_PFLAG_FAR : 1;
    unsigned char CV_PFLAG_NEVER : 1;
    unsigned char CV_PFLAG_NOTREACHED : 1;
    unsigned char CV_PFLAG_CUST_CALL : 1;
    unsigned char CV_PFLAG_NOINLINE : 1;
    unsigned char CV_PFLAG_OPTDBGINFO : 1;
};
struct PROCSYM32 {
    unsigned short reclen;
    unsigned short rectyp;
    unsigned long pParent;
    unsigned long pEnd;
    unsigned long pNext;
    unsigned long len;
    unsigned long DbgStart;
    unsigned long DbgEnd;
    unsigned long typind;
    unsigned long off;                              // 0x20
    unsigned short seg;
    CV_PROCFLAGS flags;
    unsigned char name[1];
};

char *__fastcall und_name_aux(tagSYMBOL *symbol, int, int);

namespace OptDbg {
class CDbgInfoGenerator {
protected:
    virtual void CollectBinaryAnnotation();
public:
    void GenerateProcSym();
    DebugInfoClasses::DebugSOptimizedCodeSymbols *syms;
    void *inlinees[3];
    tagFUNC *func;                                  // 0x14
};

// @ 0x101dc730 open 90% regalloc: with frame align pad only the flags byte differs: the original merges the no-return bit with the optimised-debug bit and inserts the no-inline bit last, with the symbol in eax
void CDbgInfoGenerator::GenerateProcSym()
{
    tagSYMBOL *symbol = func->symbol;
    char *name = und_name_aux(symbol, 0, 1);
    unsigned len = strlen(name) + 1;
    PROCSYM32 rec;
    memset(&rec, 0, sizeof(rec));
    rec.reclen = (unsigned short)(offsetof(PROCSYM32, name) - sizeof(rec.reclen) + len);
    if ((symbol->flags3b & 0x1e0) == 0xa0) {
        if (EmitIDRefProcSym.value)
            rec.rectyp = 0x1147;                    // S_LPROC32_ID
        else
            rec.rectyp = 0x1110;                    // S_LPROC32
    } else {
        if (EmitIDRefProcSym.value)
            rec.rectyp = 0x1146;                    // S_GPROC32_ID
        else
            rec.rectyp = 0x110f;                    // S_GPROC32
    }
    rec.pParent = 0;
    rec.pEnd = 0;
    rec.pNext = 0;
    rec.len = func->length;
    rec.DbgStart = symbol->debugStart;
    rec.DbgEnd = symbol->debugEnd;
    rec.typind = symbol->typeIndex;
    rec.off = 0;
    rec.seg = 0;
    CV_PROCFLAGS flags = {0};
    flags.CV_PFLAG_NOFPO = !(func->flags >> 13 & 1);
    flags.CV_PFLAG_NEVER = !(func->flags & 0x80000) &&
        ((func->symbol->flags20 & 0x80) ||
         (func->symbol->storage == 4 && (func->symbol->flags3b & 0x8000) &&
          func->symbol->inlineInfo->bottomUp.get_ipIsNoReturn()));
    flags.CV_PFLAG_OPTDBGINFO = 1;
    flags.CV_PFLAG_NOINLINE = symbol->flags5c >> 23 & 1;
    rec.flags = flags;
    syms->sub.buffer.Append((const unsigned char *)&rec, offsetof(PROCSYM32, off));
    syms->sub.GenerateReloc(0, symbol, 0);
    syms->sub.buffer.Append((const unsigned char *)&rec.off, 7);
    syms->sub.buffer.Append((const unsigned char *)name, len);
}
}
