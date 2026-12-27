// Puts the probe that counts entries at the start of an instrumented function.
struct tagSYM;
struct tagSYMBOL;
struct tagBLOCK;
struct tagPROBEINFO;
class TupleType {
public:
    unsigned bits;
    TupleType() {}
    TupleType(const TupleType &other) : bits(other.bits) {}
};
class Tuple {
public:
    void *field_0;
    Tuple *next;
    int opcode;
    unsigned char kind;
    unsigned char flags;
    unsigned char field_e;
    unsigned char condition;
    TupleType type;
    int field_14;
    Tuple *prev;
    tagBLOCK *block;
    int line;
    union { tagSYM *sym; unsigned char size; };
    union { int field_28; tagSYM *reg; tagBLOCK *start; tagPROBEINFO *probe; };
    union { int field_2c; tagSYM *indirect; };
    Tuple *src;
    Tuple *dst;
    int field_38;
    int field_3c;
    int field_40;
    int field_44;
    unsigned short intrinNum;
    static Tuple *FindNext(Tuple *, unsigned char);
    static void Remove(Tuple *, int);
    static void InsertAfter(Tuple *, Tuple *);
    static Tuple *MakeProbeWithInfo(tagPROBEINFO *);
};
struct tagMOD;
struct tagSYMBOL;
struct initil;
#pragma pack(push, 1)
struct tagSYMBOL {
    tagSYMBOL *link;                // 0x00
    int field_4;
    tagMOD *mod;                    // 0x08
    tagSYMBOL *segment;             // 0x0c
    int field_10;
    int field_14;
    int offset;                     // 0x18
    int size;                       // 0x1c
    unsigned flags;                 // 0x20
    int field_24[4];
    unsigned char storage;          // 0x34
    unsigned char field_35;
    unsigned char field_36;
    initil *init;                   // 0x37
    unsigned bits;                  // 0x3b
    unsigned char field_3f;
    unsigned char field_40;
    unsigned char field_41;
    unsigned char field_42;
    int alignment;                  // 0x43
    char field_47[13];
    tagSYMBOL **field_54;           // 0x54
    struct tagFUNCINFO *info;       // 0x58
    unsigned field_5c;
};
#pragma pack(pop)
enum _pogo_probe_type { PROBE_ENTRY = 0xb };
struct tagPROBEINFO {
    char field_0[0x1c];
    int field_1c;
    int field_20;
    int field_24;
};
#pragma pack(push, 1)
struct tagFUNCINFO {
    char field_0[0xcb];
    int field_cb;
    char field_cf[0x2d];
    unsigned field_fc;
};
#pragma pack(pop)
struct tagBLOCK {
    char field_0[0x1c];
    Tuple *first;
};
struct tagFUNC {
    tagSYMBOL *sym;
    int field_4;
    tagBLOCK **blocks;
};
template <class T, class Validation> class AccessControlled { public: T value; };
class ValidateNoWorkerWrite;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoMasterFlag;
extern AccessControlled<int, ValidateNoWorkerWrite> PogoNoMDSThunks;
tagPROBEINFO *PogoAllocProbeInfoFromPool(_pogo_probe_type, int);
void PogoMdInlinePathProbeThunk(tagFUNC *, Tuple *);
// @ 0x1011ac10 forced 0,4/1,2,3; conv ?PogoMdInlinePathProbeThunk@@YIXPAUtagFUNC@@PAVTuple@@@Z dead=0; conv ?Remove@Tuple@@SIXPAV1@H@Z dead=1; frame align pad
void PogoPrepEncode(tagFUNC *func)
{
    if (PogoNoMDSThunks.value && PogoMasterFlag.value == 1 && (func->sym->info->field_fc & 0x1000)) {
        Tuple *entry = Tuple::FindNext((*func->blocks)->first, 0x17);
        Tuple *probe = Tuple::MakeProbeWithInfo(PogoAllocProbeInfoFromPool(PROBE_ENTRY, 0));
        probe->probe->field_1c = 1;
        probe->probe->field_24 = func->sym->info->field_cb;
        probe->probe->field_20 = 0;
        Tuple::InsertAfter(entry, probe);
        PogoMdInlinePathProbeThunk(func, probe);
        Tuple::Remove(probe, 0);
    }
}
