// ttfio's binding with tables initialized when the native module loads.
// SPDX-License-Identifier: MIT

#include "../src/mod_ttfio.c"
#define mpy_init ttfio_init_tables
#include "natmod_init.c"
#undef mpy_init

mp_obj_t mpy_init(mp_obj_fun_bc_t *self, size_t n_args, size_t n_kw, mp_obj_t *args) {
    // Validate the object representation before probing the float ABI.
    mp_obj_t result = ttfio_init_tables(self, n_args, n_kw, args);
    #if defined(__ARM_PCS_VFP) && defined(__ARM_FP) && (__ARM_FP & 0x4)
    const mp_float_t expected = 37.0f;
    mp_obj_t probe = mp_obj_new_float(expected);
    // Check the boxed value in firmware too. A softfp callee can leave s0
    // holding the original argument, making a round trip alone look correct.
    if (mp_obj_get_type(probe) != &mp_type_float
        || mp_binary_op(MP_BINARY_OP_EQUAL, probe, MP_OBJ_NEW_SMALL_INT(37)) != mp_const_true
        || mp_obj_get_float(probe) != expected) {
        mp_raise_msg(&mp_type_ImportError, "ttfio.mpy armv7emsp needs hard-float MicroPython firmware");
    }
    #endif
    return result;
}
