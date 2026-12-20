// DPCCodeEmitter::GenOperator: appends the HLSL operator text for an operator code.
extern unsigned short g_1001b140[];
extern char g_1002d62c[];
extern char g_1002d630[];
extern char g_1002d634[];
extern char g_1002d638[];
extern char g_1002d628[];
extern char g_1002bb40[];
extern char g_1003da88[];
extern char g_1003da8c[];
extern char g_1003da90[];
extern char g_1003da94[];
extern char g_1003da98[];
// assert returns as far as the compiler knows; __assume(0) after the call gives the original's code.
void __fastcall assert(const unsigned short *file, int line);

struct DPCCodeEmitter {
    struct TextBuffer {
        template <class T> void __thiscall Append(T v);
    };
    char field_0[0x18];
    TextBuffer text;            // +0x18
protected:
    void __thiscall GenOperator(unsigned long op);
};

// @ 0x10232230 exact
void __thiscall DPCCodeEmitter::GenOperator(unsigned long op)
{
    switch (op) {
    case 1293: case 1295: case 1296: case 1300: case 1303: case 1317:
        break;
    case 1301: text.Append<char *>(g_1002d62c); break;
    case 1302: case 1325: text.Append<char *>(g_1002d630); break;
    case 1324: text.Append<char *>(g_1002d638); break;
    case 1326: text.Append<char *>(g_1002bb40); break;
    case 1328: text.Append<char *>(g_1003da88); break;
    case 1329: text.Append<char *>(g_1002d634); break;
    case 1330: text.Append<char *>(g_1003da8c); break;
    case 1331: text.Append<char *>(g_1002d628); break;
    case 1332: text.Append<char *>(g_1003da90); break;
    case 1333: text.Append<char *>(g_1003da94); break;
    case 1335: text.Append<char *>(g_1003da98); break;
    case 1341: case 1343: case 1344: case 1345: case 1346: case 1347: case 1348:
        assert(g_1001b140, 0x1748); __assume(0);
    case 1316: case 1320: case 1349: case 1350: case 1351: case 1360: case 1362: case 1363:
        assert(g_1001b140, 0x1753); __assume(0);
    default:
        assert(g_1001b140, 0x1757); __assume(0);
    }
}
