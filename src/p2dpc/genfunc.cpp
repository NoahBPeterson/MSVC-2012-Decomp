// HLSL function declarations and the corresponding closing text.
class Tuple {
public:
    void *field_0;
    Tuple *next;
    char field_8[0x28];
    Tuple *src;
};
struct tagBLOCK;
struct FunctionBody { tagBLOCK *first; };
struct FunctionInfo {
    char pad[8];
    FunctionBody **body;
};
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T, class A> class vector { public: void push_back(T const &); };
}
struct VecOwner {
    char pad[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *vec;
};
class TupleToHLSLCodeSegLocMap {
public:
    Tuple *tuple;
    void EndTuple(Tuple *, unsigned, short);
};
int IsDPDebugInfoGenerationEnabled();
int sub_10234380(Tuple *, Tuple *, Tuple **);

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
    virtual void GenFuncHeader();
    void GenFunc();
protected:
    unsigned field_4;
    FunctionInfo *info;
    Tuple *first;
    void *symmap;
    VecOwner *owner;
    TextBuffer text;
    char field_19[0xcc - 0x19];
    unsigned field_cc;
    unsigned field_d0;
    short field_d4;
    char field_d6[0xf8 - 0xd6];
    int hasSideEffects;
    TupleToHLSLCodeSegLocMap *locations;
    void GenDecls();
    void GenBlock(tagBLOCK *);
    void GenSideEffects();
    void GenBufferMemOpMacros();
    void GenGroupVarsDecl();
    void GenLvalue(Tuple *);
    void GenConstBufferRead(Tuple *);
};

class HLSLEmitter : public DPCCodeEmitter {
    void GenDisabledRules();
    void GenMathIncludes();
    void GenBufferDecl();
    void GenConstBufferAndThreadGroupDecl();
public:
    virtual void GenFuncHeader();
};

// @ 0x102301d0 forced frame align pad; reg this edi
void DPCCodeEmitter::GenFunc()
{
    GenDecls();
    GenBlock((*info->body)->first);
    if (hasSideEffects)
        GenSideEffects();
    text.Append("}");
    owner->vec->push_back(first);
    text.NewLine();
    if (IsDPDebugInfoGenerationEnabled())
        locations->EndTuple(locations->tuple, field_cc, field_d4);
}

// @ 0x10230250 exact
void HLSLEmitter::GenFuncHeader()
{
    GenDisabledRules();
    GenMathIncludes();
    GenBufferMemOpMacros();
    GenBufferDecl();
    GenGroupVarsDecl();
    GenConstBufferAndThreadGroupDecl();
    text.Format("void %s(%s, %s, %s) ", "__kernel_stub", "uint3 GTid: SV_GroupThreadId",
                "uint3 Gid: SV_GroupId", "uint3 DTid: SV_DispatchThreadID");
    owner->vec->push_back(first);
    text.NewLine();
    text.Append("{");
    owner->vec->push_back(first);
    text.NewLine();
}

// @ 0x1022f130 forced frame align pad
void DPCCodeEmitter::GenConstBufferRead(Tuple *t)
{
    int buffer = sub_10234380(t, t->src, 0);
    int index = sub_10234380(t, t->src->next, 0);
    GenLvalue(t);
    text.Append("=");
    text.Format("%s%d[%d];", "_const_buffer_", buffer, index);
    owner->vec->push_back(first);
    text.NewLine();
}
