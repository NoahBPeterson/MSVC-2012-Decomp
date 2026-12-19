// Builds the immediate dominator tree for a function's basic blocks.
class Tuple;
struct tagBLOCK {
    tagBLOCK *next;        // 0x00
    char pad_04[0x14];
    unsigned int flags;    // 0x18
};

struct tagBLOCKLIST {
    tagBLOCK *head;        // 0x00
};

struct tagFUNC {
    char pad_00[0x08];
    tagBLOCKLIST *blocks;  // 0x08
};

template <int N, class T>
T *__fastcall AllocateArray(unsigned int count);

extern __declspec(thread) unsigned int tls_dc50;

void __fastcall MscDeriveDomTree(tagBLOCK *entry, tagBLOCK **idom, tagBLOCK **work, int flag);

// @ 0x1019b6b0 exact
tagBLOCK **__fastcall MscBuildIDomTree(tagFUNC *func)
{
    for (tagBLOCK *b = func->blocks->head; b; b = b->next)
        b->flags &= ~1u;
    tagBLOCK **idom = (tagBLOCK **)AllocateArray<8, Tuple *>(tls_dc50);
    tagBLOCK **work = (tagBLOCK **)AllocateArray<8, Tuple *>(tls_dc50 + 1);
    MscDeriveDomTree(func->blocks->head, idom, work, 0);
    return idom;
}
