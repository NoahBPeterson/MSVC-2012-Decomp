// SymName (sym.obj): the printable name of a back-end symbol, built in a buffer of the thread where it has none.
#include <stddef.h>

struct tagSYMBOL;
class Tuple;

struct tagSYM {
    int field_0;
    tagSYMBOL *symbol;              // +4
    unsigned char kind;             // +8
    unsigned char flags;            // +9
    tagSYM *root;                   // +0c: the symbol this one is a piece of
    tagSYM *nextPiece;              // +10
    tagSYM *physReg;                // +14
    int isVariable;                 // +18
    int field_1c;
    long id;                        // +20
    int field_24;
    long offset;                    // +28
    union { Tuple *constant; tagSYM *whole; };  // +2c
    int field_30, field_34, field_38;
    int hasWhole;                   // +3c
};

class Tuple {
public:
    int field_0, field_4, field_8;
    unsigned char kind;             // +0c
    char field_d[0x17];
    union { tagSYMBOL *feSym; tagSYM *sym; };   // +24
    __int64 value;                  // +28
};

const int NAME_SIZE = 0x1037;
struct NameState {
    char field_8[0x98a0];
    char name[NAME_SIZE];           // +98a8
    char piece[NAME_SIZE];          // +a8df
};
extern __declspec(thread) NameState tls_8;
extern const char *const RegName[];

extern "C" __declspec(dllimport) int __cdecl strcat_s(char *to, size_t size, const char *from);
template<size_t N> int __cdecl _snprintf_s(char (&to)[N], size_t count, const char *format, ...);
char *namestring2(tagSYMBOL *sym, unsigned char flags);
int our_ltoa(long value, char *to, int size, int radix);
int our_lltoa(__int64 value, char *to, int size, int radix);
__declspec(noreturn) void assert(const unsigned short *file, int line);

static __forceinline char *NameBuffer() { NameState *state = &tls_8; __assume(state != 0); return state->name; }
static __forceinline char *PieceBuffer() { NameState *state = &tls_8; __assume(state != 0); return state->piece; }

static __forceinline tagSYMBOL *SymbolOf(tagSYM *sym) { __assume(sym != 0); return sym->symbol; }

// With two returns, and not `return kind == 1;`: that keeps c2 from copying this test to the end of SymName's outer loop.
static __forceinline bool IsRegister(unsigned char kind)
{
    if (kind == 1)
        return true;
    return false;
}

// The accessors keep c2 from sharing the buffer's address between its uses.
// @ 0x101e6830 forced 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,40,41,35,36,37,38,39,42,43,44,45,46,47,48; conv ?our_ltoa@@YIHJPADHH@Z dead=3; conv ?our_lltoa@@YIH_JPADHH@Z dead=2,3; reg __tls_array$1#2 ecx
const char *SymName(tagSYM *sym)
{
    unsigned char kind = sym->kind;
    for (;;) {
        if (IsRegister(kind))
            return RegName[sym->id];
        if (kind == 2) {
            char *name = tls_8.name;
            char *p = tls_8.name;
            *p++ = 'g';
            *p++ = 'r';
            our_ltoa(sym->id, p, NAME_SIZE - 2, 10);
            if (sym->id && sym->physReg && !(sym->flags & 2)) {
                strcat_s(p, tls_8.name + NAME_SIZE - p, ":");
                strcat_s(p, tls_8.name + NAME_SIZE - p, RegName[sym->physReg->id]);
            }
            return name;
        }
        if (kind != 0xe)
            break;
        if (!sym->hasWhole)
            return "ComplexSym";
        do {
            sym = sym->whole;
            kind = sym->kind;
        } while (kind == 0xe);
    }
    tagSYM *root = sym->root;
    int offset = sym->offset - root->offset;
    tagSYM *p;
    int piece;
    for (p = sym->root, piece = 0; p != sym; p = p->nextPiece, ++piece)
        ;
    char *name;
    if (root->symbol) {
        name = namestring2(root->symbol, 0);
    } else if (root->kind == 3 && root->isVariable) {
        tls_8.name[0] = 't';
        our_ltoa(root->id, tls_8.name + 1, NAME_SIZE - 1, 10);
        name = NameBuffer();
    } else if (root->kind == 3 && !root->isVariable) {
        char *p = tls_8.name;
        *p++ = 't';
        *p = 'v';
        our_ltoa(root->id, p + 1, NAME_SIZE - 2, 10);
        name = NameBuffer();
    } else if (root->kind == 6) {
        char *p = tls_8.name;
        *p++ = 't';
        *p = 'a';
        our_ltoa(root->id, p + 1, NAME_SIZE - 2, 10);
        name = NameBuffer();
    } else if (root->kind == 9) {
        char *p = tls_8.name;
        *p++ = 's';
        *p = 'c';
        our_ltoa(root->offset, p + 1, NAME_SIZE - 2, 10);
        name = NameBuffer();
    } else {
        Tuple *c = root->constant;
        if (!c)
            return "<immed>";
        if (c->kind == 7) {
            name = NameBuffer();
            our_lltoa(c->value, name, NAME_SIZE, 10);
        } else if (c->kind == 3) {
            name = namestring2(SymbolOf(c->sym->root), 0);
        } else {
            name = namestring2(c->feSym, 0);
        }
    }
    if (offset) {
        if (_snprintf_s(tls_8.piece, (size_t)-1, "%s+%d:%d", name, offset, piece) < 0) {
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\sym.c", 0xa23);
        }
        name = PieceBuffer();
    } else if (root->nextPiece) {
        if (_snprintf_s(tls_8.piece, (size_t)-1, "%s:%d", name, piece) < 0) {
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\sym.c", 0xa2b);
        }
        name = PieceBuffer();
    }
    return name;
}
