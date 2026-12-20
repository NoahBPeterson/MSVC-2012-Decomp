// DPCCodeEmitter::GenCond: appends the HLSL comparison operator text for a condition code.
extern unsigned short g_1001b140[];
extern char g_1003da7c[];
extern char g_1003da78[];
extern char g_1003da84[];
extern char g_1003da80[];
extern char g_1002bb34[];
extern char g_1002bb30[];
// assert returns as far as the compiler knows; __assume(0) after the call gives the original's code.
void __fastcall assert(const unsigned short *file, int line);

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
    };
    char field_0[0x18];
    TextBuffer text;            // +0x18
protected:
    void __thiscall GenCond(unsigned char cond, int flag);
};

// @ 0x1022ef50 exact
void __thiscall DPCCodeEmitter::GenCond(unsigned char cond, int flag)
{
    if (flag == 0) {
        switch (cond) {
        case 1:  text.Append<char *>(g_1003da7c); break;
        case 2:  text.Append<char *>(g_1003da78); break;
        case 3:  text.Append<char *>(g_1002bb30); break;
        case 4:  text.Append<char *>(g_1002bb34); break;
        case 5:  text.Append<char *>(g_1003da80); break;
        case 6:  text.Append<char *>(g_1003da84); break;
        case 7:  text.Append<char *>(g_1002bb30); break;
        case 8:  text.Append<char *>(g_1002bb34); break;
        case 9:  text.Append<char *>(g_1003da80); break;
        case 10: text.Append<char *>(g_1003da84); break;
        default: { assert(g_1001b140, 0x16e8); __assume(0); }
        }
    } else {
        switch (cond) {
        case 2:  text.Append<char *>(g_1003da7c); break;
        case 1:  text.Append<char *>(g_1003da78); break;
        case 3:  text.Append<char *>(g_1003da84); break;
        case 4:  text.Append<char *>(g_1003da80); break;
        case 5:  text.Append<char *>(g_1002bb34); break;
        case 6:  text.Append<char *>(g_1002bb30); break;
        case 7:  text.Append<char *>(g_1003da84); break;
        case 8:  text.Append<char *>(g_1003da80); break;
        case 9:  text.Append<char *>(g_1002bb34); break;
        case 10: text.Append<char *>(g_1002bb30); break;
        default: { assert(g_1001b140, 0x1704); __assume(0); }
        }
    }
}
