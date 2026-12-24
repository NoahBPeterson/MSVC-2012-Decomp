// The inheritance graph of the metadata types: adding a type with its bases.
// build: ltcg /Oi /Zc:wchar_t-
#include <wchar.h>

struct tagGRAPHNODE;
struct tagGRAPHEDGE;
struct tagCILMETASCOPE;
struct tagOONODE;

struct OOEDGE {
    OOEDGE *next;
    unsigned field_4, field_8;
    tagOONODE *sink;
};
struct tagOONODE {
    char field_0[0xc];
    OOEDGE *out;                    // +0x0c: the types derived from this one
    char field_10[0xc];
    tagOONODE *nextInBucket;        // +0x1c
    unsigned token;                 // +0x20
    unsigned definition;            // +0x24: the typedef a typeref resolves to
    unsigned long typeFlags;        // +0x28
    unsigned short *name;           // +0x2c
    unsigned char kind;             // +0x30
    char field_31[3];
    unsigned hasCctor : 1;          // +0x34
    unsigned isValueType : 1;
    unsigned hasShortcut : 1;
    unsigned isMarshalByRef : 1;
};
struct tagGRAPH {
    char field_0[0x34];
    tagOONODE *root;
};
struct tagOOHASH {
    tagOONODE *buckets[1000];
    tagGRAPH *graph;
};

struct IMetaDataImport2;
struct IMetaDataImport2Vtbl {
    void *slot[12];
    long (__stdcall *GetTypeDefProps)(IMetaDataImport2 *, unsigned token, unsigned short *name, unsigned long size,
                                      unsigned long *length, unsigned long *flags, unsigned *extends);
};
struct IMetaDataImport2 {
    IMetaDataImport2Vtbl *vptr;
};
struct tagCILMETASCOPE {
    char field_0[0x18];
    IMetaDataImport2 *import;
};

class ValidateNoWorkerWrite;
template <class T, class Policy> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> ExpectAssemblyLocations;

char *getmem(unsigned pool, unsigned size);
void assert(const unsigned short *file, int line);
void __cdecl error(int number, ...);
tagGRAPHEDGE *GrAddEdge(tagGRAPH *graph, tagGRAPHNODE *source, tagGRAPHNODE *sink);
tagOONODE *ooFindType(tagOOHASH *hash, unsigned token);
tagOONODE *ooAddType(tagOOHASH *hash, unsigned token);
long ooParentFromTypeSpec(IMetaDataImport2 *import, unsigned token, unsigned long *flags, unsigned *parent);
int IMetaResolveTypeRefImport(tagCILMETASCOPE *scope, unsigned token, unsigned short **name,
                              tagCILMETASCOPE **definingScope, unsigned short **assembly, int *index,
                              unsigned *definition);
unsigned long IMetaGetTypeDefFlags(tagCILMETASCOPE *scope, unsigned long index, unsigned token);
void IMetaSetTypeProperties(tagOONODE *node, unsigned token, tagCILMETASCOPE *scope, int index);
int IMetaTypeHasCCTor(tagCILMETASCOPE *scope, int index, unsigned token);

#define OOGRAPH_FILE L"f:\\dd\\vctools\\compiler\\utc\\src\\p2\\oograph.cpp"

unsigned short *IMetaGetStrongAssemblyName(tagCILMETASCOPE *scope, unsigned token, int);
tagCILMETASCOPE *IMetaFindAssemblyByName(const unsigned short *name, unsigned token);
unsigned IMetaFindTypeDefByName(tagCILMETASCOPE *scope, const unsigned short *name, unsigned token, int *index);

// Stands in for the function of imeta.obj (src/imeta/subq_1013d1c0.cpp), shortened: it stores through the
// addresses it is given and keeps none of them. The whole-program link sees that, so the caller holds the
// results in registers after the call.
__declspec(noinline) int IMetaResolveTypeRefImport(tagCILMETASCOPE *scope, unsigned token, unsigned short **name,
                                                   tagCILMETASCOPE **definingScope, unsigned short **assembly,
                                                   int *index, unsigned *definition)
{
    unsigned short *text = (unsigned short *)getmem(4, 0x100);
    *name = text;
    unsigned short *owner = IMetaGetStrongAssemblyName(scope, token, 0);
    *assembly = owner;
    tagCILMETASCOPE *found = IMetaFindAssemblyByName(owner, token);
    *definingScope = found;
    if (!found)
        return 0;
    int position;
    *definition = IMetaFindTypeDefByName(found, text, token, &position);
    *index = position;
    return 1;
}

// The node of a type, made together with the nodes of its bases when it is not in the graph yet.
// 0 for a type specification that has no usable parent.
// @ 0x1013c750 forced 0,1,6,14,15,18,33,35,36,37,38,39,40,42,43,45,47,48,50,51,49,7,8,9,13,34,12,41,19,21,22,2,4,5,44,3,20,46/23,24,25,26,27,28,29,30,31,32,16,17,10,11; frame align pad; csplit _assembly$4549; corder _length$4550 < _name$4547
tagOONODE *sub_1013c750(tagOOHASH *hash, tagCILMETASCOPE *scope, unsigned token)
{
    unsigned parent = 0;
    int index = -1;
    unsigned definition = 0;
    unsigned long flags = 0;
    IMetaDataImport2 *import = scope->import;
    tagGRAPH *graph = hash->graph;
    unsigned short *name;
    tagCILMETASCOPE *definingScope;
    unsigned short *assembly;
    unsigned long length;

    tagOONODE *node = ooFindType(hash, token);
    if (node)
        return node;
    if (!(token & 0xffffff)) {
        flags = 0;
        if (token == 0x1000000) {
            parent = 0;
            name = L"<Global Def>";
        } else {
            parent = 0x1000000;
            name = L"<Global Ref>";
        }
    } else if ((token & 0xff000000) == 0x1000000) {
        if (IMetaResolveTypeRefImport(scope, token, &name, &definingScope, &assembly, &index,
                                      &definition)) {
            if (definition != 0x2000000)
                flags = IMetaGetTypeDefFlags(definingScope, index, definition);
            else
                flags = 0;
        } else {
            if (ExpectAssemblyLocations.value)
                error(0x243, name, token, assembly);
            flags = 0;
        }
        parent = 0x1000000;
    } else if ((token & 0xff000000) == 0x2000000) {
        if (import->vptr->GetTypeDefProps(import, token, 0, 0, &length, &flags, &parent) < 0) {
            assert(OOGRAPH_FILE, 0x28b);
            __assume(0);
        }
        definingScope = scope;
        index = -1;
        definition = token;
        name = (unsigned short *)getmem(4, length * 2);
        import->vptr->GetTypeDefProps(import, token, name, length, &length, 0, 0);
    } else {
        long result = ooParentFromTypeSpec(import, token, &flags, &parent);
        if (result < 0) {
            assert(OOGRAPH_FILE, 0x267);
            __assume(0);
        }
        if (result == 1)
            return 0;
        if ((parent & 0xff000000) == 0x2000000) {
            definingScope = scope;
            index = -1;
            definition = parent;
        } else {
            if (IMetaResolveTypeRefImport(scope, parent, &name, &definingScope, &assembly, &index,
                                      &definition)) {
                if (definition != 0x2000000)
                    flags = IMetaGetTypeDefFlags(definingScope, index, definition);
                else
                    flags = 0;
            } else {
                if (ExpectAssemblyLocations.value)
                    error(0x243, name, token, assembly);
                flags = 0;
            }
            parent = 0x1000000;
        }
        name = L"<Type Spec>";
    }

    node = ooAddType(hash, token);
    node->typeFlags = flags;
    node->name = name;
    if ((token & 0xff000000) == 0x1000000)
        node->definition = definition;
    if ((definition & 0xffffff) && definition != 0x2000001)
        IMetaSetTypeProperties(node, definition, definingScope, index);
    if (ExpectAssemblyLocations.value && definition)
        node->hasCctor = definition == 0x2000000 ? 1 : IMetaTypeHasCCTor(definingScope, index, definition);
    else
        node->hasCctor = 1;
    if (!wcsncmp(name, L"System.MarshalByRefObject", 0x1a))
        node->isMarshalByRef = 1;
    if (parent & 0xffffff) {
        tagOONODE *base = sub_1013c750(hash, scope, parent);
        GrAddEdge(graph, (tagGRAPHNODE *)base, (tagGRAPHNODE *)node);
    } else {
        GrAddEdge(graph, (tagGRAPHNODE *)graph->root, (tagGRAPHNODE *)node);
    }
    return node;
}

