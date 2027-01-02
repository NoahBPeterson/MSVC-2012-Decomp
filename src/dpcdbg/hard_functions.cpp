// Functions in this object file whose codegen I could not reproduce byte for byte.
struct tagLOCBLK;
struct tagSYMBOL;
namespace CodeViewInfo { class BinaryAnnotation; }

namespace DebugInfoClasses {
struct BytecodeRange {
    unsigned int a, b;
    // @ 0x1023dd80 exact
    bool operator<(const BytecodeRange &) const;
};
class CDPCDbgInfoGenerator {
    struct TupleBytecodeInfo {
        // @ 0x1023dda0 exact
        unsigned int a, b, c;
        bool operator<(const TupleBytecodeInfo &) const;
    };
    unsigned long GetCrossScopeTI(tagSYMBOL *, tagLOCBLK *);
};
struct DPCDebugSSymbols {
    void db_typedef(tagSYMBOL *, unsigned long);
};
}

bool DebugInfoClasses::BytecodeRange::operator<(const BytecodeRange &o) const {
    if (a != o.a) return a < o.a;
    return b < o.b;
}
bool DebugInfoClasses::CDPCDbgInfoGenerator::TupleBytecodeInfo::operator<(const TupleBytecodeInfo &o) const {
    if (a == o.a) {
        if (b == o.b)
            return c < o.c;
        return b < o.b;
    }
    return a < o.a;
}
unsigned long DebugInfoClasses::CDPCDbgInfoGenerator::GetCrossScopeTI(tagSYMBOL *, tagLOCBLK *) { return 0; }
void DebugInfoClasses::DPCDebugSSymbols::db_typedef(tagSYMBOL *, unsigned long) {}

struct CMemoryIStream {
    virtual unsigned long __stdcall Release();
};
unsigned long __stdcall CMemoryIStream::Release() { return 0; }
