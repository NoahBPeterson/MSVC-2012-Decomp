struct tagBV;
struct tagSYMBOL {
    char field_0[0x20];
    unsigned flags_20;
};
struct tagCALLGRAPHNODE {
    tagCALLGRAPHNODE *next;
    tagSYMBOL *symbol;
    char field_8[0x84];
    unsigned number : 31;
    unsigned field_8c_31 : 1;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<tagCALLGRAPHNODE *, ValidateNoWorkerWrite> CGnodes;
void FbvZeroAll(tagBV *bv);
void FbvSetBit(tagBV *bv, unsigned long bit);
class CallGraph {
    char field_0[8];
    tagBV *entryPoints;
public:
    bool IsValidNode(tagCALLGRAPHNODE *node) const;
private:
    void IdentifyEntryPoints();
};

// Marks the functions that something outside the module can call.
// @ 0x10137fa0 forced 0,5,1,2,4,3,6
void CallGraph::IdentifyEntryPoints()
{
    FbvZeroAll(entryPoints);
    for (tagCALLGRAPHNODE *n = CGnodes.value; n; n = n->next)
        if (IsValidNode(n) && (n->symbol->flags_20 & 0x2040))
            FbvSetBit(entryPoints, n->number);
}
