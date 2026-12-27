// InitContextMembers (context.obj): sets every member of a thread's compiler context to its start value.
// Offsets are read off 17.00.61030 (fields without a known meaning are named by their offset).

struct State {
    int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    int field_14;
    int field_18;
    int field_1c;
    int field_20;
    int field_24;
    int field_28;
    int field_2c;
    unsigned char field_30;
    char field_31[0x33];
};

class TupleType { public: unsigned bits; };
extern TupleType g_103e7004;
extern State g_103e7008;
extern const unsigned long *const g_100015e4[];     // the registers of each class, in the order they are given out
extern const unsigned g_10001604[];                 // how many

struct CContext {
    char pad_0[0x9864];
    char *field_9864;                               // 0x9864
    char pad_9868[0x20c4];
    int field_b92c;                                 // 0xb92c
    char pad_b930[4];
    int field_b934;                                 // 0xb934
    int field_b938;                                 // 0xb938
    char pad_b93c[4];
    int field_b940;                                 // 0xb940
    int field_b944;                                 // 0xb944
    char pad_b948[0x34];
    int field_b97c;                                 // 0xb97c
    int field_b980;                                 // 0xb980
    char pad_b984[4];
    int field_b988;                                 // 0xb988
    int field_b98c;                                 // 0xb98c
    char pad_b990[0x14];
    int field_b9a4;                                 // 0xb9a4
    char pad_b9a8[4];
    int field_b9ac;                                 // 0xb9ac
    int field_b9b0;                                 // 0xb9b0
    int field_b9b4;                                 // 0xb9b4
    char pad_b9b8[0x1030];
    int field_c9e8;                                 // 0xc9e8
    int field_c9ec;                                 // 0xc9ec
    char pad_c9f0[0x10];
    int field_ca00;                                 // 0xca00
    int field_ca04;                                 // 0xca04
    int field_ca08;                                 // 0xca08
    int field_ca0c;                                 // 0xca0c
    char pad_ca10[4];
    int field_ca14;                                 // 0xca14
    char pad_ca18[0x1004];
    int field_da1c;                                 // 0xda1c
    char pad_da20[4];
    int field_da24;                                 // 0xda24
    char pad_da28[0x1a0];
    int field_dbc8;                                 // 0xdbc8
    char pad_dbcc[0x80];
    int field_dc4c;                                 // 0xdc4c
    int field_dc50;                                 // 0xdc50
    char pad_dc54[4];
    int field_dc58;                                 // 0xdc58
    int field_dc5c;                                 // 0xdc5c
    int field_dc60;                                 // 0xdc60
    char pad_dc64[0x34];
    int field_dc98;                                 // 0xdc98
    int field_dc9c;                                 // 0xdc9c
    int field_dca0;                                 // 0xdca0
    int field_dca4;                                 // 0xdca4
    int field_dca8;                                 // 0xdca8
    int field_dcac;                                 // 0xdcac
    int field_dcb0;                                 // 0xdcb0
    int field_dcb4;                                 // 0xdcb4
    int field_dcb8;                                 // 0xdcb8
    char pad_dcbc[4];
    int field_dcc0;                                 // 0xdcc0
    int field_dcc4;                                 // 0xdcc4
    char pad_dcc8[4];
    int field_dccc;                                 // 0xdccc
    int field_dcd0;                                 // 0xdcd0
    int field_dcd4;                                 // 0xdcd4
    int field_dcd8;                                 // 0xdcd8
    char pad_dcdc[0xc];
    unsigned char field_dce8;                       // 0xdce8
    char pad_dce9[3];
    int field_dcec;                                 // 0xdcec
    int field_dcf0;                                 // 0xdcf0
    int field_dcf4;                                 // 0xdcf4
    char pad_dcf8[4];
    int field_dcfc;                                 // 0xdcfc
    int field_dd00;                                 // 0xdd00
    int field_dd04;                                 // 0xdd04
    int field_dd08;                                 // 0xdd08
    int field_dd0c;                                 // 0xdd0c
    int field_dd10;                                 // 0xdd10
    int field_dd14;                                 // 0xdd14
    int field_dd18;                                 // 0xdd18
    char pad_dd1c[4];
    int field_dd20;                                 // 0xdd20
    char pad_dd24[0xc];
    int field_dd30;                                 // 0xdd30
    int field_dd34;                                 // 0xdd34
    int field_dd38;                                 // 0xdd38
    int field_dd3c;                                 // 0xdd3c
    int field_dd40;                                 // 0xdd40
    char pad_dd44[0x3c];
    int field_dd80;                                 // 0xdd80
    int field_dd84;                                 // 0xdd84
    int field_dd88;                                 // 0xdd88
    int field_dd8c;                                 // 0xdd8c
    int field_dd90;                                 // 0xdd90
    int field_dd94;                                 // 0xdd94
    int field_dd98;                                 // 0xdd98
    int field_dd9c;                                 // 0xdd9c
    int field_dda0;                                 // 0xdda0
    int field_dda4;                                 // 0xdda4
    int field_dda8;                                 // 0xdda8
    int field_ddac;                                 // 0xddac
    int field_ddb0;                                 // 0xddb0
    int field_ddb4;                                 // 0xddb4
    int field_ddb8;                                 // 0xddb8
    int field_ddbc;                                 // 0xddbc
    int field_ddc0;                                 // 0xddc0
    int field_ddc4;                                 // 0xddc4
    int field_ddc8;                                 // 0xddc8
    int field_ddcc;                                 // 0xddcc
    int field_ddd0;                                 // 0xddd0
    int field_ddd4;                                 // 0xddd4
    unsigned char field_ddd8;                       // 0xddd8
    char pad_ddd9[0x27];
    int field_de00;                                 // 0xde00
    int field_de04;                                 // 0xde04
    int field_de08;                                 // 0xde08
    int field_de0c;                                 // 0xde0c
    int field_de10;                                 // 0xde10
    int field_de14;                                 // 0xde14
    int field_de18;                                 // 0xde18
    int field_de1c;                                 // 0xde1c
    int field_de20;                                 // 0xde20
    int field_de24;                                 // 0xde24
    int field_de28;                                 // 0xde28
    int field_de2c;                                 // 0xde2c
    int field_de30;                                 // 0xde30
    char pad_de34[0x34];
    int field_de68;                                 // 0xde68
    int field_de6c;                                 // 0xde6c
    int field_de70;                                 // 0xde70
    int field_de74;                                 // 0xde74
    char pad_de78[0xa0];
    int field_df18;                                 // 0xdf18
    int field_df1c;                                 // 0xdf1c
    int field_df20;                                 // 0xdf20
    int field_df24;                                 // 0xdf24
    unsigned char field_df28;                       // 0xdf28
    char pad_df29[3];
    State field_df2c;                               // 0xdf2c
    char pad_df90[0x108];
    int field_e098;                                 // 0xe098
    int field_e09c;                                 // 0xe09c
    int field_e0a0;                                 // 0xe0a0
    int field_e0a4;                                 // 0xe0a4
    int field_e0a8;                                 // 0xe0a8
    int field_e0ac;                                 // 0xe0ac
    int field_e0b0;                                 // 0xe0b0
    int field_e0b4;                                 // 0xe0b4
    char pad_e0b8[4];
    int field_e0bc;                                 // 0xe0bc
    int field_e0c0;                                 // 0xe0c0
    char pad_e0c4[4];
    char field_e0c8[0x15];                           // 0xe0c8
    char pad_e0dd[3];
    int field_e0e0;                                 // 0xe0e0
    char pad_e0e4[0x198];
    int field_e27c;                                 // 0xe27c
    char pad_e280[0x830];
    int field_eab0;                                 // 0xeab0
    int field_eab4;                                 // 0xeab4
    int field_eab8;                                 // 0xeab8
    char pad_eabc[0xfc];
    int field_ebb8;                                 // 0xebb8
    int field_ebbc;                                 // 0xebbc
    int field_ebc0;                                 // 0xebc0
    int field_ebc4;                                 // 0xebc4
    char pad_ebc8[0xc];
    int field_ebd4;                                 // 0xebd4
    int field_ebd8;                                 // 0xebd8
    char pad_ebdc[0x14];
    int field_ebf0;                                 // 0xebf0
    int field_ebf4;                                 // 0xebf4
    int field_ebf8;                                 // 0xebf8
    char pad_ebfc[0x10];
    int field_ec0c;                                 // 0xec0c
    char pad_ec10[0xc];
    int field_ec1c;                                 // 0xec1c
    char pad_ec20[8];
    int field_ec28;                                 // 0xec28
    int field_ec2c;                                 // 0xec2c
    int field_ec30;                                 // 0xec30
    char pad_ec34[0x3c];
    int field_ec70;                                 // 0xec70
    unsigned char field_ec74;                       // 0xec74
    char pad_ec75[3];
    int field_ec78;                                 // 0xec78
    int field_ec7c;                                 // 0xec7c
    int field_ec80;                                 // 0xec80
    int field_ec84;                                 // 0xec84
    char pad_ec88[4];
    int field_ec8c;                                 // 0xec8c
    int field_ec90;                                 // 0xec90
    int field_ec94;                                 // 0xec94
    char pad_ec98[0x50];
    int field_ece8;                                 // 0xece8
    int field_ecec;                                 // 0xecec
    int field_ecf0;                                 // 0xecf0
    int field_ecf4;                                 // 0xecf4
    int field_ecf8;                                 // 0xecf8
    int field_ecfc;                                 // 0xecfc
    char pad_ed00[0x2b0];
    int field_efb0;                                 // 0xefb0
    char pad_efb4[0x5f0];
    int field_f5a4;                                 // 0xf5a4
    char pad_f5a8[4];
    unsigned char field_f5ac;                       // 0xf5ac
    unsigned char field_f5ad;                       // 0xf5ad
    unsigned char field_f5ae;                       // 0xf5ae
    char pad_f5af[0x1e];
    unsigned char field_f5cd;                       // 0xf5cd
    char pad_f5ce[0x22];
    int field_f5f0;                                 // 0xf5f0
    char pad_f5f4[0xf4];
    unsigned char field_f6e8;                       // 0xf6e8
    char pad_f6e9[7];
    int field_f6f0;                                 // 0xf6f0
    unsigned char field_f6f4;                       // 0xf6f4
    unsigned char field_f6f5;                       // 0xf6f5
    char pad_f6f6[2];
    int field_f6f8;                                 // 0xf6f8
    int field_f6fc;                                 // 0xf6fc
    int field_f700;                                 // 0xf700
    int field_f704;                                 // 0xf704
    char pad_f708[0x1020];
    int field_10728;                                // 0x10728
    char pad_1072c[0xd8];
    int field_10804;                                // 0x10804
    char pad_10808[0x78];
    int field_10880;                                // 0x10880
    char pad_10884[0x30];
    int field_108b4;                                // 0x108b4
    int field_108b8;                                // 0x108b8
    char pad_108bc[0xc];
    int field_108c8;                                // 0x108c8
    int field_108cc;                                // 0x108cc
    char pad_108d0[0xc];
    int field_108dc;                                // 0x108dc
    char pad_108e0[0xbd4];
    int field_114b4;                                // 0x114b4
    char pad_114b8[8];
    int field_114c0;                                // 0x114c0
    char pad_114c4[0x34];
    int field_114f8;                                // 0x114f8
    char pad_114fc[4];
    int field_11500;                                // 0x11500
    char pad_11504[0x38];
    int field_1153c;                                // 0x1153c
    char pad_11540[0x38];
    int field_11578;                                // 0x11578
    int field_1157c;                                // 0x1157c
    int field_11580;                                // 0x11580
    int field_11584;                                // 0x11584
    int field_11588;                                // 0x11588
    int field_1158c;                                // 0x1158c
    int field_11590;                                // 0x11590
    unsigned char field_11594;                      // 0x11594
    char pad_11595[3];
    int field_11598;                                // 0x11598
    int field_1159c;                                // 0x1159c
    unsigned char field_115a0;                      // 0x115a0
    char pad_115a1[3];
    int field_115a4;                                // 0x115a4
    int field_115a8;                                // 0x115a8
    char pad_115ac[0x4c];
    int field_115f8;                                // 0x115f8
    int field_115fc;                                // 0x115fc
    char pad_11600[0x44];
    int field_11644[8];                             // 0x11644
    int field_11664[11];                            // 0x11664
    int field_11690;                                // 0x11690
    char pad_11694[0x2c];
    int field_116c0;                                // 0x116c0
    int field_116c4;                                // 0x116c4
    int field_116c8;                                // 0x116c8
    int field_116cc;                                // 0x116cc
    char pad_116d0[0x284];
    int field_11954;                                // 0x11954
    char pad_11958[0xa94];
    int field_123ec;                                // 0x123ec
    char pad_123f0[8];
    int field_123f8;                                // 0x123f8
    char pad_123fc[0x14];
    int field_12410;                                // 0x12410
    int field_12414;                                // 0x12414
    int field_12418;                                // 0x12418
    int field_1241c;                                // 0x1241c
    int field_12420;                                // 0x12420
    int field_12424;                                // 0x12424
    int field_12428;                                // 0x12428
    char pad_1242c[0x548];
    int field_12974;                                // 0x12974
};

// @ 0x100941a0 exact
void __fastcall InitContextMembers(CContext *context)
{
    context->field_9864 = "Unknown";
    context->field_b92c = 0;
    context->field_b934 = 0;
    context->field_b938 = 0;
    context->field_b940 = 0;
    context->field_b944 = 0;
    context->field_b97c = 0;
    context->field_b980 = 0;
    context->field_b988 = 0;
    context->field_b98c = 0;
    context->field_b9a4 = 0;
    context->field_b9ac = 0;
    context->field_b9b0 = 0;
    context->field_b9b4 = 0;
    context->field_c9e8 = 8;
    context->field_c9ec = 0xb;
    context->field_ca00 = 0;
    context->field_ca04 = 0;
    context->field_ca08 = 0;
    context->field_ca0c = 0;
    context->field_ca14 = 0;
    context->field_da1c = 1;
    context->field_da24 = 0;
    context->field_dbc8 = 0;
    context->field_dc4c = 0;
    context->field_dc50 = 1;
    context->field_dc58 = 0;
    context->field_dc5c = 0;
    context->field_dc60 = 0;
    context->field_dc98 = g_103e7004.bits;
    context->field_dc9c = g_103e7004.bits;
    context->field_dca0 = 1;
    context->field_dca4 = 0;
    context->field_dca8 = 0;
    context->field_dcac = 1;
    context->field_dcb0 = 0;
    context->field_dcb4 = 0;
    context->field_dcb8 = 0;
    context->field_dcc0 = 0;
    context->field_dcc4 = 0;
    context->field_dccc = 0;
    context->field_dcd0 = 0;
    context->field_dcd4 = 0;
    context->field_dcd8 = 0;
    context->field_dce8 = 0;
    context->field_dcec = 0;
    context->field_dcf0 = 0;
    context->field_dcf4 = 0;
    context->field_dcfc = 0;
    context->field_dd00 = 1;
    context->field_dd04 = 0;
    context->field_dd08 = 0;
    context->field_dd0c = 0;
    context->field_dd10 = 8;
    context->field_dd14 = 0;
    context->field_dd18 = 0;
    context->field_dd20 = 1;
    context->field_dd30 = 1;
    context->field_dd34 = 0;
    context->field_dd38 = 1;
    context->field_dd3c = 0;
    context->field_dd40 = -1;
    context->field_dd80 = -1;
    context->field_dd84 = 0;
    context->field_dd88 = 0;
    context->field_dd8c = 0;
    context->field_dd90 = 0;
    context->field_dd94 = 0;
    context->field_dd98 = 0;
    context->field_dd9c = 0;
    context->field_dda0 = 0;
    context->field_dda4 = 0;
    context->field_dda8 = 0;
    context->field_ddac = 0;
    context->field_ddb0 = 0;
    context->field_ddb4 = 0;
    context->field_ddb8 = 0;
    context->field_ddbc = 0;
    context->field_ddc0 = 0;
    context->field_ddc4 = 0;
    context->field_ddc8 = -1;
    context->field_ddcc = -1;
    context->field_ddd0 = -1;
    context->field_ddd4 = -1;
    context->field_ddd8 = 0;
    context->field_de00 = 0;
    context->field_de04 = 0;
    context->field_de08 = 0;
    context->field_de0c = 0;
    context->field_de10 = 0;
    context->field_de14 = 0;
    context->field_de18 = 0;
    context->field_de1c = 0;
    context->field_de20 = 0;
    context->field_de24 = 0;
    context->field_de28 = 0;
    context->field_de2c = 0;
    context->field_de30 = 0;
    context->field_de68 = -1;
    context->field_de6c = 0;
    context->field_de70 = 0;
    context->field_de74 = 0;
    context->field_df18 = 0;
    context->field_df1c = 0;
    context->field_df20 = 0;
    context->field_df24 = 0;
    context->field_df28 = 0;
    context->field_df2c = g_103e7008;
    context->field_e098 = 0;
    context->field_e09c = 0;
    context->field_e0a0 = 0;
    context->field_e0a4 = 0;
    context->field_e0a8 = 0;
    context->field_e0ac = 0;
    context->field_e0b0 = 0;
    context->field_e0b4 = 0;
    context->field_e0bc = 0;
    context->field_e0c0 = 0;
    for (int i = 0; i < 0x15; ++i)
        context->field_e0c8[i] = "@_RTC_Check_#_to_#@#"[i];
    context->field_e0e0 = 0;
    context->field_e27c = 0;
    context->field_eab0 = 0;
    context->field_eab4 = 0;
    context->field_eab8 = 0;
    context->field_ebb8 = 0;
    context->field_ebbc = 0;
    context->field_ebc0 = 0;
    context->field_ebc4 = 0;
    context->field_ebd4 = 0;
    context->field_ebd8 = 0;
    context->field_ebf0 = 0;
    context->field_ebf4 = 0;
    context->field_ebf8 = 0;
    context->field_ec0c = 0;
    context->field_ec1c = 0;
    context->field_ec28 = 0;
    context->field_ec2c = 0;
    context->field_ec30 = 0;
    context->field_ec70 = 0;
    context->field_ec74 = 1;
    context->field_ec78 = 0;
    context->field_ec7c = 0;
    context->field_ec80 = 0;
    context->field_ec84 = 0;
    context->field_ec8c = 0;
    context->field_ec90 = 0;
    context->field_ec94 = 0;
    context->field_ece8 = 0;
    context->field_ecec = 0;
    context->field_ecf0 = 0;
    context->field_ecf4 = 0;
    context->field_ecf8 = 0;
    context->field_ecfc = 0;
    context->field_efb0 = 0;
    context->field_f5a4 = 0;
    context->field_f5ac = 0;                        // two bytes: c2 joins the stores into one of bx
    context->field_f5ad = 0;
    context->field_f5ae = 0;
    context->field_f5cd = 0;
    context->field_f5f0 = 0;
    context->field_f6e8 = 0;
    context->field_f6f0 = 0;
    context->field_f6f4 = 0;
    context->field_f6f5 = 0;
    context->field_f6f8 = 1;
    context->field_f6fc = 0;
    context->field_f700 = 1;
    context->field_f704 = 0;
    context->field_10728 = 0;
    context->field_10804 = 0;
    context->field_10880 = 0;
    context->field_108b4 = 0;
    context->field_108b8 = 0;
    context->field_108c8 = 0;
    context->field_108cc = 0;
    context->field_108dc = 0;
    context->field_114b4 = 0;
    context->field_114c0 = 0;
    context->field_114f8 = 0;
    context->field_11500 = 0;
    context->field_1153c = 1;
    context->field_11578 = 0;
    context->field_1157c = 0;
    context->field_11580 = 0;
    context->field_11584 = 0;
    context->field_11588 = 0;
    context->field_1158c = 0;
    context->field_11590 = 0;
    context->field_11594 = 0;
    context->field_11598 = 0;
    context->field_1159c = 0;
    context->field_115a0 = 0;
    context->field_115a4 = 0;
    context->field_115a8 = 0;
    context->field_115f8 = 0;
    context->field_115fc = 0;
    for (int i = 0; i < 8; ++i)
        context->field_11644[i] = (int)g_10001604[i];
    for (int i = 0; i < 8; ++i)
        context->field_11664[i] = (int)g_100015e4[i];
    context->field_11690 = 0x10;
    context->field_116c0 = 0;
    context->field_116c4 = 0;
    context->field_116c8 = 0;
    context->field_116cc = 0;
    context->field_11954 = 0;
    context->field_123ec = 0;
    context->field_123f8 = 0;
    context->field_12410 = 0;
    context->field_12414 = 0;
    context->field_12418 = 0;
    context->field_1241c = 0;
    context->field_12420 = 0;
    context->field_12424 = 0;
    context->field_12428 = 0;
    context->field_12974 = 0;
}
