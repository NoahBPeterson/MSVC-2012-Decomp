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
void assert(const unsigned short *file, int line);

static __forceinline char *NameBuffer() { NameState *state = &tls_8; __assume(state != 0); return state->name; }
static __forceinline char *PieceBuffer() { NameState *state = &tls_8; __assume(state != 0); return state->piece; }

// The accessors keep c2 from sharing the buffer's address between its uses.
// @ 0x101e6830 open 85% layout: the original does not rotate the ComplexSym loop and keeps the first assert call in place
const char *SymName(tagSYM *sym)
{
    unsigned char kind = sym->kind;
    for (;;) {
        if (kind == 1)
            return RegName[sym->id];
        if (kind == 2) {
            char *name = tls_8.name;
            char *p = NameBuffer();
            p[0] = 'g';
            p[1] = 'r';
            p += 2;
            our_ltoa(sym->id, p, NAME_SIZE - 2, 10);
            if (sym->id && sym->physReg && !(sym->flags & 2)) {
                strcat_s(p, tls_8.name + NAME_SIZE - p, ":");
                strcat_s(p, tls_8.name + NAME_SIZE - p, RegName[sym->physReg->id]);
            }
            return name;
        }
        if (kind != 0xe)
            break;
        do {
            if (!sym->hasWhole)
                return "ComplexSym";
            sym = sym->whole;
            kind = sym->kind;
        } while (kind == 0xe);
    }
    tagSYM *root = sym->root;
    int offset = sym->offset - root->offset;
    tagSYM *p;
    int piece;
    for (p = root, piece = 0; p != sym; p = p->nextPiece, ++piece)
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
        *p++ = 'v';
        our_ltoa(root->id, p, NAME_SIZE - 2, 10);
        name = NameBuffer();
    } else if (root->kind == 6) {
        char *p = tls_8.name;
        *p++ = 't';
        *p++ = 'a';
        our_ltoa(root->id, p, NAME_SIZE - 2, 10);
        name = NameBuffer();
    } else if (root->kind == 9) {
        char *p = tls_8.name;
        *p++ = 's';
        *p++ = 'c';
        our_ltoa(root->offset, p, NAME_SIZE - 2, 10);
        name = NameBuffer();
    } else {
        Tuple *c = root->constant;
        if (!c)
            return "<immed>";
        if (c->kind == 7) {
            name = NameBuffer();
            our_lltoa(c->value, name, NAME_SIZE, 10);
        } else if (c->kind == 3) {
            name = namestring2(c->sym->root->symbol, 0);
        } else {
            name = namestring2(c->feSym, 0);
        }
    }
    if (offset) {
        if (_snprintf_s(tls_8.piece, (size_t)-1, "%s+%d:%d", name, offset, piece) < 0) {
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\sym.c", 0xa23);
            __assume(0);
        }
        name = PieceBuffer();
    } else if (root->nextPiece) {
        if (_snprintf_s(tls_8.piece, (size_t)-1, "%s:%d", name, piece) < 0) {
            assert((const unsigned short *)L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\sym.c", 0xa2b);
            __assume(0);
        }
        name = PieceBuffer();
    }
    return name;
}
