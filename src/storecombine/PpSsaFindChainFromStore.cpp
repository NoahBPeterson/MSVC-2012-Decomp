// storecombine.obj: try to extend a store chain with the store t

class Tuple {
public:
    void *vtable;                                      // 0
    Tuple *next;                                       // 4
    int opcode;                                        // 8
    char field_c[0x14 - 0xc];
    unsigned field_14;                                 // 14
    char field_18[0x30 - 0x18];
    Tuple *field_30;                                   // 30
};

struct Chaintbl {
    char field_0[0xac];
    int field_ac;
    int field_b0;
};

struct TlsEntry {
    int kind;
    int field_4;
    int field_8;
};

extern __declspec(thread) TlsEntry *tls_114cc;

int __fastcall PpSsaAddStoreToChaintbl(Chaintbl &tbl, Tuple *t, int n);
int __fastcall PpSsaIsIntConst(Tuple *t, __int64 *value);
Tuple *__fastcall PpSsaFindDef(Tuple *use, Tuple **def);
int __fastcall PpSsaFindChainFromStoreHelper(Chaintbl &tbl, Tuple *t, int n, int flag);

// @ 0x1007dac0 layout
int __fastcall PpSsaFindChainFromStore(Chaintbl &tbl, Tuple *t, int n)
{
    Tuple *src = t->field_30;
    if (PpSsaAddStoreToChaintbl(tbl, t, n)) {
        if (!PpSsaIsIntConst(src, 0)) {
            Tuple *def;
            Tuple *r = PpSsaFindDef(src, &def);
            int kind = tls_114cc[def->field_14 >> 2].kind;
            if (kind == 1)
                return PpSsaFindChainFromStoreHelper(tbl, r, n, kind);
            return tbl.field_b0 * kind >= tbl.field_ac;
        }
        return 1;
    }
    return 0;
}
