// tagSYM: the compiler's symbol of one variable, temporary, register, constant or label.
//
// The first 0x34 bytes are the same for every kind of symbol. What follows depends on the kind, so the same bytes have several
// meanings there; a label keeps the tuple it stands for at the odd offset 0x37. Earlier members are used again too, by different
// phases of the compiler. Members of one type at one place stand on one line: they are the same bytes, named for what they mean
// to a phase or a kind of symbol. field_ and the offset is one whose meaning is not known.
#pragma once
#include "tuple.h"

struct tagBLOCK;
struct tagBV;
struct tagGOPTLIST;
struct tagMETHOD;
struct tagPAS;
struct tagSYMBOL;
struct tagSYMLINK;
struct tagSYMLIST;

struct tagSYM {
    TupleType type;
    union {
        tagSYMBOL *symbol, *fe, *symbol_4, *local, *info_4, *sym_4;
        int field_4;
        tagSYM *field_4_sym, *variable, *base_4, *source, *value, *symbol_sym, *def_4, *definition_4, *next_4, *location;
        void *symbol_p, *ssr, *name_4;
        unsigned field_4_u;
    };
    union {
        int field_8;
        unsigned field_8_u, flags_8;
        struct {
            union { unsigned char kind, storage, opcode, regClass, cls, symbolClass; char kind_8_c; };
            union { unsigned char flags, used, symFlags, fl5; char field_9_c; };
            union { unsigned char field_a, flags_a, flags_a_b, gcFlags, marks, fl6, visited, mark; char field_a_c; };
            union { unsigned char field_b, flags_b, flags_b_b, flags_a_b_b, fl7; char field_b_c; };
        };
        struct { char pad_a_[2]; short field_a_s; };
        // the bytes at 0x9, 0xa and 0xb as single bits
        struct { unsigned char : 8; unsigned char : 1; unsigned char fl5_1 : 1; unsigned char : 5; unsigned char addressTaken : 1;
            unsigned char : 2; unsigned char flag_a_2 : 1; unsigned char field_a_3 : 1; unsigned char : 2; unsigned char isGcRef : 1;
            unsigned char fl6_7 : 1; unsigned char : 4; unsigned char alignmentChanged : 1; unsigned char field_b_5 : 1;
            unsigned char : 1; unsigned char isReadOnly : 1; };
    };
    union {
        tagSYM *base, *root, *first, *owner_sym, *equiv, *home, *parent, *aliases, *widest, *sym_sym, *overlaps, *representative,
            *fullReg, *symbol_c, *full, *name, *family, *primary, *whole, *def_c, *alias, *self, *equivHead, *component,
            *source_c, *subSym, *real_c, *be_sym, *classType, *info_c;
        tagSYMLINK *owner, *link;
        void *base_p, *info_c_p, *interf, *equiv_p, *ptr_c, *owner_p;
        int field_c_int, id_c, number_c, base_int, key_c;
        tagSYMBOL *symbol_c_symbol, *sym, *base_symbol;
        Tuple *uses_c, *name_tuple;
        unsigned char kind_c;
        unsigned pasIndex;
        tagSYMLIST *symbols;
    };
    union {
        tagSYM *next, *nextEquiv, *nextAlias, *nextPart, *equiv_10, *part, *nextOverlap, *nextPiece, *overlaps_10, *link_10,
            *sibling, *next_root;
        int field_10, priority, benefit, start;
        void *others;
    };
    union {
        int field_14, lifetime, ty;
        tagSYM *field_14_sym, *assigned, *phys, *real, *physReg;
        unsigned field_14_u, bitMask, mask;
        void *field_14_p;
    };
    union {
        Tuple *def, *definition, *value_18, *copyTuple, *uses_18, *assign, *owner_18;
        int field_18, def_int, offset_18, stackOffset_18, isVariable;
        void *field_18_p, *definition_p, *variable_18, *aliasInfo, *ptr_18;
        tagSYM *nextList, *original;
        unsigned field_18_u, def_u, frameOffset, alignMask;
    };
    union {
        int field_1c, offset_1c, weight;
        void *field_1c_p, *value_1c, *hash, *hsh, *defs_1c, *node;
        tagSYM *prevList, *owner_1c;
        unsigned field_1c_u;
        Tuple *use_1c;
    };
    union {
        unsigned number, regno, globalRegno, key, index, bit, reg, id, regnum, bitIndex, flags_20, size_20, flags_20_u, physReg_20, bitNumber, attrib;
        int number_int, reg_int, id_int, storage_20, regId, index_int, kind_20;
        unsigned char flags_20_b;
        unsigned short line;
        Tuple *definition_20;
    };
    union {
        int size, offset_24, id_24;
        unsigned size_u, u24, pas, number_24, offset_24_u;
        tagSYM *field_24_sym;
        tagBV *field_24_bv, *livebv, *components, *splits, *available;
        void *field_24_p;
        tagSYMBOL *function;
        struct { char pad_24; unsigned char field_25; };
    };
    union { int offset, low_bound, size_28, number_28, bitOffset; unsigned offset_u, number_28_u; tagSYM *field_28_sym; };
    union {
        int field_2c, encoding, offset_2c, stackOffset, code, bit_2c, home_2c, frameOffset_2c;
        tagSYM *field_2c_sym, *rename, *freeNext, *renamed, *nextDead, *nextFree, *symList, *whole_2c;
        Tuple *value_2c, *constant, *operand, *leaf;
        unsigned index_2c, code_u;
        tagBLOCK *firstBlock, *first_2c;
        unsigned char encoding_b;
    };
    union {
        int field_30, alignment_int;
        struct { unsigned char : 8; unsigned char isRefPtr : 1; };    // at 0x31
        tagBLOCK *lastBlock, *last_30;
        tagSYM *symListEnd, *regTable;
        struct {
            union { unsigned char alignment, restrictIndex, alignmentLog2Plus1, alignCode; };
            union { unsigned char flags_31, flags_31_b, managed; };
        };
    };
    union {
        struct {
            union {
                int field_34;
                tagSYM *field_34_sym, *next_34, *classNext, *replacement, *nextPreferred, *nextMade, *nextInitial, *nextLocal,
                    *link_34, *nextMember, *preferred, *nextLive, *previous, *outerScope, *nextInOverlay, *nextPreference,
                    *nextExtra, *prev;
                void *field_34_p, *undo_list;
                struct {
                    union { unsigned char field_34_b, kind_34, storage_34, alignment_34; };
                    union { unsigned char field_35, flags_35, kind_35, labelKind, subcls; char kind35; };
                    union { char field_36; unsigned char flags_36; };
                };
            };
            union {
                int field_38, defs_38;
                unsigned field_38_u, candidate, flags_38, index_38, number_38, tag, value_38, lifetime_38, tagKey, cse,
                    position_38, extraPosition, index_38_u, id_38, idx, key_38;
                tagPAS *members, *children, *uses_38, *list;
                void *field_38_p, *info, *members_p, *dds;
                tagBV *field_38_bv, *defs_38_bv, *pasBv, *liveOnDef, *conflicts;
                tagSYM *field_38_sym, *nextGroup, *replacement_38, *copy_38, *protectedCopy, *next_38;
                Tuple *writer, *def_38, *tempDef;
                tagSYMLIST *members_symlist;
                tagSYMBOL *addressSymbol;
                struct {
                    union { unsigned char nestDepth, storeCount, marked, live, depth; };
                    union { unsigned char field_39, usedOutside, isDead, dead, highGarbage; };
                    union { unsigned char flags3a, usedInside, flags_3a_b; };
                    union { unsigned char byAddress, flags_3b; };
                };
                struct { char pad_3a_[2]; union { unsigned short flags_3a, gflags, flags_3a_w; }; };
            };
            union {
                Tuple *last, *use, *uses_3c, *value_3c, *store, *lastStore;
                int field_3c, uses_3c_int, vulnerable, protect, candidate_3c, hasWhole;
                unsigned bit_3c, index_3c;
                tagSYM *parent_3c, *home_3c, *base_3c, *map, *canonical, *replacement_3c;
                tagBV *targets, *pointsTo;
                void *field_3c_p, *prefs, *uses_3c_p;
                tagGOPTLIST *derived;
                struct { unsigned char field_3c_b; unsigned char field_3d; char pad_3e; unsigned char flags3f; };
            };
            union {
                int field_40, writes, slot, partialWrite, home_40, defCount;
                unsigned field_40_u, defs_40, uses_40, references, firstDef, weight_40, addrKey, slot_u;
                tagSYM *copy, *nextGlobal, *replacement_40, *pointee, *base_40;
                void *field_40_p, *info_40;
                Tuple *def_40, *recalc;
                tagBV *deps, *bv40;
                struct { unsigned char field_40_b; unsigned char field_41; unsigned char field_42; };
            };
            union {
                unsigned char flags_44, flags_44_b, p40;
                int field_44, uses_44, benefit_44, ord, addrOffset, useCount;
                tagBV *shadowParams, *avoid, *antiPreference, *antiPreferred, *loads;
                unsigned refs, secondDef;
                tagGOPTLIST *derived_44, *copies, *assignments_44;
                tagSYM *tracked;
            };
            union {
                int field_48, position, hasTracked;
                tagBV *expressions, *killVector, *conflicts_48, *stores;
                void *field_48_p, *conflicts_48_p;
                unsigned order, use_48;
            };
            union { tagBV *assignments; unsigned char defined, access; };
            union { unsigned char flags_50, flags_50_b; unsigned generation, flags_50_u; void *field_50; tagGOPTLIST *folds; };
            union { tagMETHOD *method; tagSYMBOL *type_symbol; };
            int field_58;
            union {
                tagGOPTLIST *defs, *uses_5c, *list_5c, *aliasRefs;
                void *uses_5c_p;
                Tuple *candidate_5c, *intrinDef;
            };
            union { tagGOPTLIST *uses, *folded, *list_60, *increments, *defs_60; Tuple *use_60; unsigned short flags_60; };
        };
#pragma pack(push, 1)
        struct { char to_37_label[3]; union { Tuple *label, *target; }; };
        struct { char to_37_label_int[3]; int label_int; };
        struct { char to_37_symbol_37[3]; tagSYMBOL *symbol_37; };
        struct { char to_3b_level[7]; union { int level, state; }; };
        struct { char to_3b_field_3b_u[7]; unsigned field_3b_u; };
        struct { char to_3b_bits[7]; unsigned storage_3b : 5; unsigned access_3b : 4; unsigned : 6; unsigned bit_15 : 1; };
        struct { char to_47_bits[0x13]; unsigned short isUserLabel : 1; unsigned short : 1; unsigned short field_47_2 : 1; unsigned short isHandler : 1; };
        struct { char to_47[0x13]; unsigned short field_47; };
        struct { char to_5d[0x29]; unsigned short priority_5d; };
        struct { char to_3a_bits[6]; unsigned short flag_3a_0 : 1; unsigned short isInductionVariable : 1; unsigned short field_3a_2 : 1;
            unsigned short isCandidate : 1; unsigned short isLiveOutside : 1; unsigned short : 2; unsigned short flag_3a_7 : 1; };
        struct { char to_44_bits[0x10]; unsigned char manyDefs : 1; unsigned char manyUses : 1; };
        struct { char to_4d_read[0x19]; unsigned char read; unsigned char written; };
        struct { char to_60_bits[0x2c]; unsigned short intrinMoved : 1; unsigned short intrinVaries : 1; };
#pragma pack(pop)
    };
};
