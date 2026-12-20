class Tuple;
struct tagBV;
struct tagSYMLIST;
struct tagSYMBOL { char pad[0x20]; unsigned field_20; };
struct tagSYM {
    char pad[0xc];
    struct SymInfo { char pad[0x50]; unsigned char flags; } *info;   // 0xc
};
struct tagSYMLIST {
    tagSYMLIST *next;
    tagSYMBOL *sym;
};
template <int N, class T> class UTCPoolAllocator;
namespace std {
template <class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner8 {
    char field_0[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};
struct BackEnd { char pad[0x60]; tagBV *bits; };
extern char g_1003de88[];
extern char g_1002d548[];
BackEnd *sub_102342d0();
unsigned char __fastcall SbvTestBit(tagBV *, unsigned long);
struct Sym32 { char pad[0x20]; unsigned id; };
tagSYM *__fastcall SSGetBESym(tagSYMBOL *);

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
        void __thiscall NewLine();
    };
    char field_0[0xc];
    Tuple *first;               // +0xc, pushed to the output vector
    void *symmap;               // +0x10
    VecOwner8 *tupleVecOwner;   // +0x14
    TextBuffer text;            // +0x18
protected:
    void __thiscall GenSideEffectsForSym(tagSYM *);
    void __thiscall GenSideEffects(tagSYMLIST *);
};

// @ 0x10232790 open 95% frame: body identical; the original has the 4-byte alignment pad (second push ecx) and pushes esi in the prologue, ours pushes esi after the early exit
void __thiscall DPCCodeEmitter::GenSideEffects(tagSYMLIST *list)
{
    bool opened = false;
    tagSYM *sym;
    if (list) {
        do {
            sym = SSGetBESym(list->sym);
            if (sym && SbvTestBit(sub_102342d0()->bits, ((tagSYMBOL *)sym)->field_20) && (sym->info->flags & 0x20)) {
                if (!opened) {
                    text.Append<char *>(g_1003de88);
                    tupleVecOwner->vec->push_back(first);
                    text.NewLine();
                    opened = true;
                }
                GenSideEffectsForSym(sym);
            }
            list = list->next;
        } while (list);
        if (opened) {
            text.Append<char *>(g_1002d548);
            tupleVecOwner->vec->push_back(first);
            text.NewLine();
        }
    }
}
