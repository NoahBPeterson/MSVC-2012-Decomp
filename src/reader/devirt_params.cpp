struct tagRICHTYPE;
struct tagMOD;
struct tagSYMBOL;
struct SymbolRef { char field_0[0x28]; tagSYMBOL *symbol; };
struct tagILTREE {
    unsigned opcode;
    int field_4;
    SymbolRef *ref;
    tagILTREE *left, *right;
};
struct tagNODE { char field_0[0x34]; tagILTREE *tree; };
struct ThreadState { char field_0[0x848]; tagMOD *module; };
extern __declspec(thread) ThreadState tls_8;
class ValidateNoWorkerWrite {};
template<class T, class V> class AccessControlled {
public:
    T value;
};
namespace TypeSystem {
    class Builder {
    public:
        int ShouldBuildTypes(tagMOD *);
    };
    extern AccessControlled<Builder *, ValidateNoWorkerWrite> builder;
}
tagRICHTYPE *RdrGetStaticType(tagILTREE *);
void RdrFindDevirtualizationParamsFromExtract(tagILTREE *, tagRICHTYPE *&, long &);

// @ 0x10134ef0 forced 0,1,2,3,6,7/4,5
void RdrFindDevirtualizationParams(tagNODE *node, tagRICHTYPE *&type, long &offset, tagSYMBOL *&symbol)
{
    // Load the offset reference before clearing the separate symbol output.
    tagSYMBOL **__restrict output = &symbol;
    *output = 0;
    offset = -1;
    TypeSystem::Builder *builder = TypeSystem::builder.value;
    type = 0;
    if (!builder)
        return;
    ThreadState *state = &tls_8;
    __assume(state != 0);
    if (!builder->ShouldBuildTypes(state->module))
        return;
    tagILTREE *tree = node->tree;
    *output = tree->left->ref->symbol;
    if (!*output)
        return;
    tagILTREE *arg = tree->right->left;
    if (arg->opcode == 0xb9) {
        type = RdrGetStaticType(arg);
        if (type)
            offset = 0;
    } else
        RdrFindDevirtualizationParamsFromExtract(arg, type, offset);
}
