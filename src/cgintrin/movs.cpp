// Lowering of __movsb/__movsw/__movsd/__movsq intrinsics (cgintrin.obj).
// build: ltcg
class TupleType {
public:
    unsigned bits;
    TupleType(const TupleType &o) : bits(o.bits) {}
};

class Tuple {
public:
    static Tuple *__fastcall AppendSrc(Tuple *instr, Tuple *src);
    static Tuple *__fastcall AppendDst(Tuple *instr, Tuple *dst);
    static Tuple *__fastcall MakeSymSet(unsigned int pas);
    static Tuple *__fastcall MakeMultiSrc(unsigned long op, TupleType type, Tuple *s0, Tuple *s1, Tuple *s2, Tuple *s3, Tuple *s4, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos);
};

Tuple *__fastcall LoForceOprToType(Tuple *arg, TupleType type, Tuple *instr);
unsigned int __fastcall MscGetSrcPasIndex(Tuple *instr);
unsigned int __fastcall MscGetDstPasIndex(Tuple *instr);

extern volatile int g_movs_sink;
__declspec(noinline) Tuple *__fastcall Tuple::MakeMultiSrc(unsigned long op, TupleType type, Tuple *s0, Tuple *s1, Tuple *s2, Tuple *s3, Tuple *s4, void (__fastcall *fn)(Tuple *, Tuple *), Tuple *pos)
{
    (void)s3; (void)s4; (void)fn;
    g_movs_sink = (int)(op + type.bits + (unsigned)s0 + (unsigned)s1 + (unsigned)s2 + (unsigned)pos);
    return s0;
}

Tuple *__fastcall CgiMovsOtherOpCaller(unsigned long op, TupleType type, Tuple *s0, Tuple *s1, Tuple *s2, Tuple *pos)
{
    return Tuple::MakeMultiSrc(op, type, s0, s1, s2, 0, 0, 0, pos);
}

extern TupleType g_103fa5e8;
__declspec(thread) struct MovsTls {
    char pad[0xdcf4];
    int dcf4;
} tls_0;
class ValidateNoWorkerWrite;
template<class T, class V> class AccessControlled { public: T value; };
extern AccessControlled<int, ValidateNoWorkerWrite> FWvmSafe;

// @ 0x1024d7d0 exact
Tuple *__fastcall CgiMovs(TupleType type, Tuple *instr, Tuple **args)
{
    Tuple *res = Tuple::MakeMultiSrc(0x20c, type, args[0], args[1],
        LoForceOprToType(args[2], g_103fa5e8, instr), 0, 0, 0, instr);
    if (tls_0.dcf4 && !FWvmSafe.value) {
        Tuple::AppendSrc(res, Tuple::MakeSymSet(MscGetSrcPasIndex(instr)));
        Tuple::AppendDst(res, Tuple::MakeSymSet(MscGetDstPasIndex(instr)));
    }
    return res;
}
