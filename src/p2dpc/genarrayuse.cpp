struct tagSYM { int pad[0x50 / 4]; unsigned char field_50; };
extern __declspec(thread) int tls_dcf4;
int __fastcall sub_102348a0(tagSYM *);

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
        void __cdecl Format(const char *fmt, ...);
    };
    char pad[0x18];
    TextBuffer buf;
protected:
    static unsigned __fastcall GetSymHLSLArraySize(tagSYM *);
    void __thiscall GenSymName(tagSYM *, int);
    void __thiscall GenArrayUse(tagSYM *, unsigned, int);
};

// @ 0x1022d340 forced frame align pad
void __thiscall DPCCodeEmitter::GenArrayUse(tagSYM *sym, unsigned index, int arg)
{
    if (index < GetSymHLSLArraySize(sym)) {
        GenSymName(sym, arg);
        const char *fmt;
        if (!tls_dcf4 || sub_102348a0(sym)) {
            fmt = "[%d]";
        } else {
            fmt = "_%d";
            if (sym->field_50 & 8)
                fmt = "[%d]";
        }
        buf.Format(fmt, index);
    } else {
        buf.Append<char *>("__dummy_oob");
    }
}
