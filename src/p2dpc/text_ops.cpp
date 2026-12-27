struct tagSYMBOL;
struct tagBV;
struct tagSYM {
    char pad[0xc];
    tagSYM *base;
    char field_10[0x10];
    unsigned key;
    unsigned field_24;
    int offset;
    char field_2c[0x24];
    unsigned char flags;
};
struct tagSYMLIST { tagSYMLIST *next; tagSYMBOL *symbol; };
struct callStubInfo {
    char pad[0x60];
    tagBV *sideEffects;
};
callStubInfo *sub_102342d0();
tagSYM *SSGetBESym(tagSYMBOL *);
unsigned char SbvTestBit(tagBV *, unsigned long);
class Tuple {
public:
    unsigned field_0;
    Tuple *next;
    unsigned field_8;
    unsigned char kind;
    char field_d[3];
    unsigned short typeBits;
    char field_12[0x12];
    tagSYM *sym;
    char field_28[8];
    Tuple *src;
};
template<int Pool, class T> class UTCPoolAllocator;
namespace std {
template<class T, class A> class vector { public: void push_back(T const &); };
}
struct Output {
    char pad[0x7c];
    std::vector<Tuple *, UTCPoolAllocator<8, Tuple *> > *lines;
};
class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template<class T> void Append(T);
        void __cdecl Format(const char *, ...);
        void NewLine();
    };
protected:
    char pad[0xc];
    Tuple *current;
    unsigned field_10;
    Output *output;
    TextBuffer text;
    char field_19[0xec - 0x19];
    int tagged;

    __forceinline void FinishLine()
    {
        output->lines->push_back(current);
        text.NewLine();
    }
    void GenSideEffectsForSym(tagSYM *);
    void GenSideEffects(tagSYMLIST *);
    void GenVarUse(Tuple *, int, int, int);
    void GenDoubleUse(Tuple *, int);
    void GenDoubleOpOperandsInit(Tuple *);
    void GenReinterpreter(Tuple *);
    void GenReadDword(Tuple *, Tuple *);
    void GenWriteMultibyte(Tuple *, Tuple *);
    void GenArrayUse(Tuple *, unsigned, int);
    void GenMemResourceLoad(Tuple *, unsigned, int);
    void GenMemResourceStoreStart(Tuple *, unsigned, int);
    void GenMemResourceStoreComplete();
};

// @ 0x10232790 forced frame align pad
void DPCCodeEmitter::GenSideEffects(tagSYMLIST *list)
{
    bool started = false;
    for (; list; list = list->next) {
        tagSYM *s = SSGetBESym(list->symbol);
        if (s && SbvTestBit(sub_102342d0()->sideEffects, s->key) && (s->base->flags & 0x20)) {
            if (!started) {
                text.Append("if (__side_effects_cond_var) {");
                FinishLine();
                started = true;
            }
            GenSideEffectsForSym(s);
        }
    }
    if (started) {
        text.Append("}");
        FinishLine();
    }
}

// @ 0x1022f900 forced frame align pad; prio this first; reg this edi
void DPCCodeEmitter::GenDoubleOpOperandsInit(Tuple *t)
{
    int i = 0;
    for (Tuple *s = t->src; s; s = s->next, ++i) {
        text.Format("double _tmp_dfp_%d", i);
        text.Append("=");
        if (s->kind == 8) {
            GenVarUse(s, 1, 0, 0);
            text.Append(";");
        } else {
            text.Append("asdouble(");
            GenDoubleUse(s, 1);
            text.Append(",");
            GenDoubleUse(s, 0);
            text.Append(");");
        }
        FinishLine();
    }
}
// @ 0x10232480 forced frame align pad
void DPCCodeEmitter::GenReadDword(Tuple *dst, Tuple *offset)
{
    if (dst->sym->flags & 1) {
        GenVarUse(dst, 0, 1, 0);
        text.Append("=");
        if (tagged)
            GenMemResourceLoad(offset, 0, 1);
        else
            text.Append("0");
        text.Append(";");
        FinishLine();
    }
    GenVarUse(dst, 0, 0, 0);
    text.Append("=");
    GenReinterpreter(dst);
    text.Append("(");
    GenMemResourceLoad(offset, 0, 0);
    text.Append(")");
    text.Append(";");
    FinishLine();
}

// @ 0x10233b20 forced counts entry=1 fill; speed off
void DPCCodeEmitter::GenWriteMultibyte(Tuple *offset, Tuple *src)
{
    unsigned size = src->typeBits & 0xfff;
    int first = src->sym->offset / 4;
    if (src->sym->base->flags & 4) {
        for (unsigned i = 0; i < size / 4; ++i) {
            if (tagged) {
                GenMemResourceStoreStart(offset, i, 1);
                GenArrayUse(src, first + i, 1);
                GenMemResourceStoreComplete();
                FinishLine();
            }
        }
    }
    for (unsigned i = 0; i < size / 4; ++i) {
        GenMemResourceStoreStart(offset, i, 0);
        GenArrayUse(src, first + i, 0);
        GenMemResourceStoreComplete();
        FinishLine();
    }
}
