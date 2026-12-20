extern "C" __declspec(dllimport) int __cdecl isprint(int);
extern char g_1003ae8c[];

class DPCCodeEmitter {
public:
    class TextBuffer {
    public:
        template <class T> void Append(T v);
        void __cdecl Format(const char *fmt, ...);
        void AppendStringLiteral(const char *s);
    };
};

// @ 0x1022c040 open 93% schedule: original has the stack padding slot (push ecx) and keeps the printable-char Append call unmerged, mine tail-merges it with the \b case. Tried: /O2, ltcg, continue forms, split/negated isprint branch, escape-char local, int slots[2] pad: none beat 93%.
void __thiscall DPCCodeEmitter::TextBuffer::AppendStringLiteral(const char *s)
{
    for (char c = *s; c != 0; c = *++s) {
        int ch = (unsigned char)c;
        if (isprint(ch)) {
            if (c == '"' || c == '\\')
                Append<char>('\\');
            Append<char>(c);
        } else {
            switch (ch) {
            case 8:  Append<char>('\\'); Append<char>('b'); break;
            case 9:  Append<char>('\\'); Append<char>('t'); break;
            case 10: Append<char>('\\'); Append<char>('n'); break;
            case 12: Append<char>('\\'); Append<char>('f'); break;
            case 13: Append<char>('\\'); Append<char>('r'); break;
            default: Format(g_1003ae8c, ch); break;
            }
        }
    }
}
