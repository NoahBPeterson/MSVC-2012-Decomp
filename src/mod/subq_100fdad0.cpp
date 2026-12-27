// ModSetModuleFlags from mod.obj: a module takes the options of the compilation, one bit field after the other.

struct Three { unsigned a, b, c; };

struct ModuleFlags394 {
    unsigned bit0 : 1;
    unsigned bit1 : 1;
    unsigned bit2 : 1;
    unsigned bit3 : 1;
    unsigned bit4 : 1;
    unsigned bit5 : 1;
    unsigned bit6 : 1;
    unsigned bits7 : 3;
    unsigned bit10 : 1;
    unsigned bit11 : 1;
    unsigned bit12 : 1;
    unsigned bit13 : 1;
    unsigned bit14 : 1;
    unsigned bit15 : 1;
    unsigned bit16 : 1;
    unsigned bit17 : 1;
    unsigned bit18 : 1;
    unsigned bits19 : 3;
    unsigned bit22 : 1;
    unsigned bit23 : 1;
    unsigned : 1;
    unsigned bit25 : 1;
    unsigned bit26 : 1;
    unsigned bit27 : 1;
    unsigned bit28 : 1;
    unsigned bit29 : 1;
    unsigned : 1;
    unsigned bit31 : 1;
};

struct ModuleFlags398 {
    unsigned bit0 : 1;
    unsigned bit1 : 1;
    unsigned bit2 : 1;
    unsigned bit3 : 1;
    unsigned bit4 : 1;
    unsigned bit5 : 1;
    unsigned bit6 : 1;
    unsigned bit7 : 1;
    unsigned bit8 : 1;
    unsigned bit9 : 1;
    unsigned bit10 : 1;
    unsigned bit11 : 1;
    unsigned bit12 : 1;
    unsigned : 1;
    unsigned bit14 : 1;
    unsigned bit15 : 1;
    unsigned bits16 : 4;
    unsigned bit20 : 1;
    unsigned bit21 : 1;
    unsigned bit22 : 1;
    unsigned bits23 : 4;
    unsigned bits27 : 4;
    unsigned bit31 : 1;
};

struct ModuleFlags388 {
    unsigned : 3;
    unsigned bit3 : 1;
    unsigned : 28;
};

struct tagMOD {
    int field_0;
    void *field_4;                          // 0x04
    void *field_8;                          // 0x08
    char pad_c[0x2d4 - 0xc];
    unsigned field_2d4;                     // 0x2d4
    char pad_2d8[0x330 - 0x2d8];
    unsigned field_330, field_334, field_338;   // 0x330
    char pad_33c[0x34c - 0x33c];
    unsigned field_34c, field_350, field_354;   // 0x34c
    char pad_358[0x35c - 0x358];
    unsigned short field_35c;               // 0x35c
    char pad_35e[2];
    Three field_360;                        // 0x360
    char pad_36c[0x388 - 0x36c];
    ModuleFlags388 field_388;               // 0x388
    unsigned field_38c;                     // 0x38c
    char pad_390[4];
    ModuleFlags394 field_394;               // 0x394
    ModuleFlags398 field_398;               // 0x398
};

// The options, which c2 keeps in the same bit fields.
extern unsigned g_103e73cc, g_103e73d0;
extern ModuleFlags394 g_103e775c;
extern int g_103e7760;
extern ModuleFlags388 g_103e7750;
extern unsigned g_103e769c, g_103e7754, g_103e7714, g_103e7718, g_103e771c, g_103e76f8, g_103e76fc, g_103e7700;
extern unsigned short g_103e7724;
extern Three g_103e7728;

// @ 0x100fdad0 forced swap 342; swap 345; swap 360; swap 380; swap 383; swap 386
void __fastcall ModSetModuleFlags(tagMOD *mod)
{
    if (g_103e73cc)
        mod->field_4 = (void *)g_103e73cc;
    mod->field_394.bit0 = g_103e775c.bit0;
    mod->field_2d4 = g_103e769c;
    mod->field_394.bit1 = g_103e775c.bit1;
    mod->field_394.bit5 = g_103e775c.bit5;
    mod->field_394.bit2 = g_103e775c.bit2;
    mod->field_394.bit4 = g_103e775c.bit4;
    mod->field_394.bit3 = g_103e775c.bit3;
    mod->field_394.bit6 = g_103e775c.bit6;
    mod->field_394.bit10 = g_103e775c.bit10;
    mod->field_394.bits7 = g_103e775c.bits7;
    mod->field_394.bit11 = g_103e775c.bit11;
    mod->field_394.bit12 = g_103e775c.bit12;
    mod->field_394.bit13 = g_103e775c.bit13;
    mod->field_394.bit14 = g_103e775c.bit14;
    mod->field_394.bit15 = g_103e775c.bit15;
    mod->field_394.bit16 = g_103e775c.bit16;
    mod->field_394.bit17 = g_103e775c.bit17;
    mod->field_394.bit18 = g_103e775c.bit18;
    mod->field_8 = (void *)g_103e73d0;
    mod->field_394.bits19 = g_103e775c.bits19;
    mod->field_394.bit22 = g_103e775c.bit22;
    mod->field_38c = g_103e7754;
    mod->field_394.bit23 = g_103e775c.bit23;
    mod->field_34c = g_103e7714;
    mod->field_350 = g_103e7718;
    mod->field_354 = g_103e771c;
    mod->field_398.bits27 = ((ModuleFlags398 &)g_103e7760).bits27;
    mod->field_360 = g_103e7728;
    mod->field_398.bit7 = ((ModuleFlags398 &)g_103e7760).bit7;
    mod->field_398.bit8 = ((ModuleFlags398 &)g_103e7760).bit8;
    mod->field_398.bit9 = ((ModuleFlags398 &)g_103e7760).bit9;
    mod->field_398.bit10 = ((ModuleFlags398 &)g_103e7760).bit10;
    mod->field_398.bit11 = ((ModuleFlags398 &)g_103e7760).bit11;
    mod->field_398.bit12 = ((ModuleFlags398 &)g_103e7760).bit12;
    mod->field_394.bit31 = g_103e775c.bit31;
    mod->field_394.bit25 = g_103e775c.bit25;
    mod->field_394.bit26 = g_103e775c.bit26;
    mod->field_394.bit27 = g_103e775c.bit27;
    mod->field_394.bit28 = g_103e775c.bit28;
    mod->field_35c = g_103e7724;
    mod->field_394.bit29 = g_103e775c.bit29;
    mod->field_330 = g_103e76f8;
    mod->field_334 = g_103e76fc;
    mod->field_338 = g_103e7700;
    mod->field_388.bit3 = g_103e7750.bit3;
    mod->field_398.bit0 = ((ModuleFlags398 &)g_103e7760).bit0;
    mod->field_398.bit1 = ((ModuleFlags398 &)g_103e7760).bit1;
    mod->field_398.bit2 = ((ModuleFlags398 &)g_103e7760).bit2;
    mod->field_398.bit4 = ((ModuleFlags398 &)g_103e7760).bit4;
    mod->field_398.bit5 = ((ModuleFlags398 &)g_103e7760).bit5;
    mod->field_398.bit6 = ((ModuleFlags398 &)g_103e7760).bit6;
    mod->field_398.bit14 = ((ModuleFlags398 &)g_103e7760).bit14;
    mod->field_398.bit15 = ((ModuleFlags398 &)g_103e7760).bit15;
    mod->field_398.bits16 = ((ModuleFlags398 &)g_103e7760).bits16;
    mod->field_398.bit20 = ((ModuleFlags398 &)g_103e7760).bit20;
    mod->field_398.bit21 = ((ModuleFlags398 &)g_103e7760).bit21;
    mod->field_398.bit22 = ((ModuleFlags398 &)g_103e7760).bit22;
    mod->field_398.bits23 = ((ModuleFlags398 &)g_103e7760).bits23;
    mod->field_398.bit3 = ((ModuleFlags398 &)g_103e7760).bit3;
    mod->field_398.bit31 = ((ModuleFlags398 &)g_103e7760).bit31;
}
