// ModSetModuleFlags from mod.obj: a module takes the options of the compilation, one bit field after the other.
#include "mainmod.h"

// @ 0x100fdad0 forced swap 360; swap 380; swap 383; swap 386
void __fastcall ModSetModuleFlags(tagMOD *mod)
{
    if (MainMod.name)
        mod->name = MainMod.name;
    mod->bits394.bit0 = MainMod.bits394.bit0;
    mod->field_2d4 = MainMod.field_2d4;
    mod->bits394.bit1 = MainMod.bits394.bit1;
    mod->bits394.bit5 = MainMod.bits394.bit5;
    mod->bits394.bit2 = MainMod.bits394.bit2;
    mod->bits394.bit4 = MainMod.bits394.bit4;
    mod->bits394.bit3 = MainMod.bits394.bit3;
    mod->bits394.bit6 = MainMod.bits394.bit6;
    mod->bits394.bit10 = MainMod.bits394.bit10;
    mod->bits394.bits7 = MainMod.bits394.bits7;
    mod->bits394.bit11 = MainMod.bits394.bit11;
    mod->bits394.bit12 = MainMod.bits394.bit12;
    mod->bits394.bit13 = MainMod.bits394.bit13;
    mod->bits394.bit14 = MainMod.bits394.bit14;
    mod->bits394.bit15 = MainMod.bits394.bit15;
    mod->bits394.bit16 = MainMod.bits394.bit16;
    mod->bits394.bit17 = MainMod.bits394.bit17;
    mod->bits394.bit18 = MainMod.bits394.bit18;
    mod->field_8 = MainMod.field_8;
    mod->bits394.bits19 = MainMod.bits394.bits19;
    mod->bits394.bit22 = MainMod.bits394.bit22;
    mod->field_38c = MainMod.field_38c;
    mod->bits394.bit23 = MainMod.bits394.bit23;
    mod->field_34c = MainMod.field_34c;
    mod->field_350 = MainMod.field_350;
    mod->field_354 = MainMod.field_354;
    mod->bits398.bits27 = MainMod.bits398.bits27;
    const ModuleNumbers &numbers = MainMod.field_360;
    mod->field_360 = numbers;
    mod->bits398.bit7 = MainMod.bits398.bit7;
    mod->bits398.bit8 = MainMod.bits398.bit8;
    mod->bits398.bit9 = MainMod.bits398.bit9;
    mod->bits398.bit10 = MainMod.bits398.bit10;
    mod->bits398.bit11 = MainMod.bits398.bit11;
    mod->bits398.bit12 = MainMod.bits398.bit12;
    mod->bits394.bit31 = MainMod.bits394.bit31;
    mod->bits394.bit25 = MainMod.bits394.bit25;
    mod->bits394.bit26 = MainMod.bits394.bit26;
    mod->bits394.bit27 = MainMod.bits394.bit27;
    mod->bits394.bit28 = MainMod.bits394.bit28;
    mod->field_35c = MainMod.field_35c;
    mod->bits394.bit29 = MainMod.bits394.bit29;
    mod->field_330 = MainMod.field_330;
    mod->field_334 = MainMod.field_334;
    mod->field_338 = MainMod.field_338;
    mod->bits388.bit3 = MainMod.bits388.bit3;
    mod->bits398.bit0 = MainMod.bits398.bit0;
    mod->bits398.bit1 = MainMod.bits398.bit1;
    mod->bits398.bit2 = MainMod.bits398.bit2;
    mod->bits398.bit4 = MainMod.bits398.bit4;
    mod->bits398.bit5 = MainMod.bits398.bit5;
    mod->bits398.bit6 = MainMod.bits398.bit6;
    mod->bits398.bit14 = MainMod.bits398.bit14;
    mod->bits398.bit15 = MainMod.bits398.bit15;
    mod->bits398.bits16 = MainMod.bits398.bits16;
    mod->bits398.bit20 = MainMod.bits398.bit20;
    mod->bits398.bit21 = MainMod.bits398.bit21;
    mod->bits398.bit22 = MainMod.bits398.bit22;
    mod->bits398.bits23 = MainMod.bits398.bits23;
    mod->bits398.bit3 = MainMod.bits398.bit3;
    mod->bits398.bit31 = MainMod.bits398.bit31;
}
