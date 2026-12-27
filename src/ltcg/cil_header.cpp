struct _iobuf;
struct tagCOFF_PHYSSECT {
    char field_0[0x1c];
    unsigned long field_1c;
};
template<int N, class T> class BTree {
public:
    T *Find(unsigned);
};
#pragma pack(push, 1)
struct CilSection {
    char field_0[0x18];
    unsigned long field_18;
    char field_1c[0x32];
    unsigned section;
};
#pragma pack(pop)

template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<CilSection *, ValidateNoWorkerWrite> g_103e7f90;
class ValidateNoWorkerWrite;
extern AccessControlled<BTree<10, tagCOFF_PHYSSECT> *, ValidateNoWorkerWrite> g_103e6fe0;
void UtcCOMWriteCilObjHeader(_iobuf *, unsigned long, unsigned long, unsigned long, unsigned long);

// @ 0x101a95b0 forced 0,1,3,2; frame align pad; reg size ecx; reg first esi; reg file edi
void LtcgWriteCilObjHeader(_iobuf *file, unsigned long first, unsigned long second)
{
    unsigned long offset, size;
    if (!g_103e7f90.value)
        offset = size = 0;
    else {
        size = g_103e6fe0.value->Find(g_103e7f90.value->section)->field_1c;
        offset = g_103e7f90.value->field_18;
    }
    UtcCOMWriteCilObjHeader(file, first, second, offset, size);
}
