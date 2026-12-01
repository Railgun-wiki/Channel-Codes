#include "channel_codes/convolutional.h"

extern "C" cc_status cc_conv_init_trellis(cc_conv_trellis *)
{
    return CC_NOT_IMPLEMENTED;
}

extern "C" cc_status cc_conv_encoded_size(size_t, size_t *)
{
    return CC_NOT_IMPLEMENTED;
}

extern "C" cc_status cc_conv_encode(
    const cc_conv_trellis *, const cc_bit *, size_t, cc_bit *, size_t)
{
    return CC_NOT_IMPLEMENTED;
}
