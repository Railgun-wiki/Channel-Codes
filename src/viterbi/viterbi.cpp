#include "channel_codes/viterbi.h"

extern "C" cc_status cc_viterbi_decode_hard(
    const cc_conv_trellis *, const cc_bit *, size_t, size_t, cc_bit *, size_t)
{
    return CC_NOT_IMPLEMENTED;
}

extern "C" cc_status cc_viterbi_decode_soft(
    const cc_conv_trellis *, const double *, size_t, size_t, cc_bit *, size_t)
{
    return CC_NOT_IMPLEMENTED;
}
