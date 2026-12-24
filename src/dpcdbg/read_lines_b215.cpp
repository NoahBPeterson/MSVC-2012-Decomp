// build: ltcg /GS /Zc:wchar_t-
// dpcdbg.obj: reading the line numbers of a shader's kernel from its PDB.
typedef unsigned short wchar;
char *getmem(unsigned pool, unsigned size);
extern "C" __declspec(dllimport) wchar *__stdcall PathFindFileNameW(const wchar *);
extern "C" __declspec(dllimport) wchar *__cdecl wcsstr(const wchar *, const wchar *);

// CodeView's CV_Line_t and CV_Column_t.
struct CV_Line_t {
    unsigned long offset;
    unsigned long linenumStart : 24;
    unsigned long deltaLineEnd : 7;
    unsigned long fStatement : 1;
};
struct CV_Column_t {
    unsigned short offColumnStart;
    unsigned short offColumnEnd;
};
struct EnumLines {
    virtual void release();
    virtual void reset();
    virtual int next();
    virtual void f3();
    virtual bool getLines(unsigned long *file, unsigned long *offset, unsigned short *section, unsigned long *size,
                          unsigned long *count, CV_Line_t *lines, CV_Column_t *columns);
};
struct Mod {
    virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4(); virtual void f5();
    virtual void f6(); virtual void f7(); virtual void f8(); virtual void f9(); virtual void f10(); virtual void f11();
    virtual void f12(); virtual void f13(); virtual void f14(); virtual void f15(); virtual void f16(); virtual void f17();
    virtual void f18(); virtual void f19(); virtual void f20(); virtual void f21(); virtual void f22(); virtual void f23();
    virtual void f24(); virtual void f25();
    virtual bool GetEnumLines(EnumLines **lines);
    virtual bool QueryLineFlags(unsigned long *flags);
    virtual bool QueryFileNameInfo(unsigned long file, wchar *name, unsigned long *nameLength, unsigned long *checksumType,
                                   unsigned char *checksum, unsigned long *checksumSize);
};
enum { CV_LINES_HAVE_COLUMNS = 1 };

struct HLSLCodeLoc {
    unsigned a, b;                                  // line and column
    static int __fastcall Compare(const HLSLCodeLoc &, const HLSLCodeLoc &);
};
// Its body is in dpcdbg/code_loc.cpp.
__declspec(noinline) int __fastcall HLSLCodeLoc::Compare(const HLSLCodeLoc &x, const HLSLCodeLoc &y)
{
    if (x.a == y.a && x.b == y.b) return 0;
    if (x.a > y.a || (x.a == y.a && x.b > y.b)) return 1;
    return -1;
}

namespace DebugInfoClasses { class HLSLDbgInfo; }

// The predicate of the sort, a lambda in the original: its call operator is in dpcdbg/line_sort.cpp.
#pragma warning(disable:4483)
class __identifier("<lambda_53d39d4999d34b578cbad2d75efc5e04>") {
public:
    const DebugInfoClasses::HLSLDbgInfo *table;
    __forceinline __identifier("<lambda_53d39d4999d34b578cbad2d75efc5e04>")(const DebugInfoClasses::HLSLDbgInfo *t) : table(t) {}
};
typedef __identifier("<lambda_53d39d4999d34b578cbad2d75efc5e04>") LineOrder;
namespace std { template <class It, class Pr> void sort(It first, It last, Pr less); }

namespace DebugInfoClasses {
class HLSLDbgInfo {
    unsigned long count;                            // 0
    CV_Line_t *lines;                               // 4
    CV_Column_t *columns;                           // 8
    unsigned *order;                                // 0xc: the lines by source position
    HLSLCodeLoc *keys;                              // 0x10: the furthest end of a line up to that place in the order
    unsigned long offsetBase;                       // 0x14
    unsigned endOffset;                             // 0x18
    bool ReadLineNumberInfo(Mod *mod);
};

// @ 0x1023fd20 forced frame align pad; speed off; counts entry=0 fill; order 11 12 < 10 < 13 < 11
bool HLSLDbgInfo::ReadLineNumberInfo(Mod *mod)
{
    unsigned long flags;
    flags = mod->QueryLineFlags(&flags) ? flags : 0;
    bool found = false;
    EnumLines *blocks;
    if (mod->GetEnumLines(&blocks)) {
        while (!found && blocks->next()) {
            unsigned long file, offset, size, lineCount;
            unsigned short section;
            if (blocks->getLines(&file, &offset, &section, &size, &lineCount, 0, 0) && lineCount > 0) {
                wchar name[260];
                unsigned char checksum[256];
                unsigned long nameLength = 260, checksumSize = sizeof(checksum), checksumType;
                if (mod->QueryFileNameInfo(file, name, &nameLength, &checksumType, checksum, &checksumSize)) {
                    wchar *base = PathFindFileNameW(name);
                    if (base && wcsstr(base, L"CppAMP_kernel")) {
                        count = lineCount;
                        lines = (CV_Line_t *)getmem(8, count * sizeof(CV_Line_t));
                        columns = (flags & CV_LINES_HAVE_COLUMNS) ? (CV_Column_t *)getmem(8, count * sizeof(CV_Column_t)) : 0;
                        blocks->getLines(&file, &offsetBase, &section, &size, &count, lines, columns);
                        // In steps with assertions between them: as one sum c2 adds offsetBase before size.
                        unsigned long at = lines[0].offset + size; __assume(this != 0);
                        at += offsetBase; __assume(this != 0);
                        endOffset = at;

                        order = (unsigned *)getmem(8, count * sizeof(unsigned));
                        for (unsigned i = 0; i < count; ++i)
                            order[i] = i;
                        std::sort(order, order + count, LineOrder(this));

                        keys = (HLSLCodeLoc *)getmem(8, count * sizeof(HLSLCodeLoc));
                        HLSLCodeLoc furthest = { 1, 1 };
                        for (unsigned i = 0; i < count; ++i) {
                            unsigned k = order[i];
                            HLSLCodeLoc end;
                            end.a = lines[k].linenumStart + lines[k].deltaLineEnd;
                            end.b = columns[k].offColumnEnd;
                            if (HLSLCodeLoc::Compare(end, furthest) > 0)
                                furthest = end;
                            keys[i] = furthest;
                        }
                        found = true;
                    }
                }
            }
        }
        blocks->release();
    }
    return found;
}
}
