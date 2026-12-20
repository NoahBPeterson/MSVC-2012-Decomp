// DPC debug info: one DEFRANGESYM record, copied in pieces with a relocation to the function symbol.
struct tagSYMBOL;
struct tagFUNC { tagSYMBOL *sym; };   // only the first member is read here

struct DEFRANGESYMHLSL {
    unsigned short reclen;            // +0
    unsigned short rectyp;            // +2
    char field_4[8];                  // +4
    char field_c[1];                  // +0xc, the ranges that follow
};

namespace DebugInfoClasses {

struct SymbolBuffer {
    void Append(const unsigned char *data, unsigned size);   // Array<unsigned char>::Append(const E*, unsigned)
};
struct DebugSSubsection {
    void *field_0;
    void GenerateReloc(int, tagSYMBOL *, tagSYMBOL *);
};
struct DPCSymbols {
    char vptr[4];
    DebugSSubsection subsection;      // +4
    SymbolBuffer buffer;              // +8
};
struct DPCDebugSSymbols { void UpdateOffset(); };

class CDPCDbgInfoGenerator {
    void *vptr;
    DPCSymbols *syms;                 // +4
    char field_8[0xc];                // +8
    tagFUNC *func;                    // +0x14
    char field_18[0x28];              // +0x18
    DPCDebugSSymbols *dpcSymbols;     // +0x40
    void AppendSymbolBytes(const void *data, unsigned size)
    {
        syms->buffer.Append(static_cast<const unsigned char *>(data), size);
    }
protected:
    void GenerateDefrangeSym(unsigned short, const DEFRANGESYMHLSL *);
};

// @ 0x1023eb90 open 96% frame: 4-byte alignment padding slot (push ecx/pop ecx) set by the link, not by the source; rest identical
void CDPCDbgInfoGenerator::GenerateDefrangeSym(unsigned short kind, const DEFRANGESYMHLSL *sym)
{
    AppendSymbolBytes(&sym->reclen, sizeof(sym->reclen));
    AppendSymbolBytes(&kind, sizeof(kind));
    AppendSymbolBytes(sym->field_4, sizeof(sym->field_4));
    syms->subsection.GenerateReloc(0, func->sym, 0);
    AppendSymbolBytes(sym->field_c, sym->reclen - sizeof(sym->field_4) - sizeof(sym->rectyp));
    dpcSymbols->UpdateOffset();
}
}
