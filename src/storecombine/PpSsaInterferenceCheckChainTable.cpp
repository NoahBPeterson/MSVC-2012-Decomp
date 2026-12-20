// storecombine.obj: does any chain in the table interfere with its column's last tuple?

class Tuple {
public:
    void *vtable;                                      // 0
    Tuple *next;                                       // 4
    int opcode;                                        // 8
    char field_c[0x18 - 0xc];
    Tuple *prev;                                       // 18
};

struct Chaintbl {
    int rows;                                          // 0
    int cols;                                          // 4
    int field_8;                                       // 8
    Tuple *cell[4][10];                                // c, rows of 0x28 bytes
    int field_ac;
    int field_b0;
    int field_b4[3];
    Tuple *last[10];                                   // b4
};

Tuple *__fastcall PpSsaHasMemLeaf(Tuple *t, long *offset);
Tuple *__fastcall PpSsaDefInRange(Tuple *def, Tuple *limit, Tuple *op);

// @ 0x101a3870 open 98% layout: the original places the return-1 block right after the entry test and swaps the two spill slots (self -0xc, t -0x10); both look profile-driven
int __fastcall PpSsaInterferenceCheckChainTable(Chaintbl &tbl)
{
    Tuple *t, *self;
    for (int col = 1; col < tbl.cols; col++) {
        self = tbl.last[col - 1];
        for (int row = 0; row < tbl.rows; row++) {
            t = tbl.cell[row][col - 1];
            if (t != self) {
                Tuple *m = PpSsaHasMemLeaf(t, (long *)t);  // second argument is dead in the callee; the original passes t's register along
                if (m && PpSsaDefInRange(self, t->prev, m))
                    return 0;
            }
        }
    }
    return 1;
}
