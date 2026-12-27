// The table of the OpenMP helpers, and which of them updates a variable atomically.
#include "omp_helpers.h"

extern const tagOMPHELPER OmpHelperArray[OMPH_COUNT];
extern const OMPHELPER_ENUM g_1001cb48[9][2][4], g_1001cc68[4][2];

// For integers: by the operator, unsigned or not, and the size (1, 2, 4 and 8 bytes).
// @ 0x1001cb48 data
const OMPHELPER_ENUM g_1001cb48[9][2][4] = {
    { { OMPH_ATOMIC_ADD_I1, OMPH_ATOMIC_ADD_I2, OMPH_ATOMIC_ADD_I4, OMPH_ATOMIC_ADD_I8 },
      { OMPH_ATOMIC_ADD_I1, OMPH_ATOMIC_ADD_I2, OMPH_ATOMIC_ADD_I4, OMPH_ATOMIC_ADD_I8 } },
    { { OMPH_ATOMIC_SUB_I1, OMPH_ATOMIC_SUB_I2, OMPH_ATOMIC_SUB_I4, OMPH_ATOMIC_SUB_I8 },
      { OMPH_ATOMIC_SUB_I1, OMPH_ATOMIC_SUB_I2, OMPH_ATOMIC_SUB_I4, OMPH_ATOMIC_SUB_I8 } },
    { { OMPH_ATOMIC_MUL_I1, OMPH_ATOMIC_MUL_I2, OMPH_ATOMIC_MUL_I4, OMPH_ATOMIC_MUL_I8 },
      { OMPH_ATOMIC_MUL_I1, OMPH_ATOMIC_MUL_I2, OMPH_ATOMIC_MUL_I4, OMPH_ATOMIC_MUL_I8 } },
    { { OMPH_ATOMIC_DIV_I1, OMPH_ATOMIC_DIV_I2, OMPH_ATOMIC_DIV_I4, OMPH_ATOMIC_DIV_I8 },
      { OMPH_ATOMIC_DIV_UI1, OMPH_ATOMIC_DIV_UI2, OMPH_ATOMIC_DIV_UI4, OMPH_ATOMIC_DIV_UI8 } },
    { { OMPH_ATOMIC_AND_I1, OMPH_ATOMIC_AND_I2, OMPH_ATOMIC_AND_I4, OMPH_ATOMIC_AND_I8 },
      { OMPH_ATOMIC_AND_I1, OMPH_ATOMIC_AND_I2, OMPH_ATOMIC_AND_I4, OMPH_ATOMIC_AND_I8 } },
    { { OMPH_ATOMIC_XOR_I1, OMPH_ATOMIC_XOR_I2, OMPH_ATOMIC_XOR_I4, OMPH_ATOMIC_XOR_I8 },
      { OMPH_ATOMIC_XOR_I1, OMPH_ATOMIC_XOR_I2, OMPH_ATOMIC_XOR_I4, OMPH_ATOMIC_XOR_I8 } },
    { { OMPH_ATOMIC_OR_I1, OMPH_ATOMIC_OR_I2, OMPH_ATOMIC_OR_I4, OMPH_ATOMIC_OR_I8 },
      { OMPH_ATOMIC_OR_I1, OMPH_ATOMIC_OR_I2, OMPH_ATOMIC_OR_I4, OMPH_ATOMIC_OR_I8 } },
    { { OMPH_ATOMIC_SHL_I1, OMPH_ATOMIC_SHL_I2, OMPH_ATOMIC_SHL_I4, OMPH_ATOMIC_SHL_I8 },
      { OMPH_ATOMIC_SHL_I1, OMPH_ATOMIC_SHL_I2, OMPH_ATOMIC_SHL_I4, OMPH_ATOMIC_SHL_I8 } },
    { { OMPH_ATOMIC_SHR_I1, OMPH_ATOMIC_SHR_I2, OMPH_ATOMIC_SHR_I4, OMPH_ATOMIC_SHR_I8 },
      { OMPH_ATOMIC_SHR_UI1, OMPH_ATOMIC_SHR_UI2, OMPH_ATOMIC_SHR_UI4, OMPH_ATOMIC_SHR_UI8 } },
};

// For floating point: by the operator, float and double.
// @ 0x1001cc68 data
const OMPHELPER_ENUM g_1001cc68[4][2] = {
    { OMPH_ATOMIC_ADD_R4, OMPH_ATOMIC_ADD_R8 },
    { OMPH_ATOMIC_SUB_R4, OMPH_ATOMIC_SUB_R8 },
    { OMPH_ATOMIC_MUL_R4, OMPH_ATOMIC_MUL_R8 },
    { OMPH_ATOMIC_DIV_R4, OMPH_ATOMIC_DIV_R8 },
};

// The parameters are strings of OmpHelperType.
// @ 0x1001cc88 data
const tagOMPHELPER OmpHelperArray[OMPH_COUNT] = {
    { "_vcomp_barrier", "?_vcomp_barrier@@$$J0YAXXZ", 1, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_master_barrier", "?_vcomp_master_barrier@@$$J0YAXXZ", 0, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_copyprivate_broadcast", "?_vcomp_copyprivate_broadcast@@$$J0YAXHZZ", 1, 1, { 0 }, 1, OMPT_VOID, { 0 }, "\x01" }, // INT
    { "_vcomp_copyprivate_receive", "?_vcomp_copyprivate_receive@@$$J0YAPAXXZ", 0, 0, { 0 }, 0, OMPT_VOID_PTR, { 0 }, "" },
    { "_vcomp_enter_critsect", "?_vcomp_enter_critsect@@$$J0YAXPAPAX@Z", 1, 0, { 0 }, 1, OMPT_VOID, { 0 }, "\x1a" }, // VOID_PTR_PTR
    { "_vcomp_flush", "?_vcomp_flush@@$$J0YAXHZZ", 0, 1, { 0 }, 1, OMPT_VOID, { 0 }, "\x19" }, // VOID_PTR
    { "_vcomp_fork", "?_vcomp_fork@@$$J0YAXHHPAXZZ", 0, 1, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x01\x19" }, // INT, INT, VOID_PTR
    { "_vcomp_for_dynamic_init", "?_vcomp_for_dynamic_init@@$$J0YAXHHHHH@Z", 0, 0, { 0 }, 5, OMPT_VOID, { 0 }, "\x01\x04\x04\x04\x04" }, // INT, I4, I4, I4, I4
    { "_vcomp_for_dynamic_init_i8", "?_vcomp_for_dynamic_init_i8@@$$J0YAXH_J000@Z", 0, 0, { 0 }, 5, OMPT_VOID, { 0 }, "\x01\x05\x05\x05\x05" }, // INT, I8, I8, I8, I8
    { "_vcomp_for_dynamic_next", "?_vcomp_for_dynamic_next@@$$J0YAHPAH0@Z", 0, 0, { 0 }, 2, OMPT_INT, { 0 }, "\x10\x10" }, // I4_PTR, I4_PTR
    { "_vcomp_for_dynamic_next_i8", "?_vcomp_for_dynamic_next_i8@@$$J0YAHPA_J0@Z", 0, 0, { 0 }, 2, OMPT_INT, { 0 }, "\x11\x11" }, // I8_PTR, I8_PTR
    { "_vcomp_for_static_end", "?_vcomp_for_static_end@@$$J0YAXXZ", 0, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_for_static_init", "?_vcomp_for_static_init@@$$J0YAXHHHHPAH0000@Z", 0, 0, { 0 }, 9, OMPT_VOID, { 0 }, "\x04\x04\x04\x04\x10\x10\x10\x10\x10" }, // I4, I4, I4, I4, I4_PTR, I4_PTR, I4_PTR, I4_PTR, I4_PTR
    { "_vcomp_for_static_init_i8", "?_vcomp_for_static_init_i8@@$$J0YAX_J000PA_J1111@Z", 0, 0, { 0 }, 9, OMPT_VOID, { 0 }, "\x05\x05\x05\x05\x11\x11\x11\x11\x11" }, // I8, I8, I8, I8, I8_PTR, I8_PTR, I8_PTR, I8_PTR, I8_PTR
    { "_vcomp_for_static_simple_init", "?_vcomp_for_static_simple_init@@$$J0YAXHHHHPAH0@Z", 0, 0, { 0 }, 6, OMPT_VOID, { 0 }, "\x04\x04\x04\x01\x10\x10" }, // I4, I4, I4, INT, I4_PTR, I4_PTR
    { "_vcomp_for_static_simple_init_i8", "?_vcomp_for_static_simple_init_i8@@$$J0YAX_J00HPA_J1@Z", 0, 0, { 0 }, 6, OMPT_VOID, { 0 }, "\x05\x05\x05\x01\x11\x11" }, // I8, I8, I8, INT, I8_PTR, I8_PTR
    { "_vcomp_leave_critsect", "?_vcomp_leave_critsect@@$$J0YAXPAX@Z", 1, 0, { 0 }, 1, OMPT_VOID, { 0 }, "\x19" }, // VOID_PTR
    { "_vcomp_master_begin", "?_vcomp_master_begin@@$$J0YAHXZ", 0, 0, { 0 }, 0, OMPT_INT, { 0 }, "" },
    { "_vcomp_master_end", "?_vcomp_master_end@@$$J0YAXXZ", 0, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_ordered_begin", "?_vcomp_ordered_begin@@$$J0YAXXZ", 1, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_ordered_end", "?_vcomp_ordered_end@@$$J0YAXXZ", 1, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_ordered_loop_end", "?_vcomp_ordered_loop_end@@$$J0YAXXZ", 0, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_reduction_i1", "?_vcomp_reduction_i1@@$$J0YAXHPADD@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x0e\x02" }, // INT, I1_PTR, I1
    { "_vcomp_reduction_i2", "?_vcomp_reduction_i2@@$$J0YAXHPAFF@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x0f\x03" }, // INT, I2_PTR, I2
    { "_vcomp_reduction_i4", "?_vcomp_reduction_i4@@$$J0YAXHPAHH@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x10\x04" }, // INT, I4_PTR, I4
    { "_vcomp_reduction_i8", "?_vcomp_reduction_i8@@$$J0YAXHPA_J_J@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x11\x05" }, // INT, I8_PTR, I8
    { "_vcomp_reduction_u1", "?_vcomp_reduction_u1@@$$J0YAXHPAEE@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x13\x07" }, // INT, U1_PTR, U1
    { "_vcomp_reduction_u2", "?_vcomp_reduction_u2@@$$J0YAXHPAGG@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x14\x08" }, // INT, U2_PTR, U2
    { "_vcomp_reduction_u4", "?_vcomp_reduction_u4@@$$J0YAXHPAII@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x15\x09" }, // INT, U4_PTR, U4
    { "_vcomp_reduction_u8", "?_vcomp_reduction_u8@@$$J0YAXHPA_K_K@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x16\x0a" }, // INT, U8_PTR, U8
    { "_vcomp_reduction_r4", "?_vcomp_reduction_r4@@$$J0YAXHPAMM@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x17\x0b" }, // INT, R4_PTR, R4
    { "_vcomp_reduction_r8", "?_vcomp_reduction_r8@@$$J0YAXHPANN@Z", 0, 0, { 0 }, 3, OMPT_VOID, { 0 }, "\x01\x18\x0c" }, // INT, R8_PTR, R8
    { "_vcomp_sections_init", "?_vcomp_sections_init@@$$J0YAXH@Z", 0, 0, { 0 }, 1, OMPT_VOID, { 0 }, "\x01" }, // INT
    { "_vcomp_sections_next", "?_vcomp_sections_next@@$$J0YAHXZ", 0, 0, { 0 }, 0, OMPT_INT, { 0 }, "" },
    { "_vcomp_set_num_threads", "?_vcomp_set_num_threads@@$$J0YAXH@Z", 0, 0, { 0 }, 1, OMPT_VOID, { 0 }, "\x01" }, // INT
    { "_vcomp_get_thread_num", "?_vcomp_get_thread_num@@$$J0YAHXZ", 0, 0, { 0 }, 0, OMPT_INT, { 0 }, "" },
    { "_vcomp_single_begin", "?_vcomp_single_begin@@$$J0YAHH@Z", 0, 0, { 0 }, 1, OMPT_INT, { 0 }, "\x01" }, // INT
    { "_vcomp_single_end", "?_vcomp_single_end@@$$J0YAXXZ", 0, 0, { 0 }, 0, OMPT_VOID, { 0 }, "" },
    { "_vcomp_atomic_add_i1", "?_vcomp_atomic_add_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_add_i2", "?_vcomp_atomic_add_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_add_i4", "?_vcomp_atomic_add_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_add_i8", "?_vcomp_atomic_add_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_sub_i1", "?_vcomp_atomic_sub_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_sub_i2", "?_vcomp_atomic_sub_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_sub_i4", "?_vcomp_atomic_sub_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_sub_i8", "?_vcomp_atomic_sub_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_mul_i1", "?_vcomp_atomic_mul_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_mul_i2", "?_vcomp_atomic_mul_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_mul_i4", "?_vcomp_atomic_mul_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_mul_i8", "?_vcomp_atomic_mul_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_div_i1", "?_vcomp_atomic_div_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_div_i2", "?_vcomp_atomic_div_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_div_i4", "?_vcomp_atomic_div_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_div_i8", "?_vcomp_atomic_div_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_div_ui1", "?_vcomp_atomic_div_ui1@@$$J0YAXPAEE@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x13\x07" }, // U1_PTR, U1
    { "_vcomp_atomic_div_ui2", "?_vcomp_atomic_div_ui2@@$$J0YAXPAGG@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x14\x08" }, // U2_PTR, U2
    { "_vcomp_atomic_div_ui4", "?_vcomp_atomic_div_ui4@@$$J0YAXPAII@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x15\x09" }, // U4_PTR, U4
    { "_vcomp_atomic_div_ui8", "?_vcomp_atomic_div_ui8@@$$J0YAXPA_K_K@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x16\x0a" }, // U8_PTR, U8
    { "_vcomp_atomic_and_i1", "?_vcomp_atomic_and_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_and_i2", "?_vcomp_atomic_and_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_and_i4", "?_vcomp_atomic_and_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_and_i8", "?_vcomp_atomic_and_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_xor_i1", "?_vcomp_atomic_xor_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_xor_i2", "?_vcomp_atomic_xor_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_xor_i4", "?_vcomp_atomic_xor_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_xor_i8", "?_vcomp_atomic_xor_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_or_i1", "?_vcomp_atomic_or_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_or_i2", "?_vcomp_atomic_or_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_or_i4", "?_vcomp_atomic_or_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_or_i8", "?_vcomp_atomic_or_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_shl_i1", "?_vcomp_atomic_shl_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_shl_i2", "?_vcomp_atomic_shl_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_shl_i4", "?_vcomp_atomic_shl_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_shl_i8", "?_vcomp_atomic_shl_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x11\x05" }, // I8_PTR, I8
    { "_vcomp_atomic_shr_i1", "?_vcomp_atomic_shr_i1@@$$J0YAXPADD@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0e\x02" }, // I1_PTR, I1
    { "_vcomp_atomic_shr_i2", "?_vcomp_atomic_shr_i2@@$$J0YAXPAFF@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x0f\x03" }, // I2_PTR, I2
    { "_vcomp_atomic_shr_i4", "?_vcomp_atomic_shr_i4@@$$J0YAXPAHH@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x10\x04" }, // I4_PTR, I4
    { "_vcomp_atomic_shr_i8", "?_vcomp_atomic_shr_i8@@$$J0YAXPA_J_J@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x16\x0a" }, // U8_PTR, U8
    { "_vcomp_atomic_shr_ui1", "?_vcomp_atomic_shr_ui1@@$$J0YAXPAEE@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x13\x07" }, // U1_PTR, U1
    { "_vcomp_atomic_shr_ui2", "?_vcomp_atomic_shr_ui2@@$$J0YAXPAGG@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x14\x08" }, // U2_PTR, U2
    { "_vcomp_atomic_shr_ui4", "?_vcomp_atomic_shr_ui4@@$$J0YAXPAII@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x15\x09" }, // U4_PTR, U4
    { "_vcomp_atomic_shr_ui8", "?_vcomp_atomic_shr_ui8@@$$J0YAXPA_K_K@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x16\x0a" }, // U8_PTR, U8
    { "_vcomp_atomic_add_r4", "?_vcomp_atomic_add_r4@@$$J0YAXPAMM@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x17\x0b" }, // R4_PTR, R4
    { "_vcomp_atomic_add_r8", "?_vcomp_atomic_add_r8@@$$J0YAXPANN@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x18\x0c" }, // R8_PTR, R8
    { "_vcomp_atomic_sub_r4", "?_vcomp_atomic_sub_r4@@$$J0YAXPAMM@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x17\x0b" }, // R4_PTR, R4
    { "_vcomp_atomic_sub_r8", "?_vcomp_atomic_sub_r8@@$$J0YAXPANN@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x18\x0c" }, // R8_PTR, R8
    { "_vcomp_atomic_mul_r4", "?_vcomp_atomic_mul_r4@@$$J0YAXPAMM@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x17\x0b" }, // R4_PTR, R4
    { "_vcomp_atomic_mul_r8", "?_vcomp_atomic_mul_r8@@$$J0YAXPANN@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x18\x0c" }, // R8_PTR, R8
    { "_vcomp_atomic_div_r4", "?_vcomp_atomic_div_r4@@$$J0YAXPAMM@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x17\x0b" }, // R4_PTR, R4
    { "_vcomp_atomic_div_r8", "?_vcomp_atomic_div_r8@@$$J0YAXPANN@Z", 0, 0, { 0 }, 2, OMPT_VOID, { 0 }, "\x18\x0c" }, // R8_PTR, R8
};
