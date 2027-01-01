// tagSYMBOL: a symbol as the front end hands it over: a function, variable, label, string or segment.
//
// The struct is packed, and what follows the first 0x34 bytes depends on the kind of symbol, so the same bytes have several
// meanings there. Each member of that part has a view of its own, in the order of the offsets, which _atNN gives. Members of one
// type at one place stand on one line. field_ and the offset is one whose meaning is not known. How large a symbol is depends on
// its kind too: the end given here is only that of the last member known, so do not use sizeof.
#pragma once

class Tuple;
struct LISTER_BUFFER;
struct initil;
struct tagANNOTATION;
struct tagBESYMTAB;
struct tagCALLGRAPHNODE;
struct tagCORSIG;
struct tagFUNCINFO;
struct tagIFILE;
struct tagINLINE;
struct tagMOD;
struct tagRELOC_HASH;
struct tagRICHTYPE;
struct tagSTRINFO;
struct tagSUBS;
struct tagSYM;
struct tagSYMEXTRA;
struct tagSYMLIST;
struct tagTOKENS;
struct tagTYPE;

#pragma pack(push, 1)
struct tagSYMBOL {
    union { tagSYMBOL *link, *next, *nextL2, *hashNext; int x; unsigned line; };  // 0x0
    union {  // 0x4
        char *name, *name_04;
        tagSYMBOL *next_4, *parent, *ssr;
        unsigned short *name_unsignedshort;
        unsigned char *name_unsignedchar;
    };
    union { tagMOD *module, *mod, *mod_08; unsigned char kind_8; unsigned short *name_8; };  // 0x8
    union { tagSYMBOL *segment, *section_c, *seg, *parent_c; int section_c_int, segment_int; };  // 0xc
    union {  // 0x10
        int field_10;
        unsigned field_10_u;
        tagSYMBOL *field_10_symbol;
        tagANNOTATION *annotations;
        tagSYM *syms;
    };
    union { int field_14; unsigned l1Key; };  // 0x14
    union {  // 0x18
        int offset, position, frameOffset_18, value;
        unsigned offset_u, size_18, section_size;
        Tuple *definition, *def;
        unsigned short offset_u16;
    };
    union { int size, type_1c, localSize; unsigned size_u, argType, typeSize, type_1c_u; };  // 0x1c
    union {  // 0x20
        unsigned flags, flags_20, flags20, attributes_20, number_20;
        unsigned char flags_u8, flags_20_u8, flags20_u8, flagsLow;
        int attributes_20_int, flags_int, flags20_int;
    };
    union { int index, size_24; unsigned index_u, coffIndex; tagSYMBOL *nextSeg; unsigned char labelState; };  // 0x24
    union {  // 0x28
        unsigned key, hash, id, number, index_28, pas, bit, order, offset_28, field_28;
        int size_28, index_28_int, field_28_int;
        unsigned char hash_u8;
    };
    union { unsigned typeIndex, type_2c, typeId; };  // 0x2c
    union { tagRICHTYPE *type, *richType; unsigned functionTypeIndex, flags_30, functionType; };  // 0x30
    union {  // 0x34 to the end, by offset
        unsigned char kind, storage, subclass, cls, symbolClass, kind_34, flags_34, cls_34, field_34;
        char field_34_c;
        struct { char _at35_storage_35[0x1]; union { unsigned char storage_35, kind_35, subkind, level, labelKind, b35, classtype, typeKind, field_35; }; };
        struct { char _at35_kind35[0x1]; union { char kind35, kind_35_c, field_35_c; }; };
        struct { char _at36_flags_36[0x2]; union { unsigned char flags_36, flags_36_u8, flags36, marks, field_36; }; };
        struct { char _at36_field_36_c[0x2]; char field_36_c; };
        struct { char _at36_usageFlags[0x2]; int usageFlags; };
        struct { char _at37_init[0x3]; union { initil *init, *initializer, *field_37_initil; }; };
        struct { char _at37_label[0x3]; union { Tuple *label, *def_37, *ehRegion, *target_37, *tuple, *field_37_tuple; }; };
        struct { char _at37_original_37[0x3]; union { tagSYM *original_37, *copyOf, *tag, *origin; }; };
        struct { char _at37_next_37[0x3]; union { tagSYMBOL *next_37, *nextSegment; }; };
        struct { char _at37_level_37[0x3]; union { int level_37, field_37; }; };
        struct { char _at37_aliasKey[0x3]; union { unsigned aliasKey, field_37_u; }; };
        struct { char _at37_str[0x3]; tagSTRINFO *str; };
        struct { char _at37_name_37[0x3]; char *name_37; };
        struct { char _at38_field_38[0x4]; int field_38; };
        struct { char _at39_field_39[0x5]; unsigned char field_39; };
        struct { char _at3a_field_3a[0x6]; char field_3a; };
        struct { char _at3a_field_3a_u8[0x6]; unsigned char field_3a_u8; };
        struct { char _at3b_bits[0x7]; union { unsigned bits, attributes, flags_3b, flags_3b_u, typeInfo, flags3b, type_3b, returnType, attrs, typeFlags, returnBits, baseType, bits_3b, attr, field_3b; }; };
        struct { char _at3b_state[0x7]; union { int state, flags_3b_int, tryLevel, returnType_int, field_3b_int; }; };
        struct { char _at3b_className[0x7]; char *className; };
        struct { char _at3b_field_3b_u16[0x7]; unsigned short field_3b_u16; };
        struct { char _at3b_field_3b_u8[0x7]; unsigned char field_3b_u8; };
        struct { char _at3c_flags_3b_3c[0x8]; union { unsigned flags_3b_3c, typeFlags_3c, field_3c; }; };
        struct { char _at3c_field_3c_u8[0x8]; unsigned char field_3c_u8; };
        struct { char _at3c_field_3c_int[0x8]; int field_3c_int; };
        struct { char _at3d_flags3d[0x9]; union { unsigned short flags3d, field_3d; }; };
        struct { char _at3d_field_3d_u8[0x9]; unsigned char field_3d_u8; };
        struct { char _at3f_storageFlags[0xb]; union { unsigned char storageFlags, storage_3f, flags3f, flags_3f, flags_3f_u8, storageBits, functionFlags, probeFlags, b3f, mode, data, field_3f; }; };
        struct { char _at3f_refs[0xb]; union { int refs, branchCount, size_3f, pos, count, field_3f_int; }; };
        struct { char _at3f_field_3f_c[0xb]; char field_3f_c; };
        struct { char _at3f_position_3f[0xb]; union { unsigned position_3f, bytes, size_3f_u; }; };
        struct { char _at40_alignment_40[0xc]; union { unsigned char alignment_40, flags_40, flags2_40, field_40; }; };
        struct { char _at40_slot[0xc]; union { unsigned slot, field_40_u; }; };
        struct { char _at40_field_40_int[0xc]; int field_40_int; };
        struct { char _at40_field_40_c[0xc]; char field_40_c; };
        struct { char _at41_flags_41[0xd]; union { unsigned char flags_41, flags_40_41, field_41; }; };
        struct { char _at41_field_41_c[0xd]; char field_41_c; };
        struct { char _at42_flags42[0xe]; union { unsigned char flags42, attr2, flags_42, field_42; }; };
        struct { char _at42_pogoLive[0xe]; int pogoLive; };
        struct { char _at43_alignment[0xf]; union { int alignment, number_43, align, field_43; }; };
        struct { char _at43_alignment_u[0xf]; union { unsigned alignment_u, align_u, id_43, field_43_u; }; };
        struct { char _at43_field_43_c[0xf]; char field_43_c; };
        struct { char _at43_field_43_u8[0xf]; unsigned char field_43_u8; };
        struct { char _at44_size_44[0x10]; union { unsigned size_44, returnSize, typeIndex_44, funcType, parameterSize, field_44_u; }; };
        struct { char _at44_returnSize_int[0x10]; union { int returnSize_int, field_44; }; };
        struct { char _at44_flags44[0x10]; union { unsigned char flags44, field_44_u8; }; };
        struct { char _at45_field_45[0x11]; unsigned field_45; };
        struct { char _at47_labelFlags[0x13]; union { unsigned short labelFlags, flags_47, flags_47_u16, references, field_47; }; };
        struct { char _at47_pending[0x13]; union { tagSYMLIST *pending, *symbols; }; };
        struct { char _at47_flags47[0x13]; union { unsigned char flags47, flags_47_u8; }; };
        struct { char _at47_field_47_int[0x13]; int field_47_int; };
        struct { char _at48_parameterBytes[0x14]; union { int parameterBytes, field_48; }; };
        struct { char _at48_field_48_u8[0x14]; unsigned char field_48_u8; };
        struct { char _at48_typeIndex_48[0x14]; unsigned typeIndex_48; };
        struct { char _at49_field_49[0x15]; unsigned char field_49; };
        struct { char _at49_next_49[0x15]; tagSYMBOL *next_49; };
        struct { char _at49_field_49_c[0x15]; char field_49_c; };
        struct { char _at4a_promoted[0x16]; union { tagSYMBOL *promoted, *alias, *owner_symbol, *base_4a; }; };
        struct { char _at4a_owner[0x16]; tagFUNCINFO *owner; };
        struct { char _at4a_field_4a[0x16]; unsigned short field_4a; };
        struct { char _at4a_field_4a_u[0x16]; unsigned field_4a_u; };
        struct { char _at4b_segmentKind[0x17]; union { unsigned char segmentKind, storageClass, comdat, selection, field_4b; }; };
        struct { char _at4b_segmentClass_4b[0x17]; union { char segmentClass_4b, field_4b_c; }; };
        struct { char _at4c_segmentKind_4c[0x18]; union { unsigned char segmentKind_4c, sectionType, kind_4c, segmentClass, field_4c; }; };
        struct { char _at4c_flags_4c[0x18]; union { unsigned flags_4c, field_4c_u; }; };
        struct { char _at4c_segmentKind_4c_c[0x18]; union { char segmentKind_4c_c, field_4c_c; }; };
        struct { char _at4d_token[0x19]; union { unsigned token, dataToken, typeToken, callSignature, field_4d; }; };
        struct { char _at4d_flags_4d[0x19]; union { unsigned char flags_4d, segFlags, flags_4d_u8, field_4d_u8; }; };
        struct { char _at4d_token_int[0x19]; int token_int; };
        struct { char _at4d_field_4d_c[0x19]; char field_4d_c; };
        struct { char _at4e_section[0x1a]; union { int section, field_4e; }; };
        struct { char _at4e_relocs[0x1a]; tagRELOC_HASH *relocs; };
        struct { char _at50_functionKind[0x1c]; unsigned char functionKind; };
        struct { char _at50_field_50[0x1c]; unsigned field_50; };
        struct { char _at51_token_51[0x1d]; union { unsigned token_51, tokenSymbol, field_51; }; };
        struct { char _at51_field_51_c[0x1d]; char field_51_c; };
        struct { char _at51_field_51_int[0x1d]; int field_51_int; };
        struct { char _at52_attributes_52[0x1e]; union { unsigned attributes_52, characteristics, flags_52, field_52; }; };
        struct { char _at54_cinfo[0x20]; union { tagSYMBOL **cinfo, **origin_54, **descriptor, **field_54; }; };
        struct { char _at54_extra[0x20]; tagSYMEXTRA *extra; };
        struct { char _at54_field_54_int[0x20]; int field_54_int; };
        struct { char _at54_subs[0x20]; tagSUBS *subs; };
        struct { char _at54_data_54[0x20]; union { char *data_54, *extra_char; }; };
        struct { char _at54_field_54_symbol[0x20]; tagSYMBOL *field_54_symbol; };
        struct { char _at54_tokens[0x20]; tagTOKENS *tokens; };
        struct { char _at54_field_54_c[0x20]; char field_54_c; };
        struct { char _at54_info_54[0x20]; tagFUNCINFO *info_54; };
        struct { char _at55_signature[0x21]; union { tagCORSIG *signature, *corSig, *corsig; }; };
        struct { char _at56_xdata[0x22]; union { tagSYMBOL *xdata, *related, *field_56; }; };
        struct { char _at56_field_56_u[0x22]; unsigned field_56_u; };
        struct { char _at58_node[0x24]; union { tagCALLGRAPHNODE *node, *entry, *cg, *cgnode, *field_58_callgraphnode; }; };
        struct { char _at58_info[0x24]; tagFUNCINFO *info; };
        struct { char _at58_field_58[0x24]; int field_58; };
        struct { char _at58_entry_char[0x24]; char *entry_char; };
        struct { char _at58_type_58[0x24]; tagTYPE *type_58; };
        struct { char _at58_field_58_u[0x24]; unsigned field_58_u; };
        struct { char _at59_slot_59[0x25]; tagSYMBOL *slot_59; };
        struct { char _at59_field_59[0x25]; unsigned field_59; };
        struct { char _at5a_pdata[0x26]; union { tagSYMBOL *pdata, *field_5a; }; };
        struct { char _at5c_flags_5c[0x28]; union { unsigned flags_5c, flags_5c_u, instantiationFlags_u, target, inlineFlags, flags2, entryFlags, defaultKey, codeFlags, flags5c_u, attributes_5c, field_5c; }; };
        struct { char _at5c_flags_5c_u8[0x28]; union { unsigned char flags_5c_u8, flags5c, low, instantiationFlags_u8, initFlags, field_5c_u8; }; };
        struct { char _at5c_instantiationFlags[0x28]; union { int instantiationFlags, flags_5c_int, uses, field_5c_int; }; };
        struct { char _at5d_word5d[0x29]; union { unsigned short word5d, priority, refs_5d, refCount, references_5d, field_5d_u16; }; };
        struct { char _at5d_field_5d[0x29]; unsigned char field_5d; };
        struct { char _at5e_base[0x2a]; union { tagSYMBOL *base, *associated, *comdatOwner, *field_5e_symbol; }; };
        struct { char _at5e_field_5e[0x2a]; int field_5e; };
        struct { char _at5f_key_5f[0x2b]; union { unsigned key_5f, field_5f; }; };
        struct { char _at5f_reg[0x2b]; tagTYPE *reg; };
        struct { char _at5f_reg_sym[0x2b]; tagSYM *reg_sym; };
        struct { char _at60_size_60[0x2c]; union { unsigned short size_60, ticks, inlineSize, field_60; }; };
        struct { char _at62_association[0x2e]; union { unsigned char association, comdatKind, kind_62, selection_62, field_62; }; };
        struct { char _at62_formalCount[0x2e]; union { short formalCount, argumentCount; }; };
        struct { char _at62_formals[0x2e]; union { unsigned short formals, parameterCount, field_62_u16; }; };
        struct { char _at63_copies[0x2f]; union { unsigned char copies, field_63; }; };
        struct { char _at63_debugSection[0x2f]; tagSYMBOL *debugSection; };
        struct { char _at63_field_63_c[0x2f]; char field_63_c; };
        struct { char _at64_assignedID[0x30]; unsigned assignedID; };
        struct { char _at67_file[0x33]; tagIFILE *file; };
        struct { char _at67_field_67[0x33]; int field_67; };
        struct { char _at68_elementSize[0x34]; union { int elementSize, field_68; }; };
        struct { char _at70_debugStart[0x3c]; union { unsigned debugStart, start; }; };
        struct { char _at70_valueSize[0x3c]; short valueSize; };
        struct { char _at70_prologSize[0x3c]; int prologSize; };
        struct { char _at74_debugEnd[0x40]; union { unsigned debugEnd, end, length; }; };
        struct { char _at74_epilogStart[0x40]; int epilogStart; };
        struct { char _at78_frameFlags[0x44]; unsigned frameFlags; };
        struct { char _at7c_frameOffset[0x48]; union { unsigned frameOffset, framepos; }; };
        struct { char _at80_nextEntry[0x4c]; union { tagSYMBOL *nextEntry, *next_80, *nextEentry, *eeNext, *field_80; }; };
        struct { char _at80_field_80_u[0x4c]; unsigned field_80_u; };
        struct { char _at84_prevLink[0x50]; union { tagSYMBOL **prevLink, **eeLink, **field_84; }; };
        struct { char _at84_field_84_u[0x50]; unsigned field_84_u; };
        struct { char _at88_field_88[0x54]; unsigned field_88; };
        struct { char _at8c_field_8c[0x58]; char field_8c; };
        struct { char _at8d_flags8d[0x59]; union { unsigned char flags8d, flags_8d, field_8d; }; };
        struct { char _at8e_size_8e[0x5a]; union { int size_8e, references_8e, field_8e; }; };
        struct { char _at8e_field_8e_u[0x5a]; unsigned field_8e_u; };
        struct { char _at92_entryData[0x5e]; union { tagSYMBOL *entryData, *sub92, *entry_92, *partner, *field_92; }; };
        struct { char _at92_field_92_int[0x5e]; int field_92_int; };
        struct { char _at96_sub96[0x62]; union { tagSYMBOL *sub96, *field_96; }; };
        struct { char _at9a_sub9a[0x66]; tagSYMBOL *sub9a; };
        struct { char _at9e_token_9e[0x6a]; union { unsigned token_9e, memberToken, field_9e_u; }; };
        struct { char _at9e_token_9e_int[0x6a]; union { int token_9e_int, field_9e; }; };
        struct { char _ata2_localSignature[0x6e]; union { unsigned localSignature, localSigKey, field_a2; }; };
        struct { char _ata6_extraRelocs[0x72]; tagRELOC_HASH *extraRelocs; };
        struct { char _ata6_field_a6[0x72]; unsigned field_a6; };
        struct { char _ataa_original[0x76]; union { tagSYMBOL *original, *thunk, *field_aa; }; };
        struct { char _atae_flags_ae[0x7a]; union { unsigned flags_ae, flags_ae_u, attributes_ae, pogoFlags, flagsAe, field_ae; }; };
        struct { char _atae_field_ae_int[0x7a]; int field_ae_int; };
        struct { char _atae_flags_ae_u8[0x7a]; unsigned char flags_ae_u8; };
        struct { char _atb2_field_b2[0x7e]; unsigned field_b2; };
        struct { char _atb2_entry_b2[0x7e]; tagBESYMTAB *entry_b2; };
        struct { char _atb2_info_b2[0x7e]; tagFUNCINFO *info_b2; };
        struct { char _atb2_regInfo[0x7e]; tagSYM *regInfo; };
        struct { char _atb2_inlined[0x7e]; tagINLINE *inlined; };
        struct { char _atb6_listerBuf[0x82]; union { LISTER_BUFFER *listerBuf, *closedBuffer; }; };
        struct { char _atba_pendingEdges[0x86]; union { int pendingEdges, indegree, refcount, field_ba; }; };
        struct { char _atbe_deps[0x8a]; union { tagSYMLIST *deps, *dependencies; }; };
        char tail[0x8e];
    };
};
#pragma pack(pop)
