// tagMOD: a module, which is what one object file is made from, with the options it is compiled with.
//
// From 0x388 on stand words of flags. The same bytes can have several names there and elsewhere, as bytes, words or single bits:
// each such member has a view of its own, which _atNN gives the offset for. field_ and the offset is one whose meaning is not known.
#pragma once

class Tuple;
struct IdScopeManager;
struct hashtab;
struct initil;
struct rwlock;
struct tagCORSIG;
struct TypeSigNode;
struct tagFILEMAPLIST;
struct tagILPDB;
struct tagOBJMAPLIST;
struct tagOOHASH;
struct tagPCHFILELIST;
struct tagRICHTYPE;
struct tagSSRMAP;
struct tagSYMBOL;
struct tagSYMLIST;

struct _IMAGE_NT_HEADERS64;
struct _IMAGE_SECTION_HEADER;
struct IMetaDataImport;
struct IMetaDataImport2;
struct IMetaDataEmit;
struct IMetaDataAssemblyImport;

// A stream of intermediate language that is being read: the place, the beginning and the size.
struct tagILMAP {
    union { char *cur, *cursor; unsigned char *cur_u8, *cursor_u8; int field_0; };  // 0x0
    union { char *start, *base, *data; unsigned char *start_u8, *base_u8; int field_4; };  // 0x4
    union { unsigned size, length; int size_int, end, field_8; };  // 0x8
};

// The metadata of a managed module: the mapped image, and the interfaces that read and write its metadata.
struct tagCILMETASCOPE {
    union { void *image, *mappedView; int field_0; };              // 0x0
    union { _IMAGE_NT_HEADERS64 *header; void *header_void; };     // 0x4
    union { _IMAGE_SECTION_HEADER *sections; int field_8; };       // 0x8
    unsigned scopeCount;                                           // 0xc
    unsigned file;                                                 // 0x10
    void *readers;                                                 // 0x14
    union { IMetaDataImport *import; IMetaDataImport2 *import2; void *import_void; };  // 0x18
    union { IMetaDataEmit *emit; void *emit_void; };               // 0x1c
    union { IMetaDataAssemblyImport *assemblyImport; void *assemblyImport_void; };  // 0x20
    int field_24;                                                  // 0x24
    void *writer;                                                  // 0x28: of debug symbols
    int field_2c;                                                  // 0x2c
    int field_30;                                                  // 0x30
    union { int borrowed; tagOOHASH *types; };                     // 0x34
};

struct tagMOD {
    tagMOD *next;                                              // 0x0
    union {  // 0x4
        void *context, *symtab, *name_4;
        char *name_4_char;
        unsigned short *name_4_unsignedshort, *sourceName;
        unsigned id;
    };
    union { unsigned short *name, *objectName, *file_8; void *metadata; char *path; };  // 0x8
    union { tagSSRMAP **ssrMap, **buckets; };  // 0xc
    union { initil *initlist, *pending, *firstInit; };  // 0x10
    initil *lastInit;                                          // 0x14
    union { tagSYMLIST *emitted, *symbols, *emitHead; };  // 0x18
    union { tagSYMLIST *last, *emitTail; };  // 0x1c
    tagSYMLIST *initializers_20;                               // 0x20
    union { tagSYMLIST *initializers_24, *initialized; };  // 0x24
    union { initil *initializers, *segments_28; };  // 0x28
    union {  // 0x2c
        void *fileTable[127];                                      // a hash table of files
        struct { char _at3c_functions[0x10]; unsigned functions; };
    };
    tagSYMBOL *segments;                                       // 0x228
    union { tagSYMBOL *lastSegment, *tail; };                  // 0x22c
    union { int base; void *view; };  // 0x230
    int field_234;                                             // 0x234
    int field_238;                                             // 0x238
    int field_23c;                                             // 0x23c
    int field_240;                                             // 0x240
    int field_244;                                             // 0x244
    int field_248;                                             // 0x248
    int field_24c;                                             // 0x24c
    union { int fileId, offset; };  // 0x250
    union { tagFILEMAPLIST *files, *file; };  // 0x254
    union { tagOBJMAPLIST *objects, *object, *objs; };  // 0x258
    union {  // 0x25c: the streams of intermediate language, by kind
        tagILMAP maps[7], map, map_25c;
        struct { int field_25c;
            int field_260; int field_264; int field_268; int field_26c; int field_270; int field_274; int field_278;
            int field_27c; int field_280; int field_284; int field_288; int field_28c; int field_290; int field_294;
            int field_298; int field_29c; int field_2a0; int field_2a4; int field_2a8; int field_2ac; };
        struct { char _at268_symbolMap[0xc]; tagILMAP symbolMap; };
        struct { char _at274_map_274[0x18]; union { tagILMAP map_274, codeMap; }; };
        struct { char _at280_map_280[0x24]; tagILMAP map_280; };
        struct { char _at28c_debugIL[0x30]; tagILMAP debugIL; };
        struct { char _at298_ilmap[0x3c]; union { tagILMAP ilmap, map_298; }; };
        struct { char _at2a4_map_2a4[0x48]; tagILMAP map_2a4; };
    };
    union { tagPCHFILELIST *pch; int hasPch; };  // 0x2b0
    int field_2b4;                                             // 0x2b4
    int field_2b8;                                             // 0x2b8
    unsigned timestampOffset;                                  // 0x2bc
    int field_2c0;                                             // 0x2c0
    char *firstCountedString;                                  // 0x2c4
    union { IdScopeManager *idScopes, *idScope, *scopes, *scope_2c8; };  // 0x2c8
    union { rwlock *lock, *scopeLock; };  // 0x2cc
    char *temporaryFile;                                       // 0x2d0
    union { unsigned short *listingName, *temporaryFile_2d4; };  // 0x2d4
    union { unsigned __int64 token, id_2d8, timestamp, fileToken; };  // 0x2d8
    union { void **pdb; tagILPDB *pdb_ilpdb; };  // 0x2e0
    tagSYMBOL *text;                                           // 0x2e4
    union { tagSYMBOL *debugSection, *symbols_2e8; };  // 0x2e8
    union { tagSYMBOL *types_2ec, *codeSegment; };  // 0x2ec
    union { void *database; unsigned id_2f0; };  // 0x2f0
    union {  // 0x2f4
        tagCILMETASCOPE scope, metaScope;
        struct { int field_2f4; int field_2f8; int field_2fc; int field_300; int field_304; int field_308; int field_30c;
            int field_310; int field_314; int field_318; int field_31c; int field_320; int field_324; };
        struct { char _at328_types[0x34]; union { tagOOHASH *types, *classes, *typeHash; }; };
    };
    union { int field_32c; tagCORSIG **corSigTable; };                                             // 0x32c
    unsigned memberRefs;                                       // 0x330
    unsigned attributes;                                       // 0x334
    unsigned attributeCtor;                                    // 0x338
    int field_33c;                                             // 0x33c
    union { int field_340; TypeSigNode **typeSigs; };                                             // 0x340
    unsigned signature;                                        // 0x344
    union { int language, glByte; };  // 0x348
    int linkMode;                                              // 0x34c
    int field_350;                                             // 0x350
    union { int hasTypeIndex, typedIL, hasRichTypes; };  // 0x354
    int field_358;                                             // 0x358
    union { unsigned short cpu, mode, field_35c; };  // 0x35c
    union {  // 0x360
        int field_360;
        struct { char _at360_field_362[2]; unsigned char field_362; };
        struct { char _at360_field_362_bool[2]; bool field_362_bool; };
        struct { char _at360_hasSse[3]; union { unsigned char hasSse, hasMovddup, fastUnaligned, sse41, field_363; }; };
        struct { char _at360_field_363_c[3]; char field_363_c; };
    };
    union {  // 0x364
        unsigned char vex, hasAvx, useVex, avx, field_364;
        bool vex_bool, field_364_bool;
        struct { char _at364_field_365[1]; unsigned char field_365; };
    };
    int field_368;                                             // 0x368
    int field_36c;                                             // 0x36c
    int field_370;                                             // 0x370
    int field_374;                                             // 0x374
    int field_378;                                             // 0x378
    union { int field_37c; void *field_37c_void; };  // 0x37c
    union { int field_380; void *field_380_void, *fileHashes; };  // 0x380
    int field_384;                                             // 0x384
    union {  // 0x388 to the end, by offset
        unsigned char flags_388, flags_388_u8, ilFlags, field_388;
        unsigned flags_388_u, flags388, flags_388_388_u, field_388_u;
        struct { char _at38c_maxSharedName[0x4]; union { unsigned maxSharedName, externalNameLength, field_38c_u; }; };
        struct { char _at38c_field_38c[0x4]; int field_38c; };
        struct { char _at390_index[0x8]; union { unsigned short index, order, field_390; }; };
        struct { char _at390_field_390_int[0x8]; int field_390_int; };
        struct { char _at394_flags[0xc]; union { unsigned flags, flags_394, flags394, field_394; }; };
        struct { char _at394_flags_u8[0xc]; union { unsigned char flags_u8, charflags, flagByte, flags_394_u8, field_394_u8; }; };
        struct { char _at394_flags_int[0xc]; union { int flags_int, options, field_394_int; }; };
        struct { char _at394_flags_394_u16[0xc]; union { unsigned short flags_394_u16, lowFlags, field_394_u16; }; };
        struct { char _at396_flags_396[0xe]; union { unsigned char flags_396, flags_396_u8, highFlags, field_396; }; };
        struct { char _at397_flags_397[0xf]; union { unsigned char flags_397, field_397; }; };
        struct { char _at398_flags_398[0x10]; union { unsigned flags_398, flags_398_u, flags398, target, managedFlags, value, field_398_u; }; };
        struct { char _at398_flags_398_u8[0x10]; union { unsigned char flags_398_u8, flags_398_398_u8, targetFlags, flags398_u8, field_398; }; };
        struct { char _at398_flags_398_int[0x10]; union { int flags_398_int, flags398_int; }; };
        struct { char _at39c_addressTypes[0x14]; union { hashtab *addressTypes, *typePairs; }; };
        struct { char _at39c_field_39c[0x14]; int field_39c; };
        struct { char _at3a0_types_3a0[0x18]; tagRICHTYPE **types_3a0; };
        struct { char _at3a0_field_3a0[0x18]; int field_3a0; };
        struct { char _at3a0_types_3a0_void[0x18]; void *types_3a0_void; };
        struct { char _at3a4_field_3a4[0x1c]; unsigned short field_3a4; };
        struct { char _at3a6_field_3a6[0x1e]; unsigned short field_3a6; };
        struct { char _at3a8_field_3a8[0x20]; unsigned short field_3a8; };
        struct { char _at3aa_field_3aa[0x22]; unsigned short field_3aa; };
        // the same bytes as single bits
        struct { unsigned field_388_0 : 1; unsigned field_388_1 : 1; unsigned field_388_2 : 30; };
        struct { unsigned field_388_0_3 : 3; unsigned field_388_3 : 1; };
        struct { char _at394_bits_flag394_0[0xc]; unsigned flag394_0 : 1; unsigned listing : 1; unsigned listCode : 1;
            unsigned listB : 1; unsigned listSource : 1; unsigned listBlocks : 1; unsigned listU : 1; unsigned flag394_7 : 3;
            unsigned flag394_10 : 1; unsigned flag394_11 : 1; unsigned debug_394 : 1; unsigned m13 : 1;
            unsigned asynchronousEh : 1; unsigned codeInComdat : 1; unsigned flag394_16 : 1; unsigned flag394_17 : 1;
            unsigned librarySearch : 1; unsigned probes : 3; unsigned codeBasedStrings : 1; unsigned newDebugInfo : 1;
            unsigned flag394_24 : 1; unsigned flag394_25 : 1; unsigned flag394_26 : 1; unsigned homeParams : 1;
            unsigned flag394_28 : 1; unsigned epilogUnwind : 1; unsigned flag394_30 : 1; unsigned flag394_31 : 1; };
        struct { char _at394_bits_m0[0xc]; unsigned m0 : 12; unsigned debugBlocks : 1; unsigned onlySynchronousEh : 1;
            unsigned m14 : 18; };
        struct { char _at394_bits_field_394_0[0xc]; unsigned field_394_0 : 12; unsigned flag394_12 : 1;
            unsigned field_394_13 : 12; unsigned field_394_25 : 1; unsigned field_394_26 : 6; };
        struct { char _at394_bits_m12[0xc]; unsigned : 12; unsigned m12 : 1; unsigned : 3; unsigned field_394_16 : 16; };
        struct { char _at394_bits_field_394_0_15[0xc]; unsigned field_394_0_15 : 15; };
        struct { char _at394_bits_listing_394[0xc]; unsigned char listing_394 : 1; unsigned char : 5;
            unsigned char keepUtf8 : 1; };
        struct { char _at394_bits_ownSegments[0xc]; unsigned char ownSegments : 1; };
        struct { char _at394_bits_utf16[0xc]; unsigned char utf16 : 6; };
        struct { char _at394_bits_field_394_0_16[0xc]; unsigned long field_394_0_16 : 16; unsigned long securityCheck : 1;
            unsigned long field_394_17 : 15; };
        struct { char _at394_bits_field_394_16_1[0xc]; unsigned long : 16; unsigned long field_394_16_1 : 1; };
        struct { char _at398_bits_bit0[0x10]; unsigned bit0 : 1; unsigned bit1 : 1; unsigned flag398_2 : 1;
            unsigned targetWinRt : 1; unsigned flag398_4 : 1; unsigned flag398_5 : 1; unsigned flag398_6 : 1;
            unsigned flag398_7 : 1; unsigned flag398_8 : 1; unsigned flag398_9 : 1; unsigned flag398_10 : 1;
            unsigned flag398_11 : 1; unsigned flag398_12 : 1; unsigned flag398_13 : 1; unsigned flag398_14 : 1;
            unsigned flag398_15 : 1; unsigned flag398_16 : 4; unsigned flag398_20 : 1; unsigned flag398_21 : 1;
            unsigned flag398_22 : 1; unsigned flag398_23 : 4; unsigned bgiChecks : 4; unsigned noNativeMetadata : 1; };
        struct { char _at398_bits_flag398_0[0x10]; unsigned flag398_0 : 1; unsigned flag398_1 : 1; unsigned field_398_2 : 30; };
        struct { char _at398_bits_field_398_0[0x10]; unsigned field_398_0 : 1; unsigned isManaged : 1; };
        struct { char _at398_bits_isMsil[0x10]; unsigned : 1; unsigned isMsil : 1; };
        struct { char _at398_bits_flag0[0x10]; unsigned char flag0 : 1; unsigned char field_398_1 : 1; };
        struct { char _at398_bits_flag_398_0[0x10]; unsigned char flag_398_0 : 1; };
        char _rest[0x28];
    };
};
