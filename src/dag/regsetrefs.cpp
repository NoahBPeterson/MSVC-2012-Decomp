// Checking the references of every symbol in a register set.

struct tagBV;
struct tagSYM;

class Tuple;

struct tagDAGNODE {
    char field_0[0x1c];
    Tuple *atom;                // 0x1c
};

unsigned long SbvNext(tagBV *bv);
void DagChkSymRefs(tagSYM *sym, tagDAGNODE *node, unsigned int mode, Tuple *tuple);

extern __declspec(thread) unsigned char *tls_113f4;

// Check references of every symbol in a bit vector, with mode 2.
// DagChkSymRefs does not read its fourth argument, so the original
// call passes whatever ecx holds for it instead of loading `tuple`;
// that choice is forced below (conv).
// @ 0x101bdc80 forced frame align pad; conv ?DagChkSymRefs@@YIXPAUtagSYM@@PAUtagDAGNODE@@IPAVTuple@@@Z dead=3
void DagChkRegsetRefs(tagBV *bv, tagDAGNODE *node, unsigned int mode, Tuple *tuple)
{
    unsigned int index = SbvNext(bv);
    if (index == -1)
        return;
    do {
        tagSYM *sym = (tagSYM *)(tls_113f4 + index * 0x64);
        DagChkSymRefs(sym, node, 2, tuple);
    } while ((index = SbvNext(0)) != -1);
}
