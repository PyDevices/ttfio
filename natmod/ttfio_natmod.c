// ttfio's binding with tables initialized when the native module loads.
// SPDX-License-Identifier: MIT

#include "../src/mod_ttfio.c"

static const char *ttfio_check_import(void) {
    #if defined(__ARM_PCS_VFP) && defined(__ARM_FP) && (__ARM_FP & 0x4)
    const mp_float_t expected = 37.0f;
    mp_obj_t probe = mp_obj_new_float(expected);
    // Check the boxed value in firmware too. A softfp callee can leave s0
    // holding the original argument, making a round trip alone look correct.
    if (mp_obj_get_type(probe) != &mp_type_float
        || mp_binary_op(MP_BINARY_OP_EQUAL, probe, MP_OBJ_NEW_SMALL_INT(37)) != mp_const_true
        || mp_obj_get_float(probe) != expected) {
        return "ttfio.mpy armv7emsp needs hard-float MicroPython firmware";
    }
    #endif
    return NULL;
}

#define NATMOD_IMPORT_CHECK ttfio_check_import
#include "natmod_init.c"
