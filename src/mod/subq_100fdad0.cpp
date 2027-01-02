// ModSetModuleFlags from mod.obj: a module takes the options of the compilation, one bit field after the other.
#include "mainmod.h"

// @ 0x100fdad0 forced swap 360; swap 380; swap 383; swap 386
void __fastcall ModSetModuleFlags(tagMOD *mod)
{
    if (MainMod.name_4)
        mod->name_4 = MainMod.name_4;
    ((ModuleFlags394 *)&mod->field_394)->bit0 = ((ModuleFlags394 *)&MainMod.field_394)->bit0;
    mod->listingName = MainMod.listingName;
    ((ModuleFlags394 *)&mod->field_394)->bit1 = ((ModuleFlags394 *)&MainMod.field_394)->bit1;
    ((ModuleFlags394 *)&mod->field_394)->bit5 = ((ModuleFlags394 *)&MainMod.field_394)->bit5;
    ((ModuleFlags394 *)&mod->field_394)->bit2 = ((ModuleFlags394 *)&MainMod.field_394)->bit2;
    ((ModuleFlags394 *)&mod->field_394)->bit4 = ((ModuleFlags394 *)&MainMod.field_394)->bit4;
    ((ModuleFlags394 *)&mod->field_394)->bit3 = ((ModuleFlags394 *)&MainMod.field_394)->bit3;
    ((ModuleFlags394 *)&mod->field_394)->bit6 = ((ModuleFlags394 *)&MainMod.field_394)->bit6;
    ((ModuleFlags394 *)&mod->field_394)->bit10 = ((ModuleFlags394 *)&MainMod.field_394)->bit10;
    ((ModuleFlags394 *)&mod->field_394)->bits7 = ((ModuleFlags394 *)&MainMod.field_394)->bits7;
    ((ModuleFlags394 *)&mod->field_394)->bit11 = ((ModuleFlags394 *)&MainMod.field_394)->bit11;
    ((ModuleFlags394 *)&mod->field_394)->bit12 = ((ModuleFlags394 *)&MainMod.field_394)->bit12;
    ((ModuleFlags394 *)&mod->field_394)->bit13 = ((ModuleFlags394 *)&MainMod.field_394)->bit13;
    ((ModuleFlags394 *)&mod->field_394)->bit14 = ((ModuleFlags394 *)&MainMod.field_394)->bit14;
    ((ModuleFlags394 *)&mod->field_394)->bit15 = ((ModuleFlags394 *)&MainMod.field_394)->bit15;
    ((ModuleFlags394 *)&mod->field_394)->bit16 = ((ModuleFlags394 *)&MainMod.field_394)->bit16;
    ((ModuleFlags394 *)&mod->field_394)->bit17 = ((ModuleFlags394 *)&MainMod.field_394)->bit17;
    ((ModuleFlags394 *)&mod->field_394)->bit18 = ((ModuleFlags394 *)&MainMod.field_394)->bit18;
    mod->metadata = MainMod.metadata;
    ((ModuleFlags394 *)&mod->field_394)->bits19 = ((ModuleFlags394 *)&MainMod.field_394)->bits19;
    ((ModuleFlags394 *)&mod->field_394)->bit22 = ((ModuleFlags394 *)&MainMod.field_394)->bit22;
    mod->field_38c_u = MainMod.field_38c_u;
    ((ModuleFlags394 *)&mod->field_394)->bit23 = ((ModuleFlags394 *)&MainMod.field_394)->bit23;
    mod->linkMode = MainMod.linkMode;
    mod->field_350 = MainMod.field_350;
    mod->hasTypeIndex = MainMod.hasTypeIndex;
    ((ModuleFlags398 *)&mod->flags_398)->bits27 = ((ModuleFlags398 *)&MainMod.flags_398)->bits27;
    const ModuleNumbers &numbers = *(const ModuleNumbers *)&MainMod.field_360;
    *(ModuleNumbers *)&mod->field_360 = numbers;
    ((ModuleFlags398 *)&mod->flags_398)->bit7 = ((ModuleFlags398 *)&MainMod.flags_398)->bit7;
    ((ModuleFlags398 *)&mod->flags_398)->bit8 = ((ModuleFlags398 *)&MainMod.flags_398)->bit8;
    ((ModuleFlags398 *)&mod->flags_398)->bit9 = ((ModuleFlags398 *)&MainMod.flags_398)->bit9;
    ((ModuleFlags398 *)&mod->flags_398)->bit10 = ((ModuleFlags398 *)&MainMod.flags_398)->bit10;
    ((ModuleFlags398 *)&mod->flags_398)->bit11 = ((ModuleFlags398 *)&MainMod.flags_398)->bit11;
    ((ModuleFlags398 *)&mod->flags_398)->bit12 = ((ModuleFlags398 *)&MainMod.flags_398)->bit12;
    ((ModuleFlags394 *)&mod->field_394)->bit31 = ((ModuleFlags394 *)&MainMod.field_394)->bit31;
    ((ModuleFlags394 *)&mod->field_394)->bit25 = ((ModuleFlags394 *)&MainMod.field_394)->bit25;
    ((ModuleFlags394 *)&mod->field_394)->bit26 = ((ModuleFlags394 *)&MainMod.field_394)->bit26;
    ((ModuleFlags394 *)&mod->field_394)->bit27 = ((ModuleFlags394 *)&MainMod.field_394)->bit27;
    ((ModuleFlags394 *)&mod->field_394)->bit28 = ((ModuleFlags394 *)&MainMod.field_394)->bit28;
    mod->field_35c = MainMod.field_35c;
    ((ModuleFlags394 *)&mod->field_394)->bit29 = ((ModuleFlags394 *)&MainMod.field_394)->bit29;
    mod->memberRefs = MainMod.memberRefs;
    mod->attributes = MainMod.attributes;
    mod->attributeCtor = MainMod.attributeCtor;
    ((ModuleFlags388 *)&mod->field_388_u)->bit3 = ((ModuleFlags388 *)&MainMod.field_388_u)->bit3;
    ((ModuleFlags398 *)&mod->flags_398)->bit0 = ((ModuleFlags398 *)&MainMod.flags_398)->bit0;
    ((ModuleFlags398 *)&mod->flags_398)->bit1 = ((ModuleFlags398 *)&MainMod.flags_398)->bit1;
    ((ModuleFlags398 *)&mod->flags_398)->bit2 = ((ModuleFlags398 *)&MainMod.flags_398)->bit2;
    ((ModuleFlags398 *)&mod->flags_398)->bit4 = ((ModuleFlags398 *)&MainMod.flags_398)->bit4;
    ((ModuleFlags398 *)&mod->flags_398)->bit5 = ((ModuleFlags398 *)&MainMod.flags_398)->bit5;
    ((ModuleFlags398 *)&mod->flags_398)->bit6 = ((ModuleFlags398 *)&MainMod.flags_398)->bit6;
    ((ModuleFlags398 *)&mod->flags_398)->bit14 = ((ModuleFlags398 *)&MainMod.flags_398)->bit14;
    ((ModuleFlags398 *)&mod->flags_398)->bit15 = ((ModuleFlags398 *)&MainMod.flags_398)->bit15;
    ((ModuleFlags398 *)&mod->flags_398)->bits16 = ((ModuleFlags398 *)&MainMod.flags_398)->bits16;
    ((ModuleFlags398 *)&mod->flags_398)->bit20 = ((ModuleFlags398 *)&MainMod.flags_398)->bit20;
    ((ModuleFlags398 *)&mod->flags_398)->bit21 = ((ModuleFlags398 *)&MainMod.flags_398)->bit21;
    ((ModuleFlags398 *)&mod->flags_398)->bit22 = ((ModuleFlags398 *)&MainMod.flags_398)->bit22;
    ((ModuleFlags398 *)&mod->flags_398)->bits23 = ((ModuleFlags398 *)&MainMod.flags_398)->bits23;
    ((ModuleFlags398 *)&mod->flags_398)->bit3 = ((ModuleFlags398 *)&MainMod.flags_398)->bit3;
    ((ModuleFlags398 *)&mod->flags_398)->bit31 = ((ModuleFlags398 *)&MainMod.flags_398)->bit31;
}
