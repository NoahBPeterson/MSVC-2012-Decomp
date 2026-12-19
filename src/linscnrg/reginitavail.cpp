// Returns the initial available register bit vector for a linear-scan interval.
struct tagBV;

class TupleType {
public:
    unsigned bits;
    TupleType() : bits(0) {}
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    TupleType type; // 0x00
};

struct RegEntry {
    Tuple *tuple;     // 0x00
    char pad_04[0x60];
};

struct tagLSRAINTERVAL {
    Tuple *tuple;     // 0x00
    char pad_04[0x10];
    int regId;        // 0x14
};

extern TupleType g_103fa330[];
extern __declspec(thread) RegEntry *tls_113f4;

int __fastcall NColMdGetRegClassIndexFromType(TupleType type);
tagBV *__fastcall NColMdGetInitialRegisters(TupleType type);

// @ 0x1009cbe0 open 68% frame: whole body; every instruction matches except a dead push ecx/pop ecx frame slot and the TLS fallback block placed after ret
tagBV *__fastcall LsraRegInitAvail(tagLSRAINTERVAL *iv)
{
    Tuple *t = iv->tuple;
    if (!t)
        t = tls_113f4[iv->regId].tuple;
    int cls = NColMdGetRegClassIndexFromType(t->type);
    return NColMdGetInitialRegisters(g_103fa330[cls]);
}
