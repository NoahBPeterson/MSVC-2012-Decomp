// build: ltcg /Zc:wchar_t-
#define _HAS_EXCEPTIONS 0
// @ 0x10132710 open 92% regalloc: with frame align pad, speed off, counts entry=1000 L25#1=1000/0 fill, ftail L37#1 off and reg this#3 esi one store is left: where the return type is not found the original stores the zero from esi (mov [ebp-8], esi), ours from eax after the copy. Tried: conditional and if forms, the flag set earlier, other counts, spill and prio of returnType
// TypeSystem::LookupContext::FillTypeDetails from typeSysBuild.obj: fills in a type's description from its CodeView
// record: signature, pointee, element type, or the symbol and the members of a class.
// The functions it calls are the bodies of their own files, shortened: the whole-program build sees which of them do not
// read `this`, and that none keeps an address it is given.
#include "pool.h"
#include <utility>

// The parts of <list>, <xhash> and <unordered_map> that a lookup uses, hand-declared like subq_1012f870.cpp: under the
// profile the library's own find, end and operator-> stay calls, and the original has them inlined.
namespace std {
template<class _Kty> struct hash;
template<class _Ty> struct equal_to;
template<class _Kty, class _Hasher, class _Keyeq> class _Uhash_compare;

template<class _Ty> struct _List_simple_types {
    typedef _Ty value_type;
};
template<class _Ty> struct _List_node {
    _List_node *_Next;
    _List_node *_Prev;
    _Ty _Myval;
};
template<class _Ty> class _List_val {
public:
    typedef typename _Ty::value_type value_type;
    typedef _List_node<value_type> *_Nodeptr;
    _Nodeptr _Myhead;           // the node before begin(), its end()
    unsigned _Mysize;
};
template<class _Mylist> class _List_const_iterator {
public:
    typename _Mylist::_Nodeptr _Ptr;
    __declspec(noinline) bool operator==(const _List_const_iterator &_Right) const { return _Ptr == _Right._Ptr; }
    __declspec(noinline) bool operator!=(const _List_const_iterator &_Right) const { return !(*this == _Right); }
};
template<class _Mylist> class _List_iterator : public _List_const_iterator<_Mylist> {
public:
    __forceinline _List_iterator() { }
    __forceinline _List_iterator(typename _Mylist::_Nodeptr _Pnode) { _Ptr = _Pnode; }
    __forceinline typename _Mylist::value_type *operator->() const { return &_Ptr->_Myval; }
};
template<class _Kty, class _Ty, class _Tr, class _Alloc, bool _Mfl> class _Umap_traits;
template<class _Traits> class _Hash;
template<class _Kty, class _Ty, class _Tr, class _Alloc, bool _Mfl>
class _Hash<_Umap_traits<_Kty, _Ty, _Tr, _Alloc, _Mfl> > {
public:
    typedef _List_val<_List_simple_types<pair<const _Kty, _Ty> > > _Mylist;
    typedef _List_iterator<_Mylist> iterator;
    typedef typename _Mylist::_Nodeptr _Nodeptr;
    _Mylist _List;              // +0
    _Nodeptr (*_Vec)[2];        // +8: first and last node of each bucket
    _Nodeptr (*_Veclast)[2];
    _Nodeptr (*_Vecend)[2];
    unsigned _Mask;             // +14
    unsigned _Maxidx;           // +18
    __declspec(noinline) iterator lower_bound(const _Kty &_Keyval)
    {   // with its body: the build sees that it does not keep the key's address
        unsigned _H = 0x811c9dc5;
        for (unsigned _I = 0; _I < sizeof(_Keyval); ++_I)
            _H = 0x1000193 * (_H ^ ((const unsigned char *)&_Keyval)[_I]);
        unsigned _Bucket = _H & _Mask;
        if (_Maxidx <= _Bucket)
            _Bucket -= (_Mask >> 1) + 1;
        _Nodeptr _Last = _Vec[_Bucket][0] == _List._Myhead ? _List._Myhead : _Vec[_Bucket][1]->_Next;
        for (_Nodeptr _Where = _Vec[_Bucket][0]; _Where != _Last; _Where = _Where->_Next)
            if (_Where->_Myval.first == _Keyval)
                return iterator(_Where);
        return end();
    }
    __forceinline iterator find(const _Kty &_Keyval) { return lower_bound(_Keyval); }
    __forceinline iterator end() { return iterator(_List._Myhead); }
};
}

struct tagSYMBOL;
struct tagRICHTYPE;
enum PARAMETERKIND { PARAMETER_0, PARAMETER_1, PARAMETER_2, PARAMETER_3, PARAMETER_4 };
enum CV_call_e { NearC = 0, NearFast = 4, NearStd = 7, ThisCall = 11, ClrCall = 17 };
struct Argument {
    PARAMETERKIND kind;
    tagRICHTYPE *type;
    Argument *next;
};
#pragma pack(push, 1)
struct Signature {
    unsigned char callingConvention;    // +0
    tagRICHTYPE *thisType;              // +1
    char field_5[4];
    Argument *arguments;                // +9
    unsigned parameterCount;            // +d
    unsigned ellipsisCount;             // +11
    unsigned ellipsisIndex;             // +15
};
struct Modifier {
    unsigned flags;                     // 1: const, 4: volatile, 10: unaligned
    unsigned field_4;
};
struct tagRICHTYPE {
    unsigned id;
    unsigned char kind;                 // +4
    char field_5[3];
    tagSYMBOL *symbol;                  // +8
    unsigned field_c;
    union {
        Signature *signature;           // +10
        tagRICHTYPE *element;
        Modifier *modifier;
    };
    tagRICHTYPE *modified;              // +14
};
// The CodeView records, by their names in cvinfo.h
struct CV_prop {
    unsigned short packed : 1, ctor : 1, ovlops : 1, isnested : 1, cnested : 1, opassign : 1, opcast : 1, fwdref : 1,
        rest : 8;
};
struct lfRecord { unsigned short leaf; };
struct lfModifier {
    unsigned short leaf;
    unsigned type;                      // +2
    unsigned short isConst : 1, isVolatile : 1, isUnaligned : 1, rest : 13;     // +6
};
struct lfPointer {
    unsigned short leaf;
    unsigned type;                      // +2
};
struct lfArray {
    unsigned short leaf;
    unsigned elementType;               // +2
};
struct lfProc {
    unsigned short leaf;
    unsigned returnType;                // +2
    unsigned char call;                 // +6
    unsigned char returnsUdt : 1, ctor : 1, ctorVbase : 1, rest : 5;            // +7
    unsigned short parameterCount;      // +8
    unsigned arguments;                 // +a
};
struct lfMFunc {
    unsigned short leaf;
    unsigned returnType;                // +2
    unsigned classType;                 // +6
    unsigned thisType;                  // +a
    unsigned char call;                 // +e
    unsigned char returnsUdt : 1, ctor : 1, ctorVbase : 1, rest : 5;            // +f
    unsigned short parameterCount;      // +10
    unsigned arguments;                 // +12
};
struct lfArgList {
    unsigned short leaf;
    unsigned count;                     // +2
    unsigned arguments[1];              // +6
};
struct lfClass {
    unsigned short leaf;
    unsigned short count;               // +2
    CV_prop property;                   // +4
    unsigned fields;                    // +6
    unsigned derived;                   // +a
    unsigned vshape;                    // +e
    char data[1];                       // +12
};
struct lfUnion {
    unsigned short leaf;
    unsigned short count;               // +2
    CV_prop property;                   // +4
    unsigned fields;                    // +6
    char data[1];                       // +a
};
#pragma pack(pop)
char *getmem(unsigned pool, unsigned size);
unsigned short *MscUtf8Decode(unsigned char *, unsigned);
tagSYMBOL *MakeSymbol(unsigned short *);
extern "C" unsigned __cdecl strlen(const char *);
#pragma intrinsic(strlen)
struct tagBV;
unsigned char SbvTestBit(tagBV *, unsigned long);

namespace TypeSystem {
extern tagBV *conflictingTypeIDs;

class TRReader {
public:
    const char *start;
    const char *end;
    const char *cursor;
    unsigned short *ReadString();
    unsigned __int64 ReadUnsigned();
};

class TRP {
public:
    virtual const lfRecord *GetTypeRecord(unsigned id, int *size) = 0;
};

typedef std::_Hash<std::_Umap_traits<unsigned, tagRICHTYPE *, std::_Uhash_compare<unsigned, std::hash<unsigned>,
    std::equal_to<unsigned> >, UTCPoolAllocator<37, std::pair<unsigned, tagRICHTYPE *> >, false> > TypeMap;

class LookupContext {
public:
    TypeMap *typeMap;           // +0
    unsigned field_4;
    TRP *trp;                   // +8
    static void AppendParameterToFuncType(tagRICHTYPE *function, tagRICHTYPE *type, PARAMETERKIND kind);
private:
    __forceinline tagRICHTYPE *LookUpType(const unsigned &id)
    {
        TypeMap *types = typeMap;
        TypeMap::iterator it = types->find(id);
        return it != types->end() ? it->second : 0;
    }
    __forceinline void FindType(const unsigned &id, tagRICHTYPE *&type)
    {
        TypeMap *types = typeMap;
        TypeMap::iterator it = types->find(id);
        if (it == types->end())
            type = 0;
        else
            type = it->second;
    }
    void FillTypeDetails(unsigned id);
    void ProcessFieldList(unsigned id, tagRICHTYPE *type);
    tagSYMBOL *CreateTypeSymbol(unsigned short *name);
    void SetCallingConvention(tagRICHTYPE *type, CV_call_e call);
    void BuildFunctionArgumentList(tagRICHTYPE *, tagRICHTYPE *, tagRICHTYPE *, unsigned, int, int);
};

__declspec(noinline) unsigned __int64 TRReader::ReadUnsigned()
{
    const char *p = cursor;
    unsigned short leaf = *(const unsigned short *)p;
    int value = leaf;
    if (leaf < 0x8000) {
        cursor = p + 2;
        return value;
    }
    switch (leaf) {
    case 0x8000:
        cursor = p + 3;
        return p[2];
    case 0x8001:
        cursor = p + 4;
        return *(const short *)(p + 2);
    case 0x8002:
        cursor = p + 4;
        return (int)*(const unsigned short *)(p + 2);
    case 0x8003:
        cursor = p + 6;
        return *(const int *)(p + 2);
    case 0x8004:
        cursor = p + 6;
        return *(const unsigned *)(p + 2);
    case 0x8009:
        cursor = p + 10;
        return *(const __int64 *)(p + 2);
    case 0x800a:
        cursor = p + 10;
        return *(const unsigned __int64 *)(p + 2);
    default:
        __assume(0);
    }
}

__declspec(noinline) unsigned short *TRReader::ReadString()
{
    unsigned bytes = strlen(cursor);
    unsigned length = bytes + 1;
    unsigned short *text = MscUtf8Decode((unsigned char *)cursor, bytes);
    unsigned remaining = end - cursor;
    if (remaining < length)
        length = remaining;
    cursor += length;
    return text;
}

__declspec(noinline) int TypeIsConflicting(tagRICHTYPE *type)
{
    return conflictingTypeIDs && SbvTestBit(conflictingTypeIDs, type->id);
}

__declspec(noinline) void LookupContext::SetCallingConvention(tagRICHTYPE *type, CV_call_e call)
{
    switch (call) {
    case NearC:    type->signature->callingConvention = 0; break;
    case NearFast: type->signature->callingConvention = 4; break;
    case NearStd:  type->signature->callingConvention = 0x10; break;
    case ThisCall: type->signature->callingConvention = 0x14; break;
    case ClrCall:  type->signature->callingConvention = 0x18; break;
    default:       type->signature->callingConvention = 0xc; break;
    }
}

__declspec(noinline) tagSYMBOL *LookupContext::CreateTypeSymbol(unsigned short *name)
{
    return MakeSymbol(name);
}

__declspec(noinline) void LookupContext::AppendParameterToFuncType(tagRICHTYPE *function, tagRICHTYPE *type, PARAMETERKIND kind)
{
    Argument *a = (Argument *)getmem(0x22, sizeof(Argument));
    a->kind = kind;
    a->type = type;
    a->next = 0;
    Argument *last = function->signature->arguments;
    if (last) {
        while (last->next)
            last = last->next;
        last->next = a;
    } else {
        function->signature->arguments = a;
    }
}

__declspec(noinline) void LookupContext::BuildFunctionArgumentList(tagRICHTYPE *func, tagRICHTYPE *classType, tagRICHTYPE *resultType, unsigned listIndex, int ellipsisFirst, int hasThis)
{
    int variadic = 1;
    unsigned appended = 0;
    if (resultType) {
        AppendParameterToFuncType(func, resultType, PARAMETER_0);
        ++appended;
    }
    if (hasThis) {
        AppendParameterToFuncType(func, classType, PARAMETER_1);
        ++appended;
    }
    int size;
    const lfArgList *list = (const lfArgList *)trp->GetTypeRecord(listIndex, &size);
    if (func->signature->callingConvention == 0xc || list->count == 0 || list->arguments[list->count - 1] != 0)
        variadic = 0;
    if (ellipsisFirst && variadic) {
        AppendParameterToFuncType(func, 0, PARAMETER_3);
        ++appended;
    }
    func->signature->ellipsisIndex = 0xffffffff;
    for (unsigned i = 0; i < list->count; ++i) {
        unsigned key = list->arguments[i];
        tagRICHTYPE *type;
        PARAMETERKIND kind;
        if (variadic && key == 0) {
            if (func->signature->arguments == 0)
                continue;
            type = 0;
            func->signature->ellipsisIndex = func->signature->parameterCount + appended;
            kind = PARAMETER_2;
        } else {
            FindType(key, type);
            kind = PARAMETER_4;
        }
        AppendParameterToFuncType(func, type, kind);
        ++appended;
    }
    if (ellipsisFirst && !variadic) {
        AppendParameterToFuncType(func, 0, PARAMETER_3);
        ++appended;
    }
    func->signature->ellipsisCount = appended;
}

void LookupContext::FillTypeDetails(unsigned id)
{
    int size;
    const lfRecord *record = trp->GetTypeRecord(id, &size);
    TRReader reader;
    reader.start = (const char *)record;
    reader.end = reader.start + size;
    reader.cursor = reader.start;
    TypeMap *allTypes = typeMap;
    TypeMap::iterator it = allTypes->find(id);
    tagRICHTYPE *type = it._Ptr == allTypes->end()._Ptr ? 0 : it->second;
    if (TypeIsConflicting(type) && record->leaf != 0x1505 && record->leaf != 0x1504)
        return;
    int leaf = record->leaf;
    unsigned index; // one variable for this type, element type and field list: they share a stack slot
    if (leaf == 0x1009) { // member function
        const lfMFunc *function = (const lfMFunc *)record;
        type->kind = 6;
        type->signature = (Signature *)getmem(0x22, sizeof(Signature));
        SetCallingConvention(type, (CV_call_e)function->call);
        tagRICHTYPE *thisType = 0;
        index = function->thisType;
        if (index) {
            TypeMap *types = typeMap;
            TypeMap::iterator it = types->find(index);
            if (it == types->end())
                thisType = 0;
            else
                thisType = it->second;
            type->signature->thisType = thisType;
        }
        unsigned returnId = function->returnType;
        tagRICHTYPE *returnType;
        TypeMap *types2 = typeMap;
        TypeMap::iterator found = types2->find(returnId);
        if (found == types2->end())
            returnType = 0;
        else
            returnType = found->second;
        int isVbaseCtor = 0;
        if (!function->returnsUdt) {
            if (function->ctor)
                returnType = thisType;
            if (function->ctorVbase)
                isVbaseCtor = 1;
        }
        AppendParameterToFuncType(type, returnType, PARAMETER_4);
        type->signature->parameterCount = 1;
        BuildFunctionArgumentList(type, returnType, thisType, function->arguments, isVbaseCtor, function->returnsUdt);
    } else if (leaf == 0x1002) { // pointer
        type->kind = 7;
        unsigned pointee = ((const lfPointer *)record)->type;
        if (pointee)
            type->element = LookUpType(pointee);
    } else if (leaf == 0x1008) { // function
        const lfProc *function = (const lfProc *)record;
        type->kind = 8;
        type->signature = (Signature *)getmem(0x22, sizeof(Signature));
        SetCallingConvention(type, (CV_call_e)function->call);
        unsigned returnId = function->returnType;
        tagRICHTYPE *returnType = LookUpType(returnId);
        AppendParameterToFuncType(type, returnType, PARAMETER_4);
        type->signature->parameterCount = 1;
        BuildFunctionArgumentList(type, returnType, 0, function->arguments, 0, function->returnsUdt);
    } else if (leaf == 0x1001) { // const, volatile
        const lfModifier *modifier = (const lfModifier *)record;
        type->kind = 5;
        unsigned flags = 0;
        if (modifier->isConst)
            flags = 1;
        if (modifier->isVolatile)
            flags |= 4;
        if (modifier->isUnaligned)
            flags |= 0x10;
        Modifier *m = (Modifier *)getmem(0x22, sizeof(Modifier));
        m->flags = flags;
        m->field_4 = 0;
        type->modifier = m;
        unsigned modified = modifier->type;
        type->modified = LookUpType(modified);
    } else if (leaf == 0x1503) { // array
        type->kind = 2;
        index = ((const lfArray *)record)->elementType;
        type->element = LookUpType(index);
    } else { // struct, class, union
        CV_prop property;
        if (record->leaf != 0x1506) {
            const lfClass *c = (const lfClass *)record;
            property = c->property;
            index = c->fields;
            reader.cursor = c->data;
        } else {
            const lfUnion *u = (const lfUnion *)record;
            property = u->property;
            index = u->fields;
            reader.cursor = u->data;
        }
        if (!type->symbol) {
            reader.ReadUnsigned(); // the size
            reader.ReadString(); // the name; the decorated one follows
            type->symbol = CreateTypeSymbol(reader.ReadString());
        }
        if (property.fwdref)
            return;
        ProcessFieldList(index, type);
        type->kind = record->leaf == 0x1504 ? 3 : record->leaf == 0x1505 ? 4 : 9;
    }
}

} // namespace TypeSystem
