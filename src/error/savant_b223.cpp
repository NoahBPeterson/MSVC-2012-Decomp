// build: ltcg /Oi /GS /Zc:wchar_t-
// Functions of error.obj, p2symtab.obj and dbg.obj.
#include <stdarg.h>
#include <malloc.h>
#include <string.h>

extern int ___security_cookie;
extern "C" {
void __cdecl __security_check_cookie(void *);
__declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int, unsigned long, const char *, int, unsigned short *, int);
__declspec(dllimport) int __cdecl wcscpy_s(unsigned short *, unsigned int, const unsigned short *);
}
__declspec(noreturn) void __fastcall assert(const unsigned short *, int);
int __fastcall our_ltoaw(long number, unsigned short *out, int capacity, int radix);

static const unsigned short k_error_c[] = L"f:\\dd\\vctools\\compiler\\utc\\src\\common\\error.c";
static const unsigned short k_p2symtab_c[] = L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\p2symtab.c";

// The compiler's thread state: the debug-info fields and the name buffers.
struct ThreadState {
    char pad_0[0x388];
    unsigned char field_388;                     // 0x388
    char pad_389[0x398 - 0x389];
    unsigned char field_398;                     // 0x398
    char pad_399[0x850 - 0x399];
    void *field_850;                             // 0x850
    char pad_854[0x1858 - 0x854];
    char buf_1858[0x1020];                       // 0x1858
    char buf_2878[0x1020];                       // 0x2878
    char pad_3898[0xdbd4 - 0x3898];
    void *field_dbd4;                            // 0xdbd4
    char pad_dbd8[0xdccc - 0xdbd8];
    void *field_dccc;                            // 0xdccc
    char pad_dcd0[0xdcf4 - 0xdcd0];
    int field_dcf4;                              // 0xdcf4
};
extern __declspec(thread) ThreadState tls_0;

// ---------------------------------------------------------------------------
// Undecorating a symbol name (p2symtab.obj)
// ---------------------------------------------------------------------------

struct tagSYMBOL {
    char pad_0[4];
    char *field_4;                              // 0x4: the decorated name
    void *field_8;                              // 0x8
    char pad_c[0x20 - 0xc];
    int field_20;                               // 0x20
    char pad_24[0x34 - 0x24];
    unsigned char field_34;                     // 0x34
};
char *__fastcall cxx_undname_aux(const char *name, int wide);


// ---------------------------------------------------------------------------
// Locals of a lexical block (dbg.obj)
// ---------------------------------------------------------------------------

struct tagLOCBLK;

namespace DebugInfoClasses {
class DebugSSymbols {
public:
    void db_symbol(tagSYMBOL *, bool);
private:
    void db_blockstart(tagSYMBOL *, long, long);
    void db_blockend();
    int db_locals(tagSYMBOL *, int);
};
}

struct tagLOCNode {
    short field_0;                              // 0x0
    char pad_2[2];
    void *field_4;                              // 0x4
    tagLOCNode *field_c;                        // 0xc
    tagLOCNode *field_10;                       // 0x10
};

int __fastcall LexicalBlockFindBinaryLocationByFunction(tagLOCNode *, tagSYMBOL *, unsigned *, unsigned *);
extern int g_103f99a4;

// @ 0x100feab0 open 56% other: the tree walk is rebuilt from the disassembly; the std::set lookup and the recursive block walk do not reproduce
int DebugInfoClasses::DebugSSymbols::db_locals(tagSYMBOL *sym, int n)
{
    if (!tls_0.field_dbd4)
        return n;
    int count = 0;
    if (tls_0.field_dcf4)
        count = g_103f99a4 == 0;
    int result = n;
    tagLOCNode *node = (tagLOCNode *)tls_0.field_dbd4;
    short level = node->field_0;
    while (tls_0.field_dbd4) {
        node = (tagLOCNode *)tls_0.field_dbd4;
        if (node->field_0 < level)
            break;
        unsigned lo, hi;
        if (!count) {
            if (LexicalBlockFindBinaryLocationByFunction(node, sym, &lo, &hi)) {
                count = 1;
            } else if (node->field_4 && ((int *)tls_0.field_dccc)[0x39] & 0x80000) {
                // the std::set<tagLOCBLK *> membership test, not reproduced
            }
        }
        if (node->field_4 && node->field_0 > 2 && count) {
            LexicalBlockFindBinaryLocationByFunction(node, sym, &lo, &hi);
            db_blockstart(sym, lo, hi - lo);
        }
        if (node->field_10) {
            tagLOCNode *child = (tagLOCNode *)node->field_4;
            while (child) {
                if (result >= 0x1f4)
                    break;
                ++result;
                db_symbol((tagSYMBOL *)child->field_4, child->field_0 == 1);
                child = (tagLOCNode *)child->field_4;
            }
        } else {
            tls_0.field_dbd4 = node->field_c;
            if (!tls_0.field_dbd4)
                break;
            if (((tagLOCNode *)tls_0.field_dbd4)->field_0 < node->field_0) {
                result = db_locals(sym, result);
                db_blockend();
            }
            continue;
        }
        tls_0.field_dbd4 = node->field_c;
    }
    return result;
}

